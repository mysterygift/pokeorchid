// The ranch's books, who's been hired to help, and how the town's doing: opened from the shelf in the cottage, with Deng or at the bunkhouse.
// Drawn first in dev_scripts/pinestamp_allotments/mock_phase10.py, in the style of the herd's screens (src/ranch_screens.c) and with their
// pictures. This is only what's on the screen. Every rule is in src/ranch_hands.c and src/ranch_town.c. Hiring somebody, signing a contract
// or paying for a project is left to the script, which asks first.
//
// Layers: BG3 grid, BG2 the header band and the tray, BG0 windows for everything that changes. The people are sprites.
#include "global.h"
#include "allotment.h"
#include "bg.h"
#include "clock.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_screen_effect.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "money.h"
#include "overworld.h"
#include "palette.h"
#include "phone_ui.h"
#include "ranch.h"
#include "ranch_hands.h"
#include "ranch_town.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/allotment.h"
#include "constants/ranch.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/vars.h"

static const u32 sBg_Gfx[] = INCGFX_U32("graphics/pinestamp_farm/screens_bg.png", ".4bpp.smol");
static const u32 sPlain_Tilemap[] = INCGFX_U32("graphics/pinestamp_farm/screens_plain.bin", ".smolTM");
static const u16 sBg_Pal[] = INCGFX_U16("graphics/pinestamp_farm/screens_bg.pal", ".gbapal");
static const u8 sGlyphs_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/screens_glyphs.png", ".4bpp");
static const u8 sRanchGlyphs_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/ranch_glyphs.png", ".4bpp");

#define GRID_TILES      20 // SCREENS_GRID_TILES in src/data/allotment_screens_layout.h, which would bring everybody's pictures with it
#define RED_DARK        KIT_SPARE_A

#define RIGHT           236
#define TRAY_Y          112
#define TRAY_X          8
#define ROWS            4
#define ROW_Y           18
#define ROW_STEP        24
#define ROW_H           22
#define STEP_SMALL      1000  // left and right
#define STEP_BIG        10000 // up and down

enum { WIN_TITLE, WIN_BODY, WIN_TRAY };
enum { MODE_BOOKS, MODE_MOVE, MODE_LIST, MODE_HAND, MODE_TOWN, MODE_MESSAGE };
enum { LINE_JOB, LINE_PAY, LINE_TICKS, LINE_LET_GO = LINE_TICKS + RANCH_TICK_COUNT, LINE_COUNT }; // on a hand's page
#define TOWN_ROWS (RANCH_CONTRACT_COUNT + RANCH_PROJECT_COUNT)

struct BooksScreens
{
    u16 bg2Tilemap[32 * 32];
    u16 bg3Tilemap[32 * 32];
    s32 amount;         // to pay in, or take out if it's less than 0
    u8 mode;
    u8 then;            // what a message goes back to
    u8 cursor, top;     // in the list
    u8 hand, line;
    u8 result, who;     // for the script
    bool8 exit;
    u8 gridTimer;
    u8 people[ROWS];    // sprites
};

static EWRAM_DATA struct BooksScreens *sBooks = NULL;

#define RANCH (&gSaveBlock3Ptr->ranch)

static const struct WindowTemplate sWindows[] =
{
    [WIN_TITLE] = { .bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 30, .height = 2, .paletteNum = 0, .baseBlock = 1 },
    [WIN_BODY]  = { .bg = 0, .tilemapLeft = 0, .tilemapTop = 2, .width = 30, .height = 12, .paletteNum = 0, .baseBlock = 61 },
    [WIN_TRAY]  = { .bg = 0, .tilemapLeft = 0, .tilemapTop = 14, .width = 30, .height = 6, .paletteNum = 0, .baseBlock = 421 },
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 28, .screenSize = 0, .paletteMode = 0, .priority = 1, .baseTile = 0 },
    { .bg = 2, .charBaseIndex = 2, .mapBaseIndex = 30, .screenSize = 0, .paletteMode = 0, .priority = 2, .baseTile = 0 },
    { .bg = 3, .charBaseIndex = 2, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 3, .baseTile = 0 },
};

// Ink and its shadow, on a panel and on the selected row
static const u8 sTitle[] = {0, KIT_WHITE, KIT_ACCENT_DARK};
static const u8 sInk[][3] = {{0, KIT_INK, KIT_PANEL_SHADE}, {0, KIT_INK, KIT_SELECT_DARK}};
static const u8 sSoft[][3] = {{0, KIT_INK_SOFT, KIT_PANEL_SHADE}, {0, KIT_INK_SOFT, KIT_SELECT_DARK}};
static const u8 sGreen[][3] = {{0, KIT_ACCENT_DARK, KIT_PANEL_SHADE}, {0, KIT_ACCENT_DARK, KIT_SELECT_DARK}};
static const u8 sRed[][3] = {{0, RED_DARK, KIT_PANEL_SHADE}, {0, RED_DARK, KIT_SELECT_DARK}};

static const u8 *const sHeadings[RANCH_BOOK_COUNT] =
{
    [RANCH_BOOK_GOODS]   = COMPOUND_STRING("Crops and goods"),
    [RANCH_BOOK_PRODUCE] = COMPOUND_STRING("Wool, milk and eggs"),
    [RANCH_BOOK_ORDERS]  = COMPOUND_STRING("Orders"),
    [RANCH_BOOK_WAGES]   = COMPOUND_STRING("Wages"),
    [RANCH_BOOK_UPKEEP]  = COMPOUND_STRING("Running costs"),
    [RANCH_BOOK_LOAN]    = COMPOUND_STRING("Loan"),
};

static const u8 *const sWageNames[RANCH_WAGE_COUNT] =
{
    [RANCH_WAGE_LOW]      = COMPOUND_STRING("Low"),
    [RANCH_WAGE_FAIR]     = COMPOUND_STRING("Fair"),
    [RANCH_WAGE_GENEROUS] = COMPOUND_STRING("Generous"),
};

static const u8 *const sLikes[RANCH_JOB_COUNT] =
{
    [RANCH_JOB_FIELD] = COMPOUND_STRING("Has green fingers"),
    [RANCH_JOB_STOCK] = COMPOUND_STRING("Good with animals"),
    [RANCH_JOB_STALL] = COMPOUND_STRING("Could sell you anything"),
};

static const u8 *const sJobLines[RANCH_JOB_COUNT] =
{
    [RANCH_JOB_NONE]  = COMPOUND_STRING("Standing about, mostly."),
    [RANCH_JOB_FIELD] = COMPOUND_STRING("Picks, waters and sows the same again\nif there's seed. Keeps one in ten."),
    [RANCH_JOB_STOCK] = COMPOUND_STRING("Looks after the herd, every day."),
    [RANCH_JOB_STALL] = COMPOUND_STRING("Sells on market days, for nine tenths\nof what you'd get. Stops at a fair price."),
    [RANCH_JOB_DRIVER] = COMPOUND_STRING("Takes a load to the cargo hall on market\ndays. It pays a quarter more than here."),
};

// A hand's tick boxes, and what the tray says about them
static const struct { const u8 *name, *line; } sTicks[RANCH_JOB_COUNT][RANCH_TICK_COUNT] =
{
    [RANCH_JOB_FIELD] =
    {
        {COMPOUND_STRING("Bed 1")}, {COMPOUND_STRING("Bed 2")}, {COMPOUND_STRING("Bed 3")}, {COMPOUND_STRING("Bed 4")},
    },
    [RANCH_JOB_STOCK] =
    {
        [RANCH_STOCK_FEED]    = {COMPOUND_STRING("Feed"),    COMPOUND_STRING("Out of the bin, when there's some in it.\nDeng still sees to six of them.")},
        [RANCH_STOCK_BRUSH]   = {COMPOUND_STRING("Brush"),   COMPOUND_STRING("They'd like it more from you, but\nthey'd like it every day as well.")},
        [RANCH_STOCK_COLLECT] = {COMPOUND_STRING("Collect"), COMPOUND_STRING("Into the store or your Bag. If there's\nno room, it waits for you.")},
    },
    [RANCH_JOB_STALL] =
    {
        [RANCH_STALL_CROPS]    = {COMPOUND_STRING("Crops"),       COMPOUND_STRING("What you've picked, as it is. Never\nwhat there's too much of that day.")},
        [RANCH_STALL_MADE]     = {COMPOUND_STRING("Made goods"),  COMPOUND_STRING("Whatever you've made at a work table\nor in a kitchen.")},
        [RANCH_STALL_PRODUCE]  = {COMPOUND_STRING("Ranch goods"), COMPOUND_STRING("Wool, milk and eggs. Never the feed!")},
        [RANCH_STALL_KEEP_TEN] = {COMPOUND_STRING("Keep ten"),    COMPOUND_STRING("Ten of everything stay in the store,\nfor cooking and for orders.")},
    },
    [RANCH_JOB_DRIVER] =
    {
        [RANCH_STALL_CROPS]    = {COMPOUND_STRING("Crops"),       COMPOUND_STRING("What you've picked, as it is. Not the\nstraw, though.")},
        [RANCH_STALL_MADE]     = {COMPOUND_STRING("Made goods"),  COMPOUND_STRING("Whatever you've made at a work table\nor in a kitchen.")},
        [RANCH_STALL_PRODUCE]  = {COMPOUND_STRING("Ranch goods"), COMPOUND_STRING("Wool, milk and eggs, packed in straw.")},
        [RANCH_STALL_KEEP_TEN] = {COMPOUND_STRING("Keep ten"),    COMPOUND_STRING("Ten of everything stay in the store,\nfor cooking and for orders.")},
    },
};

static void CB2_SetUp(void);
static void Task_Books(u8 taskId);
static void Redraw(void);

// ---------------------------------------------------------------- opening

static bool32 Open(u32 mode)
{
    DoTimeBasedEvents();
    gSpecialVar_Result = RANCH_SCREEN_CLOSED;
    sBooks = AllocZeroed(sizeof(*sBooks));
    if (sBooks == NULL) // straight back, still in black
    {
        SetMainCallback2(CB2_ReturnToFieldContinueScript);
        return FALSE;
    }
    sBooks->mode = mode;
    gMain.state = 0;
    SetMainCallback2(CB2_SetUp);
    return TRUE;
}

// Scripts fade to black, then call one of these with waitstate. VAR_RESULT = RANCH_SCREEN_* afterwards, and VAR_0x8004 = who it's about
void Ranch_OpenBooksScreen(void)
{
    Open(MODE_BOOKS);
}

static void MoveTo(u32 row)
{
    sBooks->cursor = row;
    if (sBooks->cursor < sBooks->top)
        sBooks->top = sBooks->cursor;
    else if (sBooks->cursor >= sBooks->top + ROWS)
        sBooks->top = sBooks->cursor - ROWS + 1;
}

static u32 GetSelected(void)
{
    return sBooks->cursor + 1; // RANCH_PERSON_*
}

// VAR_0x8004 = whose row or page to start at, or RANCH_PERSON_NONE for the list
void Ranch_OpenHandsScreen(void)
{
    u32 who = gSpecialVar_0x8004;

    if (!Open(MODE_LIST) || who == RANCH_PERSON_NONE || who > RANCH_PERSON_COUNT)
        return;
    MoveTo(who - 1);
    if (RanchHands_Find(who) != RANCH_NONE)
    {
        sBooks->mode = MODE_HAND;
        sBooks->hand = RanchHands_Find(who);
    }
}

// VAR_0x8004 = the row to start at
void Ranch_OpenTownScreen(void)
{
    u32 row = gSpecialVar_0x8004;

    RanchTown_HeardLevel();
    if (Open(MODE_TOWN) && row < TOWN_ROWS)
        sBooks->cursor = row;
}

static void VBlankCB_Books(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Books(void)
{
    if ((++sBooks->gridTimer & 3) == 0)
    {
        ChangeBgX(3, 1 << 8, BG_COORD_SUB);
        ChangeBgY(3, 1 << 8, BG_COORD_SUB);
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void LoadGfx(void)
{
    u32 i, x, y;

    DecompressAndCopyTileDataToVram(2, sBg_Gfx, 0, 0, 0);
    for (y = 0; y < 32; y++)
    {
        for (x = 0; x < 32; x++)
            sBooks->bg3Tilemap[y * 32 + x] = (GRID_TILES + (x & 1) + (y & 1) * 2) | (1 << 12);
    }
    DecompressDataWithHeaderWram(sPlain_Tilemap, sBooks->bg2Tilemap);
    LoadPalette(sBg_Pal, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
    for (i = 0; i < ROWS; i++)
        sBooks->people[i] = MAX_SPRITES;
}

static void CB2_SetUp(void)
{
    u32 i;

    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        for (i = 0; i < 4; i++)
        {
            ChangeBgX(i, 0, BG_COORD_SET);
            ChangeBgY(i, 0, BG_COORD_SET);
        }
        SetBgTilemapBuffer(2, sBooks->bg2Tilemap);
        SetBgTilemapBuffer(3, sBooks->bg3Tilemap);
        InitWindows(sWindows);
        DeactivateAllTextPrinters();
        gMain.state++;
        break;
    case 1:
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetTempTileDataBuffers();
        LoadGfx();
        gMain.state++;
        break;
    case 2:
        if (!FreeTempTileDataBuffersIfPossible())
            gMain.state++;
        break;
    case 3:
        for (i = 0; i < ARRAY_COUNT(sWindows) - 1; i++)
            PutWindowTilemap(i);
        Redraw();
        ScheduleBgCopyTilemapToVram(0);
        ScheduleBgCopyTilemapToVram(2);
        ScheduleBgCopyTilemapToVram(3);
        gMain.state++;
        break;
    case 4:
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(2);
        ShowBg(3);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_Books);
        SetMainCallback2(CB2_Books);
        CreateTask(Task_Books, 0);
        break;
    }
}

// ---------------------------------------------------------------- pieces

static void HidePeople(void)
{
    u32 i;

    for (i = 0; i < ROWS; i++)
    {
        if (sBooks->people[i] != MAX_SPRITES)
            DestroySprite(&gSprites[sBooks->people[i]]);
        sBooks->people[i] = MAX_SPRITES;
    }
}

// x is their middle, and y their feet
static void ShowPerson(u32 row, u32 who, s32 x, s32 y)
{
    struct Sprite *sprite;

    sBooks->people[row] = CreateObjectGraphicsSprite(RanchHands_GetGraphics(who), SpriteCallbackDummy, x, y - 16, 0);
    if (sBooks->people[row] == MAX_SPRITES)
        return;
    sprite = &gSprites[sBooks->people[row]];
    sprite->oam.priority = 0;
    sprite->subspriteMode = SUBSPRITES_IGNORE_PRIORITY;
}

static void Key(u32 x, u32 y, bool32 b)
{
    BlitBitmapRectToWindow(WIN_TRAY, sGlyphs_Gfx, b ? 72 : 64, 0, 128, 64, x, y, 8, 8);
}

static void Print(u32 win, u32 font, s32 x, s32 y, const u8 *colours, const u8 *text)
{
    AddTextPrinterParameterized4(win, font, x, y, 0, 0, colours, TEXT_SKIP_DRAW, text);
}

// In WIN_BODY, and y is the screen's
static void Text(s32 x, s32 y, const u8 *colours, const u8 *text)
{
    Print(WIN_BODY, FONT_NARROW, x, y - 16, colours, text);
}

static void TextRight(s32 x, s32 y, const u8 *colours, const u8 *text)
{
    Text(x - GetStringWidth(FONT_NARROW, text, 0), y, colours, text);
}

static void TextMiddle(s32 x, s32 y, const u8 *colours, const u8 *text)
{
    Text(x - GetStringWidth(FONT_NARROW, text, 0) / 2, y, colours, text);
}

static void Fill(u8 colour, s32 x, s32 y, s32 w, s32 h)
{
    FillWindowPixelRect(WIN_BODY, PIXEL_FILL(colour), x, y - 16, w, h);
}

static void Panel(s32 x, s32 y, s32 w, s32 h, u32 round, bool32 selected)
{
    if (selected)
        PhoneUI_RoundBox(WIN_BODY, x, y - 16, w, h, round, KIT_SELECT, KIT_INK, KIT_SELECT_LIGHT, KIT_SELECT_DARK, TRUE);
    else
        PhoneUI_RoundBox(WIN_BODY, x, y - 16, w, h, round, KIT_PANEL, KIT_INK, KIT_WHITE, KIT_PANEL_SHADE, TRUE);
}

static void Disc(s32 cx, s32 cy, s32 r, u8 colour)
{
    s32 y, half;

    for (y = -r; y <= r; y++)
    {
        for (half = r; half * half + y * y > r * r + r; half--)
            ;
        Fill(colour, cx - half, cy + y, 2 * half + 1, 1);
    }
}

static void Stars(s32 x, s32 y, u32 count)
{
    u32 i;

    for (i = 0; i < RANCH_STARS_MAX; i++)
    {
        if (i < count)
            BlitBitmapRectToWindow(WIN_BODY, sRanchGlyphs_Gfx, 16, 0, 32, 16, x + 9 * i, y - 16, 9, 9);
        else
            Fill(KIT_PANEL_DARK, x + 9 * i + 4, y + 5, 2, 1);
    }
}

static void Arrows(s32 left, s32 right, s32 y)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        Fill(KIT_INK, left + i, y - i, 1, 2 * i + 1);
        Fill(KIT_INK, right - i, y - i, 1, 2 * i + 1);
    }
}

// "-¥1,600"
static u8 *AddYen(u8 *dest, s32 amount)
{
    u8 digits[12];
    u32 i, count;

    if (amount < 0)
        *dest++ = CHAR_HYPHEN;
    *dest++ = CHAR_CURRENCY;
    ConvertIntToDecimalStringN(digits, abs(amount), STR_CONV_MODE_LEFT_ALIGN, 7);
    count = StringLength(digits);
    for (i = 0; i < count; i++)
    {
        if (i != 0 && (count - i) % 3 == 0)
            *dest++ = CHAR_COMMA;
        *dest++ = digits[i];
    }
    *dest = EOS;
    return dest;
}

// The account's always in the corner
// The ranch's account is at the top, or the player's purse on the page where that's what pays
static void DrawHeader(const u8 *title)
{
    u8 account[16];

    AddYen(account, sBooks->mode == MODE_TOWN ? GetMoney(&gSaveBlock1Ptr->money) : RANCH->account);
    FillWindowPixelBuffer(WIN_TITLE, PIXEL_FILL(0));
    BlitBitmapRectToWindow(WIN_TITLE, sRanchGlyphs_Gfx, 0, 0, 32, 16, 4, 2, 14, 12);
    Print(WIN_TITLE, FONT_NORMAL, 23, 0, sTitle, title);
    Print(WIN_TITLE, FONT_NORMAL, RIGHT - GetStringWidth(FONT_NORMAL, account, 0), 0, sTitle, account);
    CopyWindowToVram(WIN_TITLE, COPYWIN_GFX);
}

// `a` and `b` are what the buttons do, or NULL. The text has up to two lines
static void DrawTray(const u8 *title, const u8 *text, const u8 *a, const u8 *b)
{
    s32 x = RIGHT;

    FillWindowPixelBuffer(WIN_TRAY, PIXEL_FILL(0));
    if (b != NULL)
    {
        x -= GetStringWidth(FONT_NARROW, b, 0);
        Print(WIN_TRAY, FONT_NARROW, x, 118 - TRAY_Y, sSoft[0], b);
        x -= 11;
        Key(x, 122 - TRAY_Y, TRUE);
        x -= 7;
    }
    if (a != NULL)
    {
        x -= GetStringWidth(FONT_NARROW, a, 0);
        Print(WIN_TRAY, FONT_NARROW, x, 118 - TRAY_Y, sSoft[0], a);
        Key(x - 11, 122 - TRAY_Y, FALSE);
    }
    if (title != NULL)
        Print(WIN_TRAY, FONT_NARROW, TRAY_X, 118 - TRAY_Y, sGreen[0], title);
    AddTextPrinterParameterized4(WIN_TRAY, GetStringWidth(FONT_NORMAL, text, 0) <= RIGHT - TRAY_X ? FONT_NORMAL : FONT_NARROW, TRAY_X, 130 - TRAY_Y, 0, -2, sInk[0], TEXT_SKIP_DRAW, text);
    CopyWindowToVram(WIN_TRAY, COPYWIN_GFX);
}

// Until the player presses something
static void Say(const u8 *text)
{
    sBooks->then = sBooks->mode;
    sBooks->mode = MODE_MESSAGE;
    DrawTray(NULL, text, COMPOUND_STRING("Next"), NULL);
}

// ---------------------------------------------------------------- the books

static void DrawAmounts(s32 y, s32 now, s32 last, bool32 profit)
{
    u8 text[16];

    AddYen(text, now);
    TextRight(168, y, now < 0 ? sRed[0] : profit ? sGreen[0] : sInk[0], text);
    AddYen(text, last);
    TextRight(228, y, last < 0 ? sRed[0] : profit ? sGreen[0] : sSoft[0], text);
}

static void DrawMoveBox(void)
{
    u8 text[32];
    const u8 *title = COMPOUND_STRING("Pay in or take out");

    if (sBooks->amount > 0)
        title = COMPOUND_STRING("Pay in");
    else if (sBooks->amount < 0)
        title = COMPOUND_STRING("Take out");
    PhoneUI_RoundBox(WIN_BODY, 52, 38 - 16, 136, 54, 4, KIT_SELECT_LIGHT, KIT_INK, KIT_WHITE, KIT_SELECT_DARK, TRUE);
    TextMiddle(120, 40, sInk[1], title);
    AddYen(text, abs(sBooks->amount));
    Print(WIN_BODY, FONT_NORMAL, 120 - GetStringWidth(FONT_NORMAL, text, 0) / 2, 57 - 16, sInk[1], text);
    Arrows(72, 168, 65);
    AddYen(StringCopy(text, COMPOUND_STRING("Purse: ")), GetMoney(&gSaveBlock1Ptr->money));
    TextMiddle(120, 74, sSoft[1], text);
}

static void DrawBooksTray(void)
{
    u8 *end;

    if (sBooks->mode == MODE_MOVE && sBooks->amount == 0)
    {
        DrawTray(COMPOUND_STRING("The account"), COMPOUND_STRING("Left and right for ¥1,000, and up and\ndown for ¥10,000."), NULL, COMPOUND_STRING("Back"));
        return;
    }
    if (sBooks->mode == MODE_MOVE)
    {
        DrawTray(COMPOUND_STRING("The account"), sBooks->amount < 0 ? COMPOUND_STRING("Back into your purse. Mind you leave\nenough for the wages.")
                                                                    : COMPOUND_STRING("It comes out of your purse. You can\ntake it out again whenever you like."),
                 sBooks->amount < 0 ? COMPOUND_STRING("Take out") : COMPOUND_STRING("Pay in"), COMPOUND_STRING("Back"));
        return;
    }
    if (RanchHands_CountAway() != 0)
        StringCopy(gStringVar4, COMPOUND_STRING("Somebody's at home until there's enough\nhere for their wages."));
    else if (RANCH->paidIn != 0)
    {
        end = StringCopy(gStringVar4, RANCH->paidIn > 0 ? COMPOUND_STRING("You've paid in ") : COMPOUND_STRING("You've taken out "));
        end = AddYen(end, abs(RANCH->paidIn));
        StringCopy(end, COMPOUND_STRING(" since\nthe last market."));
    }
    else
        StringCopy(gStringVar4, COMPOUND_STRING("Wages and costs come out of this. What\nyou sell yourself is in your purse."));
    DrawTray(COMPOUND_STRING("The account"), gStringVar4, COMPOUND_STRING("Pay in or take out"), COMPOUND_STRING("Close"));
}

static void DrawBooks(void)
{
    u32 i;

    DrawHeader(COMPOUND_STRING("THE BOOKS"));
    FillWindowPixelBuffer(WIN_BODY, PIXEL_FILL(0));
    Panel(6, 18, 228, 94, 4, FALSE);
    TextRight(168, 18, sSoft[0], COMPOUND_STRING("This market"));
    TextRight(228, 18, sSoft[0], COMPOUND_STRING("The last"));
    for (i = 0; i < RANCH_BOOK_COUNT; i++)
    {
        Text(13, 30 + 11 * i, sInk[0], sHeadings[i]);
        DrawAmounts(30 + 11 * i, RANCH->books[0][i], RANCH->books[1][i], FALSE);
    }
    Fill(KIT_PANEL_DARK, 12, 98, 216, 1);
    Text(13, 97, sInk[0], COMPOUND_STRING("Profit"));
    DrawAmounts(97, RanchBooks_GetProfit(0), RanchBooks_GetProfit(1), TRUE);
    if (sBooks->mode == MODE_MOVE)
        DrawMoveBox();
    DrawBooksTray();
}

// ---------------------------------------------------------------- who's for hire

static void DrawPersonRow(u32 row)
{
    u32 who = sBooks->top + row + 1, hand = RanchHands_Find(who);
    s32 y = ROW_Y + ROW_STEP * row;
    bool32 selected = who == GetSelected();

    Panel(8, y, 218, ROW_H, 4, selected);
    ShowPerson(row, who, 22, y + 21);
    Text(38, y + 3, sInk[selected], RanchHands_GetName(who));
    Stars(82, y + 7, RanchHands_GetStars(who, hand != RANCH_NONE ? RANCH->hands[hand].job : RanchHands_GetFavourite(who)));
    if (hand == RANCH_NONE)
        TextRight(220, y + 3, sSoft[selected], COMPOUND_STRING("For hire"));
    else if (RANCH->hands[hand].away)
        TextRight(220, y + 3, sRed[selected], COMPOUND_STRING("Unpaid"));
    else
        TextRight(220, y + 3, sGreen[selected], RanchHands_GetJobName(RANCH->hands[hand].job));
}

static void DrawList(void)
{
    u32 i, who = GetSelected();
    s32 track = ROW_STEP * ROWS - 2 - 2, height = track * ROWS / RANCH_PERSON_COUNT;

    DrawHeader(COMPOUND_STRING("HIRED HANDS"));
    FillWindowPixelBuffer(WIN_BODY, PIXEL_FILL(0));
    for (i = 0; i < ROWS; i++)
        DrawPersonRow(i);
    PhoneUI_RoundBox(WIN_BODY, 229, ROW_Y - 16, 7, track + 2, 2, KIT_PANEL_DARK, KIT_INK, KIT_PANEL_SHADE, KIT_PANEL_DARK, TRUE);
    PhoneUI_RoundBox(WIN_BODY, 230, ROW_Y + 1 - 16 + (track - height) * sBooks->top / (RANCH_PERSON_COUNT - ROWS), 5, height, 1, KIT_SELECT, KIT_INK, KIT_SELECT_LIGHT, KIT_SELECT_DARK, TRUE);
    DrawTray(sLikes[RanchHands_GetFavourite(who)], RanchHands_GetSaying(who), RanchHands_Find(who) != RANCH_NONE ? COMPOUND_STRING("Look") : COMPOUND_STRING("Hire"), COMPOUND_STRING("Close"));
}

// ---------------------------------------------------------------- one of them

static bool32 HasLine(u32 line)
{
    return line < LINE_TICKS || line == LINE_LET_GO || sTicks[RANCH->hands[sBooks->hand].job][line - LINE_TICKS].name != NULL;
}

static bool32 IsBedToCome(u32 tick)
{
    return RANCH->hands[sBooks->hand].job == RANCH_JOB_FIELD && !Allotment_IsBedClear(tick);
}

static void DrawTick(u32 tick)
{
    static const u8 sMark[][2] = {{7, 8}, {8, 9}, {9, 10}, {10, 8}, {11, 7}, {12, 6}};
    const struct RanchHand *hand = &RANCH->hands[sBooks->hand];
    bool32 selected = sBooks->line == LINE_TICKS + tick;
    s32 x = 72 + 82 * (tick % 2), y = 58 + 18 * (tick / 2);
    u32 i;

    Panel(x, y, 80, 16, 4, selected);
    PhoneUI_RoundBox(WIN_BODY, x + 5, y + 4 - 16, 9, 9, 1, KIT_WHITE, KIT_INK, KIT_WHITE, KIT_PANEL_SHADE, FALSE);
    for (i = 0; i < ARRAY_COUNT(sMark) && (hand->ticks >> tick) & 1; i++)
        Fill(KIT_ACCENT_DARK, x + sMark[i][0], y + sMark[i][1] - 1, 1, 2);
    Text(x + 18, y, IsBedToCome(tick) ? sSoft[selected] : sInk[selected], sTicks[hand->job][tick].name);
}

static void DrawHandTray(void)
{
    const struct RanchHand *hand = &RANCH->hands[sBooks->hand];
    const u8 *title, *text, *change = COMPOUND_STRING("Change");
    u32 tick = sBooks->line - LINE_TICKS;

    switch (sBooks->line)
    {
    case LINE_JOB:
        title = RanchHands_GetJobName(hand->job);
        text = sJobLines[hand->job];
        if (hand->job == RANCH_JOB_DRIVER && !RanchHands_CanDrive())
        {
            title = COMPOUND_STRING("Nobody to pull the cart");
            text = COMPOUND_STRING("It takes a Ponyta or a Mudbray, living\nat the ranch and old enough to work.");
        }
        if (hand->away)
        {
            title = COMPOUND_STRING("Unpaid");
            text = COMPOUND_STRING("At home, until there's enough in the\naccount for a day's wage.");
        }
        break;
    case LINE_PAY:
        title = COMPOUND_STRING("Every market day");
        text = COMPOUND_STRING("The more it is, the faster they get\nbetter at it.");
        break;
    case LINE_LET_GO:
        title = NULL;
        text = COMPOUND_STRING("They'd come back if you asked, and\nthey wouldn't forget anything.");
        change = COMPOUND_STRING("Let go");
        break;
    default:
        title = sTicks[hand->job][tick].name;
        text = sTicks[hand->job][tick].line;
        if (text == NULL)
            text = IsBedToCome(tick) ? COMPOUND_STRING("That one's still overgrown. They'll start\nwhen you've cleared it.") : COMPOUND_STRING("They'll see to this one. The others are\nleft to you.");
        break;
    }
    DrawTray(title, text, change, COMPOUND_STRING("Back"));
}

static void DrawHand(void)
{
    const struct RanchHand *hand = &RANCH->hands[sBooks->hand];
    u32 i, progress = RanchHands_GetProgress(hand->who);
    u8 text[32], *end;

    DrawHeader(RanchHands_GetName(hand->who));
    FillWindowPixelBuffer(WIN_BODY, PIXEL_FILL(0));
    Panel(6, 19, 62, 92, 4, FALSE);
    Disc(37, 48, 22, KIT_INK);
    Disc(37, 48, 21, KIT_WHITE);
    ShowPerson(0, hand->who, 37, 60);
    Stars(15, 75, RanchHands_GetStars(hand->who, hand->job));
    PhoneUI_RoundBox(WIN_BODY, 14, 92 - 16, 46, 8, 2, KIT_PANEL_DARK, KIT_INK, KIT_PANEL_SHADE, KIT_PANEL_DARK, TRUE);
    if (progress * 44 / 100 > 2)
        PhoneUI_RoundBox(WIN_BODY, 14, 92 - 16, progress * 44 / 100 + 2, 8, 2, KIT_ACCENT, KIT_INK, KIT_ACCENT_LIGHT, KIT_ACCENT_DARK, TRUE);
    for (i = LINE_JOB; i <= LINE_PAY; i++)
    {
        s32 y = 19 + 19 * i;
        bool32 selected = sBooks->line == i;

        Panel(72, y, 162, 17, 4, selected);
        Text(79, y, sSoft[selected], i == LINE_JOB ? COMPOUND_STRING("Job") : COMPOUND_STRING("Pay"));
        end = StringCopy(text, i == LINE_JOB ? RanchHands_GetJobName(hand->job) : sWageNames[hand->wage]);
        if (i == LINE_PAY)
            AddYen(StringCopy(end, COMPOUND_STRING(", ")), RanchHands_GetWage(hand->wage));
        TextMiddle(170, y, sInk[selected], text);
        if (selected)
            Arrows(112, 228, y + 8);
    }
    for (i = 0; i < RANCH_TICK_COUNT; i++)
    {
        if (HasLine(LINE_TICKS + i))
            DrawTick(i);
    }
    Panel(72, 94, 162, 17, 4, sBooks->line == LINE_LET_GO);
    StringCopy(StringCopy(StringCopy(text, COMPOUND_STRING("Let ")), RanchHands_GetName(hand->who)), COMPOUND_STRING(" go"));
    TextMiddle(153, 94, sInk[sBooks->line == LINE_LET_GO], text);
    DrawHandTray();
}

// ---------------------------------------------------------------- the town
// Its level, the two contracts and the three projects

static u32 GetProject(u32 row)
{
    return RANCH_PROJECT_FIRST + row - RANCH_CONTRACT_COUNT;
}

// The contract on a row, or what's on offer there. Returns FALSE if there's neither
static bool32 GetContract(u32 row, struct RanchContract *contract)
{
    *contract = RANCH->contracts[row];
    return contract->buyer != 0 || RanchTown_GetOffer(row, contract);
}

// "12 carrots"
static u8 *AddGoods(u8 *dest, const struct RanchContract *contract)
{
    dest = ConvertIntToDecimalStringN(dest, contract->count, STR_CONV_MODE_LEFT_ALIGN, 2);
    *dest++ = CHAR_SPACE;
    return StringCopy(dest, Allotment_GetGoodName(contract->good));
}

static void DrawTownRow(u32 row)
{
    struct RanchContract contract;
    bool32 selected = sBooks->cursor == row;
    s32 y = 42 + 14 * row;
    u8 text[48];

    if (selected)
        PhoneUI_RoundBox(WIN_BODY, 9, y - 16, 222, 14, 3, KIT_SELECT, KIT_INK, KIT_SELECT_LIGHT, KIT_SELECT_DARK, FALSE);
    if (row >= RANCH_CONTRACT_COUNT)
    {
        Text(14, y, sInk[selected], RanchTown_GetProjectName(GetProject(row)));
        if (Ranch_HasBuilding(GetProject(row)))
        {
            TextRight(226, y, sGreen[selected], COMPOUND_STRING("Done"));
            return;
        }
        AddYen(text, RanchTown_GetProjectPrice(GetProject(row)));
        TextRight(226, y, sSoft[selected], text);
        return;
    }
    if (!GetContract(row, &contract))
    {
        Text(14, y, sSoft[selected], COMPOUND_STRING("Nobody's asking"));
        return;
    }
    AddGoods(text, &contract);
    Text(14, y, sInk[selected], text);
    if (RANCH->contracts[row].buyer != 0)
        TextRight(226, y, sGreen[selected], COMPOUND_STRING("Signed"));
    else
        TextRight(226, y, sSoft[selected], COMPOUND_STRING("On offer"));
}

static void DrawTownTray(void)
{
    static const u8 *const sProjectLines[RANCH_PROJECT_COUNT][2] = // before and after
    {
        {COMPOUND_STRING("Lanterns all round the green. The\nmarket could stay open until midnight."), COMPOUND_STRING("The market's open until midnight.")},
        {COMPOUND_STRING("They'd give you some of what they grow,\nevery day you go by."), COMPOUND_STRING("Go by for some of what they've grown.\nThere's more every day.")},
        {COMPOUND_STRING("Somewhere to leave a Pokémon for a\nwhile. My niece would run it."), COMPOUND_STRING("My niece is up by the north road, if you\nwant to leave somebody with her.")},
    };
    struct RanchContract contract;
    u32 row = sBooks->cursor, project = GetProject(row), have;
    u8 title[48], *end;

    if (row >= RANCH_CONTRACT_COUNT)
    {
        bool32 done = Ranch_HasBuilding(project);

        DrawTray(RanchTown_GetProjectName(project), sProjectLines[row - RANCH_CONTRACT_COUNT][done], done ? NULL : COMPOUND_STRING("Pay for it"), COMPOUND_STRING("Close"));
        return;
    }
    if (!GetContract(row, &contract))
    {
        DrawTray(COMPOUND_STRING("Contracts"), COMPOUND_STRING("Grow something, and somebody will want\nit every market."), NULL, COMPOUND_STRING("Close"));
        return;
    }
    end = StringCopy(title, COMPOUND_STRING("For "));
    StringCopy(end, RanchTown_GetContractBuyer(&contract));
    end = AddYen(gStringVar4, RanchTown_GetContractPays(&contract));
    if (RANCH->contracts[row].buyer == 0)
    {
        end = StringCopy(end, COMPOUND_STRING(" each market, for the next "));
        end = ConvertIntToDecimalStringN(end, contract.marketsLeft, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringCopy(end, COMPOUND_STRING(".\nIt comes out of the farm's store."));
        DrawTray(title, gStringVar4, COMPOUND_STRING("Sign"), COMPOUND_STRING("Close"));
        return;
    }
    end = StringCopy(end, COMPOUND_STRING(" each market. Markets left: "));
    end = ConvertIntToDecimalStringN(end, contract.marketsLeft, STR_CONV_MODE_LEFT_ALIGN, 1);
    end = StringCopy(end, COMPOUND_STRING("\nIn the farm's store: "));
    have = gSaveBlock3Ptr->allotment.goods[contract.good];
    ConvertIntToDecimalStringN(end, have, STR_CONV_MODE_LEFT_ALIGN, 2);
    DrawTray(title, gStringVar4, NULL, COMPOUND_STRING("Close"));
}

static void DrawTown(void)
{
    u32 i, level = RanchTown_GetLevel(), progress = RanchTown_GetProgress();

    DrawHeader(COMPOUND_STRING("PINESTAMP"));
    FillWindowPixelBuffer(WIN_BODY, PIXEL_FILL(0));
    Panel(6, 18, 228, 20, 4, FALSE);
    Text(13, 20, sInk[0], RanchTown_GetLevelName(level));
    Stars(104, 24, level);
    PhoneUI_RoundBox(WIN_BODY, 160, 24 - 16, 68, 8, 2, KIT_PANEL_DARK, KIT_INK, KIT_PANEL_SHADE, KIT_PANEL_DARK, TRUE);
    if (progress * 66 / 100 > 2)
        PhoneUI_RoundBox(WIN_BODY, 160, 24 - 16, progress * 66 / 100 + 2, 8, 2, KIT_ACCENT, KIT_INK, KIT_ACCENT_LIGHT, KIT_ACCENT_DARK, TRUE);
    Panel(6, 39, 228, 76, 4, FALSE);
    for (i = 0; i < TOWN_ROWS; i++)
        DrawTownRow(i);
    DrawTownTray();
}

static void Redraw(void)
{
    HidePeople();
    switch (sBooks->mode)
    {
    case MODE_BOOKS:
    case MODE_MOVE:
        DrawBooks();
        break;
    case MODE_LIST:
        DrawList();
        break;
    case MODE_HAND:
        DrawHand();
        break;
    case MODE_TOWN:
        DrawTown();
        break;
    }
    CopyWindowToVram(WIN_BODY, COPYWIN_GFX);
}

// ---------------------------------------------------------------- what the buttons do

static void Leave(u32 result, u32 who)
{
    sBooks->result = result;
    sBooks->who = who;
    sBooks->exit = TRUE;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

static void GoTo(u32 mode)
{
    PlaySE(SE_SELECT);
    sBooks->mode = mode;
    sBooks->amount = 0;
    sBooks->line = 0;
    Redraw();
}

// It stops at nothing on the way past, and at whatever there is in the purse or the account
static void ChangeAmount(s32 by)
{
    s32 was = sBooks->amount, amount = was + by;

    if ((was < 0 && amount > 0) || (was > 0 && amount < 0))
        amount = 0;
    amount = min(amount, (s32)min(GetMoney(&gSaveBlock1Ptr->money), RANCH_ACCOUNT_LIMIT - RANCH->account));
    amount = max(amount, -(s32)min(RANCH->account, MAX_MONEY - GetMoney(&gSaveBlock1Ptr->money)));
    if (amount == was)
        return;
    PlaySE(SE_SELECT);
    sBooks->amount = amount;
    Redraw();
}

static void HandleMove(void)
{
    if (JOY_NEW(B_BUTTON))
        GoTo(MODE_BOOKS);
    else if (JOY_NEW(A_BUTTON))
    {
        if (sBooks->amount == 0 || !RanchBooks_Move(sBooks->amount))
        {
            PlaySE(SE_FAILURE);
            return;
        }
        GoTo(MODE_BOOKS);
        PlaySE(SE_SHOP);
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
        ChangeAmount(STEP_SMALL);
    else if (JOY_REPEAT(DPAD_LEFT))
        ChangeAmount(-STEP_SMALL);
    else if (JOY_REPEAT(DPAD_UP))
        ChangeAmount(STEP_BIG);
    else if (JOY_REPEAT(DPAD_DOWN))
        ChangeAmount(-STEP_BIG);
}

static void HandleBooks(void)
{
    if (JOY_NEW(A_BUTTON))
        GoTo(MODE_MOVE);
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Leave(RANCH_SCREEN_CLOSED, 0);
    }
}

static void ChoosePerson(void)
{
    u32 who = GetSelected();

    if (RanchHands_Find(who) != RANCH_NONE)
    {
        sBooks->hand = RanchHands_Find(who);
        GoTo(MODE_HAND);
    }
    else if (RanchHands_Count() >= RanchHands_GetMost())
    {
        PlaySE(SE_FAILURE);
        Say(Ranch_HasBuilding(RANCH_BUILDING_BUNKHOUSE) ? COMPOUND_STRING("There are three here already, and only\nthree beds.")
                                                        : COMPOUND_STRING("There's nowhere for anybody else to\nsleep. You'd need a bunkhouse."));
    }
    else if (RANCH->account < (s32)RanchHands_GetWage(RANCH_WAGE_LOW))
    {
        PlaySE(SE_FAILURE);
        StringCopy(AddYen(StringCopy(gStringVar4, COMPOUND_STRING("It's ")), RanchHands_GetWage(RANCH_WAGE_LOW)), COMPOUND_STRING(" to begin with, out of the\naccount. Pay some in at the books."));
        Say(gStringVar4);
    }
    else
    {
        PlaySE(SE_SELECT);
        Leave(RANCH_SCREEN_HIRE, who);
    }
}

static void HandleList(void)
{
    u32 cursor = sBooks->cursor;

    if (JOY_NEW(A_BUTTON))
        ChoosePerson();
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Leave(RANCH_SCREEN_CLOSED, 0);
    }
    else if (JOY_REPEAT(DPAD_UP) && cursor != 0)
        cursor--;
    else if (JOY_REPEAT(DPAD_DOWN) && cursor != RANCH_PERSON_COUNT - 1)
        cursor++;
    if (cursor == sBooks->cursor)
        return;
    PlaySE(SE_SELECT);
    MoveTo(cursor);
    Redraw();
}

static void ChangeLine(s32 by)
{
    const struct RanchHand *hand = &RANCH->hands[sBooks->hand];

    if (sBooks->line == LINE_JOB)
        RanchHands_SetJob(sBooks->hand, (hand->job - RANCH_JOB_FIELD + by + RANCH_JOB_COUNT - RANCH_JOB_FIELD) % (RANCH_JOB_COUNT - RANCH_JOB_FIELD) + RANCH_JOB_FIELD);
    else if (sBooks->line == LINE_PAY)
        RanchHands_SetWage(sBooks->hand, (hand->wage + by + RANCH_WAGE_COUNT) % RANCH_WAGE_COUNT);
    else
        RanchHands_SetTick(sBooks->hand, sBooks->line - LINE_TICKS, !((hand->ticks >> (sBooks->line - LINE_TICKS)) & 1));
    PlaySE(SE_SELECT);
    Redraw();
}

static void SelectLine(u32 line)
{
    if (line >= LINE_COUNT || !HasLine(line) || line == sBooks->line)
        return;
    PlaySE(SE_SELECT);
    sBooks->line = line;
    Redraw();
}

// The ticks are two by two
static void HandleHand(void)
{
    u32 line = sBooks->line;
    bool32 tick = line >= LINE_TICKS && line < LINE_LET_GO;

    if (JOY_NEW(B_BUTTON))
    {
        MoveTo(RANCH->hands[sBooks->hand].who - 1);
        GoTo(MODE_LIST);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        if (line == LINE_LET_GO)
        {
            PlaySE(SE_SELECT);
            Leave(RANCH_SCREEN_LET_GO, RANCH->hands[sBooks->hand].who);
        }
        else
            ChangeLine(1);
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        if (line == LINE_LET_GO)
            SelectLine(HasLine(LINE_TICKS + 2) ? LINE_TICKS + 2 : LINE_TICKS);
        else if (tick)
            SelectLine(line < LINE_TICKS + 2 ? LINE_PAY : line - 2);
        else if (line != LINE_JOB)
            SelectLine(line - 1);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (tick)
            SelectLine(line < LINE_TICKS + 2 && HasLine(line + 2) ? line + 2 : LINE_LET_GO);
        else if (line != LINE_LET_GO)
            SelectLine(HasLine(line + 1) ? line + 1 : LINE_LET_GO);
    }
    else if (tick && (JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        SelectLine(LINE_TICKS + ((line - LINE_TICKS) ^ 1));
    else if (line < LINE_TICKS && JOY_NEW(DPAD_LEFT))
        ChangeLine(-1);
    else if (line < LINE_TICKS && JOY_NEW(DPAD_RIGHT))
        ChangeLine(1);
}

static void ChooseTownRow(void)
{
    struct RanchContract offer;
    u32 row = sBooks->cursor;
    bool32 contract = row < RANCH_CONTRACT_COUNT;

    if (contract ? !RanchTown_GetOffer(row, &offer) : Ranch_HasBuilding(GetProject(row)))
    {
        PlaySE(SE_FAILURE);
        return;
    }
    PlaySE(SE_SELECT);
    if (contract)
        Leave(RANCH_SCREEN_CONTRACT, row);
    else
        Leave(RANCH_SCREEN_PROJECT, GetProject(row));
}

static void HandleTown(void)
{
    u32 cursor = sBooks->cursor;

    if (JOY_NEW(A_BUTTON))
        ChooseTownRow();
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Leave(RANCH_SCREEN_CLOSED, 0);
    }
    else if (JOY_REPEAT(DPAD_UP) && cursor != 0)
        cursor--;
    else if (JOY_REPEAT(DPAD_DOWN) && cursor != TOWN_ROWS - 1)
        cursor++;
    if (cursor == sBooks->cursor)
        return;
    PlaySE(SE_SELECT);
    sBooks->cursor = cursor;
    Redraw();
}

static void FieldCB_BackFromBooks(void)
{
    Ranch_ShowAnimals();
    FieldCB_ContinueScript();
}

static void Close(u8 taskId)
{
    DestroyTask(taskId);
    HidePeople();
    gSpecialVar_Result = sBooks->result;
    if (sBooks->result != RANCH_SCREEN_CLOSED)
        gSpecialVar_0x8004 = sBooks->who;
    FreeAllWindowBuffers();
    FREE_AND_SET_NULL(sBooks);
    Ranch_HerdChanged(); // somebody may have another job, and stand somewhere else
    gFieldCallback = FieldCB_BackFromBooks;
    SetMainCallback2(CB2_ReturnToField);
}

static void Task_Books(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    if (sBooks->exit)
    {
        Close(taskId);
        return;
    }
    switch (sBooks->mode)
    {
    case MODE_BOOKS:
        HandleBooks();
        break;
    case MODE_MOVE:
        HandleMove();
        break;
    case MODE_LIST:
        HandleList();
        break;
    case MODE_HAND:
        HandleHand();
        break;
    case MODE_TOWN:
        HandleTown();
        break;
    case MODE_MESSAGE:
        if (!JOY_NEW(A_BUTTON | B_BUTTON))
            break;
        PlaySE(SE_SELECT);
        sBooks->mode = sBooks->then;
        Redraw();
        break;
    }
}
