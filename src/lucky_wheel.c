#include "global.h"
#include "casino_games.h"
#include "casino_rules.h"
#include "bg.h"
#include "coins.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "main.h"
#include "palette.h"
#include "random.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/coins.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "data/casino_games.h"

// The lucky wheel. The wedge is settled first (LuckyWheel_Spin) and the wheel eased round to it. The wheel is background 2,
// turned by the hardware behind a rim, bulbs and pointer that stay put

#define WEDGE_ANGLE  (0x10000 / WHEEL_WEDGES)
#define SPIN_TURNS   5
#define SPIN_TIME    300 // frames, half as many once A is pressed
#define WHEEL_X      88
#define WHEEL_Y      80
#define WHEEL_COLORS 88
#define WHEEL_COLOR  80 // the first
#define NO_WEDGE     WHEEL_WEDGES

struct Wheel
{
    u32 angle; // clockwise, 0x10000 all the way round
    u32 from, to;
    u32 time; // 0x100 a frame, or more in a hurry
    u16 speed;
    u8 wedge; // it'll stop on
    u8 lastWedge; // that was at the pointer
    u8 kick; // of the pointer, as a wedge goes past
    u8 bulbTimer;
    bool8 bulbs;
    bool8 spinning;
    struct Sprite *pointer;
};

#define sWheel ((struct Wheel *)gCasino->work)

static const u32 sRoom_Gfx[] = INCGFX_U32("graphics/casino/wheel.png", ".4bpp.smol");
static const u16 sRoom_Map[] = INCBIN_U16("graphics/casino/wheel.bin");
static const u16 sRoom_Pal[] = INCGFX_U16("graphics/casino/wheel.pal", ".gbapal");
static const u32 sDisc_Gfx[] = INCGFX_U32("graphics/casino/wheel_disc.png", ".8bpp.smol");
static const u8 ALIGNED(4) sDisc_Map[] = INCBIN_U8("graphics/casino/wheel_disc.bin");
static const u16 sDisc_Pal[] = INCGFX_U16("graphics/casino/wheel_disc.pal", ".gbapal");

static const u8 sSparkles[][2] = {{8, 20}, {160, 26}, {10, 124}, {158, 126}, {6, 70}, {164, 76}};
static const u8 sPrizes[] = {6, 3, 2, 1, 0}; // down the list of odds

static void State_Bet(void);
static void State_Spin(void);
static void State_Stop(void);
static void State_Again(void);

static void Turn(void)
{
    s32 sin = Casino_Sin(sWheel->angle), cos = Casino_Sin(sWheel->angle + 0x4000);
    s32 x = 64 * 0x100 - (cos * WHEEL_X + sin * WHEEL_Y), y = 64 * 0x100 - (cos * WHEEL_Y - sin * WHEEL_X);

    SetGpuReg(REG_OFFSET_BG2PA, cos);
    SetGpuReg(REG_OFFSET_BG2PB, sin);
    SetGpuReg(REG_OFFSET_BG2PC, -sin);
    SetGpuReg(REG_OFFSET_BG2PD, cos);
    SetGpuReg(REG_OFFSET_BG2X_L, x);
    SetGpuReg(REG_OFFSET_BG2X_H, x >> 16);
    SetGpuReg(REG_OFFSET_BG2Y_L, y);
    SetGpuReg(REG_OFFSET_BG2Y_H, y >> 16);
}

// The wedge it landed on stays lit, and the rest go dark
static void LightWedge(u32 wedge)
{
    u16 colors[WHEEL_COLORS];
    u32 i;

    for (i = 0; i < WHEEL_COLORS; i++)
    {
        u32 index = i + WHEEL_COLOR, color = sDisc_Pal[i];
        bool32 isLit = wedge == NO_WEDGE || index >= sWedgeColors[WHEEL_WEDGES] || (index >= sWedgeColors[wedge] && index < sWedgeColors[wedge + 1]);
        colors[i] = isLit ? color : RGB2(GET_R(color) * 5 / 8, GET_G(color) * 5 / 8, GET_B(color) * 5 / 8);
    }
    LoadPalette(colors, WHEEL_COLOR, sizeof(colors));
}

static void SwapBulbs(void)
{
    u32 i;

    sWheel->bulbs ^= TRUE;
    for (i = 0; i < ARRAY_COUNT(sBulbPalettes); i++)
    {
        u32 at = sBulbPalettes[i] * 16;
        LoadPalette(&sRoom_Pal[at + (sWheel->bulbs ? BULB_COLOR_B : BULB_COLOR_A)], at + BULB_COLOR_A, sizeof(u16));
        LoadPalette(&sRoom_Pal[at + (sWheel->bulbs ? BULB_COLOR_A : BULB_COLOR_B)], at + BULB_COLOR_B, sizeof(u16));
    }
}

static u32 WedgeAtPointer(void)
{
    return (0x10000 - (sWheel->angle & 0xFFFF) + WEDGE_ANGLE / 2) % 0x10000 / WEDGE_ANGLE % WHEEL_WEDGES;
}

static void UpdateWheel(void)
{
    s32 lean;

    if (WedgeAtPointer() != sWheel->lastWedge)
    {
        sWheel->lastWedge = WedgeAtPointer();
        if (sWheel->spinning && sWheel->kick < 5)
        {
            PlaySE(SE_CLICK);
            sWheel->kick = 8;
        }
    }
    if (sWheel->kick != 0)
        sWheel->kick--;
    // pushed over by the wedge going past, and springs back. It hangs from its top
    lean = sWheel->kick * 0x2C0;
    if (sWheel->pointer != NULL)
    {
        Casino_Turn(sWheel->pointer, lean, 0x100, 0x100);
        Casino_PlaceSprite(sWheel->pointer, SHEET_POINTER, 80 - 5 * Casino_Sin(lean) / 0x100, 11);
    }
    if (!gPaletteFade.active && ++sWheel->bulbTimer >= (sWheel->spinning ? 8 : 24))
    {
        sWheel->bulbTimer = 0;
        SwapBulbs();
    }
    Turn();
}

// ---- The panel

static void DrawOdds(s32 prize)
{
    static const u8 sColors[] = {UI_GOLD, UI_RED, UI_BLUE, UI_PALE};
    u32 i, j, count;

    Casino_Rect(179, 34, 237, 111, 0);
    Casino_TextMiddle(208, 36, COMPOUND_STRING("OUT OF 20"), UI_AMBER, UI_BLACK);
    for (i = 0; i < ARRAY_COUNT(sPrizes); i++)
    {
        s32 y = 48 + i * 13;

        for (j = 0, count = 0; j < WHEEL_WEDGES; j++)
            count += gLuckyWheelWedges[j] == sPrizes[i];
        if (sPrizes[i] == prize)
            Casino_Box(179, y - 3, 236, y + 9, UI_RUST, UI_BLACK, 2);
        if (sPrizes[i] != 0)
        {
            u8 text[4];
            StringCopy(text, COMPOUND_STRING("×"));
            ConvertIntToDecimalStringN(text + 1, sPrizes[i], STR_CONV_MODE_LEFT_ALIGN, 1);
            Casino_Text(184, y, text, sColors[i], UI_BLACK);
        }
        else
        {
            Casino_Picture(184, y - 2, sVoltorbIcon[0], 10, 10);
        }
        Casino_Number(232, y, count, UI_WHITE, UI_BLACK);
    }
    Casino_Rect(180, 113, 235, 113, UI_BLACK);
}

static void DrawBet(bool32 choosing)
{
    Casino_Rect(179, 115, 237, 133, 0);
    Casino_Text(181, 120, COMPOUND_STRING("BET"), UI_AMBER, UI_BLACK);
    if (choosing)
    {
        Casino_Text(205, 120, COMPOUND_STRING("{LEFT_ARROW}"), UI_WHITE, UI_BLACK);
        Casino_Text(232, 120, COMPOUND_STRING("{RIGHT_ARROW}"), UI_WHITE, UI_BLACK);
        Casino_Number(228, 120, gCasino->bet, UI_WHITE, UI_BLACK);
    }
    else
    {
        Casino_Number(235, 120, gCasino->bet, UI_WHITE, UI_BLACK);
    }
}

// ---- The game

static void State_Bet(void)
{
    if (gCasino->timer == 0)
    {
        if (Casino_MaxBet(GetCoins()) == 0)
        {
            Casino_Go(Casino_State_NoCoins);
            return;
        }
        gCasino->bet = min(gCasino->bet, Casino_MaxBet(GetCoins()));
        gCasino->right = 0;
        Casino_StopSparkling();
        LightWedge(NO_WEDGE);
        DrawOdds(-1);
        DrawBet(TRUE);
        Casino_Bar(NULL, NULL, COMPOUND_STRING("A"), COMPOUND_STRING("SPIN"), COMPOUND_STRING("B"), COMPOUND_STRING("QUIT"));
    }
    else if (JOY_NEW(A_BUTTON))
    {
        Casino_HurryCounters();
        Casino_TakeCoins(gCasino->bet);
        DrawBet(FALSE);
        Casino_Bar(NULL, NULL, NULL, NULL, COMPOUND_STRING("A"), COMPOUND_STRING("FASTER"));
        Casino_Go(State_Spin);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Casino_Quit();
    }
    else if (Casino_ChooseBet())
    {
        DrawBet(TRUE);
    }
}

static void State_Spin(void)
{
    u32 left;

    if (gCasino->timer == 0)
    {
        sWheel->wedge = LuckyWheel_Spin();
        sWheel->angle &= 0xFFFF;
        sWheel->from = sWheel->angle;
        // somewhere on the wedge, but never so near its edge that there's any doubt
        sWheel->to = (SPIN_TURNS + 1) * 0x10000 - sWheel->wedge * WEDGE_ANGLE + Random() % (WEDGE_ANGLE * 6 / 10) - WEDGE_ANGLE * 3 / 10;
        sWheel->time = 0;
        sWheel->speed = 0x100;
        sWheel->spinning = TRUE;
        return;
    }
    if (JOY_NEW(A_BUTTON) && sWheel->speed == 0x100)
    {
        sWheel->speed = 0x200;
        Casino_Bar(NULL, NULL, NULL, NULL, NULL, NULL);
    }
    sWheel->time += sWheel->speed;
    if (sWheel->time >= SPIN_TIME * 0x100)
    {
        sWheel->angle = sWheel->to;
        sWheel->spinning = FALSE;
        Casino_Go(State_Stop);
        return;
    }
    // what's left of the way shrinks with the cube of what's left of the time
    left = 0x1000 - sWheel->time / 0x10 * 0x1000 / (SPIN_TIME * 0x10);
    left = left * left / 0x100 * left / 0x1000; // 0x10000 to begin with
    sWheel->angle = sWheel->to - (sWheel->to - sWheel->from) / 0x100 * left / 0x100;
}

static void State_Stop(void)
{
    u32 times = gLuckyWheelWedges[sWheel->wedge], paid = gCasino->bet * times;

    if (gCasino->timer < 20)
        return;
    LightWedge(sWheel->wedge);
    DrawOdds(times);
    gCasino->right = paid;
    if (paid != 0 && !Casino_PayCoins(paid))
    {
        Casino_Rect(179, 115, 237, 133, 0);
        Casino_TextMiddle(208, 120, COMPOUND_STRING("CASE FULL"), UI_AMBER, UI_BLACK);
    }
    if (times >= 2)
    {
        Casino_Sparkle(sSparkles, ARRAY_COUNT(sSparkles));
        PlayFanfare(times == 6 ? MUS_SLOTS_JACKPOT : MUS_SLOTS_WIN);
    }
    else
    {
        PlaySE(times == 1 ? SE_PIN : SE_FAILURE);
    }
    Casino_Bar(NULL, NULL, COMPOUND_STRING("A"), COMPOUND_STRING("AGAIN"), COMPOUND_STRING("B"), COMPOUND_STRING("QUIT"));
    Casino_Go(State_Again);
}

static void State_Again(void)
{
    if (gCasino->timer < 16)
        return;
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        Casino_HurryCounters();
        Casino_Go(State_Bet);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Casino_HurryCounters();
        Casino_Quit();
    }
}

static void HangWheel(void)
{
    DecompressDataWithHeaderVram(sDisc_Gfx, (void *)BG_CHAR_ADDR(3));
    DmaCopy16(3, sDisc_Map, (void *)BG_SCREEN_ADDR(21), sizeof(sDisc_Map));
    LoadPalette(sDisc_Pal, WHEEL_COLOR, WHEEL_COLORS * sizeof(u16));
    sWheel->pointer = Casino_AddSprite(SHEET_POINTER, CASINO_PAL_POINTER, 0, 80, 11, 10);
    if (sWheel->pointer != NULL)
        Casino_LetTurn(sWheel->pointer);
    Turn();
}

static const struct CasinoGame sLuckyWheel =
{
    .tiles = sRoom_Gfx,
    .map = sRoom_Map,
    .palette = sRoom_Pal,
    .open = HangWheel,
    .state = State_Bet,
    .everyFrame = UpdateWheel,
    .sheets = 1 << SHEET_DIGITS | 1 << SHEET_SPARKLE | 1 << SHEET_POINTER,
    .pals = 1 << CASINO_PAL_DIGITS | 1 << CASINO_PAL_CHIPS | 1 << CASINO_PAL_POINTER,
    .workSize = sizeof(struct Wheel),
    .hasWheel = TRUE,
};

void PlayLuckyWheel(void)
{
    Casino_Open(&sLuckyWheel);
}
