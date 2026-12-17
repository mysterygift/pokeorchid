// The Pinestamp Show, at the ranch's show ring (Part 2 of docs/orchid/pinestamp_allotments.md). Every fourth market day, one of the herd can
// be entered against three from the rest of Tosa. The numbers to tune are in src/data/ranch_shows.h, the script's in
// data/scripts/ranch_shows.pory and the ring's in dev_scripts/pinestamp_allotments/install_shows.py.
//
// Who turns up and how well they do follows from the date and the player's own ranch, so saving first doesn't change them.
#include "global.h"
#include "allotment.h"
#include "clock.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fake_rtc.h"
#include "money.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "ranch.h"
#include "ranch_shows.h"
#include "ranch_town.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/allotment.h"
#include "constants/map_event_ids.h"
#include "constants/siirtc.h"
#include "data/ranch_shows.h"

#define RANCH (&gSaveBlock3Ptr->ranch)

STATIC_ASSERT(STAR_MARKS * RANCH_STARS_MAX + FRIENDSHIP_MARKS + BRUSHED_MARKS + BORN_MARKS == 100, RanchShowIsOutOfAHundred);
STATIC_ASSERT(ARRAY_COUNT(sRivals) >= RANCH_SHOW_ENTRIES - 1, RanchShowHasEnoughRivals);

// ---------------------------------------------------------------- when

// To the day of the show, 0 if that's today. RANCH_NONE without a ring
static u32 GetDaysLeft(void)
{
    u32 weekday = GetDayOfWeek(), today = gLocalTime.days, left; // the first sets gLocalTime

    if (!Ranch_HasBuilding(RANCH_BUILDING_SHOW_RING))
        return RANCH_NONE;
    if (Allotment_GetFestival() >= ALLOTMENT_FESTIVAL_PLANNED)
        return (gSaveBlock3Ptr->allotment.festivalDay - today + SHOW_DAYS / 2) % SHOW_DAYS;
    left = (SHOW_WEEKDAY + WEEKDAY_COUNT - weekday) % WEEKDAY_COUNT;
    return ((today + left) / WEEKDAY_COUNT + RANCH->seed) % 2 == 0 ? left : left + WEEKDAY_COUNT;
}

// The judge is there
bool32 RanchShow_IsOn(void)
{
    return GetDaysLeft() == 0 && gLocalTime.hours >= SHOW_OPENS && gLocalTime.hours < SHOW_CLOSES;
}

// To the next one the player could enter
u32 RanchShow_GetDaysLeft(void)
{
    u32 left = GetDaysLeft();

    return left == 0 && (gLocalTime.hours >= SHOW_CLOSES || RANCH->showToday) ? SHOW_DAYS : left;
}

void RanchShow_NewDay(void)
{
    RANCH->showToday = FALSE;
}

// ---------------------------------------------------------------- who

// RANCH_SHOW_*: whether one of the herd can be entered
u32 RanchShow_Check(u32 animal)
{
    if (!Ranch_IsHere(animal) || Ranch_IsEgg(animal))
        return RANCH_SHOW_NOBODY;
    if (RANCH->animals[animal].dengs)
        return RANCH_SHOW_DENGS;
    if (Ranch_IsYoung(animal))
        return RANCH_SHOW_YOUNG;
    if (RANCH->animals[animal].hungry)
        return RANCH_SHOW_HUNGRY;
    return RANCH->animals[animal].brushed ? RANCH_SHOW_READY : RANCH_SHOW_NOT_BRUSHED;
}

// Out of 100
u32 RanchShow_GetMarks(u32 animal)
{
    return Ranch_GetStars(animal) * STAR_MARKS
         + GetBoxMonData(Ranch_GetMon(animal), MON_DATA_FRIENDSHIP) * FRIENDSHIP_MARKS / MAX_FRIENDSHIP
         + (RANCH->animals[animal].brushed ? BRUSHED_MARKS : 0)
         + (Ranch_GetAnimalsWork(animal) == RANCH_WORK_SHOWS ? BORN_MARKS : 0);
}

// Lines them up and puts them in order. Nothing's changed
void RanchShow_Judge(u32 animal, struct RanchShow *show)
{
    rng_value_t rng;
    u32 i, j, rival, taken = 0;

    RtcCalcLocalTime();
    rng = LocalRandomSeed((RANCH->seed ^ 0x5409) + gLocalTime.days * 7919);
    for (i = 0; i < RANCH_SHOW_ENTRIES; i++)
    {
        show->places[i] = i;
        if (i == RANCH_SHOW_PLAYER)
        {
            show->species[i] = GetBoxMonData(Ranch_GetMon(animal), MON_DATA_SPECIES);
            show->marks[i] = RanchShow_GetMarks(animal);
            continue;
        }
        for (rival = LocalRandom(&rng) % ARRAY_COUNT(sRivals); (taken >> rival) & 1; rival = (rival + 1) % ARRAY_COUNT(sRivals))
            ;
        taken |= 1 << rival;
        show->rivals[i] = rival;
        show->species[i] = sRivals[rival].species;
        show->marks[i] = RIVAL_MARKS + RIVAL_PER_WIN * min(RANCH->showWins, RIVAL_WINS) + LocalRandom(&rng) % RIVAL_LUCK;
    }
    for (i = 1; i < RANCH_SHOW_ENTRIES; i++) // the player's comes first out of any who are level
    {
        u32 entry = show->places[i];

        for (j = i; j != 0 && (show->marks[show->places[j - 1]] < show->marks[entry]
                            || (show->marks[show->places[j - 1]] == show->marks[entry] && entry == RANCH_SHOW_PLAYER)); j--)
            show->places[j] = show->places[j - 1];
        show->places[j] = entry;
    }
}

static u32 GetPlace(const struct RanchShow *show)
{
    u32 place;

    for (place = 0; show->places[place] != RANCH_SHOW_PLAYER; place++)
        ;
    return place;
}

// One entry a show. The prize goes in the player's purse, as they're there to take it. Returns 0 for first to 3 for last, or RANCH_NONE
u32 RanchShow_Enter(u32 animal)
{
    struct RanchShow show;
    u32 place, friendship;

    if (RANCH->showToday || !RanchShow_IsOn() || RanchShow_Check(animal) > RANCH_SHOW_NOT_BRUSHED)
        return RANCH_NONE;
    RanchShow_Judge(animal, &show);
    place = GetPlace(&show);
    RANCH->showToday = TRUE;
    if (place == 0)
        RANCH->showWins = min(RANCH->showWins + 1, 255);
    AddMoney(&gSaveBlock1Ptr->money, sPrizes[place].pays);
    RanchTown_AddPoints(sPrizes[place].points);
    friendship = min(GetBoxMonData(Ranch_GetMon(animal), MON_DATA_FRIENDSHIP) + PROUD_FRIENDSHIP, MAX_FRIENDSHIP);
    SetBoxMonData(Ranch_GetMon(animal), MON_DATA_FRIENDSHIP, &friendship);
    Ranch_Changed();
    return place;
}

u32 RanchShow_GetOrdersPercent(void)
{
    return Ranch_HasBuilding(RANCH_BUILDING_SHOW_RING) ? ORDERS_PERCENT : 100;
}

// ---------------------------------------------------------------- scripts

// For the judge. VAR_RESULT = RANCH_SHOW_STATE_*, VAR_0x8005 = whether there's a shield to hand over, VAR_0x8006 = shows won
void RanchShow_GetHere(void)
{
    DoTimeBasedEvents();
    gSpecialVar_Result = !RanchShow_IsOn() ? RANCH_SHOW_STATE_OVER : RANCH->showToday ? RANCH_SHOW_STATE_ENTERED : RANCH_SHOW_STATE_OPEN;
    gSpecialVar_0x8005 = RANCH->showWins != 0 && !RANCH->showShield;
    gSpecialVar_0x8006 = RANCH->showWins;
}

// VAR_RESULT = days to the next show, RANCH_NONE without a ring. STR_VAR_1 = the same
void RanchShow_GetNextHere(void)
{
    gSpecialVar_Result = RanchShow_GetDaysLeft();
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// "the Miltank from Timah City", or the name of the player's
static void GetEntrysName(const struct RanchShow *show, u32 entry, u32 animal, u8 *dest)
{
    if (entry == RANCH_SHOW_PLAYER)
    {
        Ranch_GetName(animal, dest);
        return;
    }
    dest = StringCopy(dest, COMPOUND_STRING("the "));
    dest = StringCopy(dest, GetSpeciesName(show->species[entry]));
    dest = StringCopy(dest, COMPOUND_STRING(" from "));
    StringCopy(dest, sRivals[show->rivals[entry]].from);
}

// VAR_0x8004 = the player's entry. Behind a black screen. The three others are STR_VAR_1 to 3
void RanchShow_LineUpHere(void)
{
    struct RanchShow show;
    struct BoxPokemon *mon = Ranch_GetMon(gSpecialVar_0x8004);
    u16 graphics[RANCH_SHOW_ENTRIES];
    u8 *const names[] = {gStringVar1, gStringVar2, gStringVar3};
    u32 i, others = 0;

    RanchShow_Judge(gSpecialVar_0x8004, &show);
    for (i = 0; i < RANCH_SHOW_ENTRIES; i++)
    {
        if (i == RANCH_SHOW_PLAYER)
        {
            graphics[i] = GetGraphicsIdForMon(show.species[i], GetBoxMonData(mon, MON_DATA_IS_SHINY), GetBoxMonGender(mon) == MON_FEMALE);
            continue;
        }
        graphics[i] = GetGraphicsIdForMon(show.species[i], FALSE, FALSE);
        GetEntrysName(&show, i, gSpecialVar_0x8004, names[others++]);
    }
    Ranch_LineUp(graphics);
}

// VAR_0x8004 = the player's entry. VAR_RESULT = its place, 0 to 3. STR_VAR_1 to 3 = who came first, second and third.
// VAR_0x8005 = its stars, VAR_0x8006 = how well it knows the player, 0 to 2, VAR_0x8007 = whether it's been brushed, VAR_0x8008 = the
// winner's local ID, VAR_0x8009 = whether it was born for this
void RanchShow_EnterHere(void)
{
    u8 *const names[] = {gStringVar1, gStringVar2, gStringVar3};
    u32 i, animal = gSpecialVar_0x8004;
    struct RanchShow show;

    RanchShow_Judge(animal, &show);
    gSpecialVar_0x8005 = Ranch_GetStars(animal);
    gSpecialVar_0x8006 = GetBoxMonData(Ranch_GetMon(animal), MON_DATA_FRIENDSHIP) * 3 / (MAX_FRIENDSHIP + 1);
    gSpecialVar_0x8007 = RANCH->animals[animal].brushed;
    gSpecialVar_0x8008 = LOCALID_RANCH_ANIMAL_1 + show.places[0];
    gSpecialVar_0x8009 = Ranch_GetAnimalsWork(animal) == RANCH_WORK_SHOWS;
    for (i = 0; i < ARRAY_COUNT(names); i++)
        GetEntrysName(&show, show.places[i], animal, names[i]);
    gSpecialVar_Result = RanchShow_Enter(animal);
}

// Behind a black screen
void RanchShow_GoHomeHere(void)
{
    Ranch_PutOutAgain();
}

void RanchShow_GaveShield(void)
{
    RANCH->showShield = TRUE;
    Ranch_Changed();
}

// The morning of the next one, with a ring to hold it in and nobody hungry
void RanchShow_DebugNext(void)
{
    u32 animal;

    RANCH->buildings |= 1 << RANCH_BUILDING_PADDOCK | 1 << RANCH_BUILDING_PADDOCK2 | 1 << RANCH_BUILDING_SHOW_RING;
    FakeRtc_ForwardTimeTo(9, 0, 0); // tomorrow's, if it's later than that
    DoTimeBasedEvents();
    FakeRtc_AdvanceTimeBy(RanchShow_GetDaysLeft(), 0, 0, 0);
    DoTimeBasedEvents();
    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
        RANCH->animals[animal].hungry = FALSE;
}
