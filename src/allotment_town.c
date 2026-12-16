// Market day at the player's pitch, and the harvest festival: what there is to see of them in Pinestamp Town. The rules are in
// src/allotment.c, and the words are in data/maps/PinestampTown/scripts.pory.
#include "global.h"
#include "allotment.h"
#include "allotment_town.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "main.h"
#include "menu.h"
#include "money.h"
#include "overworld.h"
#include "palette.h"
#include "rtc.h"
#include "script.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "constants/allotment.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"
#include "constants/rgb.h"
#include "constants/siirtc.h"
#include "constants/vars.h"

// Where the player stands behind the counter. From in front of it, the camera's already two squares further down than they are, which
// keeps the customers above the text box
#define PITCH_X             14
#define PITCH_Y             15
#define PITCH_FRONT_Y       17

// Customers are drawn from OBJ_EVENT_GFX_VAR_0 to 2
#define CUSTOMER_VAR(slot)  (VAR_OBJ_GFX_ID_0 + (slot))
#define LOOK_STEP           7

// They all use the four palettes everybody else in town does, as there's only room for 16. None of them lives here
static const u16 sCustomers[] =
{
    OBJ_EVENT_GFX_TOURIST_F,  OBJ_EVENT_GFX_BEAUTY,    OBJ_EVENT_GFX_MAN_3,      OBJ_EVENT_GFX_LASS,
    OBJ_EVENT_GFX_FISHERMAN,  OBJ_EVENT_GFX_TOURIST_M, OBJ_EVENT_GFX_PICNICKER,  OBJ_EVENT_GFX_GENTLEMAN,
    OBJ_EVENT_GFX_YOUNGSTER,  OBJ_EVENT_GFX_WOMAN_5,  OBJ_EVENT_GFX_OLD_MAN,   OBJ_EVENT_GFX_RICH_BOY,   OBJ_EVENT_GFX_POKEFAN_M,
    OBJ_EVENT_GFX_HIKER,      OBJ_EVENT_GFX_ARTIST,   OBJ_EVENT_GFX_MAN_4,
};

STATIC_ASSERT(ARRAY_COUNT(sCustomers) % LOOK_STEP != 0, PitchCustomersAreAllDifferent);

static EWRAM_DATA struct AllotmentShopper sShopper = {0}; // being served
static EWRAM_DATA u32 sTakings = 0;
static EWRAM_DATA u16 sSold = 0;
static EWRAM_DATA u8 sServed = 0;
static EWRAM_DATA u8 sWindow = 0;
static EWRAM_DATA bool8 sWindowShown = FALSE;

// ---------------------------------------------------------------- the pitch

// VAR_RESULT = ALLOTMENT_PITCH_*
void Allotment_CheckPitch(void)
{
    u32 good;

    if (!Allotment_HasPitch())
    {
        gSpecialVar_Result = ALLOTMENT_PITCH_NONE;
        return;
    }
    if (Allotment_CountShoppers() == 0)
    {
        gSpecialVar_Result = ALLOTMENT_PITCH_DONE;
        return;
    }
    gSpecialVar_Result = ALLOTMENT_PITCH_EMPTY;
    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        if (gSaveBlock3Ptr->allotment.goods[good] != 0)
            gSpecialVar_Result = ALLOTMENT_PITCH_READY;
    }
}

static struct ObjectEvent *GetPlayerObject(void)
{
    return &gObjectEvents[gPlayerAvatar.objectEventId];
}

// Behind a black screen, with the player in front of the middle of the counter
void Allotment_OpenPitch(void)
{
    struct ObjectEvent *player = GetPlayerObject();

    MoveObjectEventToMapCoords(player, PITCH_X + MAP_OFFSET, PITCH_Y + MAP_OFFSET);
    ObjectEventTurn(player, DIR_SOUTH);
    sTakings = sSold = sServed = 0;
}

// Behind a black screen again
void Allotment_ClosePitch(void)
{
    struct ObjectEvent *player = GetPlayerObject();

    MoveObjectEventToMapCoords(player, PITCH_X + MAP_OFFSET, PITCH_FRONT_Y + MAP_OFFSET);
    ObjectEventTurn(player, DIR_NORTH);
}

static u32 CountGoodsOnPitch(void)
{
    u32 i, count = 0;

    for (i = 0; i < ALLOTMENT_PITCH_GOODS; i++)
    {
        if (Allotment_GetPitch()->goods[i] != ALLOTMENT_GOOD_NONE)
            count += gSaveBlock3Ptr->allotment.goods[Allotment_GetPitch()->goods[i]];
    }
    return count;
}

// Who's coming along: VAR_0x8004 = LOCALID_PINESTAMP_CUSTOMER_*, VAR_0x8005 = how many are in front of them. VAR_RESULT: whether
// there's anybody, and anything for them
void Allotment_CallCustomer(void)
{
    u32 number = gSaveBlock3Ptr->allotment.shoppersServed + gSpecialVar_0x8005;

    gSpecialVar_Result = FALSE;
    if (gSpecialVar_0x8005 >= Allotment_CountShoppers() || CountGoodsOnPitch() == 0)
        return;
    RtcCalcLocalTime();
    VarSet(CUSTOMER_VAR(gSpecialVar_0x8004 - LOCALID_PINESTAMP_CUSTOMER_1), sCustomers[(gLocalTime.days * 3 + number * LOOK_STEP) % ARRAY_COUNT(sCustomers)]);
    gSpecialVar_Result = TRUE;
}

static const u8 *const sCounts[] =
{
    COMPOUND_STRING("none"), COMPOUND_STRING("one"), COMPOUND_STRING("two"), COMPOUND_STRING("three"), COMPOUND_STRING("four"),
    COMPOUND_STRING("five"), COMPOUND_STRING("six"), COMPOUND_STRING("seven"), COMPOUND_STRING("eight"), COMPOUND_STRING("nine"), COMPOUND_STRING("ten"),
};

// The one at the counter. VAR_RESULT = ALLOTMENT_SHOPPER_*, VAR_0x8006 = any number, for how they put it. STR_VAR_1 = the good,
// STR_VAR_2 = how many, STR_VAR_3 = the player's price for one, or what they'd give if they haggle
void Allotment_HearCustomer(void)
{
    gSpecialVar_Result = Allotment_NextShopper(Allotment_GetPitch(), &sShopper);
    if (gSpecialVar_Result == ALLOTMENT_SHOPPER_NONE)
        return;
    gSpecialVar_0x8006 = (gLocalTime.days + gSaveBlock3Ptr->allotment.shoppersServed) % ALLOTMENT_SHOPPER_LINES; // never the same twice running
    StringCopy(gStringVar1, Allotment_GetGoodTitle(sShopper.good));
    if (sShopper.count < ARRAY_COUNT(sCounts))
        StringCopy(gStringVar2, sCounts[sShopper.count]);
    else
        ConvertIntToDecimalStringN(gStringVar2, sShopper.count, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, sShopper.price, STR_CONV_MODE_LEFT_ALIGN, 5);
}

static void DrawLine(u32 y, const u8 *name, const u8 *value)
{
    static const u8 sInk[] = {1, 2, 3};

    AddTextPrinterParameterized3(sWindow, FONT_NORMAL, 4, y, sInk, TEXT_SKIP_DRAW, name);
    AddTextPrinterParameterized3(sWindow, FONT_NORMAL, 12 * 8 - 4 - GetStringWidth(FONT_NORMAL, value, 0), y, sInk, TEXT_SKIP_DRAW, value);
}

static void DrawTakings(void)
{
    u8 text[24];

    FillWindowPixelBuffer(sWindow, PIXEL_FILL(1));
    text[0] = CHAR_CURRENCY;
    ConvertIntToDecimalStringN(text + 1, sTakings, STR_CONV_MODE_LEFT_ALIGN, 6);
    DrawLine(1, COMPOUND_STRING("Takings"), text);
    ConvertIntToDecimalStringN(text, sSold, STR_CONV_MODE_LEFT_ALIGN, 3);
    DrawLine(17, COMPOUND_STRING("Sold"), text);
    CopyWindowToVram(sWindow, COPYWIN_FULL);
}

void Allotment_ShowTakings(void)
{
    struct WindowTemplate template;

    SetWindowTemplateFields(&template, 0, 1, 1, 12, 4, 15, 8);
    sWindow = AddWindow(&template);
    SetStandardWindowBorderStyle(sWindow, FALSE);
    sWindowShown = TRUE;
    DrawTakings();
}

void Allotment_HideTakings(void)
{
    if (!sWindowShown)
        return;
    sWindowShown = FALSE;
    ClearStdWindowAndFrameToTransparent(sWindow, TRUE);
    RemoveWindow(sWindow);
}

// VAR_0x8005 = whether they got it
void Allotment_ServeCustomer(void)
{
    sTakings += Allotment_ServeShopper(&sShopper, gSpecialVar_0x8005);
    if (gSpecialVar_0x8005)
        sSold += sShopper.count;
    sServed++;
    if (sWindowShown)
        DrawTakings();
}

// VAR_RESULT = how many have been served since the pitch opened, STR_VAR_1 = the takings, VAR_0x8005 = whether that's everybody for today
void Allotment_GetTakings(void)
{
    gSpecialVar_Result = sServed;
    gSpecialVar_0x8005 = (Allotment_CountShoppers() == 0);
    ConvertIntToDecimalStringN(gStringVar1, sTakings, STR_CONV_MODE_LEFT_ALIGN, 6);
}

// The player holds START to pack up early
void Allotment_CheckPackUp(void)
{
    gSpecialVar_Result = (JOY_HELD(START_BUTTON) != 0);
}

static void FieldCB_StayBlack(void)
{
    LockPlayerFieldControls();
    CpuFastFill16(RGB_BLACK, gPlttBufferFaded, PLTT_SIZE);
    ScriptContext_Enable();
}

// Back from choosing what to sell. The script moves everybody into place before anything's seen
void CB2_OpenPitch(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    gFieldCallback = FieldCB_StayBlack;
    CB2_ReturnToField();
}

// ---------------------------------------------------------------- the harvest festival

// VAR_RESULT = ALLOTMENT_FESTIVAL_*, VAR_0x8005 = whether the town's had its first, STR_VAR_1 = the day of the week it's on,
// STR_VAR_2 = how many days away
void Allotment_CheckFestival(void)
{
    static const u8 *const sWeekdays[] =
    {
        [WEEKDAY_SUN] = COMPOUND_STRING("Sunday"),
        [WEEKDAY_MON] = COMPOUND_STRING("Monday"),
        [WEEKDAY_TUE] = COMPOUND_STRING("Tuesday"),
        [WEEKDAY_WED] = COMPOUND_STRING("Wednesday"),
        [WEEKDAY_THU] = COMPOUND_STRING("Thursday"),
        [WEEKDAY_FRI] = COMPOUND_STRING("Friday"),
        [WEEKDAY_SAT] = COMPOUND_STRING("Saturday"),
    };
    const struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    u32 days;

    gSpecialVar_Result = Allotment_GetFestival();
    gSpecialVar_0x8005 = farm->festivalHeld;
    if (gSpecialVar_Result < ALLOTMENT_FESTIVAL_PLANNED)
        return;
    RtcCalcLocalTime();
    days = farm->festivalDay - gLocalTime.days;
    StringCopy(gStringVar1, sWeekdays[(GetDayOfWeek() + days) % WEEKDAY_COUNT]);
    ConvertIntToDecimalStringN(gStringVar2, days, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// The stalls the player doesn't own a share of yet. VAR_RESULT = how many
void Allotment_CountStakesToGo(void)
{
    u32 stall;

    gSpecialVar_Result = 0;
    for (stall = 0; stall < ALLOTMENT_STALL_COUNT; stall++)
        gSpecialVar_Result += (gSaveBlock3Ptr->allotment.stakes[stall] < ALLOTMENT_STAKE_CO_OWNER);
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// VAR_0x8005 = whether the shield found room
void Allotment_HoldFestival(void)
{
    gSaveBlock3Ptr->allotment.festivalHeld = TRUE;
    gSaveBlock3Ptr->allotment.shieldOwed = !gSpecialVar_0x8005;
}

void Allotment_IsShieldOwed(void)
{
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.shieldOwed;
}

// VAR_RESULT = ALLOTMENT_SHOW_*, or ALLOTMENT_SHOW_COUNT if the player's entered something today already
void Allotment_GetShow(void)
{
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.shownToday ? ALLOTMENT_SHOW_COUNT : Allotment_GetShowClass();
}

// VAR_0x8005 = the good. VAR_RESULT = ALLOTMENT_ROSETTE_*, STR_VAR_1 = the good, STR_VAR_2 = the prize
void Allotment_JudgeShow(void)
{
    u32 money = GetMoney(&gSaveBlock1Ptr->money);

    StringCopy(gStringVar1, Allotment_GetGoodTitle(gSpecialVar_0x8005));
    gSpecialVar_Result = Allotment_EnterShow(gSpecialVar_0x8005);
    ConvertIntToDecimalStringN(gStringVar2, GetMoney(&gSaveBlock1Ptr->money) - money, STR_CONV_MODE_LEFT_ALIGN, 5);
}

// VAR_0x8005 = how many are in the bowl. VAR_RESULT = whether the net held
void Allotment_Scoop(void)
{
    gSpecialVar_Result = Allotment_ScoopGoldeen(gSpecialVar_0x8005);
}

// VAR_0x8005 = how many the player stopped at. VAR_RESULT = ALLOTMENT_SCOOP_*
void Allotment_StopScooping(void)
{
    gSpecialVar_Result = Allotment_GetScoopPrize(gSpecialVar_0x8005);
}
