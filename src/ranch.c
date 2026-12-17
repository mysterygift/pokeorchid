// The Pinestamp ranch, west of the allotments: a herd of the player's own Pokémon, what they need and what they give, and the
// lessons Deng sets (Part 2 of docs/orchid/pinestamp_allotments.md).
// The Pokémon are gPokemonStoragePtr->herd and everything else is gSaveBlock3Ptr->ranch. animals[] goes with the herd, number for
// number. A pair's egg is a real one, in a place of its own in the herd from the moment it's laid: whatever counts, feeds or
// shows the animals has to leave the eggs out (IsAnimal). The numbers to tune are in src/data/ranch.h, the words in data/maps/PinestampRanch/scripts.pory, the map in
// dev_scripts/pinestamp_allotments/install_ranch.py and the screens in src/ranch_screens.c.
//
// Nothing else in the game counts the herd: not the PC's own searches (free room, the lottery, ribbons and Contest condition), nor
// anybody who asks to be shown a Pokémon, who wants to see it in the party. The Pokédex remembers them as it does any other.
#include "global.h"
#include "allotment.h"
#include "battle_setup.h"
#include "clock.h"
#include "daycare.h"
#include "decoration_inventory.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_player_avatar.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "item.h"
#include "line_break.h"
#include "mail.h"
#include "malloc.h"
#include "match_call.h"
#include "menu.h"
#include "money.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "quests.h"
#include "random.h"
#include "ranch.h"
#include "ranch_hands.h"
#include "ranch_shows.h"
#include "ranch_town.h"
#include "regions.h"
#include "rtc.h"
#include "script.h"
#include "script_menu.h"
#include "string_util.h"
#include "strings.h"
#include "constants/decorations.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/opponents.h"
#include "constants/items.h"
#include "constants/layouts.h"
#include "constants/maps.h"
#include "constants/quests.h"
#include "constants/region_map_sections.h"
#include "constants/siirtc.h"
#include "constants/script_menu.h"
#include "constants/vars.h"
#include "data/ranch.h"

#define PHONE_TEXT_WIDTH 208
#define NO_ANIMAL RANCH_NONE
#define OUT_OF_TOWN -100
#define DEBUG_ACCOUNT 20000
#define RANCH (&gSaveBlock3Ptr->ranch)

STATIC_ASSERT(sizeof(struct RanchAnimal) == 4, RanchAnimalIsFourBytes);
STATIC_ASSERT(FEED_LIMIT < 256 && CAPACITY_BARN == RANCH_HERD_COUNT, RanchFitsTheSave);
STATIC_ASSERT(2 * UNITS_WAITING < 32, RanchProduceFitsTheSave);
STATIC_ASSERT(DAYS_TO_HATCH < 8 && DAYS_TO_WORK < 8 && RANCH_PAIR_COUNT == 2, RanchDaysFitTheSave);
STATIC_ASSERT(RANCH_QUEST_COUNT <= 16 && RANCH_NEWS_COUNT <= RANCH_TOLD_SPARE_FEED, RanchBitsFitTheSave);
STATIC_ASSERT(RANCH_OUTSIDE_COUNT == LOCALID_RANCH_ANIMAL_6 - LOCALID_RANCH_ANIMAL_1 + 1, RanchAnimalsAreInOrder);
STATIC_ASSERT(RANCH_HAND_COUNT == LOCALID_RANCH_HAND_3 - LOCALID_RANCH_HAND_1 + 1 && LOCALID_RANCH_HAND_1 == LOCALID_RANCH_ANIMAL_6 + 1, RanchHandsAreInOrder);

// Something here has changed since the last whole save. Saves that skip the PC's sectors would split it from the party and the
// player's money (src/save.c)
static EWRAM_DATA bool8 sUnsaved = FALSE;

// ---------------------------------------------------------------- the herd

void Ranch_Changed(void)
{
    sUnsaved = TRUE;
}

bool32 Ranch_IsUnsaved(void)
{
    return sUnsaved;
}

void Ranch_WasSaved(void)
{
    sUnsaved = FALSE;
}

// The storage moves about in memory, so nobody should hold on to this
struct BoxPokemon *Ranch_GetMon(u32 animal)
{
    return &gPokemonStoragePtr->herd[animal];
}

void Ranch_ClearHerd(void)
{
    u32 animal;

    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
        ZeroBoxMonData(Ranch_GetMon(animal));
    sUnsaved = TRUE;
}

static u32 GetSpeciesOf(u32 animal)
{
    return GetBoxMonData(Ranch_GetMon(animal), MON_DATA_SPECIES);
}

bool32 Ranch_IsHere(u32 animal)
{
    return animal < RANCH_HERD_COUNT && GetSpeciesOf(animal) != SPECIES_NONE;
}

bool32 Ranch_IsEgg(u32 animal)
{
    return Ranch_IsHere(animal) && GetBoxMonData(Ranch_GetMon(animal), MON_DATA_IS_EGG);
}

// One that eats, walks about and knows the player. An egg's friendship is how long it has left to be walked, so it mustn't be touched
static bool32 IsAnimal(u32 animal)
{
    return Ranch_IsHere(animal) && !Ranch_IsEgg(animal);
}

// Hatched, but too young to do anything yet
bool32 Ranch_IsYoung(u32 animal)
{
    return IsAnimal(animal) && RANCH->animals[animal].daysToWork != 0;
}

// RANCH_WORK_NONE for one that doesn't belong on a ranch
u32 Ranch_GetWork(u32 species)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sLines); i++)
    {
        if (sLines[i].species == species)
            return sLines[i].work;
    }
    return RANCH_WORK_NONE;
}

u32 Ranch_GetAnimalsWork(u32 animal)
{
    return Ranch_GetWork(GetSpeciesOf(animal));
}

static void DrawNest(void);

static bool32 IsHere(void)
{
    return gMapHeader.mapLayoutId == LAYOUT_PINESTAMP_RANCH;
}

// Places taken, with the eggs
u32 Ranch_CountHerd(void)
{
    u32 animal, count = 0;

    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
        count += Ranch_IsHere(animal);
    return count;
}

// Mouths to feed
u32 Ranch_CountAnimals(void)
{
    u32 animal, count = 0;

    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
        count += IsAnimal(animal);
    return count;
}

// Whether there's an animal that does this. Deng's pair don't count until they're the player's, nor the young until they've started
bool32 Ranch_HasWorker(u32 work)
{
    u32 animal;

    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
    {
        if (IsAnimal(animal) && !RANCH->animals[animal].dengs && !Ranch_IsYoung(animal) && Ranch_GetAnimalsWork(animal) == work)
            return TRUE;
    }
    return FALSE;
}

// Deng only talks about the town once they are (src/ranch_town.c)
bool32 Ranch_AreLessonsOver(void)
{
    return RANCH->quest >= RANCH_QUEST_COUNT;
}

bool32 Ranch_HasBuilding(u32 building)
{
    return (RANCH->buildings >> building) & 1;
}

u32 Ranch_GetCapacity(void)
{
    if (!Ranch_HasBuilding(RANCH_BUILDING_PADDOCK))
        return 0;
    if (Ranch_HasBuilding(RANCH_BUILDING_BIG_BARN))
        return CAPACITY_BARN;
    return Ranch_HasBuilding(RANCH_BUILDING_PADDOCK2) ? CAPACITY_SECOND : CAPACITY_FIRST;
}

static u32 GetFreePlace(void)
{
    u32 animal;

    if (Ranch_CountHerd() >= Ranch_GetCapacity())
        return NO_ANIMAL;
    for (animal = 0; animal < RANCH_HERD_COUNT && Ranch_IsHere(animal); animal++)
        ;
    return animal;
}

void Ranch_GetName(u32 animal, u8 *dest)
{
    if (Ranch_IsEgg(animal))
    {
        StringCopy(dest, COMPOUND_STRING("Egg")); // its own name is the Japanese for it, as any egg's is
        return;
    }
    GetBoxMonData(Ranch_GetMon(animal), MON_DATA_NICKNAME, dest);
    StringGet_Nickname(dest);
}

// Once it's gone to somewhere else. A pair it was in is over, and its egg stays where it is
static void ClearPlace(u32 animal)
{
    u32 nest;

    for (nest = 0; nest < RANCH_PAIR_COUNT; nest++)
    {
        if (RANCH->pairs[nest][0] == animal + 1 || RANCH->pairs[nest][1] == animal + 1)
            Ranch_SplitPair(nest);
    }
    ZeroBoxMonData(Ranch_GetMon(animal));
    RANCH->animals[animal] = (struct RanchAnimal){0};
    sUnsaved = TRUE;
}

// Whether one of the party can be left, RANCH_CAN_COME or why not
u32 Ranch_CheckMon(u32 slot)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];

    if (GetMonData(mon, MON_DATA_IS_EGG) || GetMonData(mon, MON_DATA_SANITY_IS_BAD_EGG))
        return RANCH_NOT_AN_EGG;
    if (Ranch_GetWork(GetMonData(mon, MON_DATA_SPECIES)) == RANCH_WORK_NONE)
        return RANCH_NOT_FOR_RANCH;
    if (MonHasMail(mon) || ItemIsMail(GetMonData(mon, MON_DATA_HELD_ITEM))) // the letter itself is kept with the party
        return RANCH_HAS_MAIL;
    if (CountPartyAliveNonEggMonsExcept(slot) == 0)
        return RANCH_LAST_TO_BATTLE;
    if (!Ranch_HasBuilding(RANCH_BUILDING_PADDOCK))
        return RANCH_NO_PADDOCK;
    if (GetFreePlace() == NO_ANIMAL)
        return RANCH_NO_ROOM;
    return RANCH_CAN_COME;
}

// Returns its number in the herd, or RANCH_NONE. It goes in just as it is: nothing is healed, unlike the PC
u32 Ranch_LeaveMon(u32 slot)
{
    u32 animal = GetFreePlace();

    if (Ranch_CheckMon(slot) != RANCH_CAN_COME)
        return NO_ANIMAL;
    *Ranch_GetMon(animal) = gParties[B_TRAINER_PLAYER][slot].box;
    RANCH->animals[animal] = (struct RanchAnimal){0};
    ZeroMonData(&gParties[B_TRAINER_PLAYER][slot]);
    CompactPartySlots();
    CalculatePlayerPartyCount();
    sUnsaved = TRUE;
    return animal;
}

// Whether one of the herd can join the party, RANCH_CAN_GO or why not
u32 Ranch_CheckTake(u32 animal)
{
    if (!Ranch_IsHere(animal))
        return RANCH_NOBODY_THERE;
    if (RANCH->animals[animal].dengs)
        return RANCH_STILL_DENGS;
    if (CalculatePlayerPartyCount() >= PARTY_SIZE)
        return RANCH_PARTY_FULL;
    return RANCH_CAN_GO;
}

bool32 Ranch_TakeMon(u32 animal)
{
    if (Ranch_CheckTake(animal) != RANCH_CAN_GO)
        return FALSE;
    BoxMonToMon(Ranch_GetMon(animal), &gParties[B_TRAINER_PLAYER][CalculatePlayerPartyCount()]);
    ClearPlace(animal);
    CalculatePlayerPartyCount();
    return TRUE;
}

// 1 to RANCH_STARS_MAX. 0 for an egg: nobody can tell yet
u32 Ranch_GetStars(u32 animal)
{
    u32 stat, weight, stars, score = 0, most = 0;
    u32 stats = sWork[Ranch_GetAnimalsWork(animal)].stats;

    if (Ranch_IsEgg(animal))
        return 0;
    for (stat = 0; stat < NUM_STATS; stat++)
    {
        weight = (stats >> stat) & 1 ? KEY_STAT_WEIGHT : 1;
        score += GetBoxMonData(Ranch_GetMon(animal), MON_DATA_HP_IV + stat) * weight;
        most += MAX_PER_STAT_IVS * weight;
    }
    score = score * STARS_FROM_IVS / most
          + GetBoxMonData(Ranch_GetMon(animal), MON_DATA_FRIENDSHIP) * STARS_FROM_FRIENDSHIP / MAX_FRIENDSHIP;
    for (stars = RANCH_STARS_MAX; stars > 1 && score < sStarScores[stars]; stars--)
        ;
    return stars;
}

static void AddFriendship(u32 animal, s32 points)
{
    s32 friendship = GetBoxMonData(Ranch_GetMon(animal), MON_DATA_FRIENDSHIP);
    u8 new;

    if (points < 0 && friendship + points < HUNGRY_FLOOR)
        new = min(friendship, HUNGRY_FLOOR);
    else
        new = min(friendship + points, MAX_FRIENDSHIP);
    SetBoxMonData(Ranch_GetMon(animal), MON_DATA_FRIENDSHIP, &new);
}

// ---------------------------------------------------------------- feed

// Into the bin. Returns how much didn't fit
u32 Ranch_AddFeed(u32 count)
{
    u32 added = min(count, FEED_LIMIT - min(RANCH->feed, FEED_LIMIT));

    RANCH->feed += added;
    sUnsaved = TRUE;
    return count - added;
}

// With all the feed in the farm store that fits. Returns how much
u32 Ranch_FillBin(void)
{
    u32 count = min(gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_FEED], FEED_LIMIT - min(RANCH->feed, FEED_LIMIT));

    if (count == 0 || !Allotment_TakeGoods(ALLOTMENT_GOOD_FEED, count))
        return 0;
    Ranch_AddFeed(count);
    return count;
}

// Returns RANCH_BUY_*
u32 Ranch_BuyFeed(u32 count)
{
    if (RANCH->feed + count > FEED_LIMIT)
        return RANCH_BUY_NO_ROOM;
    if (!IsEnoughMoney(&gSaveBlock1Ptr->money, count * FEED_PRICE))
        return RANCH_BUY_NO_MONEY;
    RemoveMoney(&gSaveBlock1Ptr->money, count * FEED_PRICE);
    Ranch_AddFeed(count);
    return RANCH_BUY_DONE;
}

// ---------------------------------------------------------------- looking after them

// Deng's pair are the player's once both have been fed and brushed on the same day
static void CheckPair(void)
{
    u32 animal, waiting = 0, pair = 0;

    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
    {
        if (!Ranch_IsHere(animal) || !RANCH->animals[animal].dengs)
            continue;
        pair++;
        waiting += !RANCH->animals[animal].fed || !RANCH->animals[animal].brushed;
    }
    if (pair == 0 || waiting != 0)
        return;
    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
    {
        if (!RANCH->animals[animal].dengs)
            continue;
        RANCH->animals[animal].dengs = FALSE;
        HandleSetPokedexFlag(SpeciesToNationalPokedexNum(GetSpeciesOf(animal)), FLAG_SET_SEEN, GetBoxMonData(Ranch_GetMon(animal), MON_DATA_PERSONALITY));
        HandleSetPokedexFlag(SpeciesToNationalPokedexNum(GetSpeciesOf(animal)), FLAG_SET_CAUGHT, GetBoxMonData(Ranch_GetMon(animal), MON_DATA_PERSONALITY));
    }
    Ranch_DidQuest(RANCH_QUEST_CARE);
}

// RANCH_CARE_FEED or RANCH_CARE_BRUSH. Returns RANCH_CARE_DONE or why it didn't work
u32 Ranch_CareFor(u32 animal, u32 care)
{
    struct RanchAnimal *state = &RANCH->animals[animal];

    if (!IsAnimal(animal))
        return RANCH_CARE_NOTHING;
    if (care == RANCH_CARE_FEED)
    {
        if (state->fed)
            return RANCH_CARE_ALREADY;
        if (RANCH->feed == 0)
            return RANCH_CARE_NO_FEED;
        RANCH->feed--;
        state->fed = TRUE;
        state->hungry = FALSE;
    }
    else
    {
        if (state->brushed)
            return RANCH_CARE_ALREADY;
        state->brushed = TRUE;
        AddFriendship(animal, BRUSHED_FRIENDSHIP);
    }
    CheckPair();
    sUnsaved = TRUE;
    return RANCH_CARE_DONE;
}

// For the hired hands (src/ranch_hands.c), at the end of the day. Returns whether there was anything to do
bool32 Ranch_HandFeeds(u32 animal)
{
    if (!IsAnimal(animal) || RANCH->animals[animal].fed || RANCH->feed == 0)
        return FALSE;
    RANCH->feed--;
    RANCH->animals[animal].fed = TRUE;
    return TRUE;
}

bool32 Ranch_HandBrushes(u32 animal, u32 friendship)
{
    if (!IsAnimal(animal) || RANCH->animals[animal].brushed)
        return FALSE;
    RANCH->animals[animal].brushed = TRUE;
    AddFriendship(animal, friendship);
    return TRUE;
}

u32 Ranch_GetWorkGood(u32 work)
{
    return sWork[work].good;
}

// For the Bag, ITEM_NONE if it isn't
u32 Ranch_GetWorkItem(u32 work)
{
    return sWork[work].item;
}

const u8 *Ranch_GetProduceName(u32 work, u32 count)
{
    return count == 1 ? sWork[work].one : sWork[work].many;
}

// Into the farm store, or the Bag. Returns how many fitted, and the rest wait where they are
u32 Ranch_Collect(u32 animal)
{
    struct RanchAnimal *state = &RANCH->animals[animal];
    const struct RanchWork *work = &sWork[Ranch_GetAnimalsWork(animal)];
    u32 count = 0;

    if (work->good != ALLOTMENT_GOOD_NONE)
    {
        count = state->produce - Allotment_AddGoods(work->good, state->produce);
    }
    else if (work->item != ITEM_NONE)
    {
        while (count < state->produce
            && AddBagItem(work->item == ITEM_TINY_MUSHROOM && Random() % BIG_MUSHROOMS == 0 ? ITEM_BIG_MUSHROOM : work->item, 1))
            count++;
    }
    state->produce -= count;
    if (count != 0)
        sUnsaved = TRUE;
    return count;
}

// One that can round the others up, and has had something to eat
bool32 Ranch_HasHerder(void)
{
    u32 animal;

    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
    {
        if (IsAnimal(animal) && !Ranch_IsYoung(animal) && Ranch_GetAnimalsWork(animal) == RANCH_WORK_HERDING && !RANCH->animals[animal].hungry)
            return TRUE;
    }
    return FALSE;
}

u32 Ranch_CollectAll(void)
{
    u32 animal, count = 0;

    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
    {
        if (Ranch_IsHere(animal))
            count += Ranch_Collect(animal);
    }
    return count;
}

// Waiting to be collected. RANCH_WORK_NONE = of everything
u32 Ranch_CountReady(u32 work)
{
    u32 animal, count = 0;

    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
    {
        if (Ranch_IsHere(animal) && (work == RANCH_WORK_NONE || Ranch_GetAnimalsWork(animal) == work))
            count += RANCH->animals[animal].produce;
    }
    return count;
}

// RANCH_REMARK_*
u32 Ranch_GetRemark(u32 animal)
{
    const struct RanchAnimal *state = &RANCH->animals[animal];
    u32 perDay = sWork[Ranch_GetAnimalsWork(animal)].perDay;

    if (state->hungry)
        return RANCH_REMARK_HUNGRY;
    if (perDay != 0 && state->produce >= UNITS_WAITING * max(perDay, 100) / 100)
        return RANCH_REMARK_FULL;
    if (state->produce != 0)
        return RANCH_REMARK_READY;
    if (!state->fed)
        return RANCH_REMARK_WANTS_FEED;
    if (!state->brushed)
        return RANCH_REMARK_WANTS_BRUSH;
    return Ranch_GetStars(animal) >= 4 ? RANCH_REMARK_HAPPY : RANCH_REMARK_FINE;
}

// ---------------------------------------------------------------- pairs and their eggs
// The rules of who gets on, and everything the young inherit, are the day care's (src/daycare.c), in a day care of the ranch's own
// that only exists while it's needed. Four Island's is never touched.
// RANCH->pairs is two numbers in the herd, each + 1, and RANCH->eggs is the personality of the egg in that nest. Both are
// checked whenever they're used, so one that's been taken away leaves nothing behind.

bool32 Ranch_CanBreed(void)
{
    return Ranch_HasBuilding(RANCH_BUILDING_PADDOCK) && RANCH->quest >= RANCH_QUEST_BREED;
}

// One, and the hatchery has room for another
u32 Ranch_CountNests(void)
{
    if (!Ranch_CanBreed())
        return 0;
    return Ranch_HasBuilding(RANCH_BUILDING_HATCHERY) ? RANCH_PAIR_COUNT : 1;
}

// The pair it's in, or RANCH_NONE
u32 Ranch_GetPairOf(u32 animal)
{
    u32 nest;

    for (nest = 0; nest < RANCH_PAIR_COUNT; nest++)
    {
        if (RANCH->pairs[nest][0] == animal + 1 || RANCH->pairs[nest][1] == animal + 1)
            return nest;
    }
    return RANCH_NONE;
}

// One of a pair, 0 or 1. RANCH_NONE if there isn't a pair
u32 Ranch_GetParent(u32 nest, u32 which)
{
    u32 i;

    for (i = 0; i < 2; i++)
    {
        if (RANCH->pairs[nest][i] == 0 || !IsAnimal(RANCH->pairs[nest][i] - 1))
            return NO_ANIMAL;
    }
    return RANCH->pairs[nest][which] - 1;
}

// The egg in a nest, or RANCH_NONE
u32 Ranch_GetEgg(u32 nest)
{
    u32 animal;

    if (RANCH->eggs[nest] == 0)
        return NO_ANIMAL;
    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
    {
        if (Ranch_IsEgg(animal) && GetBoxMonData(Ranch_GetMon(animal), MON_DATA_PERSONALITY) == RANCH->eggs[nest])
            return animal;
    }
    return NO_ANIMAL;
}

bool32 Ranch_IsEggReady(u32 animal)
{
    return Ranch_IsEgg(animal) && RANCH->animals[animal].daysToWork == 0;
}

// RANCH_NEST_*. An egg comes before the pair: they won't lay another while it's there
u32 Ranch_GetNest(u32 nest)
{
    u32 egg = Ranch_GetEgg(nest);

    if (egg != NO_ANIMAL)
        return Ranch_IsEggReady(egg) ? RANCH_NEST_READY : RANCH_NEST_EGG;
    if (nest >= Ranch_CountNests())
        return RANCH_NEST_NONE;
    return Ranch_GetParent(nest, 0) == NO_ANIMAL ? RANCH_NEST_EMPTY : RANCH_NEST_PAIR;
}

// RANCH_MATE_*
u32 Ranch_CheckMate(u32 animal)
{
    if (!IsAnimal(animal))
        return RANCH_MATE_NOBODY;
    if (RANCH->animals[animal].dengs)
        return RANCH_MATE_DENGS;
    if (Ranch_IsYoung(animal))
        return RANCH_MATE_YOUNG;
    return Ranch_GetPairOf(animal) != RANCH_NONE ? RANCH_MATE_TAKEN : RANCH_MATE_READY;
}

// These two in a day care of their own. NULL if there's no memory for it. Whoever asks frees it
static struct DayCare *BorrowDayCare(u32 animal, u32 mate)
{
    struct DayCare *daycare = AllocZeroed(sizeof(*daycare));

    if (daycare == NULL)
        return NULL;
    daycare->mons[0].mon = *Ranch_GetMon(animal);
    daycare->mons[1].mon = *Ranch_GetMon(mate);
    return daycare;
}

// Out of 100, each day. 0 if they don't get on
u32 Ranch_GetEggChance(u32 animal, u32 mate)
{
    struct DayCare *daycare;
    u32 chance = 0;

    if (animal == mate || !IsAnimal(animal) || !IsAnimal(mate) || (daycare = BorrowDayCare(animal, mate)) == NULL)
        return 0;
    chance = GetDaycareEggChance(daycare);
    Free(daycare);
    return chance;
}

// Whoever was in that nest goes back to the herd. Returns FALSE, and changes nothing, if these two can't be a pair
bool32 Ranch_SetPair(u32 nest, u32 animal, u32 mate)
{
    struct DayCare *daycare;
    u32 state;

    if (nest >= Ranch_CountNests() || Ranch_GetEggChance(animal, mate) == 0)
        return FALSE;
    state = Ranch_CheckMate(animal);
    if (state != RANCH_MATE_READY && (state != RANCH_MATE_TAKEN || Ranch_GetPairOf(animal) != nest))
        return FALSE;
    state = Ranch_CheckMate(mate);
    if (state != RANCH_MATE_READY && (state != RANCH_MATE_TAKEN || Ranch_GetPairOf(mate) != nest))
        return FALSE;
    daycare = BorrowDayCare(animal, mate);
    if (daycare == NULL)
        return FALSE;
    TransferEggMoves(daycare); // one that's holding a Mirror Herb learns the other's, as it would on Four Island
    *Ranch_GetMon(animal) = daycare->mons[0].mon;
    *Ranch_GetMon(mate) = daycare->mons[1].mon;
    Free(daycare);
    RANCH->pairs[nest][0] = animal + 1;
    RANCH->pairs[nest][1] = mate + 1;
    sUnsaved = TRUE;
    return TRUE;
}

// Their egg stays in the nest
void Ranch_SplitPair(u32 nest)
{
    RANCH->pairs[nest][0] = RANCH->pairs[nest][1] = 0;
    sUnsaved = TRUE;
}

// A pair's egg, into the herd. It's as if it had been laid at Four Island's day care, but in Pinestamp, wherever the player is at the
// time. Returns FALSE, and changes nothing, if there's already one in the nest or there's no place for it
bool32 Ranch_LayEgg(u32 nest)
{
    u32 animal = Ranch_GetParent(nest, 0), mate = Ranch_GetParent(nest, 1), place = GetFreePlace();
    metloc_u8_t laidAt = MAPSEC_PINESTAMP_TOWN;
    struct DayCare *daycare;
    struct Pokemon *egg;
    bool32 laid = FALSE;

    if (animal == NO_ANIMAL || place == NO_ANIMAL || Ranch_GetEgg(nest) != NO_ANIMAL)
        return FALSE;
    daycare = BorrowDayCare(animal, mate);
    egg = Alloc(sizeof(*egg));
    if (daycare != NULL && egg != NULL && CreateEggFromDaycare(daycare, GetRegionForSectionId(laidAt), egg))
    {
        SetMonData(egg, MON_DATA_MET_LOCATION, &laidAt);
        *Ranch_GetMon(place) = egg->box;
        RANCH->animals[place] = (struct RanchAnimal){.daysToWork = DAYS_TO_HATCH};
        RANCH->eggs[nest] = GetBoxMonData(Ranch_GetMon(place), MON_DATA_PERSONALITY);
        sUnsaved = TRUE;
        laid = TRUE;
    }
    TRY_FREE_AND_SET_NULL(egg);
    TRY_FREE_AND_SET_NULL(daycare);
    return laid;
}

// In the morning, if they both had something to eat yesterday
static void TryLayEgg(u32 nest)
{
    u32 animal = Ranch_GetParent(nest, 0), mate = Ranch_GetParent(nest, 1);

    if (nest >= Ranch_CountNests() || animal == NO_ANIMAL || RANCH->animals[animal].hungry || RANCH->animals[mate].hungry
     || Ranch_GetEgg(nest) != NO_ANIMAL || GetFreePlace() == NO_ANIMAL)
        return;
    if (RandomPercentage(RNG_DAYCARE_MAKE_EGG, Ranch_GetEggChance(animal, mate)))
        Ranch_LayEgg(nest);
}

// It stays in the same place in the herd
bool32 Ranch_HatchEgg(u32 animal)
{
    u32 nest;

    if (!Ranch_IsEggReady(animal))
        return FALSE;
    for (nest = 0; nest < RANCH_PAIR_COUNT; nest++)
    {
        if (Ranch_GetEgg(nest) == animal)
            RANCH->eggs[nest] = 0;
    }
    HatchBoxMon(Ranch_GetMon(animal), MAPSEC_PINESTAMP_TOWN);
    RANCH->animals[animal] = (struct RanchAnimal){.daysToWork = DAYS_TO_WORK};
    sUnsaved = TRUE;
    Ranch_DidQuest(RANCH_QUEST_BREED);
    return TRUE;
}

// From src/egg_hatch.c, for any egg that hatches in the party. One of the ranch's counts for Deng's lesson just the same
void Ranch_HatchedOnWalk(u32 laidAt)
{
    if (laidAt == MAPSEC_PINESTAMP_TOWN)
        Ranch_DidQuest(RANCH_QUEST_BREED);
}

// 0 for anything that isn't Deng's to build
u32 Ranch_GetBuildingPrice(u32 building)
{
    switch (building)
    {
    case RANCH_BUILDING_HATCHERY:
        return HATCHERY_PRICE;
    case RANCH_BUILDING_BUNKHOUSE:
        return BUNKHOUSE_PRICE;
    case RANCH_BUILDING_PADDOCK2:
        return RANCH->quest > RANCH_QUEST_BOOKS ? PADDOCK2_REWARD : PADDOCK2_PRICE;
    case RANCH_BUILDING_MILKING_SHED:
        return MILKING_SHED_PRICE;
    case RANCH_BUILDING_BIG_BARN:
        return BIG_BARN_PRICE;
    case RANCH_BUILDING_SHOW_RING:
        return SHOW_RING_PRICE;
    }
    return 0;
}

// Whether Deng would build it now
bool32 Ranch_CanBuild(u32 building)
{
    if (!Ranch_HasBuilding(RANCH_BUILDING_PADDOCK) || Ranch_HasBuilding(building) || Ranch_GetBuildingPrice(building) == 0)
        return FALSE;
    // The big barn's only worth having once both paddocks are full, and they're all off the second one's road
    if ((building == RANCH_BUILDING_BIG_BARN || building == RANCH_BUILDING_SHOW_RING) && !Ranch_HasBuilding(RANCH_BUILDING_PADDOCK2))
        return FALSE;
    if (building == RANCH_BUILDING_SHOW_RING)
        return Ranch_AreLessonsOver();
    return RANCH->quest >= (building == RANCH_BUILDING_HATCHERY ? RANCH_QUEST_BREED : RANCH_QUEST_HANDS);
}

// Out of the player's purse. Returns RANCH_BUY_*
u32 Ranch_Build(u32 building)
{
    u32 price = Ranch_GetBuildingPrice(building);

    if (Ranch_HasBuilding(building))
        return RANCH_BUY_DONE;
    if (!IsEnoughMoney(&gSaveBlock1Ptr->money, price))
        return RANCH_BUY_NO_MONEY;
    RemoveMoney(&gSaveBlock1Ptr->money, price);
    RANCH->buildings |= 1 << building;
    sUnsaved = TRUE;
    return RANCH_BUY_DONE;
}

// ---------------------------------------------------------------- breeding orders

// The kind of egg these two would have, SPECIES_NONE if they don't get on
static u32 GetYoung(u32 animal, u32 mate)
{
    struct DayCare *daycare;
    u32 species = SPECIES_NONE;

    if (Ranch_GetEggChance(animal, mate) == 0 || (daycare = BorrowDayCare(animal, mate)) == NULL)
        return SPECIES_NONE;
    species = GetDaycareEggSpecies(daycare, GetRegionForSectionId(MAPSEC_PINESTAMP_TOWN));
    Free(daycare);
    return species;
}

// Somebody asks for a kind that two of the herd could have. If no two of them get on, nobody asks
void Ranch_NewOrder(void)
{
    u32 i, j, stars, roll, first = Random() % RANCH_HERD_COUNT, second = Random() % RANCH_HERD_COUNT;

    if (!((RANCH->questsDone >> RANCH_QUEST_BREED) & 1) || !Ranch_CanBreed())
        return;
    for (i = 0; i < RANCH_HERD_COUNT; i++)
    {
        for (j = 0; j < RANCH_HERD_COUNT; j++)
        {
            u32 animal = (first + i) % RANCH_HERD_COUNT, mate = (second + j) % RANCH_HERD_COUNT;
            u32 species = animal < mate ? GetYoung(animal, mate) : SPECIES_NONE;

            if (species == SPECIES_NONE || Ranch_GetWork(species) == RANCH_WORK_NONE)
                continue;
            roll = Random() % 100;
            for (stars = 2; stars < RANCH_STARS_MAX && roll >= sOrders[stars].chance; stars++)
                roll -= sOrders[stars].chance;
            RANCH->order = (struct RanchOrder){.species = species, .stars = stars, .daysLeft = ORDER_DAYS};
            sUnsaved = TRUE;
            return;
        }
    }
}

u32 Ranch_GetOrderPays(void)
{
    return RANCH->order.species == SPECIES_NONE ? 0 : sOrders[min(RANCH->order.stars, RANCH_STARS_MAX)].pays * RanchShow_GetOrdersPercent() / 100;
}

// RANCH_ORDER_*. Only one that hatched from an egg will do, so nobody can send off something they caught by mistake
u32 Ranch_CheckOrder(u32 animal)
{
    if (RANCH->order.species == SPECIES_NONE || !Ranch_IsHere(animal) || RANCH->animals[animal].dengs)
        return RANCH_ORDER_NONE;
    if (Ranch_IsEgg(animal))
        return RANCH_ORDER_EGG;
    if (GetSpeciesOf(animal) != RANCH->order.species)
        return RANCH_ORDER_OTHER_KIND;
    if (GetBoxMonData(Ranch_GetMon(animal), MON_DATA_MET_LEVEL) != 0)
        return RANCH_ORDER_NOT_BRED;
    if (Ranch_GetStars(animal) < RANCH->order.stars)
        return RANCH_ORDER_STARS;
    if (Ranch_GetPairOf(animal) != RANCH_NONE)
        return RANCH_ORDER_PAIRED;
    if (GetBoxMonData(Ranch_GetMon(animal), MON_DATA_HELD_ITEM) != ITEM_NONE)
        return RANCH_ORDER_ITEM;
    return RANCH->animals[animal].produce != 0 ? RANCH_ORDER_PRODUCE : RANCH_ORDER_FITS;
}

// It's gone for good. Whoever calls this has asked twice
bool32 Ranch_SellToOrder(u32 animal)
{
    if (Ranch_CheckOrder(animal) != RANCH_ORDER_FITS)
        return FALSE;
    RanchBooks_Add(RANCH_BOOK_ORDERS, Ranch_GetOrderPays());
    RanchTown_FilledOrder();
    RANCH->order = (struct RanchOrder){0};
    ClearPlace(animal);
    return TRUE;
}

// ---------------------------------------------------------------- a day at a time

static void Produce(u32 animal)
{
    struct RanchAnimal *state = &RANCH->animals[animal];
    u32 perDay = sWork[Ranch_GetAnimalsWork(animal)].perDay, limit = UNITS_WAITING * max(perDay, 100) / 100;
    u32 progress = state->progress + perDay * sStarPercents[Ranch_GetStars(animal)] / 100;

    if (state->produce + progress / 100 >= limit)
    {
        state->produce = limit;
        state->progress = 0;
        return;
    }
    state->produce += progress / 100;
    state->progress = progress % 100;
}

// The day that's just gone
static void SettleDay(void)
{
    u32 animal, helped = 0;

    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
    {
        struct RanchAnimal *state = &RANCH->animals[animal];

        if (Ranch_IsEgg(animal) && state->daysToWork != 0) // it eats nothing. At 0 it's ready, and waits for somebody to see it
            state->daysToWork--;
        if (!IsAnimal(animal))
            continue;
        if (helped++ < DENGS_ANIMALS && !state->fed && RANCH->feed != 0)
        {
            RANCH->feed--;
            state->fed = TRUE;
        }
        if (state->fed)
        {
            AddFriendship(animal, FED_FRIENDSHIP);
            if (!Ranch_IsYoung(animal))
                Produce(animal);
        }
        else
        {
            AddFriendship(animal, -HUNGRY_FRIENDSHIP);
        }
        state->hungry = !state->fed;
        state->fed = FALSE;
        state->brushed = FALSE;
        if (state->daysToWork != 0)
            state->daysToWork--;
    }
    for (animal = 0; animal < RANCH_PAIR_COUNT; animal++)
        TryLayEgg(animal);
    if (RANCH->order.species != SPECIES_NONE && --RANCH->order.daysLeft == 0)
        RANCH->order.species = SPECIES_NONE;
}

// Out of the account, at the end of each market. One that can't be paid is left for later, and that's all
void Ranch_PayLoan(void)
{
    if (RANCH->loanPaymentsLeft == 0 || RANCH->account < LOAN_PAYMENT)
        return;
    RanchBooks_Add(RANCH_BOOK_LOAN, -LOAN_PAYMENT);
    RANCH->loanPaymentsLeft--;
}

// From DoDailyEvents, with however many days have passed
void Ranch_NewDay(u32 days)
{
    u32 i, today, weekday;

    if (RANCH->state != RANCH_STATE_OPEN)
        return;
    weekday = GetDayOfWeek(); // and it sets gLocalTime
    today = gLocalTime.days;
    RanchTown_NewDay();
    RanchShow_NewDay();
    for (i = min(days, DAYS_SETTLED); i != 0; i--)
    {
        if (RanchHands_Count() != 0)
            Allotment_GrowBedsUntil(i);
        RanchHands_FeedAndBrush(today - i);
        SettleDay();
        RanchHands_EndDay(today - i, (weekday + DAYS_SETTLED * WEEKDAY_COUNT - i) % WEEKDAY_COUNT);
    }
    if (RANCH->order.species == SPECIES_NONE && Random() % 100 < ORDER_CHANCE)
        Ranch_NewOrder();
    RANCH->told &= ~(1 << RANCH_TOLD_SPARE_FEED);
    DrawNest();
    sUnsaved = TRUE;
}

// ---------------------------------------------------------------- the road, the paddock and the loan

u32 Ranch_CheckRoad(void)
{
    if (RANCH->state == RANCH_STATE_OPEN)
        return RANCH_ROAD_OPEN;
    if (!Allotment_IsLandClear(ALLOTMENT_LAND_ROCKS))
        return RANCH_ROAD_LAND;
    return Allotment_GetHearts(ALLOTMENT_RESIDENT_SENG) >= OPEN_HEARTS ? RANCH_ROAD_READY : RANCH_ROAD_HEARTS;
}

bool32 Ranch_IsRoadOpen(void)
{
    return RANCH->state == RANCH_STATE_OPEN;
}

static void Open(void)
{
    if (RANCH->state == RANCH_STATE_OPEN)
        return;
    RANCH->state = RANCH_STATE_OPEN;
    RANCH->seed = Random32();
    RANCH->quest = RANCH_QUEST_PADDOCK;
    RanchTown_Begin();
    sUnsaved = TRUE;
}

// Returns RANCH_BUY_*
u32 Ranch_BuyPaddock(bool32 loan)
{
    if (Ranch_HasBuilding(RANCH_BUILDING_PADDOCK))
        return RANCH_BUY_DONE;
    if (loan)
    {
        RANCH->loanPaymentsLeft = LOAN_PAYMENTS;
    }
    else
    {
        if (!IsEnoughMoney(&gSaveBlock1Ptr->money, PADDOCK_PRICE))
            return RANCH_BUY_NO_MONEY;
        RemoveMoney(&gSaveBlock1Ptr->money, PADDOCK_PRICE);
    }
    RANCH->buildings |= 1 << RANCH_BUILDING_PADDOCK;
    sUnsaved = TRUE;
    Ranch_DidQuest(RANCH_QUEST_PADDOCK);
    return RANCH_BUY_DONE;
}

// All that's left of it. Returns RANCH_BUY_*
u32 Ranch_PayOffLoan(void)
{
    if (!IsEnoughMoney(&gSaveBlock1Ptr->money, RANCH->loanPaymentsLeft * LOAN_PAYMENT))
        return RANCH_BUY_NO_MONEY;
    RemoveMoney(&gSaveBlock1Ptr->money, RANCH->loanPaymentsLeft * LOAN_PAYMENT);
    RANCH->loanPaymentsLeft = 0;
    sUnsaved = TRUE;
    return RANCH_BUY_DONE;
}

// ---------------------------------------------------------------- Deng's lessons

// It counts whenever it's done, even before it's been set
void Ranch_DidQuest(u32 quest)
{
    if (RANCH->state == RANCH_STATE_OPEN)
        RANCH->questsDone |= 1 << quest;
}

u32 Ranch_GetQuestState(void)
{
    if (RANCH->quest == 0)
        return RANCH_QUEST_NOT_SET;
    if (RANCH->quest >= RANCH_QUESTS_READY)
        return RANCH_QUESTS_OVER;
    return (RANCH->questsDone >> RANCH->quest) & 1 ? RANCH_QUEST_DONE : RANCH_QUEST_TO_DO;
}

void Ranch_StartNextQuest(void)
{
    if (RANCH->quest < RANCH_QUESTS_READY)
        RANCH->quest++;
    sUnsaved = TRUE;
}

static u32 CountDengs(void)
{
    u32 animal, count = 0;

    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
        count += Ranch_IsHere(animal) && RANCH->animals[animal].dengs;
    return count;
}

// A male and a female Wooloo, for the second lesson. Returns whether they're here
bool32 Ranch_BringPair(void)
{
    struct Pokemon *mon;
    u32 i, animal;

    if (CountDengs() != 0 || (RANCH->questsDone >> RANCH_QUEST_CARE) & 1)
        return TRUE;
    if (Ranch_CountHerd() + 2 > Ranch_GetCapacity())
        return FALSE;
    mon = Alloc(sizeof(*mon));
    if (mon == NULL)
        return FALSE;
    for (i = 0; i < 2; i++)
    {
        animal = GetFreePlace();
        CreateMonWithIVs(mon, SPECIES_WOOLOO, PAIR_LEVEL, GetMonPersonality(SPECIES_WOOLOO, i == 0 ? MON_MALE : MON_FEMALE, NATURE_RANDOM, RANDOM_UNOWN_LETTER),
                         OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
        GiveMonInitialMoveset(mon);
        *Ranch_GetMon(animal) = mon->box;
        RANCH->animals[animal] = (struct RanchAnimal){.dengs = TRUE};
    }
    Free(mon);
    sUnsaved = TRUE;
    return TRUE;
}

// ---------------------------------------------------------------- who's in the paddock

static u32 GetGraphicsOf(u32 animal)
{
    struct BoxPokemon *mon = Ranch_GetMon(animal);

    return GetGraphicsIdForMon(GetSpeciesOf(animal), GetBoxMonData(mon, MON_DATA_IS_SHINY), GetBoxMonGender(mon) == MON_FEMALE);
}

// How many pictures those outside need, with this one as well. Each takes a palette and 3 KiB of sprite memory
static u32 CountPictures(u32 outside, u32 animal)
{
    u32 i, j, count = 1;

    for (i = 0; i < outside; i++)
    {
        u32 graphics = GetGraphicsOf(RANCH->outside[i] - 1);

        if (graphics == GetGraphicsOf(animal))
            continue;
        for (j = 0; j < i && GetGraphicsOf(RANCH->outside[j] - 1) != graphics; j++)
            ;
        count += (j == i);
    }
    return count;
}

// Up to six of the herd, of up to four kinds. It follows from the date, so the same ones are out all day. Deng's pair always are
void Ranch_ChooseOutside(void)
{
    rng_value_t rng;
    u32 i, j, pass, animal, outside = 0;
    u8 order[RANCH_HERD_COUNT];

    RtcCalcLocalTime();
    rng = LocalRandomSeed(RANCH->seed + gLocalTime.days * 7919);
    memset(RANCH->outside, 0, sizeof(RANCH->outside));
    for (i = 0; i < RANCH_HERD_COUNT; i++)
        order[i] = i;
    for (i = RANCH_HERD_COUNT - 1; i != 0; i--)
    {
        j = LocalRandom(&rng) % (i + 1);
        animal = order[i], order[i] = order[j], order[j] = animal;
    }
    for (pass = 0; pass < 2; pass++)
    {
        for (i = 0; i < RANCH_HERD_COUNT && outside < RANCH_OUTSIDE_COUNT; i++)
        {
            animal = order[i];
            if (IsAnimal(animal) && RANCH->animals[animal].dengs == (pass == 0) && CountPictures(outside, animal) <= RANCH_OUTSIDE_SPECIES)
                RANCH->outside[outside++] = animal + 1;
        }
    }
}

static void PlaceAnimals(void)
{
    u32 i, paddocks = Ranch_HasBuilding(RANCH_BUILDING_PADDOCK2);

    for (i = 0; i < RANCH_OUTSIDE_COUNT; i++)
    {
        SetObjEventTemplateCoords(LOCALID_RANCH_ANIMAL_1 + i, sAnimalSpots[paddocks][i].x, sAnimalSpots[paddocks][i].y);
        if (RANCH->outside[i] == 0)
        {
            FlagSet(FLAG_TEMP_11 + i);
            continue;
        }
        FlagClear(FLAG_TEMP_11 + i);
        VarSet(VAR_OBJ_GFX_ID_0 + i, GetGraphicsOf(RANCH->outside[i] - 1));
    }
}

// Whoever's been paid. The others are in town
static void PlaceHands(void)
{
    u32 i;
    u8 there[RANCH_JOB_COUNT] = {0};

    for (i = 0; i < RANCH_HAND_COUNT; i++)
    {
        const struct RanchHand *hand = &RANCH->hands[i];

        if (hand->who == RANCH_PERSON_NONE || hand->away)
        {
            FlagSet(FLAG_TEMP_17 + i);
            continue;
        }
        FlagClear(FLAG_TEMP_17 + i);
        VarSet(VAR_OBJ_GFX_ID_6 + i, RanchHands_GetGraphics(hand->who));
        SetObjEventTemplateCoords(LOCALID_RANCH_HAND_1 + i, sHandSpots[hand->job][there[hand->job]].x, sHandSpots[hand->job][there[hand->job]].y);
        there[hand->job]++;
    }
}

// PinestampTown's ON_TRANSITION, after everything else there. They can't be in two places at once
void Ranch_HandsLeaveTown(void)
{
    u32 i;

    for (i = 0; i < RANCH_HAND_COUNT; i++)
    {
        if (RANCH->hands[i].who != RANCH_PERSON_NONE && !RANCH->hands[i].away)
            SetObjEventTemplateCoords(RanchHands_GetTownId(RANCH->hands[i].who), OUT_OF_TOWN, OUT_OF_TOWN);
    }
}

// He has the way to the Sevii Islands, and the sailor who'd take the player only listens to the Champion (src/voyages.c)
bool32 Ranch_IsSailorHere(void)
{
    return Ranch_AreLessonsOver() && FlagGet(FLAG_SYS_GAME_CLEAR);
}

// The judge, and whoever's come to look. And the old sailor, by the gate
static void PlaceVisitors(void)
{
    if (RanchShow_IsOn())
        FlagClear(FLAG_TEMP_1A);
    else
        FlagSet(FLAG_TEMP_1A);
    if (Ranch_IsSailorHere())
        FlagClear(FLAG_TEMP_1B);
    else
        FlagSet(FLAG_TEMP_1B);
}

// ON_TRANSITION. The paddock's empty until there's a fence round it, as nobody can be left here before that
void Ranch_PlaceObjects(void)
{
    PlaceVisitors();
    Ranch_ChooseOutside();
    PlaceAnimals();
    PlaceHands();
}

// Whether it's in the paddock today
bool32 Ranch_IsOutside(u32 animal)
{
    u32 i;

    for (i = 0; i < RANCH_OUTSIDE_COUNT; i++)
    {
        if (RANCH->outside[i] == animal + 1)
            return TRUE;
    }
    return FALSE;
}

// Anybody who ought to be in view and isn't
void Ranch_ShowAnimals(void)
{
    if (IsHere())
        TrySpawnObjectEvents(0, 0);
}

// After the herd's screen, where anybody may have come or gone, and before the map's loaded again. They're all chosen and put out
// afresh, and the nest shows what's in it: Ranch_ShowAnimals does the second part, once it is
void Ranch_HerdChanged(void)
{
    u32 i;

    if (!IsHere())
        return;
    DrawNest();
    Ranch_ChooseOutside();
    PlaceAnimals();
    PlaceHands();
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        u32 localId = gObjectEvents[i].localId;

        if (gObjectEvents[i].active && localId >= LOCALID_RANCH_ANIMAL_1 && localId <= LOCALID_RANCH_HAND_3
         && gObjectEvents[i].mapNum == gSaveBlock1Ptr->location.mapNum && gObjectEvents[i].mapGroup == gSaveBlock1Ptr->location.mapGroup)
            gObjectEvents[i].active = FALSE; // its sprite went when the screen opened
    }
}

// ---------------------------------------------------------------- Deng on the phone

#define DENGS_NUMBER FLAG_PINESTAMP_DENG_PHONE

// Whether the next payment's more than there is in the account
static bool32 IsLoanShort(void)
{
    return RANCH->loanPaymentsLeft != 0 && RANCH->account < LOAN_PAYMENT;
}

// A bit for everything that's true at the moment
static u32 LookForNews(void)
{
    u32 news = 0;

    if (Ranch_CountReady(RANCH_WORK_EGGS) != 0)
        news |= 1 << RANCH_NEWS_FIRST_EGG;
    if (Ranch_CountAnimals() != 0 && RANCH->feed == 0)
        news |= 1 << RANCH_NEWS_NO_FEED;
    if (Ranch_GetEgg(0) != NO_ANIMAL || Ranch_GetEgg(1) != NO_ANIMAL)
        news |= 1 << RANCH_NEWS_PAIR_EGG;
    if (Allotment_FindFullGood() != ALLOTMENT_GOOD_NONE)
        news |= 1 << RANCH_NEWS_STORE_FULL;
    if (RanchHands_CountAway() != 0 || IsLoanShort())
        news |= 1 << RANCH_NEWS_SHORT;
    if (Ranch_AreLessonsOver() && RanchTown_IsLevelNews())
        news |= 1 << RANCH_NEWS_TOWN;
    return news;
}

// The most pressing thing Deng hasn't rung about yet, RANCH_NEWS_NONE if there isn't one. An empty bin, a full store,
// an account that's short and another level for the town can happen again
u32 Ranch_GetNews(void)
{
    static const u8 sOrder[] = {RANCH_NEWS_NO_FEED, RANCH_NEWS_SHORT, RANCH_NEWS_PAIR_EGG, RANCH_NEWS_FIRST_EGG, RANCH_NEWS_TOWN, RANCH_NEWS_STORE_FULL};
    u32 i, news = LookForNews();

    RANCH->told &= news | ~(1 << RANCH_NEWS_NO_FEED | 1 << RANCH_NEWS_STORE_FULL | 1 << RANCH_NEWS_SHORT | 1 << RANCH_NEWS_TOWN);
    for (i = 0; i < ARRAY_COUNT(sOrder); i++)
    {
        if ((news & ~RANCH->told) >> sOrder[i] & 1)
            return sOrder[i];
    }
    return RANCH_NEWS_NONE;
}

static void ListAway(u8 *dest);

static bool32 IsInPinestamp(void)
{
    return gMapHeader.regionMapSectionId == MAPSEC_PINESTAMP_TOWN;
}

// On a step, outdoors. Once a day at most. Returns whether the phone's ringing
bool32 Ranch_TryRing(void)
{
    u32 news;

    if (RANCH->state != RANCH_STATE_OPEN || !FlagGet(DENGS_NUMBER) || !FlagGet(FLAG_SYS_PHONE_ACTIVE) || IsHere() || !MapAllowsMatchCall())
        return FALSE;
    news = Ranch_GetNews();
    if (news == RANCH_NEWS_NONE)
        return FALSE;
    RtcCalcLocalTime();
    if (RANCH->rangDay == (u16)gLocalTime.days)
        return FALSE;
    RANCH->rangDay = gLocalTime.days;
    RANCH->told |= 1 << news;
    gSpecialVar_0x8004 = news;
    gSpecialVar_0x8005 = RanchHands_CountAway();
    StringCopy(gStringVar1, Allotment_GetGoodName(Allotment_FindFullGood()));
    if (news == RANCH_NEWS_SHORT)
        ListAway(gStringVar1);
    if (news == RANCH_NEWS_TOWN)
    {
        gSpecialVar_0x8005 = RanchTown_GetLevel();
        RanchTown_HeardLevel();
    }
    ScriptContext_SetupScript(PinestampRanch_EventScript_DengRings);
    return TRUE;
}

static u8 *AddNumber(u8 *dest, u32 number)
{
    static const u8 *const sNumbers[] =
    {
        COMPOUND_STRING("no"), COMPOUND_STRING("one"), COMPOUND_STRING("two"), COMPOUND_STRING("three"), COMPOUND_STRING("four"),
        COMPOUND_STRING("five"), COMPOUND_STRING("six"), COMPOUND_STRING("seven"), COMPOUND_STRING("eight"), COMPOUND_STRING("nine"), COMPOUND_STRING("ten"),
    };

    if (number < ARRAY_COUNT(sNumbers))
        return StringCopy(dest, sNumbers[number]);
    return ConvertIntToDecimalStringN(dest, number, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// "Hana and Boon"
static void ListAway(u8 *dest)
{
    u32 i, listed = 0, away = RanchHands_CountAway();

    *dest = EOS;
    for (i = 0; i < RANCH_HAND_COUNT; i++)
    {
        if (RANCH->hands[i].who == RANCH_PERSON_NONE || !RANCH->hands[i].away)
            continue;
        if (listed != 0)
            dest = StringCopy(dest, listed + 1 == away ? COMPOUND_STRING(" and ") : COMPOUND_STRING(", "));
        dest = StringCopy(dest, RanchHands_GetName(RANCH->hands[i].who));
        listed++;
    }
}

// "six fleeces, four pails of milk and an egg". Returns how many there are in all
static u32 ListReady(u8 *dest)
{
    u32 work, kinds = 0, listed = 0, total = 0;

    for (work = 1; work < RANCH_WORK_COUNT; work++)
        kinds += Ranch_CountReady(work) != 0;
    for (work = 1; work < RANCH_WORK_COUNT; work++)
    {
        u32 count = Ranch_CountReady(work);

        if (count == 0)
            continue;
        if (listed != 0)
            dest = StringCopy(dest, listed + 1 == kinds ? COMPOUND_STRING(" and ") : COMPOUND_STRING(", "));
        dest = AddNumber(dest, count);
        *dest++ = CHAR_SPACE;
        dest = StringCopy(dest, Ranch_GetProduceName(work, count));
        listed++;
        total += count;
    }
    return total;
}

// Into gStringVar4, for a list that might be too long for anybody to have broken up beforehand
static void SayReady(const u8 *text)
{
    StringExpandPlaceholders(gStringVar4, text);
    BreakStringAutomatic(gStringVar4, PHONE_TEXT_WIDTH, 2, FONT_NORMAL, SHOW_SCROLL_PROMPT);
}

// What Deng says when the player calls: the most pressing first. Every page is looked up there and then
void Ranch_GetPhoneReport(u8 *dest)
{
    u8 *p;
    u32 animal, hungry = 0, unbrushed = 0, last = 0, herd = Ranch_CountAnimals(), full = Allotment_FindFullGood(), ready;

    if (!IsInPinestamp())
        Ranch_DidQuest(RANCH_QUEST_PHONE);
    p = StringExpandPlaceholders(dest, COMPOUND_STRING("DENG: Hello, {PLAYER}! "));
    if (!Ranch_HasBuilding(RANCH_BUILDING_PADDOCK))
    {
        StringCopy(p, COMPOUND_STRING("It's very quiet here without a paddock. Have you thought any more about it?"));
        BreakStringAutomatic(dest, PHONE_TEXT_WIDTH, 2, FONT_NORMAL, SHOW_SCROLL_PROMPT);
        return;
    }
    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
    {
        if (!IsAnimal(animal))
            continue;
        hungry += RANCH->animals[animal].hungry;
        if (!RANCH->animals[animal].brushed)
            unbrushed++, last = animal;
    }
    // What's wrong
    AddNumber(gStringVar1, hungry);
    if (herd == 0)
        p = StringCopy(p, COMPOUND_STRING("The paddock's empty, so it's just me and the grass."));
    else if (RANCH->feed == 0 && hungry != 0)
        p = StringExpandPlaceholders(p, hungry == 1 ? COMPOUND_STRING("The feed bin's empty, and one of them went without yesterday!")
                                                    : COMPOUND_STRING("The feed bin's empty, and {STR_VAR_1} of them went without yesterday!"));
    else if (RANCH->feed == 0)
        p = StringCopy(p, COMPOUND_STRING("The feed bin's empty! We need some more before the day's out."));
    else if (hungry != 0)
        p = StringExpandPlaceholders(p, hungry == 1 ? COMPOUND_STRING("One of them's had nothing since yesterday. There's feed in the bin now, though.")
                                                    : COMPOUND_STRING("There are {STR_VAR_1} of them who've had nothing since yesterday. There's feed in the bin now, though."));
    else if (RANCH->feed < herd * 2)
        p = StringCopy(p, COMPOUND_STRING("Nobody's hungry, but the feed bin's nearly empty."));
    else
        p = StringCopy(p, herd == 1 ? COMPOUND_STRING("All's well! One animal, and nothing to grumble about.") : COMPOUND_STRING("All's well! Nobody's hungry, and there's plenty in the bin."));
    if (RanchHands_CountAway() != 0)
    {
        ListAway(gStringVar1);
        p = StringExpandPlaceholders(p, RanchHands_CountAway() == 1 ? COMPOUND_STRING("\p{STR_VAR_1} is at home. There wasn't enough in the account for the wages. Pay some in, and you'll see them back.")
                                                                  : COMPOUND_STRING("\p{STR_VAR_1} are at home. There wasn't enough in the account for the wages. Pay some in, and you'll see them back."));
    }
    if (full != ALLOTMENT_GOOD_NONE)
    {
        StringCopy(gStringVar1, Allotment_GetGoodName(full));
        p = StringExpandPlaceholders(p, COMPOUND_STRING("\pThe farm store's full of {STR_VAR_1}, by the way. There's no room for any more."));
    }
    // What's ready
    if (herd != 0)
    {
        ready = ListReady(gStringVar1);
        if (ready != 0)
            p = StringExpandPlaceholders(p, ready == 1 ? COMPOUND_STRING("\pThere's {STR_VAR_1} waiting for you.") : COMPOUND_STRING("\pWe've got {STR_VAR_1} waiting for you."));
        else
            p = StringCopy(p, COMPOUND_STRING("\pThere's nothing to collect just now."));
    }
    if (Ranch_GetNest(0) == RANCH_NEST_READY || Ranch_GetNest(1) == RANCH_NEST_READY)
        p = StringCopy(p, COMPOUND_STRING("\pAnd there's an egg that's ready to hatch! It's waiting for you."));
    else if (Ranch_GetNest(0) == RANCH_NEST_EGG || Ranch_GetNest(1) == RANCH_NEST_EGG)
        p = StringCopy(p, COMPOUND_STRING("\pThere's an egg in the straw, too. It should hatch tomorrow."));
    if (RanchShow_GetDaysLeft() == 0)
        p = StringCopy(p, COMPOUND_STRING("\pIt's the show today! The judge is here until eight. Give somebody a good brush first."));
    else if (RanchShow_GetDaysLeft() == 1)
        p = StringCopy(p, COMPOUND_STRING("\pThe show's tomorrow! Have you decided who's going in?"));
    if (RanchHands_Do(RANCH_JOB_STOCK, RANCH_STOCK_BRUSH))
        unbrushed = 0; // they'll get round to it
    if (unbrushed == 1)
    {
        Ranch_GetName(last, gStringVar1);
        p = StringExpandPlaceholders(p, COMPOUND_STRING("\p{STR_VAR_1} hasn't been brushed today."));
    }
    else if (unbrushed != 0)
    {
        AddNumber(gStringVar1, unbrushed);
        p = StringExpandPlaceholders(p, COMPOUND_STRING("\pThere are {STR_VAR_1} who haven't been brushed today. They do love it."));
    }
    if (RANCH->loanPaymentsLeft != 0)
    {
        AddNumber(gStringVar1, RANCH->loanPaymentsLeft);
        p = StringExpandPlaceholders(p, RANCH->loanPaymentsLeft == 1 ? COMPOUND_STRING("\pOnly one more payment on the loan!") : COMPOUND_STRING("\pThere are {STR_VAR_1} payments left on the loan."));
        if (IsLoanShort())
            p = StringCopy(p, COMPOUND_STRING(" There isn't enough in the account for the next one, mind. They'll wait."));
    }
    if (RanchHands_Count() != 0)
    {
        s32 profit = RanchBooks_GetProfit(0);

        ConvertIntToDecimalStringN(gStringVar1, abs(profit), STR_CONV_MODE_LEFT_ALIGN, 7);
        if (profit > 0)
            p = StringExpandPlaceholders(p, COMPOUND_STRING("\pThe books are ¥{STR_VAR_1} up since the last market. Not bad!"));
        else if (profit < 0)
            p = StringExpandPlaceholders(p, COMPOUND_STRING("\pThe books are ¥{STR_VAR_1} down since the last market. Is anybody minding the stall?"));
    }
    BreakStringAutomatic(dest, PHONE_TEXT_WIDTH, 2, FONT_NORMAL, SHOW_SCROLL_PROMPT);
}

// ---------------------------------------------------------------- the map

// RANCH_PLACE_*, of what's there at the moment
u32 Ranch_GetPlaceAt(s32 x, s32 y)
{
    u32 i;

    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    for (i = 0; i < ARRAY_COUNT(sPlaces); i++)
    {
        const struct RanchPlace *place = &sPlaces[i];

        if (x >= place->x0 && x <= place->x1 && y >= place->y0 && y <= place->y1 && Ranch_HasBuilding(place->building) == place->built)
            return i;
    }
    return RANCH_PLACE_NONE;
}

// From GetInteractedMetatileScript, for the cell in front of the player
const u8 *Ranch_GetInteractedScript(s32 x, s32 y)
{
    if (!IsHere() || !MapGridGetCollisionAt(x, y) || Ranch_GetPlaceAt(x, y) == RANCH_PLACE_NONE)
        return NULL;
    return PinestampRanch_EventScript_Place;
}

static void CopyPart(u32 id, s32 x0, s32 y0, s32 x1, s32 y1)
{
    const struct MapLayout *layout = GetMapLayout(id);
    s32 x, y;

    for (y = y0; y <= y1; y++)
    {
        for (x = x0; x <= x1; x++)
            MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, layout->map[x + y * layout->width]);
    }
}

static void CopyLayout(u32 id)
{
    const struct MapLayout *layout = GetMapLayout(id);

    CopyPart(id, 0, 0, layout->width - 1, layout->height - 1);
}

// As many eggs as there are. It isn't on the screen until the map's drawn again
static void DrawNest(void)
{
    static const u16 sNests[] = {NEST_EMPTY, NEST_ONE_EGG, NEST_TWO_EGGS};
    u32 eggs = (Ranch_GetEgg(0) != NO_ANIMAL) + (Ranch_GetEgg(1) != NO_ANIMAL);

    if (IsHere() && Ranch_HasBuilding(RANCH_BUILDING_HATCHERY))
        MapGridSetMetatileIdAt(NEST_X + MAP_OFFSET, NEST_Y + MAP_OFFSET, sNests[eggs] | MAPGRID_IMPASSABLE);
}

// The ranch's last columns, as the farm sees them
void Ranch_DrawEastEdge(void)
{
    const struct MapLayout *layout = GetMapLayout(LAYOUT_PINESTAMP_RANCH_PADDOCK);
    s32 x, y;

    if (!Ranch_HasBuilding(RANCH_BUILDING_PADDOCK)) // it's what the map has there anyway
        return;
    for (y = 0; y < layout->height; y++)
    {
        for (x = 0; x < MAP_OFFSET; x++)
            MapGridSetMetatileEntryAt(x, y + MAP_OFFSET, layout->map[layout->width - MAP_OFFSET + x + y * layout->width]);
    }
}

// ON_LOAD, and followed by DrawWholeMapView once the map is up. The farm can be seen over the east edge
void Ranch_DrawRanch(void)
{
    const struct MapLayout *hands = GetMapLayout(LAYOUT_PINESTAMP_RANCH_HANDS);
    u32 i;

    CopyLayout(Ranch_HasBuilding(RANCH_BUILDING_PADDOCK) ? LAYOUT_PINESTAMP_RANCH_PADDOCK : LAYOUT_PINESTAMP_RANCH);
    if (Ranch_HasBuilding(RANCH_BUILDING_HATCHERY))
        CopyPart(LAYOUT_PINESTAMP_RANCH_HATCHERY, HATCHERY_X0, HATCHERY_Y0, HATCHERY_X1, HATCHERY_Y1);
    for (i = 0; i < ARRAY_COUNT(sParts); i++)
    {
        if (Ranch_HasBuilding(sParts[i].building))
            CopyPart(sParts[i].layout, sParts[i].x0, sParts[i].y0, sParts[i].x1, sParts[i].y1);
    }
    if (Ranch_HasBuilding(RANCH_BUILDING_PADDOCK2) && !Ranch_HasBuilding(RANCH_BUILDING_HATCHERY))
    {
        for (i = 0; i < 2; i++)
            MapGridSetMetatileEntryAt(JOIN_X + i + MAP_OFFSET, JOIN_Y + MAP_OFFSET, hands->map[PLAIN_X + JOIN_Y * hands->width]);
    }
    DrawNest();
    Allotment_DrawWestEdge(gMapHeader.mapLayout->width);
}

// Crossing between the farm and the ranch changes the tileset, and a few blocks at the edge of the screen only exist in one of
// them. From CameraUpdate, which then draws the whole view again
bool32 Ranch_IsAtSeam(void)
{
    static EWRAM_DATA u16 sLastLayout = 0;
    u32 last = sLastLayout;

    sLastLayout = gMapHeader.mapLayoutId;
    return last != sLastLayout && (last == LAYOUT_PINESTAMP_RANCH || sLastLayout == LAYOUT_PINESTAMP_RANCH);
}

// ---------------------------------------------------------------- scripts: the road and Deng

// VAR_RESULT = RANCH_ROAD_*
void Ranch_GetRoad(void)
{
    gSpecialVar_Result = Ranch_CheckRoad();
}

void Ranch_OpenRoad(void)
{
    Open();
    Allotment_RedrawFarm();
}

// VAR_RESULT = whether there's a paddock, VAR_0x8005 = how many animals
void Ranch_GetState(void)
{
    gSpecialVar_Result = Ranch_HasBuilding(RANCH_BUILDING_PADDOCK);
    gSpecialVar_0x8005 = Ranch_CountAnimals();
}

// VAR_RESULT = RANCH_QUEST_NOT_SET, _TO_DO, _DONE or RANCH_QUESTS_OVER, VAR_0x8004 = which one
void Ranch_GetQuest(void)
{
    gSpecialVar_0x8004 = RANCH->quest;
    gSpecialVar_Result = Ranch_GetQuestState();
}

// VAR_0x8004 = the new one
void Ranch_NextQuest(void)
{
    Ranch_StartNextQuest();
    gSpecialVar_0x8004 = RANCH->quest;
}

// VAR_RESULT = whether Deng's pair have still to come, VAR_0x8005 = whether there's room for them
void Ranch_CheckPair(void)
{
    gSpecialVar_0x8005 = Ranch_CountHerd() + 2 <= Ranch_GetCapacity();
    gSpecialVar_Result = RANCH->quest == RANCH_QUEST_CARE && CountDengs() == 0 && !((RANCH->questsDone >> RANCH_QUEST_CARE) & 1);
}

static void TakeIn(u32 localId, u32 last)
{
    for (; localId <= last; localId++)
        RemoveObjectEventByLocalIdAndMap(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
}

// The four in the show, instead of whoever's in the paddocks. With the map up, but behind a black screen, and then Ranch_PutOutAgain
// puts them all back
void Ranch_LineUp(const u16 *graphics)
{
    u32 i;

    if (!IsHere())
        return;
    TakeIn(LOCALID_RANCH_ANIMAL_1, LOCALID_RANCH_HAND_3);
    for (i = 0; i < RANCH_OUTSIDE_COUNT + RANCH_HAND_COUNT; i++)
        FlagSet(FLAG_TEMP_11 + i);
    for (i = 0; i < RANCH_SHOW_ENTRIES; i++)
    {
        FlagClear(FLAG_TEMP_11 + i);
        VarSet(VAR_OBJ_GFX_ID_0 + i, graphics[i]);
        SetObjEventTemplateCoords(LOCALID_RANCH_ANIMAL_1 + i, sRingSpots[i].x, sRingSpots[i].y);
        SetObjEventTemplateMovementType(LOCALID_RANCH_ANIMAL_1 + i, MOVEMENT_TYPE_FACE_DOWN);
    }
    TrySpawnObjectEvents(0, 0);
}

// With the map up, but behind a black screen
void Ranch_PutOutAgain(void)
{
    u32 i;

    if (!IsHere())
        return;
    TakeIn(LOCALID_RANCH_ANIMAL_1, LOCALID_RANCH_HAND_3);
    for (i = LOCALID_RANCH_ANIMAL_1; i <= LOCALID_RANCH_ANIMAL_6; i++)
        SetObjEventTemplateMovementType(i, MOVEMENT_TYPE_WANDER_AROUND);
    PlaceVisitors();
    Ranch_ChooseOutside();
    PlaceAnimals();
    PlaceHands();
    TrySpawnObjectEvents(0, 0);
}

// Behind a black screen, once Ranch_CheckPair says there's room. VAR_RESULT = whether they came
void Ranch_BringPairHere(void)
{
    gSpecialVar_Result = Ranch_BringPair();
    if (!gSpecialVar_Result)
        return;
    Ranch_AddFeed(SPARE_FEED); // so they can be fed, whatever the player has
    Ranch_PutOutAgain();
}

// VAR_0x8004 = whether it's on the loan. VAR_RESULT = RANCH_BUY_*. Behind a black screen
void Ranch_BuyPaddockHere(void)
{
    gSpecialVar_Result = Ranch_BuyPaddock(gSpecialVar_0x8004);
    if (gSpecialVar_Result == RANCH_BUY_DONE)
    {
        Ranch_DrawRanch();
        DrawWholeMapView();
    }
}

// The last lesson's reward is half off the second paddock. VAR_RESULT = whether there's still one to buy. If not, the half comes back
void Ranch_NoteLastLesson(void)
{
    gSpecialVar_Result = !Ranch_HasBuilding(RANCH_BUILDING_PADDOCK2);
    if (!gSpecialVar_Result)
        AddMoney(&gSaveBlock1Ptr->money, PADDOCK2_PRICE - PADDOCK2_REWARD);
}

// VAR_RESULT and STR_VAR_1 = payments left. STR_VAR_2 = what that comes to. VAR_0x8005 = whether the account's short of the next
void Ranch_GetLoan(void)
{
    gSpecialVar_Result = RANCH->loanPaymentsLeft;
    ConvertIntToDecimalStringN(gStringVar1, RANCH->loanPaymentsLeft, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, RANCH->loanPaymentsLeft * LOAN_PAYMENT, STR_CONV_MODE_LEFT_ALIGN, 5);
    gSpecialVar_0x8005 = IsLoanShort();
}

// VAR_RESULT = RANCH_BUY_*
void Ranch_PayLoanHere(void)
{
    gSpecialVar_Result = Ranch_PayOffLoan();
}

// VAR_RESULT and STR_VAR_1 = how much went in
void Ranch_GiveWeeksFeed(void)
{
    u32 count = max(Ranch_CountAnimals() * WEEKDAY_COUNT, WEEKS_FEED);

    gSpecialVar_Result = count - Ranch_AddFeed(count);
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// VAR_RESULT = whether Deng has just thought of cheese: there's milk to make it from
void Ranch_CheckCheese(void)
{
    gSpecialVar_Result = Ranch_HasWorker(RANCH_WORK_MILK) && Allotment_LearnRecipe(ALLOTMENT_RECIPE_CHEESE);
}

void Ranch_LearnHay(void)
{
    Allotment_LearnRecipe(ALLOTMENT_RECIPE_HAY);
}

// The farm's own rug. There's only the one, and it's never sold
void Ranch_GiveRug(void)
{
    DecorationAdd(DECOR_WOOL_RUG);
}

void Ranch_LearnCushions(void)
{
    Allotment_LearnRecipe(ALLOTMENT_RECIPE_CUSHION);
}

// Something that's true at the moment. VAR_RESULT = RANCH_TIP_*, STR_VAR_1 = who. For RANCH_TIP_READY, gStringVar4 is all of it
void Ranch_GetTip(void)
{
    u32 animal, hungry = NO_ANIMAL, unbrushed = NO_ANIMAL, full = NO_ANIMAL;

    DoTimeBasedEvents();
    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
    {
        if (!IsAnimal(animal))
            continue;
        if (RANCH->animals[animal].hungry)
            hungry = animal;
        if (Ranch_GetRemark(animal) == RANCH_REMARK_FULL)
            full = animal;
        if (!RANCH->animals[animal].brushed)
            unbrushed = animal;
    }
    if (Ranch_CountAnimals() == 0)
        gSpecialVar_Result = RANCH_TIP_NOBODY;
    else if (RANCH->feed == 0)
        gSpecialVar_Result = RANCH_TIP_NO_FEED;
    else if (hungry != NO_ANIMAL)
        gSpecialVar_Result = RANCH_TIP_HUNGRY, Ranch_GetName(hungry, gStringVar1);
    else if (RanchHands_CountAway() != 0)
        gSpecialVar_Result = RANCH_TIP_AWAY, ListAway(gStringVar1);
    else if (full != NO_ANIMAL)
        gSpecialVar_Result = RANCH_TIP_FULL, Ranch_GetName(full, gStringVar1);
    else if (Ranch_GetNest(0) == RANCH_NEST_READY || Ranch_GetNest(1) == RANCH_NEST_READY)
        gSpecialVar_Result = RANCH_TIP_EGG_READY;
    else if (RanchShow_GetDaysLeft() <= 1)
        gSpecialVar_Result = RanchShow_GetDaysLeft() == 0 ? RANCH_TIP_SHOW : RANCH_TIP_SHOW_SOON;
    else if (RANCH->feed < Ranch_CountAnimals() * 2)
        gSpecialVar_Result = RANCH_TIP_LOW_FEED;
    else if (Ranch_IsSailorHere() && !HasTrainerBeenFought(TRAINER_OLD_SAILOR))
        gSpecialVar_Result = RANCH_TIP_SAILOR;
    else if (Ranch_GetNest(0) == RANCH_NEST_EGG || Ranch_GetNest(1) == RANCH_NEST_EGG)
        gSpecialVar_Result = RANCH_TIP_EGG;
    else if (ListReady(gStringVar2) != 0)
        gSpecialVar_Result = RANCH_TIP_READY, SayReady(COMPOUND_STRING("Ready for you to collect: {STR_VAR_2}."));
    else if (unbrushed != NO_ANIMAL && !RanchHands_Do(RANCH_JOB_STOCK, RANCH_STOCK_BRUSH))
        gSpecialVar_Result = RANCH_TIP_BRUSH, Ranch_GetName(unbrushed, gStringVar1);
    else
        gSpecialVar_Result = RANCH_TIP_ALL_WELL;
}

// ---------------------------------------------------------------- scripts: one of them, in the paddock

// Whoever the player's just spoken to. VAR_0x8004 = its number, VAR_0x8005 = its species, VAR_0x8006 = its work,
// VAR_RESULT = RANCH_REMARK_*, STR_VAR_1 = its name, STR_VAR_2 = what's ready to collect
void Ranch_GetAnimal(void)
{
    u32 animal = RANCH->outside[gSpecialVar_LastTalked - LOCALID_RANCH_ANIMAL_1] - 1, work, count;

    DoTimeBasedEvents();
    gSpecialVar_0x8004 = animal;
    gSpecialVar_0x8005 = GetSpeciesOf(animal);
    work = gSpecialVar_0x8006 = Ranch_GetAnimalsWork(animal);
    gSpecialVar_Result = Ranch_GetRemark(animal);
    Ranch_GetName(animal, gStringVar1);
    count = RANCH->animals[animal].produce;
    if (count != 0)
    {
        u8 *p = AddNumber(gStringVar2, count);

        *p++ = CHAR_SPACE;
        StringCopy(p, Ranch_GetProduceName(work, count));
    }
}

static void PushMenuItem(const u8 *name, u32 id)
{
    struct ListMenuItem item;
    u8 *buffer = Alloc(40); // freed by the menu

    StringCopy(buffer, name);
    item.name = buffer;
    item.id = id;
    MultichoiceDynamic_PushElement(item);
}

// VAR_0x8004 = which animal
void Ranch_PushCareMenu(void)
{
    const struct RanchAnimal *state = &RANCH->animals[gSpecialVar_0x8004];
    u8 *text = Alloc(40);

    PushMenuItem(state->fed ? COMPOUND_STRING("Feed (done)") : COMPOUND_STRING("Feed"), RANCH_CARE_FEED);
    PushMenuItem(state->brushed ? COMPOUND_STRING("Brush (done)") : COMPOUND_STRING("Brush"), RANCH_CARE_BRUSH);
    if (Ranch_HasHerder() && Ranch_CountReady(RANCH_WORK_NONE) > state->produce)
    {
        PushMenuItem(COMPOUND_STRING("Collect from all"), RANCH_CARE_COLLECT);
    }
    else if (state->produce != 0)
    {
        ConvertIntToDecimalStringN(gStringVar3, state->produce, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringExpandPlaceholders(text, COMPOUND_STRING("Collect {STR_VAR_3}"));
        PushMenuItem(text, RANCH_CARE_COLLECT);
    }
    if (!state->dengs)
        PushMenuItem(COMPOUND_STRING("Take along"), RANCH_CARE_TAKE);
    PushMenuItem(COMPOUND_STRING("Leave"), MULTI_B_PRESSED);
    Free(text);
}

// VAR_0x8004 = which animal, VAR_0x8007 = RANCH_CARE_FEED, _BRUSH or _COLLECT. VAR_RESULT = RANCH_CARE_DONE or why not.
// STR_VAR_2 = what was collected, and VAR_0x8008 = whether that's everything
void Ranch_CareForHere(void)
{
    u32 animal = gSpecialVar_0x8004, count, waiting;
    bool32 all = Ranch_HasHerder();
    u8 *p;

    if (gSpecialVar_0x8007 != RANCH_CARE_COLLECT)
    {
        gSpecialVar_Result = Ranch_CareFor(animal, gSpecialVar_0x8007);
        return;
    }
    waiting = all ? Ranch_CountReady(RANCH_WORK_NONE) : RANCH->animals[animal].produce;
    count = all ? Ranch_CollectAll() : Ranch_Collect(animal);
    gSpecialVar_0x8008 = (count == waiting);
    if (waiting == 0)
        gSpecialVar_Result = RANCH_CARE_NOTHING;
    else if (count == 0)
        gSpecialVar_Result = Ranch_GetWorkGood(Ranch_GetAnimalsWork(animal)) != ALLOTMENT_GOOD_NONE ? RANCH_CARE_STORE_FULL : RANCH_CARE_BAG_FULL;
    else
        gSpecialVar_Result = RANCH_CARE_DONE;
    p = AddNumber(gStringVar2, count);
    *p++ = CHAR_SPACE;
    StringCopy(p, all ? (count == 1 ? COMPOUND_STRING("thing") : COMPOUND_STRING("things")) : Ranch_GetProduceName(Ranch_GetAnimalsWork(animal), count));
}

// VAR_0x8004 = which animal. VAR_RESULT = RANCH_CAN_GO or why not, VAR_0x8008 = whether it has something to collect first
void Ranch_GetTake(void)
{
    gSpecialVar_Result = Ranch_CheckTake(gSpecialVar_0x8004);
    gSpecialVar_0x8008 = RANCH->animals[gSpecialVar_0x8004].produce != 0;
}

// VAR_0x8004 = which animal. The script takes it off the map
void Ranch_TakeHere(void)
{
    u32 i;

    Ranch_Collect(gSpecialVar_0x8004);
    Ranch_TakeMon(gSpecialVar_0x8004);
    for (i = 0; i < RANCH_OUTSIDE_COUNT; i++)
    {
        if (RANCH->outside[i] == gSpecialVar_0x8004 + 1)
            RANCH->outside[i] = 0;
    }
}

// ---------------------------------------------------------------- scripts: the barn and the bin

// VAR_RESULT = RANCH_PLACE_* of what the player's facing
void Ranch_GetPlace(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    gSpecialVar_Result = Ranch_GetPlaceAt(x, y);
}

// STR_VAR_1 = in the bin, STR_VAR_2 = in the farm store. VAR_0x8005 and VAR_0x8006 = the same
void Ranch_GetFeed(void)
{
    DoTimeBasedEvents();
    gSpecialVar_0x8005 = RANCH->feed;
    gSpecialVar_0x8006 = gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_FEED];
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_0x8005, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, gSpecialVar_0x8006, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// VAR_RESULT and STR_VAR_1 = how much went in
void Ranch_FillBinHere(void)
{
    gSpecialVar_Result = Ranch_FillBin();
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 2);
}

void Ranch_PushFeedAmounts(void)
{
    static const u8 sAmounts[] = {6, 12, 24};
    u32 i, room = FEED_LIMIT - min(RANCH->feed, FEED_LIMIT);

    for (i = 0; i < ARRAY_COUNT(sAmounts); i++)
    {
        if (sAmounts[i] > room)
            break;
        ConvertIntToDecimalStringN(gStringVar1, sAmounts[i], STR_CONV_MODE_LEFT_ALIGN, 2);
        ConvertIntToDecimalStringN(gStringVar2, sAmounts[i] * FEED_PRICE, STR_CONV_MODE_LEFT_ALIGN, 4);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} feed  ¥{STR_VAR_2}"));
        PushMenuItem(gStringVar4, sAmounts[i]);
    }
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// VAR_RESULT = how much. VAR_RESULT = RANCH_BUY_*
void Ranch_BuyFeedHere(void)
{
    gSpecialVar_Result = Ranch_BuyFeed(gSpecialVar_Result);
}

// VAR_RESULT = whether Deng's just lent the player some, who'd no way of getting any
void Ranch_CheckSpareFeed(void)
{
    gSpecialVar_Result = FALSE;
    if (Ranch_CountAnimals() == 0 || RANCH->feed != 0 || gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_FEED] != 0
     || IsEnoughMoney(&gSaveBlock1Ptr->money, SPARE_FEED * FEED_PRICE) || (RANCH->told >> RANCH_TOLD_SPARE_FEED) & 1)
        return;
    RANCH->told |= 1 << RANCH_TOLD_SPARE_FEED;
    Ranch_AddFeed(SPARE_FEED);
    gSpecialVar_Result = TRUE;
}

// ---------------------------------------------------------------- scripts: pairs, eggs and orders

// VAR_RESULT = whether Deng has still to explain the sixth lesson or the seventh, VAR_0x8004 = which. A save from before there was one is
// already up to it
void Ranch_CheckLesson(void)
{
    u32 quest = RANCH->quest == RANCH_QUEST_HANDS ? QUEST_RANCH_HANDS : QUEST_RANCH_BREED;

    gSpecialVar_0x8004 = RANCH->quest;
    gSpecialVar_Result = (RANCH->quest == RANCH_QUEST_BREED || RANCH->quest == RANCH_QUEST_HANDS) && Ranch_GetQuestState() == RANCH_QUEST_TO_DO
                      && !QuestMenu_GetSetQuestState(quest, FLAG_GET_ACTIVE);
}

// The milking shed, where everything's collected in one go. VAR_RESULT = how many things there are, and gStringVar4 asks about them. VAR_0x8005 = whether
// there's somebody here to keep its lights on, and STR_VAR_3 = who
void Ranch_GetShedHere(void)
{
    u32 animal, species;

    DoTimeBasedEvents();
    gSpecialVar_Result = ListReady(gStringVar2);
    SayReady(COMPOUND_STRING("Ready to collect: {STR_VAR_2}. Bring it all in?"));
    gSpecialVar_0x8005 = FALSE;
    for (animal = 0; animal < RANCH_HERD_COUNT && !gSpecialVar_0x8005; animal++)
    {
        species = GetSpeciesOf(animal);
        if (!IsAnimal(animal) || Ranch_IsYoung(animal) || Ranch_GetWork(species) != RANCH_WORK_WOOL || species == SPECIES_WOOLOO || species == SPECIES_DUBWOOL)
            continue;
        gSpecialVar_0x8005 = TRUE; // any of the Mareep
        Ranch_GetName(animal, gStringVar3);
    }
}

// VAR_RESULT = how many were collected, STR_VAR_1 = the same. VAR_0x8005 = whether that's everything
void Ranch_CollectAllHere(void)
{
    gSpecialVar_Result = Ranch_CollectAll();
    gSpecialVar_0x8005 = Ranch_CountReady(RANCH_WORK_NONE) == 0;
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// VAR_0x8004 = RANCH_BUILDING_*. VAR_RESULT = whether Deng could build it, STR_VAR_1 = what for, VAR_0x8005 = whether the player has that much
void Ranch_CheckBuilding(void)
{
    u32 price = Ranch_GetBuildingPrice(gSpecialVar_0x8004);

    gSpecialVar_Result = Ranch_CanBuild(gSpecialVar_0x8004);
    gSpecialVar_0x8005 = IsEnoughMoney(&gSaveBlock1Ptr->money, price);
    ConvertIntToDecimalStringN(gStringVar1, price, STR_CONV_MODE_LEFT_ALIGN, 5);
}

// VAR_0x8004 = RANCH_BUILDING_*. VAR_RESULT = RANCH_BUY_*. Behind a black screen
void Ranch_BuildHere(void)
{
    gSpecialVar_Result = Ranch_Build(gSpecialVar_0x8004);
    if (gSpecialVar_Result == RANCH_BUY_DONE)
    {
        Ranch_DrawRanch();
        DrawWholeMapView();
        Ranch_PutOutAgain();
    }
}

// ---------------------------------------------------------------- the hands' scripts

// VAR_0x8004 = RANCH_PERSON_*. VAR_RESULT = RANCH_HIRE_*. Behind a black screen
void Ranch_HireHere(void)
{
    gSpecialVar_Result = RanchHands_Hire(gSpecialVar_0x8004);
    Ranch_PutOutAgain();
}

// VAR_0x8004 = RANCH_PERSON_*. Behind a black screen
void Ranch_LetGoHere(void)
{
    if (RanchHands_Find(gSpecialVar_0x8004) != RANCH_NONE)
        RanchHands_LetGo(RanchHands_Find(gSpecialVar_0x8004));
    Ranch_PutOutAgain();
}

// VAR_0x8004 = RANCH_PERSON_*. STR_VAR_1 = their name, STR_VAR_2 = the first wage
void Ranch_GetPersonHere(void)
{
    StringCopy(gStringVar1, RanchHands_GetName(gSpecialVar_0x8004));
    ConvertIntToDecimalStringN(gStringVar2, RanchHands_GetWage(RANCH_WAGE_LOW), STR_CONV_MODE_LEFT_ALIGN, 4);
}

// The one who's being talked to. VAR_0x8004 = RANCH_PERSON_*, VAR_RESULT = RANCH_JOB_*
void Ranch_GetHandHere(void)
{
    const struct RanchHand *hand = &RANCH->hands[gSpecialVar_LastTalked - LOCALID_RANCH_HAND_1];

    gSpecialVar_0x8004 = hand->who;
    gSpecialVar_Result = hand->job;
    Ranch_GetPersonHere();
}

// VAR_RESULT = how many hands there are. VAR_0x8005 = whether anything's ever gone through the account, or been paid in
void Ranch_CountHandsHere(void)
{
    gSpecialVar_Result = RanchHands_Count();
    gSpecialVar_0x8005 = RANCH->account != 0 || RANCH->paidIn != 0;
}

// The egg that wants seeing to first. VAR_RESULT = RANCH_NEST_READY, _EGG, or _EMPTY if there aren't any. VAR_0x8004 = the egg
void Ranch_GetEggHere(void)
{
    u32 nest;

    DoTimeBasedEvents();
    gSpecialVar_Result = RANCH_NEST_EMPTY;
    for (nest = 0; nest < RANCH_PAIR_COUNT; nest++)
    {
        u32 state = Ranch_GetNest(nest);

        if (state > RANCH_NEST_PAIR && state > gSpecialVar_Result)
            gSpecialVar_Result = state, gSpecialVar_0x8004 = Ranch_GetEgg(nest);
    }
}

// VAR_0x8004 = the egg. VAR_RESULT = RANCH_CAN_GO, and it's in the party, or why not
void Ranch_TakeEggHere(void)
{
    gSpecialVar_Result = Ranch_CheckTake(gSpecialVar_0x8004);
    if (gSpecialVar_Result != RANCH_CAN_GO)
        return;
    Ranch_TakeMon(gSpecialVar_0x8004);
    DrawNest();
    CurrentMapDrawMetatileAt(NEST_X + MAP_OFFSET, NEST_Y + MAP_OFFSET);
}

// VAR_0x8004 = one of the herd. STR_VAR_1 = its name, VAR_RESULT = whether it's shiny
void Ranch_GetNameHere(void)
{
    Ranch_GetName(gSpecialVar_0x8004, gStringVar1);
    gSpecialVar_Result = GetBoxMonData(Ranch_GetMon(gSpecialVar_0x8004), MON_DATA_IS_SHINY);
}

// Whose order it is follows from the order, so it needn't be saved
static const u8 *GetBuyer(void)
{
    static const u8 *const sBuyers[] =
    {
        COMPOUND_STRING("a family in Juran City"), COMPOUND_STRING("a breeder in Timah City"), COMPOUND_STRING("a farmer in Changu City"),
        COMPOUND_STRING("a school in Corral City"), COMPOUND_STRING("a couple in Moongrove City"), COMPOUND_STRING("a sailor in Telok Town"),
    };

    return sBuyers[(RANCH->order.species * 7 + RANCH->order.stars * 5) % ARRAY_COUNT(sBuyers)];
}

// VAR_RESULT = whether there's a breeding order, VAR_0x8006 = the species. gStringVar4 = what it says, STR_VAR_1 = the species, STR_VAR_2 =
// what it pays, STR_VAR_3 = who it's for
void Ranch_GetOrderHere(void)
{
    static const u8 *const sStars[] = {gText_EmptyString2, gText_EmptyString2, COMPOUND_STRING("two"), COMPOUND_STRING("three"), COMPOUND_STRING("four"), COMPOUND_STRING("five")};
    u8 *p;

    DoTimeBasedEvents();
    gSpecialVar_Result = RANCH->order.species != SPECIES_NONE;
    if (!gSpecialVar_Result)
        return;
    gSpecialVar_0x8006 = RANCH->order.species;
    StringCopy(gStringVar1, sStars[min(RANCH->order.stars, RANCH_STARS_MAX)]);
    StringCopy(gStringVar2, GetSpeciesName(RANCH->order.species));
    StringCopy(gStringVar3, GetBuyer());
    p = StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("“Wanted: a {STR_VAR_1}-star {STR_VAR_2}, for {STR_VAR_3}. "));
    ConvertIntToDecimalStringN(gStringVar2, Ranch_GetOrderPays(), STR_CONV_MODE_LEFT_ALIGN, 5);
    ConvertIntToDecimalStringN(gStringVar1, RANCH->order.daysLeft, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders(p, RANCH->order.daysLeft == 1
                              ? COMPOUND_STRING("Pays ¥{STR_VAR_2}.”\p“Hatched from an egg, please. Today only! Ask for Deng, at the ranch.”")
                              : COMPOUND_STRING("Pays ¥{STR_VAR_2}.”\p“Hatched from an egg, please. Days left: {STR_VAR_1}. Ask for Deng, at the ranch.”"));
    BreakStringAutomatic(gStringVar4, PHONE_TEXT_WIDTH, 2, FONT_NORMAL, SHOW_SCROLL_PROMPT);
    StringCopy(gStringVar1, GetSpeciesName(RANCH->order.species));
}

// VAR_0x8004 = who's going. Behind a black screen, and once the player's been asked twice. VAR_RESULT = whether it went, STR_VAR_2 =
// what they paid
void Ranch_SellToOrderHere(void)
{
    ConvertIntToDecimalStringN(gStringVar2, Ranch_GetOrderPays(), STR_CONV_MODE_LEFT_ALIGN, 5);
    gSpecialVar_Result = Ranch_SellToOrder(gSpecialVar_0x8004);
    Ranch_PutOutAgain();
}

// ---------------------------------------------------------------- debug

// The herd goes as well, so this is only for the debug menu
void Ranch_DebugReset(void)
{
    *RANCH = (struct Ranch){0};
    Ranch_ClearHerd();
}

// Open, with the paddock paid for. The farm's land has to be clear for the road
void Ranch_DebugOpen(void)
{
    Allotment_ClearLand(ALLOTMENT_LAND_ROCKS);
    Open();
    FlagSet(DENGS_NUMBER);
    Allotment_RedrawFarm();
}

// Every place there is, with a bit of everything, and a full bin
void Ranch_DebugFill(void)
{
    static const u16 sAnimals[] = {SPECIES_WOOLOO, SPECIES_MILTANK, SPECIES_CHANSEY, SPECIES_LILLIPUP, SPECIES_MAREEP, SPECIES_LECHONK,
                                   SPECIES_COMBEE, SPECIES_PONYTA, SPECIES_SKIDDO, SPECIES_TAUROS, SPECIES_MUDBRAY, SPECIES_GROWLITHE};
    struct Pokemon *mon = Alloc(sizeof(*mon));
    u32 i, animal;

    Ranch_DebugOpen();
    RANCH->buildings |= 1 << RANCH_BUILDING_PADDOCK;
    Ranch_DidQuest(RANCH_QUEST_PADDOCK);
    for (i = 0; (animal = GetFreePlace()) != NO_ANIMAL; i++)
    {
        CreateRandomMonWithIVs(mon, sAnimals[i % ARRAY_COUNT(sAnimals)], 15 + i, USE_RANDOM_IVS);
        *Ranch_GetMon(animal) = mon->box;
        RANCH->animals[animal] = (struct RanchAnimal){0};
    }
    RANCH->feed = FEED_LIMIT;
    Free(mon);
    Ranch_HerdChanged();
}

// Up to the sixth lesson, with a hatchery and two pairs, and an egg from each. The herd's sent away first
void Ranch_DebugBreed(void)
{
    static const u16 sParents[] = {SPECIES_WOOLOO, SPECIES_WOOLOO, SPECIES_PONYTA, SPECIES_DITTO};
    struct Pokemon *mon = Alloc(sizeof(*mon));
    u32 i;

    Ranch_DebugOpen();
    Ranch_ClearHerd();
    memset(RANCH->animals, 0, sizeof(RANCH->animals));
    memset(RANCH->pairs, 0, sizeof(RANCH->pairs));
    memset(RANCH->eggs, 0, sizeof(RANCH->eggs));
    RANCH->buildings |= 1 << RANCH_BUILDING_PADDOCK | 1 << RANCH_BUILDING_HATCHERY;
    RANCH->quest = max(RANCH->quest, RANCH_QUEST_BREED);
    RANCH->feed = FEED_LIMIT;
    for (i = 0; i < ARRAY_COUNT(sParents); i++)
    {
        CreateMonWithIVs(mon, sParents[i], 15 + i, GetMonPersonality(sParents[i], i % 2 ? MON_FEMALE : MON_MALE, NATURE_RANDOM, RANDOM_UNOWN_LETTER), OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
        GiveMonInitialMoveset(mon);
        *Ranch_GetMon(i) = mon->box;
    }
    Free(mon);
    for (i = 0; i < RANCH_PAIR_COUNT; i++)
    {
        Ranch_SetPair(i, i * 2, i * 2 + 1);
        Ranch_LayEgg(i);
    }
    Ranch_HerdChanged();
}

// Whoever's wanted is somebody this herd could have
void Ranch_DebugOrder(void)
{
    Ranch_DidQuest(RANCH_QUEST_BREED);
    RANCH->quest = max(RANCH->quest, RANCH_QUEST_BREED);
    Ranch_NewOrder();
}

// Everything the old sailor waits for. He can be battled again
void Ranch_DebugSailor(void)
{
    Ranch_DebugOpen();
    RANCH->quest = RANCH_QUEST_COUNT;
    FlagSet(FLAG_SYS_GAME_CLEAR);
    ClearTrainerFlag(TRAINER_OLD_SAILOR);
}

// Everything that can be built, somebody in each job and something to pay them with
void Ranch_DebugHands(void)
{
    static const u8 sJobs[RANCH_HAND_COUNT][2] = {{RANCH_PERSON_HANA, RANCH_JOB_FIELD}, {RANCH_PERSON_IKHWAN, RANCH_JOB_STOCK}, {RANCH_PERSON_BOON, RANCH_JOB_STALL}};
    u32 i;

    Ranch_DebugOpen();
    RANCH->buildings |= 1 << RANCH_BUILDING_PADDOCK | 1 << RANCH_BUILDING_HATCHERY | 1 << RANCH_BUILDING_BUNKHOUSE | 1 << RANCH_BUILDING_PADDOCK2
                     | 1 << RANCH_BUILDING_MILKING_SHED | 1 << RANCH_BUILDING_BIG_BARN | 1 << RANCH_BUILDING_SHOW_RING;
    RANCH->quest = max(RANCH->quest, RANCH_QUEST_HANDS);
    if (RANCH->account < DEBUG_ACCOUNT)
    {
        RANCH->paidIn += DEBUG_ACCOUNT - RANCH->account;
        RANCH->account = DEBUG_ACCOUNT;
    }
    for (i = 0; i < RANCH_HAND_COUNT; i++)
        RanchHands_Hire(sJobs[i][0]);
    Ranch_HerdChanged();
}

// As if yesterday had been one
void Ranch_DebugMarket(void)
{
    RtcCalcLocalTime();
    RanchHands_EndDay(gLocalTime.days - 1, WEEKDAY_WED);
}

void Ranch_DebugNextDay(void)
{
    Ranch_NewDay(1);
}

// Whatever it asks for is done. VAR_RESULT = which one that was
void Ranch_DebugNextQuest(void)
{
    gSpecialVar_Result = RANCH->quest;
    if (RANCH->quest == 0)
        Ranch_DebugOpen();
    else if (RANCH->quest == RANCH_QUEST_PADDOCK)
        Ranch_BuyPaddock(TRUE);
    else if (RANCH->quest == RANCH_QUEST_CARE)
    {
        u32 animal;

        for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
            RANCH->animals[animal].fed = RANCH->animals[animal].brushed = TRUE;
        CheckPair();
    }
    else if (RANCH->quest < RANCH_QUESTS_READY)
        Ranch_DidQuest(RANCH->quest);
}

// Deng can ring again today, and about the same things
void Ranch_DebugRing(void)
{
    RANCH->rangDay = 0xFFFF; // a new game's first day is day 0
    RANCH->told = 0;
}
