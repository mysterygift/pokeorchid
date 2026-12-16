// Carmine, who comes to Pinestamp to look at the rice and stays to sell mochi (docs/orchid/kitakami_mochi.md). So far that's part 1:
// part 2, with Pecharunt, has its fields in the save already.
// State is gSaveBlock3Ptr->kitakami. The numbers are in src/data/kitakami.h, the words in data/maps/PinestampTown/scripts.pory and
// PinestampTerraces', and the sprite and the stall in dev_scripts/kitakami.
#include "global.h"
#include "allotment.h"
#include "event_data.h"
#include "item.h"
#include "kitakami.h"
#include "malloc.h"
#include "rtc.h"
#include "script_menu.h"
#include "string_util.h"
#include "strings.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/script_menu.h"
#include "constants/siirtc.h"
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

// From Allotment_NewDay. A market lasts a day, so whatever she hasn't made by the end of one isn't owed at the next
void Kitakami_NewDay(void)
{
    CARMINE->mochiMade = 0;
    CARMINE->taleToday = FALSE;
    CARMINE->metToday = FALSE;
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

// ---------------------------------------------------------------- scripts

// ON_TRANSITION. She's on the terraces whenever she isn't at her stall. VAR_TEMP_1 = 1 if the player hasn't met her
void Kitakami_PlaceOnTerraces(void)
{
    if (CARMINE->story == KITAKAMI_STORY_NONE || Kitakami_IsStallOpen())
        FlagSet(FLAG_TEMP_PINESTAMP_HIDE_CARMINE);
    else
        FlagClear(FLAG_TEMP_PINESTAMP_HIDE_CARMINE);
    VarSet(VAR_TEMP_1, CARMINE->story == KITAKAMI_STORY_RICE_CUT);
}

// The same for the town
void Kitakami_PlaceInTown(void)
{
    if (Kitakami_IsStallOpen())
        FlagClear(FLAG_TEMP_PINESTAMP_HIDE_CARMINE);
    else
        FlagSet(FLAG_TEMP_PINESTAMP_HIDE_CARMINE);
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

// Rice cut, met some days ago, then forgotten. Leave and come back afterwards. VAR_RESULT = KITAKAMI_STORY_*
void Kitakami_DebugNextStep(void)
{
    u32 story = CARMINE->story + 1;

    if (story > KITAKAMI_STORY_MET) // the last one that's in the game
        memset(CARMINE, 0, sizeof(*CARMINE));
    else
        CARMINE->story = story;
    gSpecialVar_Result = CARMINE->story;
}

// As if it were the next market. The stall still needs one to be on
void Kitakami_DebugNextBatch(void)
{
    Kitakami_NewDay();
}
