// Carmine, who comes to Pinestamp to look at the rice and stays to sell mochi. And what she's really there for (docs/orchid/kitakami_mochi.md).
// State is gSaveBlock3Ptr->kitakami. The numbers are in src/data/kitakami.h, the words in data/maps/PinestampTown/scripts.pory,
// PinestampTerraces' and data/scripts/kitakami.pory, and the sprite and the stall in dev_scripts/kitakami.
// How the three on the run get about is in src/roamer.c.
#include "global.h"
#include "allotment.h"
#include "event_data.h"
#include "field_specials.h"
#include "item.h"
#include "kitakami.h"
#include "malloc.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "ranch.h"
#include "region_map.h"
#include "roamer.h"
#include "rtc.h"
#include "script_menu.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "strings.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/script_menu.h"
#include "constants/siirtc.h"
#include "constants/species.h"
#include "constants/vars.h"
#include "data/kitakami.h"

#define CARMINE (&gSaveBlock3Ptr->kitakami)

STATIC_ASSERT(sizeof(struct Kitakami) == 28 * KITAKAMI_ROAMER_COUNT + 4, KitakamiIsAsPlanned);
STATIC_ASSERT(MOCHI_PER_TERRACE * ALLOTMENT_TERRACE_COUNT < 256, KitakamiBatchFitsTheSave);

// ---------------------------------------------------------------- rules

// From Allotment_CutPaddy. Carmine's there the next time the player comes
void Kitakami_CutRice(void)
{
    if (CARMINE->story == KITAKAMI_STORY_NONE)
        CARMINE->story = KITAKAMI_STORY_RICE_CUT;
}

// Caught ones still have some HP
static bool32 IsKnockedOut(u32 i)
{
    return CARMINE->story == KITAKAMI_STORY_SEEN && !CARMINE->roamers[i].active && CARMINE->roamers[i].hp == 0;
}

// From Allotment_NewDay. A market lasts a day, so whatever she hasn't made by the end of one isn't owed at the next
void Kitakami_NewDay(void)
{
    u32 i;

    for (i = 0; i < KITAKAMI_ROAMER_COUNT; i++)
    {
        if (IsKnockedOut(i))
            SetRoamerActive(KITAKAMI_ROAMER(i));
    }
    CARMINE->mochiMade = 0;
    CARMINE->taleToday = FALSE;
    CARMINE->metToday = FALSE;
    CARMINE->beatenToday = FALSE;
}

static bool32 IsMarketOpen(void)
{
    u32 weekday;

    RtcCalcLocalTime();
    if (gLocalTime.hours < MARKET_OPENS)
        return FALSE;
    if (Allotment_GetFestival() == ALLOTMENT_FESTIVAL_TODAY)
        return TRUE;
    weekday = GetDayOfWeek();
    return (weekday == WEEKDAY_WED || weekday == WEEKDAY_SAT) && gLocalTime.hours < MARKET_SHUTS;
}

// It takes her until the next market to set one up
bool32 Kitakami_IsStallOpen(void)
{
    return CARMINE->story >= KITAKAMI_STORY_MET && !CARMINE->metToday && IsMarketOpen();
}

u32 Kitakami_GetBatch(void)
{
    return gSaveBlock3Ptr->allotment.terraces * MOCHI_PER_TERRACE;
}

// Of today's batch
u32 Kitakami_CountLeft(void)
{
    u32 batch = Kitakami_GetBatch();

    return batch - min(CARMINE->mochiMade, batch);
}

// With the rice there is
u32 Kitakami_CountCanMake(void)
{
    return min(Kitakami_CountLeft(), gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_RICE] / RICE_FOR_MOCHI);
}

u32 Kitakami_GetMochi(u32 i)
{
    return sMochi[i].item;
}

// Takes the rice. The mochi are for the caller to hand over: there's room for them. Nothing's taken if there isn't
bool32 Kitakami_MakeMochi(u32 item, u32 count)
{
    if (count == 0 || count > Kitakami_CountCanMake() || !CheckBagHasSpace(item, count))
        return FALSE;
    Allotment_TakeGoods(ALLOTMENT_GOOD_RICE, count * RICE_FOR_MOCHI);
    CARMINE->mochiMade += count;
    return TRUE;
}

// Once ever, at the first market, which has no tale. The same goes for handing it over
bool32 Kitakami_GiveFreeMochi(u32 item)
{
    if (CARMINE->freeMochi || !CheckBagHasSpace(item, 1))
        return FALSE;
    CARMINE->freeMochi = TRUE;
    CARMINE->taleToday = TRUE;
    return TRUE;
}

// Round and round, one a market. KITAKAMI_TALE_NONE if today's has been told
u32 Kitakami_NextTale(void)
{
    u32 tale = CARMINE->talesTold % KITAKAMI_TALE_COUNT;

    if (CARMINE->taleToday)
        return KITAKAMI_TALE_NONE;
    CARMINE->taleToday = TRUE;
    CARMINE->talesTold = tale + 1;
    return tale;
}

// ---------------------------------------------------------------- the three on the run

enum Species Kitakami_GetRoamerSpecies(u32 i)
{
    return sRoamers[i].species;
}

static bool32 IsBoxMonSpecies(struct BoxPokemon *mon, enum Species species)
{
    return GetBoxMonData(mon, MON_DATA_SPECIES_OR_EGG) == species;
}

// Anywhere a Pokémon can be: the party, the boxes, the day care and the ranch
bool32 Kitakami_HasSpecies(enum Species species)
{
    u32 i, j;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (IsBoxMonSpecies(&gParties[B_TRAINER_PLAYER][i].box, species))
            return TRUE;
    }
    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            if (IsBoxMonSpecies(&gPokemonStoragePtr->boxes[i][j], species))
                return TRUE;
        }
    }
    for (i = 0; i < DAYCARE_MON_COUNT; i++)
    {
        if (IsBoxMonSpecies(&gSaveBlock1Ptr->daycare.mons[i].mon, species))
            return TRUE;
    }
    for (i = 0; i < RANCH_HERD_COUNT; i++)
    {
        if (IsBoxMonSpecies(Ranch_GetMon(i), species))
            return TRUE;
    }
    return FALSE;
}

// They've been seen at the Aquifer. They scatter, and their area pages in the Pokédex show where to. None of them is in Tosa's own
// Pokédex, so it has to have the National one for that
void Kitakami_StartHunt(void)
{
    u32 i;

    CARMINE->story = KITAKAMI_STORY_SEEN;
    for (i = 0; i < KITAKAMI_ROAMER_COUNT; i++)
    {
        AddRoamerAt(KITAKAMI_ROAMER(i), sRoamers[i].species, sRoamers[i].level);
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(sRoamers[i].species), FLAG_SET_SEEN);
    }
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_PECHARUNT), FLAG_SET_SEEN);
    if (!IsNationalPokedexEnabled())
        EnableNationalPokedex();
}

// From CreateRoamerMonInstance
void Kitakami_TeachRoamer(u32 i, struct Pokemon *mon)
{
    u32 slot;

    for (slot = 0; slot < MAX_MON_MOVES; slot++)
        SetMonMoveSlot(mon, sRoamers[i].moves[slot], slot);
}

// One that was caught, and then let go or traded away. A new one would be just as hard to come by, so it's the same one again
static bool32 IsLetGo(u32 i)
{
    return CARMINE->story == KITAKAMI_STORY_SEEN && !CARMINE->roamers[i].active && CARMINE->roamers[i].hp != 0 && !Kitakami_HasSpecies(sRoamers[i].species);
}

// VAR_RESULT = KITAKAMI_HUNT_*, VAR_0x8004 = which of the three, STR_VAR_1 = its name, STR_VAR_2 = where it is, if it's about
void Kitakami_GetHunt(void)
{
    u32 i, first = Random() % KITAKAMI_ROAMER_COUNT;
    u8 mapGroup, mapNum;

    gSpecialVar_Result = KITAKAMI_HUNT_OVER;
    for (i = 0; i < KITAKAMI_ROAMER_COUNT; i++)
    {
        u32 which = (first + i) % KITAKAMI_ROAMER_COUNT;

        if (IsLetGo(which))
        {
            SetRoamerActive(KITAKAMI_ROAMER(which));
            gSpecialVar_Result = KITAKAMI_HUNT_LET_GO;
            gSpecialVar_0x8004 = which;
            break;
        }
        if (CARMINE->roamers[which].active && gSpecialVar_Result != KITAKAMI_HUNT_RUMOUR)
        {
            gSpecialVar_Result = KITAKAMI_HUNT_RUMOUR;
            gSpecialVar_0x8004 = which;
        }
        else if (IsKnockedOut(which) && gSpecialVar_Result == KITAKAMI_HUNT_OVER)
        {
            gSpecialVar_Result = KITAKAMI_HUNT_RESTING;
            gSpecialVar_0x8004 = which;
        }
    }
    if (gSpecialVar_Result == KITAKAMI_HUNT_OVER)
        return;
    StringCopy(gStringVar1, GetSpeciesName(sRoamers[gSpecialVar_0x8004].species));
    GetRoamerLocation(KITAKAMI_ROAMER(gSpecialVar_0x8004), &mapGroup, &mapNum);
    GetMapNameGeneric(gStringVar2, Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->regionMapSectionId);
}

// ---------------------------------------------------------------- scripts

// The player's Champion, so she can tell. It isn't the first thing she ever says
static bool32 IsTruthReady(void)
{
    return CARMINE->story == KITAKAMI_STORY_MET && CARMINE->freeMochi && !CARMINE->metToday && FlagGet(FLAG_SYS_GAME_CLEAR);
}

// Which of these it is. VAR_RESULT = KITAKAMI_TALK_*. For the truth and for going up, VAR_0x8004 = how many terraces are in the way
void Kitakami_CheckTalk(void)
{
    gSpecialVar_Result = KITAKAMI_TALK_NONE;
    gSpecialVar_0x8004 = ALLOTMENT_TERRACE_COUNT - min(gSaveBlock3Ptr->allotment.terraces, ALLOTMENT_TERRACE_COUNT);
    if (IsTruthReady())
    {
        gSpecialVar_Result = KITAKAMI_TALK_TRUTH;
    }
    else if (CARMINE->story == KITAKAMI_STORY_TOLD)
    {
        gSpecialVar_Result = KITAKAMI_TALK_GO_UP;
    }
    else if (CARMINE->story == KITAKAMI_STORY_SEEN)
    {
        gSpecialVar_Result = CARMINE->heardHunt ? KITAKAMI_TALK_HUNT : KITAKAMI_TALK_HUNT_BEGUN;
        CARMINE->heardHunt = TRUE;
    }
    else if (CARMINE->story == KITAKAMI_STORY_CAUGHT && !CARMINE->heardThanks)
    {
        gSpecialVar_Result = KITAKAMI_TALK_THANKS;
        CARMINE->heardThanks = TRUE;
    }
}

void Kitakami_Tell(void)
{
    CARMINE->story = KITAKAMI_STORY_TOLD;
    EnableNationalPokedex();
}

static const u8 *const sMissingFormats[] =
{
    COMPOUND_STRING("{STR_VAR_1}"),
    COMPOUND_STRING("{STR_VAR_1} and {STR_VAR_2}"),
    COMPOUND_STRING("{STR_VAR_1}, {STR_VAR_2} and {STR_VAR_3}"),
};

// VAR_RESULT = KITAKAMI_AQUIFER_*. If some are missing, STR_VAR_1 = who. Only the party counts, but it doesn't matter how they are
void Kitakami_CheckAquifer(void)
{
    u8 *const names[KITAKAMI_ROAMER_COUNT] = {gStringVar1, gStringVar2, gStringVar3};
    u32 i, missing = 0;

    if (CARMINE->story == KITAKAMI_STORY_CAUGHT)
    {
        gSpecialVar_Result = KITAKAMI_AQUIFER_OVER;
        return;
    }
    if (CARMINE->story != KITAKAMI_STORY_SEEN)
    {
        gSpecialVar_Result = KITAKAMI_AQUIFER_NOTHING;
        return;
    }
    if (CARMINE->beatenToday)
    {
        gSpecialVar_Result = KITAKAMI_AQUIFER_TOMORROW;
        return;
    }
    for (i = 0; i < KITAKAMI_ROAMER_COUNT; i++)
    {
        if (!CheckPartyHasSpecies(sRoamers[i].species))
            StringCopy(names[missing++], GetSpeciesName(sRoamers[i].species));
    }
    if (missing == 0)
    {
        gSpecialVar_Result = KITAKAMI_AQUIFER_READY;
        return;
    }
    StringExpandPlaceholders(gStringVar4, sMissingFormats[missing - 1]);
    StringCopy(gStringVar1, gStringVar4);
    gSpecialVar_Result = KITAKAMI_AQUIFER_MISSING;
}

// The day's go is over before the battle starts, so that blacking out counts as well. Catching it is all that ends the story
void Kitakami_StartPecharunt(void)
{
    CARMINE->beatenToday = TRUE;
    CreateScriptedWildMon(SPECIES_PECHARUNT, PECHARUNT_LEVEL, ITEM_NONE);
}

void Kitakami_CatchPecharunt(void)
{
    CARMINE->story = KITAKAMI_STORY_CAUGHT;
}

static void PlaceMochi(void)
{
    if (IsTruthReady() && !FlagGet(FLAG_TEMP_PINESTAMP_HIDE_CARMINE))
        FlagClear(FLAG_TEMP_KITAKAMI_HIDE_MOCHI);
    else
        FlagSet(FLAG_TEMP_KITAKAMI_HIDE_MOCHI);
}

// ON_TRANSITION. She's on the terraces whenever she isn't at her stall. VAR_TEMP_1 = 1 if the player hasn't met her, and
// VAR_TEMP_4 = 1 if the four of them are at the Aquifer, at their supper
void Kitakami_PlaceOnTerraces(void)
{
    bool32 supper = CARMINE->story == KITAKAMI_STORY_TOLD && gSaveBlock3Ptr->allotment.terraces >= ALLOTMENT_TERRACE_COUNT;

    if (CARMINE->story == KITAKAMI_STORY_NONE || Kitakami_IsStallOpen())
        FlagSet(FLAG_TEMP_PINESTAMP_HIDE_CARMINE);
    else
        FlagClear(FLAG_TEMP_PINESTAMP_HIDE_CARMINE);
    VarSet(VAR_TEMP_1, CARMINE->story == KITAKAMI_STORY_RICE_CUT);
    PlaceMochi();
    if (supper)
        FlagClear(FLAG_TEMP_KITAKAMI_HIDE_FOUR);
    else
        FlagSet(FLAG_TEMP_KITAKAMI_HIDE_FOUR);
    VarSet(VAR_TEMP_4, supper);
}

// The same for the town
void Kitakami_PlaceInTown(void)
{
    if (Kitakami_IsStallOpen())
        FlagClear(FLAG_TEMP_PINESTAMP_HIDE_CARMINE);
    else
        FlagSet(FLAG_TEMP_PINESTAMP_HIDE_CARMINE);
    PlaceMochi();
}

// VAR_RESULT = KITAKAMI_STORY_*
void Kitakami_GetStory(void)
{
    gSpecialVar_Result = CARMINE->story;
}

void Kitakami_Meet(void)
{
    CARMINE->story = KITAKAMI_STORY_MET;
    CARMINE->metToday = TRUE;
}

// VAR_RESULT = whether that was today
void Kitakami_CheckMetToday(void)
{
    gSpecialVar_Result = CARMINE->metToday;
}

// VAR_RESULT = whether the player's still to have it
void Kitakami_CheckFreeMochi(void)
{
    gSpecialVar_Result = !CARMINE->freeMochi;
}

// VAR_0x8005 = the mochi. VAR_RESULT = whether there's room for it
void Kitakami_TakeFreeMochi(void)
{
    gSpecialVar_Result = Kitakami_GiveFreeMochi(gSpecialVar_0x8005);
}

// VAR_RESULT = which, or KITAKAMI_TALE_NONE
void Kitakami_GetTale(void)
{
    gSpecialVar_Result = Kitakami_NextTale();
}

// VAR_RESULT = KITAKAMI_MOCHI_*, STR_VAR_1 = what's left of the batch, STR_VAR_2 = the rice in the store
void Kitakami_CheckMochi(void)
{
    if (Kitakami_CountLeft() == 0)
        gSpecialVar_Result = KITAKAMI_MOCHI_GONE;
    else if (Kitakami_CountCanMake() == 0)
        gSpecialVar_Result = KITAKAMI_MOCHI_NO_RICE;
    else
        gSpecialVar_Result = KITAKAMI_MOCHI_READY;
    ConvertIntToDecimalStringN(gStringVar1, Kitakami_CountLeft(), STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_RICE], STR_CONV_MODE_LEFT_ALIGN, 2);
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

void Kitakami_PushMochi(void)
{
    u32 i;

    for (i = 0; i < KITAKAMI_MOCHI_COUNT; i++)
        PushMenuItem(sMochi[i].label, sMochi[i].item);
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

static void PushAmount(const u8 *format, u32 count)
{
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, count * RICE_FOR_MOCHI, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders(gStringVar4, format);
    PushMenuItem(gStringVar4, count);
}

void Kitakami_PushAmounts(void)
{
    u32 most = Kitakami_CountCanMake();

    PushAmount(COMPOUND_STRING("One for {STR_VAR_2} rice"), 1);
    if (most > 3)
        PushAmount(COMPOUND_STRING("Three for {STR_VAR_2} rice"), 3);
    if (most > 1)
        PushAmount(COMPOUND_STRING("All {STR_VAR_1} for {STR_VAR_2} rice"), most);
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// VAR_0x8005 = the mochi, VAR_0x8006 = how many. VAR_RESULT = whether there's room for them
void Kitakami_SwapRice(void)
{
    gSpecialVar_Result = Kitakami_MakeMochi(gSpecialVar_0x8005, gSpecialVar_0x8006);
}

// For when she can't make any more. VAR_RESULT = KITAKAMI_TIP_*, STR_VAR_1 = the most rice the store holds
void Kitakami_GetTip(void)
{
    if (Kitakami_CountLeft() != 0)
        gSpecialVar_Result = Kitakami_GetBatch() * RICE_FOR_MOCHI > Allotment_GetStoreLimit() ? KITAKAMI_TIP_BARN : KITAKAMI_TIP_NONE;
    else
        gSpecialVar_Result = gSaveBlock3Ptr->allotment.terraces < ALLOTMENT_TERRACE_COUNT ? KITAKAMI_TIP_TERRACES : KITAKAMI_TIP_NONE;
    ConvertIntToDecimalStringN(gStringVar1, Allotment_GetStoreLimit(), STR_CONV_MODE_LEFT_ALIGN, 2);
}

// ---------------------------------------------------------------- debug

// Rice cut, met some days ago, told, the hunt, all over and then forgotten. Leave and come back afterwards. VAR_RESULT = KITAKAMI_STORY_*
void Kitakami_DebugNextStep(void)
{
    u32 story = CARMINE->story + 1;

    if (story > KITAKAMI_STORY_CAUGHT)
        memset(CARMINE, 0, sizeof(*CARMINE));
    else if (story == KITAKAMI_STORY_SEEN)
        Kitakami_StartHunt();
    else
        CARMINE->story = story;
    gSpecialVar_Result = CARMINE->story;
}

// As if it were the next market. The stall still needs one to be on
void Kitakami_DebugNextBatch(void)
{
    Kitakami_NewDay();
}

// The next of the three comes to this map, and the others go somewhere else. Walk about in the grass before leaving.
// VAR_RESULT = whether there's one to bring, STR_VAR_1 = its name
void Kitakami_DebugBringRoamer(void)
{
    u32 i, which = 0;
    u8 group = gSaveBlock1Ptr->location.mapGroup, num = gSaveBlock1Ptr->location.mapNum;

    if (CARMINE->story != KITAKAMI_STORY_SEEN)
        Kitakami_StartHunt();
    for (i = 0; i < KITAKAMI_ROAMER_COUNT; i++)
    {
        if (IsRoamerAt(KITAKAMI_ROAMER(i), group, num))
            which = i + 1;
    }
    for (i = 0; i < KITAKAMI_ROAMER_COUNT; i++)
        RoamerMoveToOtherLocationSet(KITAKAMI_ROAMER(i));
    gSpecialVar_Result = FALSE;
    for (i = 0; i < KITAKAMI_ROAMER_COUNT && !gSpecialVar_Result; i++)
    {
        u32 roamer = (which + i) % KITAKAMI_ROAMER_COUNT;

        if (!CARMINE->roamers[roamer].active)
            continue;
        SetRoamerLocation(KITAKAMI_ROAMER(roamer), group, num);
        StringCopy(gStringVar1, GetSpeciesName(sRoamers[roamer].species));
        gSpecialVar_Result = TRUE;
    }
}

// Back behind the fall, as if it were tomorrow
void Kitakami_DebugPecharunt(void)
{
    CARMINE->beatenToday = FALSE;
}
