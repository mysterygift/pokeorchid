// The farm's screens: the store, making things (the work table, the hand mill and every kitchen), the player's pitch, and choosing
// something for the Harvest Show. Drawn first in dev_scripts/pinestamp_allotments/mock_phase7.py, and the art comes from export_screens.py.
// This is only what's on the screen. Every rule is in src/allotment.c.
//
// Layers: BG3 grid, BG2 the header band and the tray, BG0 windows for everything that changes. The goods' icons are sprites.
#include "global.h"
#include "allotment.h"
#include "allotment_screens.h"
#include "allotment_town.h"
#include "bg.h"
#include "clock.h"
#include "decompress.h"
#include "event_data.h"
#include "fieldmap.h"
#include "gpu_regs.h"
#include "item.h"
#include "item_menu.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "money.h"
#include "overworld.h"
#include "palette.h"
#include "phone_ui.h"
#include "rtc.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/allotment.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "data/allotment_screens_layout.h"

static const u32 sBg_Gfx[] = INCGFX_U32("graphics/pinestamp_farm/screens_bg.png", ".4bpp.smol");
static const u32 sTray_Tilemap[] = INCGFX_U32("graphics/pinestamp_farm/screens_tray.bin", ".smolTM");
static const u32 sPlain_Tilemap[] = INCGFX_U32("graphics/pinestamp_farm/screens_plain.bin", ".smolTM");
static const u16 sBg_Pal[] = INCGFX_U16("graphics/pinestamp_farm/screens_bg.pal", ".gbapal");
static const u8 sGlyphs_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/screens_glyphs.png", ".4bpp");
static const u8 sBurst_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/screens_burst.png", ".4bpp");

#define TAG_SHEET       0x7C10 // and the next SHEET_COUNT
#define NO_ICON         0xFF

#define GLYPHS_WIDTH    128
#define GLYPHS_HEIGHT   64
#define BURST_SIZE      80

#define ROWS            4
#define ROW_Y           34
#define ROW_H           20
#define LIST_BOTTOM     (ROW_Y + ROWS * ROW_H - 2)
#define TRAY_Y          112     // WIN_TRAY's. The tray itself starts two lines down
#define TRAY_TEXT_X     47
#define TRAY_PLAIN_X    8
#define RIGHT           236
#define TAB_X           22
#define TAB_W           46
#define TAB_STEP        48
#define MIX_SHOWN       8
#define MIX_Y           76

// Colours this palette adds to the kit's
#define RED_DARK        KIT_SPARE_A
#define RED             KIT_SPARE_B

enum { WIN_TITLE, WIN_BODY, WIN_TRAY };
enum { TAB_CROPS, TAB_MADE, TAB_SEEDS, TAB_MAKE, TAB_MIX, TAB_JOBS, TAB_PITCH, TAB_SHOW, TAB_COUNT };
enum { MODE_LIST, MODE_AMOUNT, MODE_MESSAGE, MODE_FOUND };

// A sprite for each place an icon can be. Any screen uses some of them
enum
{
    ICON_TRAY,
    ICON_ROWS,
    ICON_NEEDS = ICON_ROWS + ROWS,
    ICON_MIX = ICON_NEEDS + RECIPE_NEEDS,
    ICON_RESULT = ICON_MIX + ALLOTMENT_MIX_MAX,
    ICON_STRIP,
    ICON_COUNT = ICON_STRIP + MIX_SHOWN,
};

struct Screens
{
    u16 bg2Tilemap[32 * 32];
    u16 bg3Tilemap[32 * 32];
    u8 screen;              // ALLOTMENT_SCREEN_*
    u8 maker;
    u8 tab;
    u8 mode;
    u8 cursor, top, count;
    u8 list[ALLOTMENT_GOOD_COUNT];
    u8 amount, most;        // MODE_AMOUNT
    u8 mix[ALLOTMENT_MIX_MAX];
    u8 mixCount;
    u8 mixResult;           // ICON_* for the recipe the mix turned out to be, or NO_ICON
    u8 gridTimer;
    u8 exit;                // EXIT_*
    u8 sprites[ICON_COUNT];
    u8 icons[ICON_COUNT];   // what each is showing
};

enum { EXIT_NONE, EXIT_DONE, EXIT_BERRIES };

static EWRAM_DATA struct Screens *sScreens = NULL;
static EWRAM_DATA u8 sReopenRecipe = 0; // back from choosing Berries for it
static EWRAM_DATA u8 sReopenMaker = 0;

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
static const u8 sOnGrid[] = {0, KIT_WHITE, KIT_INK_SOFT};
static const u8 sInk[][3] = {{0, KIT_INK, KIT_PANEL_SHADE}, {0, KIT_INK, KIT_SELECT_DARK}};
static const u8 sSoft[][3] = {{0, KIT_INK_SOFT, KIT_PANEL_SHADE}, {0, KIT_INK_SOFT, KIT_SELECT_DARK}};
static const u8 sGreen[][3] = {{0, KIT_ACCENT_DARK, KIT_PANEL_SHADE}, {0, KIT_ACCENT_DARK, KIT_SELECT_DARK}};
static const u8 sRed[][3] = {{0, RED_DARK, KIT_PANEL_SHADE}, {0, RED_DARK, KIT_SELECT_DARK}};

static const u8 *const sTabNames[TAB_COUNT] =
{
    [TAB_CROPS] = COMPOUND_STRING("Crops"),
    [TAB_MADE]  = COMPOUND_STRING("Made"),
    [TAB_SEEDS] = COMPOUND_STRING("Seeds"),
    [TAB_MAKE]  = COMPOUND_STRING("Make"),
    [TAB_MIX]   = COMPOUND_STRING("Mix"),
    [TAB_JOBS]  = COMPOUND_STRING("Jobs"),
};

// What's said about each, and what it's for in the Bag. A line each, up to 189 wide
static const struct { const u8 *line, *inBag; } sAbout[ALLOTMENT_GOOD_COUNT] =
{
    [ALLOTMENT_GOOD_CARROTS]        = {COMPOUND_STRING("Sweet, and still a bit muddy.")},
    [ALLOTMENT_GOOD_PAK_CHOI]       = {COMPOUND_STRING("The quickest thing to grow.")},
    [ALLOTMENT_GOOD_CABBAGES]       = {COMPOUND_STRING("Heavier than they look.")},
    [ALLOTMENT_GOOD_PUMPKINS]       = {COMPOUND_STRING("Slow to grow, and worth it.")},
    [ALLOTMENT_GOOD_STRAWBERRIES]   = {COMPOUND_STRING("Three of them make a jar of jam.")},
    [ALLOTMENT_GOOD_WHEAT]          = {COMPOUND_STRING("For the mill. It leaves straw, too.")},
    [ALLOTMENT_GOOD_SWEETCORN]      = {COMPOUND_STRING("The kueh cart can't get enough.")},
    [ALLOTMENT_GOOD_TOMATOES]       = {COMPOUND_STRING("Ripe, round and red.")},
    [ALLOTMENT_GOOD_EGGANT_BERRIES] = {COMPOUND_STRING("They grow on a small tree."), COMPOUND_STRING("For a Pokémon that's in love.")},
    [ALLOTMENT_GOOD_STRAW]          = {COMPOUND_STRING("Four bundles make a basket.")},
    [ALLOTMENT_GOOD_VEG_BOX]        = {COMPOUND_STRING("A bit of everything, boxed up.")},
    [ALLOTMENT_GOOD_PICKLES]        = {COMPOUND_STRING("Sharp, crunchy and green.")},
    [ALLOTMENT_GOOD_BASKET]         = {COMPOUND_STRING("Woven out of your own straw.")},
    [ALLOTMENT_GOOD_FLOUR]          = {COMPOUND_STRING("For bread, tarts and kueh.")},
    [ALLOTMENT_GOOD_BREAD]          = {COMPOUND_STRING("Best while it's still warm."), COMPOUND_STRING("In the Bag, it restores 80 HP.")},
    [ALLOTMENT_GOOD_PUMPKIN_TART]   = {COMPOUND_STRING("Golden, with a wavy crust.")},
    [ALLOTMENT_GOOD_STRAWBERRY_JAM] = {COMPOUND_STRING("Nearly all strawberry."), COMPOUND_STRING("Give it to a Pokémon from the Bag.")},
    [ALLOTMENT_GOOD_BERRY_JAM]      = {COMPOUND_STRING("Dark, sticky and sharp."), COMPOUND_STRING("Give it to a Pokémon from the Bag.")},
    [ALLOTMENT_GOOD_CORN_KUEH]      = {COMPOUND_STRING("Two layers, steamed and sliced.")},
    [ALLOTMENT_GOOD_SAMBAL]         = {COMPOUND_STRING("Hot enough to make you blink.")},
    [ALLOTMENT_GOOD_RICE]           = {COMPOUND_STRING("Cut by hand, up on the terraces.")},
    [ALLOTMENT_GOOD_RICE_FLOUR]     = {COMPOUND_STRING("Fine as dust. It's for kueh.")},
    [ALLOTMENT_GOOD_RICE_DUMPLINGS] = {COMPOUND_STRING("Wrapped in a leaf, tied in string.")},
    [ALLOTMENT_GOOD_PUMPKIN_KUEH]   = {COMPOUND_STRING("Steamed on a banana leaf.")},
    [ALLOTMENT_GOOD_WOOL]           = {COMPOUND_STRING("Combed, not cut. It grows back.")},
    [ALLOTMENT_GOOD_MILK]           = {COMPOUND_STRING("This morning's, still frothy."), COMPOUND_STRING("In the Bag, it restores 100 HP.")},
    [ALLOTMENT_GOOD_EGGS]           = {COMPOUND_STRING("Two sorts, brown and white.")},
    [ALLOTMENT_GOOD_FEED]           = {COMPOUND_STRING("It goes in the bin at the ranch.")},
    [ALLOTMENT_GOOD_CHEESE]         = {COMPOUND_STRING("The bigger the holes, the better.")},
    [ALLOTMENT_GOOD_CUSHION]        = {COMPOUND_STRING("Very hard to get up from.")},
    [ALLOTMENT_GOOD_NASI_LEMAK]     = {COMPOUND_STRING("Breakfast, at any time of day.")},
};

static const u8 *const sWhere[ALLOTMENT_BUYER_MERCHANT] =
{
    [ALLOTMENT_BUYER_GREENGROCER] = COMPOUND_STRING("the greengrocer's"),
    [ALLOTMENT_BUYER_BAKER]       = COMPOUND_STRING("the bakery"),
    [ALLOTMENT_BUYER_HONEY]       = COMPOUND_STRING("the honey stall"),
    [ALLOTMENT_BUYER_FLORIST]     = COMPOUND_STRING("the florist's"),
    [ALLOTMENT_BUYER_KUEH]        = COMPOUND_STRING("the kueh cart"),
};

static const u8 *const sMakers[] =
{
    [ALLOTMENT_MAKER_TABLE]   = COMPOUND_STRING("Table"),
    [ALLOTMENT_MAKER_MILL]    = COMPOUND_STRING("Hand mill"),
    [ALLOTMENT_MAKER_KITCHEN] = COMPOUND_STRING("Kitchen"),
};

static const struct { const u8 *tag, *title, *line; } sPrices[ALLOTMENT_PRICE_COUNT] =
{
    [ALLOTMENT_PRICE_LOW]  = {COMPOUND_STRING("Low"),  COMPOUND_STRING("Low price"),  COMPOUND_STRING("The best of the stalls' prices.")},
    [ALLOTMENT_PRICE_FAIR] = {COMPOUND_STRING("Fair"), COMPOUND_STRING("Fair price"), COMPOUND_STRING("More than any stall would pay.")},
    [ALLOTMENT_PRICE_HIGH] = {COMPOUND_STRING("High"), COMPOUND_STRING("High price"), COMPOUND_STRING("It'll put some people off.")},
};

static const u8 *const sShowClasses[ALLOTMENT_SHOW_COUNT] =
{
    [ALLOTMENT_SHOW_GROWN]  = COMPOUND_STRING("Home-grown"),
    [ALLOTMENT_SHOW_COOKED] = COMPOUND_STRING("Home-made"),
    [ALLOTMENT_SHOW_JARS]   = COMPOUND_STRING("Jams and pickles"),
};

static void CB2_SetUp(void);
static void Task_Screens(u8 taskId);
static void Redraw(void);
static void SetList(void);
static void Say(u32 icon, const u8 *title, const u8 *line1, const u8 *line2);
static u32 GetRecipeIcon(u32 recipe);
static u32 GetSelected(void);

// ---------------------------------------------------------------- opening

static void Open(u32 screen)
{
    sScreens = AllocZeroed(sizeof(*sScreens));
    sScreens->screen = screen;
    gMain.state = 0;
    SetMainCallback2(CB2_SetUp);
}

static u32 GetFirstTab(void)
{
    switch (sScreens->screen)
    {
    case ALLOTMENT_SCREEN_STORE: return TAB_CROPS;
    case ALLOTMENT_SCREEN_MAKE:  return TAB_MAKE;
    case ALLOTMENT_SCREEN_PITCH: return TAB_PITCH;
    default:                     return TAB_SHOW;
    }
}

static bool32 IsReady(u32 slot)
{
    return gSaveBlock3Ptr->allotment.jobs[slot].recipe != ALLOTMENT_RECIPE_NONE && gSaveBlock3Ptr->allotment.jobs[slot].minutesLeft == 0;
}

static void StartAmount(u32 most)
{
    sScreens->mode = MODE_AMOUNT;
    sScreens->most = most;
    sScreens->amount = 1;
}

static void MoveTo(u32 row)
{
    sScreens->cursor = row;
    if (sScreens->cursor < sScreens->top)
        sScreens->top = sScreens->cursor;
    else if (sScreens->cursor >= sScreens->top + ROWS)
        sScreens->top = sScreens->cursor - ROWS + 1;
}

// Only what's still in the store
static void TidyPitch(void)
{
    u32 i;

    for (i = 0; i < ALLOTMENT_PITCH_GOODS; i++)
    {
        if (gSaveBlock3Ptr->allotment.goods[Allotment_GetPitch()->goods[i]] == 0)
            Allotment_GetPitch()->goods[i] = ALLOTMENT_GOOD_NONE;
    }
}

// Where it starts: on something that's finished, or back on the recipe that Berries have just been chosen for
static void SetUpFirstTab(void)
{
    u32 i;

    sScreens->tab = GetFirstTab();
    sScreens->mixResult = NO_ICON;
    if (sScreens->screen == ALLOTMENT_SCREEN_PITCH)
        TidyPitch();
    if (sScreens->screen == ALLOTMENT_SCREEN_MAKE)
    {
        sScreens->maker = gSpecialVar_0x8006;
        if (sReopenRecipe != ALLOTMENT_RECIPE_NONE)
        {
            sScreens->maker = sReopenMaker;
            SetList();
            for (i = 0; i < sScreens->count; i++)
            {
                if (sScreens->list[i] == sReopenRecipe)
                    MoveTo(i);
            }
            Allotment_SetBerry(gSpecialVar_ItemId);
            i = (gSpecialVar_ItemId != ITEM_NONE) ? Allotment_CountCanMake(sReopenRecipe) : 0;
            sReopenRecipe = ALLOTMENT_RECIPE_NONE;
            if (i != 0)
                StartAmount(i);
            else
            {
                if (gSpecialVar_ItemId != ITEM_NONE)
                    sScreens->mode = MODE_MESSAGE; // CB2_SetUp says so
                Allotment_SetBerry(ITEM_NONE);
            }
            return;
        }
        Allotment_SetBerry(ITEM_NONE);
        for (i = 0; i < ALLOTMENT_JOB_COUNT; i++)
        {
            if (IsReady(i))
            {
                sScreens->tab = TAB_JOBS;
                SetList();
                MoveTo(i);
                return;
            }
        }
    }
    SetList();
}

// Scripts fade to black, then call this with waitstate. VAR_0x8004 = ALLOTMENT_SCREEN_*, VAR_0x8006 = ALLOTMENT_MAKER_*.
// VAR_RESULT: whether to open the pitch, or what's been entered in the show
void Allotment_OpenScreen(void)
{
    DoTimeBasedEvents();
    gSpecialVar_Result = 0;
    sReopenRecipe = ALLOTMENT_RECIPE_NONE;
    Open(gSpecialVar_0x8004);
}

static void CB2_BackFromBerries(void)
{
    Open(ALLOTMENT_SCREEN_MAKE);
}

static void VBlankCB_Screens(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Screens(void)
{
    if ((++sScreens->gridTimer & 3) == 0)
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
            sScreens->bg3Tilemap[y * 32 + x] = (SCREENS_GRID_TILES + (x & 1) + (y & 1) * 2) | (1 << 12);
    }
    LoadPalette(sBg_Pal, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
    for (i = 0; i < SHEET_COUNT; i++)
    {
        struct SpriteSheet sheet = {sSheets[i].gfx, sSheets[i].size, TAG_SHEET + i};
        struct SpritePalette palette = {sSheets[i].pal, TAG_SHEET + i};

        LoadSpriteSheet(&sheet);
        LoadSpritePalette(&palette);
    }
    for (i = 0; i < ICON_COUNT; i++)
    {
        sScreens->sprites[i] = MAX_SPRITES;
        sScreens->icons[i] = NO_ICON;
    }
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
        SetBgTilemapBuffer(2, sScreens->bg2Tilemap);
        SetBgTilemapBuffer(3, sScreens->bg3Tilemap);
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
        SetUpFirstTab();
        Redraw();
        if (sScreens->mode == MODE_MESSAGE)
            Say(GetRecipeIcon(GetSelected()), Allotment_GetRecipeTitle(GetSelected()), COMPOUND_STRING("It takes five of one kind."), COMPOUND_STRING("There aren't enough of those."));
        ScheduleBgCopyTilemapToVram(0);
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
        SetVBlankCallback(VBlankCB_Screens);
        SetMainCallback2(CB2_Screens);
        CreateTask(Task_Screens, 0);
        break;
    }
}

// ---------------------------------------------------------------- pieces

static const struct OamData sOam_Icon = { .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 0 };

// `icon` is an ALLOTMENT_GOOD_*, ICON_KAYA_TOAST or NO_ICON. x and y are its middle
static void SetIcon(u32 place, u32 icon, s32 x, s32 y)
{
    struct Sprite *sprite;

    if (sScreens->icons[place] != icon)
    {
        if (sScreens->sprites[place] != MAX_SPRITES)
            DestroySprite(&gSprites[sScreens->sprites[place]]);
        sScreens->sprites[place] = MAX_SPRITES;
        sScreens->icons[place] = icon;
        if (icon != NO_ICON)
        {
            struct SpriteTemplate template =
            {
                .tileTag = TAG_SHEET + sIcons[icon].sheet, .paletteTag = TAG_SHEET + sIcons[icon].sheet, .oam = &sOam_Icon,
                .anims = gDummySpriteAnimTable, .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy,
            };
            sScreens->sprites[place] = CreateSprite(&template, x, y, place);
            if (sScreens->sprites[place] != MAX_SPRITES)
            {
                // No animation, so it's up to us to point it at its picture
                sprite = &gSprites[sScreens->sprites[place]];
                sprite->animBeginning = FALSE;
                sprite->animPaused = TRUE;
                sprite->oam.tileNum = sprite->sheetTileStart + 16 * sIcons[icon].frame;
            }
        }
    }
    if (sScreens->sprites[place] != MAX_SPRITES)
    {
        sprite = &gSprites[sScreens->sprites[place]];
        sprite->x = x;
        sprite->y = y;
    }
}

// For other screens (src/farm_shop.c): one good's picture, with nothing loaded beforehand. It has the tag to itself
u32 Allotment_CreateGoodIcon(u32 good, u16 tag, s16 x, s16 y)
{
    const u32 size = 16 * TILE_SIZE_4BPP, sheetId = sIcons[good].sheet;
    struct SpriteSheet sheet = {sSheets[sheetId].gfx + size * sIcons[good].frame, size, tag};
    struct SpritePalette palette = {sSheets[sheetId].pal, tag};
    struct SpriteTemplate template =
    {
        .tileTag = tag, .paletteTag = tag, .oam = &sOam_Icon,
        .anims = gDummySpriteAnimTable, .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy,
    };

    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
    return CreateSprite(&template, x, y, 0);
}

// What's said about a good, up to 189 wide
const u8 *Allotment_GetGoodLine(u32 good)
{
    return sAbout[good].line;
}

static void HideIcons(u32 from, u32 count)
{
    u32 i;

    for (i = from; i < from + count; i++)
        SetIcon(i, NO_ICON, 0, 0);
}

static u32 GetRecipeIcon(u32 recipe)
{
    u32 good = Allotment_GetRecipe(recipe)->good;

    return good != ALLOTMENT_GOOD_NONE ? good : ICON_KAYA_TOAST;
}

static void Glyph(u32 win, u32 glyph, u32 x, u32 y)
{
    const u8 *g = sGlyphs[glyph];

    BlitBitmapRectToWindow(win, sGlyphs_Gfx, g[0], g[1], GLYPHS_WIDTH, GLYPHS_HEIGHT, x, y, g[2], g[3]);
}

static void Print(u32 win, u32 font, s32 x, s32 y, const u8 *colours, const u8 *text)
{
    AddTextPrinterParameterized4(win, font, x, y, 0, 0, colours, TEXT_SKIP_DRAW, text);
}

static void PrintRight(u32 win, u32 font, s32 x, s32 y, const u8 *colours, const u8 *text)
{
    Print(win, font, x - GetStringWidth(font, text, 0), y, colours, text);
}

// In WIN_BODY, and y is the screen's
static void Text(s32 x, s32 y, const u8 *colours, const u8 *text)
{
    Print(WIN_BODY, FONT_NARROW, x, y - 16, colours, text);
}

static void TextRight(s32 x, s32 y, const u8 *colours, const u8 *text)
{
    PrintRight(WIN_BODY, FONT_NARROW, x, y - 16, colours, text);
}

static void Panel(s32 x, s32 y, s32 w, s32 h, u32 round, bool32 selected)
{
    if (selected)
        PhoneUI_RoundBox(WIN_BODY, x, y - 16, w, h, round, KIT_SELECT, KIT_INK, KIT_SELECT_LIGHT, KIT_SELECT_DARK, TRUE);
    else
        PhoneUI_RoundBox(WIN_BODY, x, y - 16, w, h, round, KIT_PANEL, KIT_INK, KIT_WHITE, KIT_PANEL_SHADE, TRUE);
}

// A small solid triangle, `height` wide at its base
static void Arrow(s32 x, s32 y, s32 step, u32 height, u8 colour)
{
    s32 k;

    for (k = 0; k < (s32)height; k++)
        FillWindowPixelRect(WIN_BODY, PIXEL_FILL(colour), x + step * k, y - 16 - k, 1, 2 * k + 1);
}

static const u8 *Number(const u8 *format, u32 a, u32 b)
{
    ConvertIntToDecimalStringN(gStringVar1, a, STR_CONV_MODE_LEFT_ALIGN, 6);
    ConvertIntToDecimalStringN(gStringVar2, b, STR_CONV_MODE_LEFT_ALIGN, 6);
    StringExpandPlaceholders(gStringVar4, format);
    return gStringVar4;
}

static void DrawScroll(u32 x)
{
    s32 track = LIST_BOTTOM - ROW_Y - 2, height;

    if (sScreens->count <= ROWS)
        return;
    height = max(track * ROWS / sScreens->count, 6);
    PhoneUI_RoundBox(WIN_BODY, x, ROW_Y - 16, 7, LIST_BOTTOM - ROW_Y, 2, KIT_PANEL_DARK, KIT_INK, KIT_PANEL_SHADE, KIT_PANEL_DARK, TRUE);
    PhoneUI_RoundBox(WIN_BODY, x + 1, ROW_Y + 1 - 16 + (track - height) * sScreens->top / (sScreens->count - ROWS), 5, height, 1,
                     KIT_SELECT, KIT_INK, KIT_SELECT_LIGHT, KIT_SELECT_DARK, TRUE);
}

// ---------------------------------------------------------------- the header and the tabs

static u32 GetTabs(const u8 **tabs)
{
    static const u8 sStore[] = {TAB_CROPS, TAB_MADE, TAB_SEEDS};
    static const u8 sTable[] = {TAB_MAKE, TAB_MIX, TAB_JOBS};
    static const u8 sOthers[] = {TAB_MAKE, TAB_JOBS};

    switch (sScreens->screen)
    {
    case ALLOTMENT_SCREEN_STORE:
        *tabs = sStore;
        return ARRAY_COUNT(sStore);
    case ALLOTMENT_SCREEN_MAKE:
        *tabs = (sScreens->maker == ALLOTMENT_MAKER_TABLE) ? sTable : sOthers;
        return (sScreens->maker == ALLOTMENT_MAKER_TABLE) ? ARRAY_COUNT(sTable) : ARRAY_COUNT(sOthers);
    default:
        *tabs = NULL;
        return 0;
    }
}

static u32 CountOnPitch(void)
{
    u32 i, count = 0;

    for (i = 0; i < ALLOTMENT_PITCH_GOODS; i++)
        count += (Allotment_GetPitch()->goods[i] != ALLOTMENT_GOOD_NONE);
    return count;
}

static void DrawHeader(void)
{
    static const u8 *const sMakerTitles[] =
    {
        [ALLOTMENT_MAKER_TABLE]   = COMPOUND_STRING("WORK TABLE"),
        [ALLOTMENT_MAKER_MILL]    = COMPOUND_STRING("HAND MILL"),
        [ALLOTMENT_MAKER_KITCHEN] = COMPOUND_STRING("KITCHEN"),
    };
    const u8 *title, *right;
    u32 i, badge, jobs = 0;

    FillWindowPixelBuffer(WIN_TITLE, PIXEL_FILL(0));
    switch (sScreens->screen)
    {
    case ALLOTMENT_SCREEN_STORE:
        badge = GLYPH_BADGE_SPROUT;
        title = COMPOUND_STRING("FARM STORE");
        right = Number(COMPOUND_STRING("¥{STR_VAR_1}"), GetMoney(&gSaveBlock1Ptr->money), 0);
        break;
    case ALLOTMENT_SCREEN_MAKE:
        badge = (sScreens->maker == ALLOTMENT_MAKER_KITCHEN) ? GLYPH_BADGE_POT : GLYPH_BADGE_HAMMER;
        title = sMakerTitles[sScreens->maker];
        for (i = 0; i < ALLOTMENT_JOB_COUNT; i++)
            jobs += (gSaveBlock3Ptr->allotment.jobs[i].recipe != ALLOTMENT_RECIPE_NONE);
        right = Number(COMPOUND_STRING("Jobs {STR_VAR_1}/{STR_VAR_2}"), jobs, ALLOTMENT_JOB_COUNT);
        break;
    case ALLOTMENT_SCREEN_PITCH:
        badge = GLYPH_BADGE_COINS;
        title = COMPOUND_STRING("YOUR PITCH");
        right = Number(COMPOUND_STRING("{STR_VAR_1} of {STR_VAR_2}"), CountOnPitch(), ALLOTMENT_PITCH_GOODS);
        break;
    default:
        badge = GLYPH_BADGE_SPROUT;
        title = COMPOUND_STRING("HARVEST SHOW");
        right = sShowClasses[Allotment_GetShowClass()];
        break;
    }
    Glyph(WIN_TITLE, badge, 4, 2);
    Print(WIN_TITLE, FONT_NORMAL, 23, 0, sTitle, title);
    PrintRight(WIN_TITLE, FONT_NORMAL, RIGHT, 0, sTitle, right);
    CopyWindowToVram(WIN_TITLE, COPYWIN_GFX);
}

static void DrawTabs(void)
{
    const u8 *tabs;
    u32 i, x, count = GetTabs(&tabs);

    if (count == 0)
        return;
    Glyph(WIN_BODY, GLYPH_KEY_L, 4, 22 - 16);
    for (i = 0; i < count; i++)
    {
        bool32 on = (tabs[i] == sScreens->tab);

        x = TAB_X + TAB_STEP * i;
        Panel(x, 18, TAB_W, 14, 4, on);
        Text(x + (TAB_W - GetStringWidth(FONT_NARROW, sTabNames[tabs[i]], 0)) / 2, 17, on ? sInk[1] : sSoft[0], sTabNames[tabs[i]]);
    }
    Glyph(WIN_BODY, GLYPH_KEY_R, TAB_X + 4 + TAB_STEP * count, 22 - 16);
}

// ---------------------------------------------------------------- the tray

// `hints` are pairs of a GLYPH_KEY_* and what it does, the last one furthest right. Up to three
struct Hint { u8 key; const u8 *text; };

static void DrawTray(u32 icon, const u8 *title, const u8 *line1, const u8 *line2, const struct Hint *hints, u32 count)
{
    u32 x = (icon != NO_ICON) ? TRAY_TEXT_X : TRAY_PLAIN_X, right = RIGHT;

    DecompressDataWithHeaderWram(icon != NO_ICON ? sTray_Tilemap : sPlain_Tilemap, sScreens->bg2Tilemap);
    ScheduleBgCopyTilemapToVram(2);
    SetIcon(ICON_TRAY, icon, 20, 137);
    FillWindowPixelBuffer(WIN_TRAY, PIXEL_FILL(0));
    while (count-- != 0)
    {
        right -= GetStringWidth(FONT_NARROW, hints[count].text, 0);
        Print(WIN_TRAY, FONT_NARROW, right, 118 - TRAY_Y, sSoft[0], hints[count].text);
        right -= sGlyphs[hints[count].key][2] + 3;
        Glyph(WIN_TRAY, hints[count].key, right, 122 - TRAY_Y);
        right -= 7;
    }
    if (title != NULL)
        Print(WIN_TRAY, FONT_NARROW, x, 118 - TRAY_Y, sGreen[0], title);
    if (line1 != NULL)
        Print(WIN_TRAY, FONT_NORMAL, x, 130 - TRAY_Y, sInk[0], line1);
    if (line2 != NULL)
        Print(WIN_TRAY, FONT_NORMAL, x, 144 - TRAY_Y, sInk[0], line2);
    CopyWindowToVram(WIN_TRAY, COPYWIN_GFX);
}

// Until the player presses something
static void Say(u32 icon, const u8 *title, const u8 *line1, const u8 *line2)
{
    static const struct Hint sNext[] = {{GLYPH_KEY_A, COMPOUND_STRING("Next")}};

    sScreens->mode = MODE_MESSAGE;
    DrawTray(icon, title, line1, line2, sNext, ARRAY_COUNT(sNext));
}

// "¥60 each, at the greengrocer's": the next market's best price
static const u8 *GetPriceLine(u32 good, u8 *dest)
{
    u32 wanted, glut, stall, day;
    const u8 *weekday;

    day = Allotment_FindNextMarket(&wanted, &glut, &weekday);
    stall = Allotment_GetBestStall(good, day);
    if (stall == ALLOTMENT_BUYER_MERCHANT)
        return NULL;
    ConvertIntToDecimalStringN(gStringVar1, Allotment_GetStallPrice(good, stall, day), STR_CONV_MODE_LEFT_ALIGN, 5);
    StringCopy(gStringVar2, sWhere[stall]);
    StringExpandPlaceholders(dest, COMPOUND_STRING("¥{STR_VAR_1} each, at {STR_VAR_2}"));
    return dest;
}

// ---------------------------------------------------------------- what's in each list

static u32 CountLeftToMix(u32 good)
{
    u32 i, count = gSaveBlock3Ptr->allotment.goods[good];

    for (i = 0; i < sScreens->mixCount; i++)
        count -= (sScreens->mix[i] == good);
    return count;
}

static bool32 IsCrop(u32 good)
{
    return good < ALLOTMENT_CROP_COUNT || good == ALLOTMENT_GOOD_STRAW || good == ALLOTMENT_GOOD_RICE;
}

static bool32 IsListed(u32 id)
{
    const struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    switch (sScreens->tab)
    {
    case TAB_CROPS: return farm->goods[id] != 0 && IsCrop(id);
    case TAB_MADE:  return farm->goods[id] != 0 && !IsCrop(id);
    case TAB_SEEDS: return id < ALLOTMENT_CROP_COUNT && farm->seeds[id] != 0;
    case TAB_MAKE:  return id < ALLOTMENT_RECIPE_COUNT && Allotment_GetRecipe(id)->maker == sScreens->maker && Allotment_KnowsRecipe(id);
    case TAB_MIX:   return CountLeftToMix(id) != 0;
    case TAB_PITCH: return farm->goods[id] != 0;
    case TAB_SHOW:  return farm->goods[id] != 0 && Allotment_IsForShow(id, Allotment_GetShowClass());
    default:        return FALSE;
    }
}

static void SetList(void)
{
    u32 id;

    sScreens->count = 0;
    if (sScreens->tab == TAB_JOBS)
    {
        sScreens->count = ALLOTMENT_JOB_COUNT;
        for (id = 0; id < ALLOTMENT_JOB_COUNT; id++)
            sScreens->list[id] = id;
    }
    else
    {
        for (id = 1; id < max(ALLOTMENT_GOOD_COUNT, ALLOTMENT_RECIPE_COUNT); id++)
        {
            if (IsListed(id))
                sScreens->list[sScreens->count++] = id;
        }
    }
    if (sScreens->cursor >= sScreens->count)
        sScreens->cursor = (sScreens->count != 0) ? sScreens->count - 1 : 0;
    if (sScreens->top + ROWS > sScreens->count)
        sScreens->top = (sScreens->count > ROWS) ? sScreens->count - ROWS : 0;
    MoveTo(sScreens->cursor);
}

static u32 GetSelected(void)
{
    return sScreens->list[sScreens->cursor];
}

static u32 FindOnPitch(u32 good)
{
    u32 i;

    for (i = 0; i < ALLOTMENT_PITCH_GOODS; i++)
    {
        if (Allotment_GetPitch()->goods[i] == good)
            return i;
    }
    return ALLOTMENT_PITCH_GOODS;
}

// ---------------------------------------------------------------- the store

static void DrawStoreRow(u32 id, s32 y, bool32 selected)
{
    u32 wanted, glut, count, limit = Allotment_GetStoreLimit();
    const u8 *weekday;
    bool32 seeds = (sScreens->tab == TAB_SEEDS);

    count = seeds ? gSaveBlock3Ptr->allotment.seeds[id] : gSaveBlock3Ptr->allotment.goods[id];
    Text(36, y, sInk[selected], Allotment_GetGoodTitle(id));
    if (seeds)
    {
        TextRight(214, y, sInk[selected], Number(COMPOUND_STRING("×{STR_VAR_1}"), count, 0));
        return;
    }
    TextRight(190, y, count >= limit ? sRed[selected] : sInk[selected], Number(COMPOUND_STRING("{STR_VAR_1}/{STR_VAR_2}"), count, limit));
    Allotment_FindNextMarket(&wanted, &glut, &weekday);
    if (id == wanted || id == glut)
        Glyph(WIN_BODY, id == wanted ? GLYPH_TAG_UP : GLYPH_TAG_DOWN, 204, y + 2 - 16);
}

static void DrawStoreTray(void)
{
    static const struct Hint sToBag[] = {{GLYPH_KEY_A, COMPOUND_STRING("To the Bag")}};
    static const u8 *const sEmpty[] =
    {
        [TAB_CROPS] = COMPOUND_STRING("Nothing from the beds in here yet."),
        [TAB_MADE]  = COMPOUND_STRING("You haven't made anything yet."),
        [TAB_SEEDS] = COMPOUND_STRING("You don't have any seeds."),
    };
    u32 wanted, glut, id;
    const u8 *weekday, *line2;
    const struct AllotmentCrop *crop;
    u8 title[64];

    if (sScreens->count == 0)
    {
        DrawTray(NO_ICON, NULL, sEmpty[sScreens->tab], NULL, NULL, 0);
        return;
    }
    id = GetSelected();
    if (sScreens->tab == TAB_SEEDS)
    {
        crop = Allotment_GetCrop(id);
        Allotment_FormatMinutes(gStringVar3, crop->minutes);
        StringExpandPlaceholders(title, COMPOUND_STRING("Ready in {STR_VAR_3}"));
        DrawTray(id, title, sAbout[id].line, Number(COMPOUND_STRING("Picks {STR_VAR_1} to {STR_VAR_2} from each plant."), crop->yieldDry, crop->yieldWatered), NULL, 0);
        return;
    }
    Allotment_FindNextMarket(&wanted, &glut, &weekday);
    line2 = sAbout[id].inBag;
    if (id == wanted || id == glut)
    {
        StringCopy(gStringVar3, weekday);
        StringExpandPlaceholders(gStringVar4, id == wanted ? COMPOUND_STRING("Everybody's after it on {STR_VAR_3}!") : COMPOUND_STRING("There's too much about on {STR_VAR_3}."));
        line2 = gStringVar4;
    }
    else if (gSaveBlock3Ptr->allotment.goods[id] >= Allotment_GetStoreLimit())
    {
        line2 = COMPOUND_STRING("There's no room for any more!");
    }
    StringCopy(gStringVar3, line2 != NULL ? line2 : COMPOUND_STRING(""));
    GetPriceLine(id, title);
    DrawTray(id, title, sAbout[id].line, gStringVar3, sToBag, Allotment_GetBagItem(id) != ITEM_NONE);
}

static void DrawPackTray(void)
{
    static const struct Hint sHints[] = {{GLYPH_KEY_A, COMPOUND_STRING("Pack")}, {GLYPH_KEY_B, COMPOUND_STRING("Back")}};

    StringCopy(gStringVar3, GetItemName(Allotment_GetBagItem(GetSelected())));
    DrawTray(GetSelected(), gStringVar3, COMPOUND_STRING("How many for the Bag? They can't"), COMPOUND_STRING("be sold at the market after that."), sHints, ARRAY_COUNT(sHints));
}

// ---------------------------------------------------------------- making things

static void DrawRecipeRow(u32 recipe, s32 y, bool32 selected)
{
    u32 count = Allotment_CountCanMake(recipe);

    Text(34, y, count != 0 ? sInk[selected] : sSoft[selected], Allotment_GetRecipeTitle(recipe));
    TextRight(126, y, count != 0 ? sInk[selected] : sSoft[selected], Number(COMPOUND_STRING("×{STR_VAR_1}"), count, 0));
}

static void DrawAmount(s32 x, s32 y, s32 w)
{
    const u8 *text = Number(COMPOUND_STRING("×{STR_VAR_1}"), sScreens->amount, 0);

    Panel(x, y, w, 16, 4, TRUE);
    Text(x + (w - GetStringWidth(FONT_NARROW, text, 0)) / 2, y, sInk[1], text);
    Arrow(x + 5, y + 8, 1, 4, KIT_INK);
    Arrow(x + w - 6, y + 8, -1, 4, KIT_INK);
}

static void DrawNeeds(void)
{
    const struct AllotmentRecipe *recipe = Allotment_GetRecipe(GetSelected());
    u32 i, have;
    s32 y = ROW_Y + 17;

    Panel(142, ROW_Y, 92, LIST_BOTTOM - ROW_Y, 4, FALSE);
    if (Allotment_CountMade(GetSelected()) > 1)
        Text(149, ROW_Y, sSoft[0], Number(COMPOUND_STRING("Makes {STR_VAR_1}, from"), Allotment_CountMade(GetSelected()), 0));
    else
        Text(149, ROW_Y, sSoft[0], COMPOUND_STRING("For each one"));
    for (i = 0; i < RECIPE_NEEDS; i++)
    {
        if (recipe->needs[i].count == 0)
        {
            SetIcon(ICON_NEEDS + i, NO_ICON, 0, 0);
            continue;
        }
        have = gSaveBlock3Ptr->allotment.goods[recipe->needs[i].good];
        SetIcon(ICON_NEEDS + i, recipe->needs[i].good, 157, y + 8);
        Text(170, y, sInk[0], Number(COMPOUND_STRING("×{STR_VAR_1}"), recipe->needs[i].count, 0));
        if (have >= recipe->needs[i].count)
            TextRight(228, y, sGreen[0], Number(COMPOUND_STRING("{STR_VAR_1} left"), have, 0));
        else
            TextRight(228, y, sRed[0], Number(COMPOUND_STRING("Only {STR_VAR_1}"), have, 0));
        y += ROW_H;
    }
    if (recipe->berries != 0)
    {
        Text(149, y, sInk[0], Number(COMPOUND_STRING("{STR_VAR_1} Berries of"), recipe->berries, 0));
        Text(149, y + 14, sInk[0], COMPOUND_STRING("one kind"));
    }
    if (sScreens->mode == MODE_AMOUNT)
    {
        SetIcon(ICON_NEEDS + 2, NO_ICON, 0, 0); // only a veg box and nasi lemak need three things, and the choice is on top of the third
        DrawAmount(148, 92, 80);
    }
}

static void DrawMakeTray(void)
{
    static const struct Hint sMake[] = {{GLYPH_KEY_A, COMPOUND_STRING("Make")}};
    static const struct Hint sStart[] = {{GLYPH_KEY_A, COMPOUND_STRING("Start")}, {GLYPH_KEY_B, COMPOUND_STRING("Back")}};
    u32 id = GetSelected();
    u8 title[64];
    const struct AllotmentRecipe *recipe = Allotment_GetRecipe(id);

    if (sScreens->mode == MODE_AMOUNT)
    {
        Allotment_FormatMinutes(gStringVar3, Allotment_GetJobMinutes(id, sScreens->amount));
        StringExpandPlaceholders(gStringVar4, sScreens->amount == 1 ? COMPOUND_STRING("It'll take {STR_VAR_3}.") : COMPOUND_STRING("They'll take {STR_VAR_3}."));
        ConvertIntToDecimalStringN(gStringVar1, sScreens->amount * Allotment_CountMade(id), STR_CONV_MODE_LEFT_ALIGN, 3);
        StringExpandPlaceholders(title, COMPOUND_STRING("How many? That makes {STR_VAR_1}."));
        DrawTray(GetRecipeIcon(id), Allotment_GetRecipeTitle(id), Allotment_CountMade(id) > 1 ? title : COMPOUND_STRING("How many?"), gStringVar4, sStart, ARRAY_COUNT(sStart));
        return;
    }
    Allotment_FormatMinutes(gStringVar3, Allotment_GetJobMinutes(id, 1));
    if (recipe->good == ALLOTMENT_GOOD_NONE)
    {
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Takes {STR_VAR_3}."));
        DrawTray(ICON_KAYA_TOAST, COMPOUND_STRING("Goes in the Bag"), COMPOUND_STRING("Sweet, green and buttery."), gStringVar4, sMake, 1);
        return;
    }
    GetPriceLine(recipe->good, title);
    StringExpandPlaceholders(gStringVar4, Allotment_CountMade(id) > 1 ? COMPOUND_STRING("Takes {STR_VAR_3} a batch.") : COMPOUND_STRING("Takes {STR_VAR_3} each."));
    DrawTray(recipe->good, title, sAbout[recipe->good].line, gStringVar4, sMake, 1);
}

static void DrawJobRow(u32 slot, s32 y, bool32 selected)
{
    const struct AllotmentJob *job = &gSaveBlock3Ptr->allotment.jobs[slot];
    u32 total;

    if (job->recipe == ALLOTMENT_RECIPE_NONE)
    {
        Text(34, y, sSoft[selected], COMPOUND_STRING("Free"));
        return;
    }
    StringCopy(gStringVar3, Allotment_GetRecipeTitle(job->recipe));
    Text(34, y, sInk[selected], Number(COMPOUND_STRING("{STR_VAR_3} ×{STR_VAR_1}"), job->count, 0));
    if (job->minutesLeft == 0)
    {
        PhoneUI_RoundBox(WIN_BODY, 192, y + 2 - 16, 36, 13, 3, KIT_ACCENT, KIT_INK, KIT_ACCENT_LIGHT, KIT_ACCENT_DARK, TRUE);
        Print(WIN_BODY, FONT_SMALL, 192 + (36 - GetStringWidth(FONT_SMALL, COMPOUND_STRING("Ready"), 0)) / 2, y - 16, sTitle, COMPOUND_STRING("Ready"));
        return;
    }
    // 30 pixels of it, but some always left to go
    total = max(Allotment_GetJobMinutes(job->recipe, job->count), job->minutesLeft);
    PhoneUI_RoundBox(WIN_BODY, 152, y + 4 - 16, 30, 8, 2, KIT_PANEL_DARK, KIT_INK, KIT_PANEL_SHADE, KIT_PANEL_DARK, TRUE);
    total = 28 * (total - job->minutesLeft) / total;
    if (total > 2)
        PhoneUI_RoundBox(WIN_BODY, 152, y + 4 - 16, total, 8, 2, KIT_ACCENT, KIT_INK, KIT_ACCENT_LIGHT, KIT_ACCENT_DARK, TRUE);
    Allotment_FormatMinutes(gStringVar4, job->minutesLeft);
    PrintRight(WIN_BODY, FONT_SMALL, 230, y - 16, sInk[selected], gStringVar4);
}

static void DrawJobTray(void)
{
    static const struct Hint sCollect[] = {{GLYPH_KEY_A, COMPOUND_STRING("Collect")}};
    u32 slot = GetSelected();
    const struct AllotmentJob *job = &gSaveBlock3Ptr->allotment.jobs[slot];

    if (job->recipe == ALLOTMENT_RECIPE_NONE)
    {
        DrawTray(NO_ICON, NULL, COMPOUND_STRING("There's room for another job."), COMPOUND_STRING("They all count, wherever you are."), NULL, 0);
        return;
    }
    if (IsReady(slot))
    {
        DrawTray(GetRecipeIcon(job->recipe), Allotment_GetRecipeTitle(job->recipe), COMPOUND_STRING("All done!"),
                 Allotment_GetRecipe(job->recipe)->good != ALLOTMENT_GOOD_NONE ? COMPOUND_STRING("It's for the farm store.") : COMPOUND_STRING("It's for the Bag."), sCollect, 1);
        return;
    }
    StringCopy(gStringVar3, sMakers[Allotment_GetRecipe(job->recipe)->maker]);
    Allotment_FormatMinutes(gStringVar1, job->minutesLeft);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Ready in {STR_VAR_1}."));
    DrawTray(GetRecipeIcon(job->recipe), gStringVar3, Allotment_GetRecipeTitle(job->recipe), gStringVar4, NULL, 0);
}

static void StartMaking(void)
{
    u32 recipe = GetSelected(), count = sScreens->amount;

    sScreens->mode = MODE_LIST;
    if (!Allotment_StartJob(recipe, count)) // it's all been checked
    {
        PlaySE(SE_FAILURE);
        Redraw();
        return;
    }
    PlaySE(SE_SUCCESS);
    Allotment_SetBerry(ITEM_NONE);
    Redraw();
    Allotment_FormatMinutes(gStringVar3, Allotment_GetJobMinutes(recipe, count));
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Ready in {STR_VAR_3}."));
    Say(GetRecipeIcon(recipe), Allotment_GetRecipeTitle(recipe), COMPOUND_STRING("You got started!"), gStringVar4);
}

static void TryToMake(void)
{
    u32 recipe = GetSelected(), count = Allotment_CountCanMake(recipe);
    const struct AllotmentRecipe *info = Allotment_GetRecipe(recipe);

    if (count == 0)
    {
        PlaySE(SE_FAILURE);
        Say(GetRecipeIcon(recipe), Allotment_GetRecipeTitle(recipe), COMPOUND_STRING("There isn't enough for that"),
            info->berries != 0 ? COMPOUND_STRING("in the Bag.") : COMPOUND_STRING("in the farm store."));
    }
    else if (!Allotment_HasFreeJob())
    {
        PlaySE(SE_FAILURE);
        Say(GetRecipeIcon(recipe), Allotment_GetRecipeTitle(recipe), COMPOUND_STRING("Four jobs are going already."), COMPOUND_STRING("One has to finish first."));
    }
    else if (info->berries != 0)
    {
        PlaySE(SE_SELECT);
        sReopenRecipe = recipe;
        sReopenMaker = sScreens->maker;
        sScreens->exit = EXIT_BERRIES;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    }
    else
    {
        PlaySE(SE_SELECT);
        StartAmount(count);
        Redraw();
    }
}

static void TryToCollect(void)
{
    u32 slot = GetSelected(), recipe = gSaveBlock3Ptr->allotment.jobs[slot].recipe, count;
    bool32 toBag;

    if (!IsReady(slot))
        return;
    toBag = (Allotment_GetRecipe(recipe)->good == ALLOTMENT_GOOD_NONE);
    count = Allotment_CollectJob(slot);
    if (count == 0)
    {
        PlaySE(SE_FAILURE);
        Say(GetRecipeIcon(recipe), Allotment_GetRecipeTitle(recipe), COMPOUND_STRING("There's no room for any more"), toBag ? COMPOUND_STRING("in the Bag.") : COMPOUND_STRING("in the farm store."));
        return;
    }
    PlaySE(SE_SUCCESS);
    Redraw();
    Say(GetRecipeIcon(recipe), Allotment_GetRecipeTitle(recipe), Number(toBag ? COMPOUND_STRING("×{STR_VAR_1} went into the Bag.") : COMPOUND_STRING("×{STR_VAR_1} went into the farm store."), count, 0),
        IsReady(slot) ? COMPOUND_STRING("The rest wouldn't fit.") : NULL);
}

// ---------------------------------------------------------------- mixing
// Nothing's ever used up: it all stays in the store, whatever happens

static void DrawMix(void)
{
    u32 i, good, first;

    for (i = 0; i < ALLOTMENT_MIX_MAX; i++)
    {
        Glyph(WIN_BODY, GLYPH_WELL, 24 + 40 * i, 39 - 16);
        SetIcon(ICON_MIX + i, i < sScreens->mixCount ? sScreens->mix[i] : NO_ICON, 40 + 40 * i, 55);
        Print(WIN_BODY, FONT_NORMAL, 57 + 40 * i, 47 - 16, sOnGrid, i + 1 < ALLOTMENT_MIX_MAX ? COMPOUND_STRING("+") : COMPOUND_STRING("="));
    }
    Glyph(WIN_BODY, GLYPH_RESULT, 159, 36 - 16);
    SetIcon(ICON_RESULT, sScreens->mixResult, 178, 55);
    if (sScreens->mixResult == NO_ICON)
        Print(WIN_BODY, FONT_NORMAL, 175, 47 - 16, sInk[1], COMPOUND_STRING("?"));

    first = (sScreens->cursor >= MIX_SHOWN) ? sScreens->cursor - MIX_SHOWN + 1 : 0;
    for (i = 0; i < MIX_SHOWN; i++)
    {
        u32 x = 16 + 26 * i;
        const u8 *text;
        bool32 selected = (first + i == sScreens->cursor);

        if (first + i >= sScreens->count)
        {
            SetIcon(ICON_STRIP + i, NO_ICON, 0, 0);
            continue;
        }
        good = sScreens->list[first + i];
        Panel(x, MIX_Y, 24, 34, 3, selected);
        SetIcon(ICON_STRIP + i, good, x + 12, MIX_Y + 11);
        text = Number(COMPOUND_STRING("{STR_VAR_1}"), CountLeftToMix(good), 0);
        Print(WIN_BODY, FONT_SMALL, x + 12 - GetStringWidth(FONT_SMALL, text, 0) / 2, MIX_Y + 19 - 16, sInk[selected], text);
    }
    if (first != 0)
        Arrow(6, 93, 1, 5, KIT_SELECT);
    if (first + MIX_SHOWN < sScreens->count)
        Arrow(234, 93, -1, 5, KIT_SELECT);
}

static void DrawMixTray(void)
{
    static const struct Hint sAddOrNot[] = {{GLYPH_KEY_A, COMPOUND_STRING("Add")}, {GLYPH_KEY_B, COMPOUND_STRING("Take out")}};
    static const struct Hint sAll[] = {{GLYPH_KEY_A, COMPOUND_STRING("Add")}, {GLYPH_KEY_B, COMPOUND_STRING("Take out")}, {GLYPH_KEY_START, COMPOUND_STRING("Try it")}};
    static const struct Hint sFull[] = {{GLYPH_KEY_B, COMPOUND_STRING("Take out")}, {GLYPH_KEY_START, COMPOUND_STRING("Try it")}};
    const u8 *title = (sScreens->count != 0) ? Allotment_GetGoodTitle(GetSelected()) : NULL;

    if (sScreens->mixCount == ALLOTMENT_MIX_MAX)
        DrawTray(NO_ICON, NULL, COMPOUND_STRING("That's as many as will fit."), COMPOUND_STRING("Will they go together?"), sFull, ARRAY_COUNT(sFull));
    else if (sScreens->count == 0 && sScreens->mixCount == 0)
        DrawTray(NO_ICON, NULL, COMPOUND_STRING("It takes at least two things from the"), COMPOUND_STRING("farm store to try anything."), NULL, 0);
    else if (sScreens->mixCount >= 2)
        DrawTray(NO_ICON, title, COMPOUND_STRING("Add one more thing, or see if those"), COMPOUND_STRING("go together. Nothing's used up."), sAll, ARRAY_COUNT(sAll));
    else
        DrawTray(NO_ICON, title, COMPOUND_STRING("Put in two or three things and see"), COMPOUND_STRING("if they go together. Nothing's used up."), sAddOrNot, sScreens->mixCount + 1);
}

static void AddToMix(void)
{
    if (sScreens->count == 0 || sScreens->mixCount == ALLOTMENT_MIX_MAX)
        return;
    PlaySE(SE_SELECT);
    sScreens->mix[sScreens->mixCount++] = GetSelected();
    SetList();
    Redraw();
}

static void TryMix(void)
{
    static const struct Hint sNext[] = {{GLYPH_KEY_A, COMPOUND_STRING("Next")}};
    static const struct { const u8 *line1, *line2; } sPlaces[] =
    {
        [ALLOTMENT_MIX_NOWHERE]    = {COMPOUND_STRING("It works! It'll need a kitchen,"), COMPOUND_STRING("though. Uncle Seng can fit one.")},
        [ALLOTMENT_MIX_AT_A_STALL] = {COMPOUND_STRING("It works! It'll need a stove,"), COMPOUND_STRING("like the one in the bakery.")},
        [ALLOTMENT_MIX_AT_HOME]    = {COMPOUND_STRING("It works! It'll need a stove,"), COMPOUND_STRING("and the cottage has one.")},
    };
    u32 recipe = ALLOTMENT_RECIPE_NONE, result;
    u8 title[64];

    if (sScreens->mixCount < 2)
        return;
    result = Allotment_MixGoods(sScreens->mix, sScreens->mixCount, &recipe);
    if (result == ALLOTMENT_MIX_LEARNT)
    {
        StringCopy(gStringVar1, Allotment_GetRecipeTitle(recipe));
        StringExpandPlaceholders(title, COMPOUND_STRING("New recipe: {STR_VAR_1}"));
        sScreens->mode = MODE_FOUND;
        HideIcons(ICON_MIX, ICON_COUNT - ICON_MIX);
        FillWindowPixelBuffer(WIN_BODY, PIXEL_FILL(0));
        DrawTabs();
        BlitBitmapRectToWindow(WIN_BODY, sBurst_Gfx, 0, 0, BURST_SIZE, BURST_SIZE, 80, 34 - 16, BURST_SIZE, BURST_SIZE - 2);
        SetIcon(ICON_RESULT, GetRecipeIcon(recipe), 120, 74);
        CopyWindowToVram(WIN_BODY, COPYWIN_GFX);
        DrawTray(GetRecipeIcon(recipe), title, sPlaces[Allotment_GetMixPlace(recipe)].line1, sPlaces[Allotment_GetMixPlace(recipe)].line2, sNext, 1);
        PlayFanfare(MUS_OBTAIN_TMHM);
        return;
    }
    if (result == ALLOTMENT_MIX_KNOWN)
    {
        PlaySE(SE_SELECT);
        sScreens->mixResult = GetRecipeIcon(recipe);
        Redraw();
        Say(sScreens->mixResult, Allotment_GetRecipeTitle(recipe), COMPOUND_STRING("They go together, but you know"), COMPOUND_STRING("that one already."));
        return;
    }
    PlaySE(SE_FAILURE);
    if (result == ALLOTMENT_MIX_CLOSE)
        Say(NO_ICON, COMPOUND_STRING("Nearly!"), COMPOUND_STRING("It's nearly something! They go together,"), COMPOUND_STRING("but the amounts aren't right."));
    else
        Say(NO_ICON, COMPOUND_STRING("Never mind"), COMPOUND_STRING("Those don't go together at all."), NULL);
}

// ---------------------------------------------------------------- the pitch, and the Harvest Show

static void DrawPitchRow(u32 good, s32 y, bool32 selected)
{
    u32 slot = FindOnPitch(good), w = 34, x = 186;
    const struct AllotmentPitch *pitch = Allotment_GetPitch();
    bool32 on = (slot != ALLOTMENT_PITCH_GOODS);
    u32 price = on ? pitch->prices[slot] : ALLOTMENT_PRICE_FAIR;
    static const u8 sFaces[ALLOTMENT_PRICE_COUNT][3] =
    {
        [ALLOTMENT_PRICE_LOW]  = {KIT_INK_SOFT, KIT_PANEL_DARK, KIT_INK_SOFT},
        [ALLOTMENT_PRICE_FAIR] = {KIT_ACCENT, KIT_ACCENT_LIGHT, KIT_ACCENT_DARK},
        [ALLOTMENT_PRICE_HIGH] = {RED, KIT_WHITE, RED_DARK},
    };

    Text(36, y, sInk[selected], Allotment_GetGoodTitle(good));
    TextRight(134, y, sSoft[selected], Number(COMPOUND_STRING("×{STR_VAR_1}"), gSaveBlock3Ptr->allotment.goods[good], 0));
    TextRight(170, y, sInk[selected], Number(COMPOUND_STRING("¥{STR_VAR_1}"), Allotment_GetPitchPrice(good, price), 0));
    if (!on)
        return;
    PhoneUI_RoundBox(WIN_BODY, x, y + 2 - 16, w - 4, 13, 3, sFaces[price][0], KIT_INK, sFaces[price][1], sFaces[price][2], TRUE);
    Print(WIN_BODY, FONT_SMALL, x + (w - 4 - GetStringWidth(FONT_SMALL, sPrices[price].tag, 0)) / 2, y - 16, sTitle, sPrices[price].tag);
    if (selected)
    {
        Arrow(177, y + 8, 1, 4, KIT_INK);
        Arrow(224, y + 8, -1, 4, KIT_INK);
    }
}

static void DrawPitchTray(void)
{
    static const struct Hint sOff[] = {{GLYPH_KEY_A, COMPOUND_STRING("Take off")}, {GLYPH_KEY_START, COMPOUND_STRING("Open")}};
    static const struct Hint sOn[] = {{GLYPH_KEY_A, COMPOUND_STRING("Put on")}, {GLYPH_KEY_START, COMPOUND_STRING("Open")}};
    u32 good, slot, wanted, glut, price;
    const u8 *weekday, *line2 = NULL;

    if (sScreens->count == 0)
    {
        DrawTray(NO_ICON, NULL, COMPOUND_STRING("There's nothing in the farm store to sell."), NULL, NULL, 0);
        return;
    }
    good = GetSelected();
    slot = FindOnPitch(good);
    Allotment_FindNextMarket(&wanted, &glut, &weekday);
    if (good == wanted)
        line2 = COMPOUND_STRING("Everybody's after it today!");
    else if (good == glut)
        line2 = COMPOUND_STRING("There's too much about today.");
    if (slot == ALLOTMENT_PITCH_GOODS)
    {
        DrawTray(good, NULL, sAbout[good].line, line2, sOn, CountOnPitch() != 0 ? 2 : 1);
        return;
    }
    price = Allotment_GetPitch()->prices[slot];
    DrawTray(good, sPrices[price].title, sPrices[price].line, line2, sOff, ARRAY_COUNT(sOff));
}

static void TogglePitch(void)
{
    struct AllotmentPitch *pitch = Allotment_GetPitch();
    u32 slot = FindOnPitch(GetSelected());

    if (slot != ALLOTMENT_PITCH_GOODS)
    {
        PlaySE(SE_SELECT);
        pitch->goods[slot] = ALLOTMENT_GOOD_NONE;
    }
    else
    {
        slot = FindOnPitch(ALLOTMENT_GOOD_NONE);
        if (slot == ALLOTMENT_PITCH_GOODS)
        {
            PlaySE(SE_FAILURE);
            Say(GetSelected(), NULL, COMPOUND_STRING("There's only room for three"), COMPOUND_STRING("things on the pitch."));
            return;
        }
        PlaySE(SE_SELECT);
        pitch->goods[slot] = GetSelected();
        pitch->prices[slot] = ALLOTMENT_PRICE_FAIR;
    }
    Redraw();
}

static void ChangePrice(s32 by)
{
    struct AllotmentPitch *pitch = Allotment_GetPitch();
    u32 slot = FindOnPitch(GetSelected());
    s32 price;

    if (slot == ALLOTMENT_PITCH_GOODS)
        return;
    price = pitch->prices[slot] + by;
    if (price < 0 || price >= ALLOTMENT_PRICE_COUNT)
        return;
    PlaySE(SE_SELECT);
    pitch->prices[slot] = price;
    Redraw();
}

static void DrawShowRow(u32 good, s32 y, bool32 selected)
{
    Text(36, y, sInk[selected], Allotment_GetGoodTitle(good));
    TextRight(214, y, sSoft[selected], Number(COMPOUND_STRING("×{STR_VAR_1}"), gSaveBlock3Ptr->allotment.goods[good], 0));
}

static void DrawShowTray(void)
{
    static const struct Hint sEnter[] = {{GLYPH_KEY_A, COMPOUND_STRING("Enter it")}};

    if (sScreens->count == 0)
        DrawTray(NO_ICON, NULL, COMPOUND_STRING("There's nothing in the farm store for"), COMPOUND_STRING("this year's show."), NULL, 0);
    else
        DrawTray(GetSelected(), NULL, sAbout[GetSelected()].line, COMPOUND_STRING("Put one in the show?"), sEnter, 1);
}

// ---------------------------------------------------------------- drawing it all

static void DrawList(void)
{
    u32 i, id, icon, w = 218, x = 8;
    s32 y;
    bool32 selected;

    if (sScreens->tab == TAB_MAKE)
        w = 124, x = 6;
    else if (sScreens->tab == TAB_JOBS)
        w = 228, x = 6;
    for (i = 0; i < ROWS; i++)
    {
        if (sScreens->top + i >= sScreens->count)
        {
            SetIcon(ICON_ROWS + i, NO_ICON, 0, 0);
            continue;
        }
        id = sScreens->list[sScreens->top + i];
        y = ROW_Y + ROW_H * i;
        selected = (sScreens->top + i == sScreens->cursor);
        icon = id;
        Panel(x, y, w, ROW_H - 1, 4, selected);
        y++;
        switch (sScreens->tab)
        {
        case TAB_MAKE:
            DrawRecipeRow(id, y, selected);
            icon = GetRecipeIcon(id);
            break;
        case TAB_JOBS:
            DrawJobRow(id, y, selected);
            id = gSaveBlock3Ptr->allotment.jobs[id].recipe;
            icon = (id != ALLOTMENT_RECIPE_NONE) ? GetRecipeIcon(id) : NO_ICON;
            break;
        case TAB_PITCH:
            DrawPitchRow(id, y, selected);
            break;
        case TAB_SHOW:
            DrawShowRow(id, y, selected);
            break;
        default:
            DrawStoreRow(id, y, selected);
            break;
        }
        SetIcon(ICON_ROWS + i, icon, sScreens->tab == TAB_MAKE ? 19 : 21, y + ROW_H / 2 - 2);
    }
    if (sScreens->tab == TAB_MAKE)
        DrawScroll(132);
    else if (sScreens->tab != TAB_JOBS)
        DrawScroll(230);
}

static void Redraw(void)
{
    bool32 amount = (sScreens->mode == MODE_AMOUNT);

    DrawHeader();
    FillWindowPixelBuffer(WIN_BODY, PIXEL_FILL(0));
    DrawTabs();
    if (sScreens->tab != TAB_MAKE)
        HideIcons(ICON_NEEDS, RECIPE_NEEDS);
    if (sScreens->tab == TAB_MIX)
    {
        HideIcons(ICON_ROWS, ROWS);
        DrawMix();
        DrawMixTray();
    }
    else
    {
        HideIcons(ICON_MIX, ICON_COUNT - ICON_MIX);
        DrawList();
        switch (sScreens->tab)
        {
        case TAB_MAKE:
            DrawNeeds();
            DrawMakeTray();
            break;
        case TAB_JOBS:
            DrawJobTray();
            break;
        case TAB_PITCH:
            DrawPitchTray();
            break;
        case TAB_SHOW:
            DrawShowTray();
            break;
        default:
            if (amount)
            {
                DrawAmount(134, ROW_Y + ROW_H * (sScreens->cursor - sScreens->top) + 1, 90);
                DrawPackTray();
            }
            else
            {
                DrawStoreTray();
            }
            break;
        }
    }
    CopyWindowToVram(WIN_BODY, COPYWIN_GFX);
}

// ---------------------------------------------------------------- input

static void Leave(void)
{
    sScreens->exit = EXIT_DONE;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

static void ChangeTab(s32 by)
{
    const u8 *tabs;
    u32 i, count = GetTabs(&tabs);

    if (count == 0)
        return;
    for (i = 0; tabs[i] != sScreens->tab; i++)
        ;
    PlaySE(SE_SELECT);
    sScreens->tab = tabs[(i + count + by) % count];
    sScreens->cursor = sScreens->top = 0;
    sScreens->mixCount = 0;
    sScreens->mixResult = NO_ICON;
    SetList();
    Redraw();
}

static void MoveCursor(s32 by)
{
    s32 row = sScreens->cursor + by;

    if (row < 0 || row >= sScreens->count)
        return;
    PlaySE(SE_SELECT);
    MoveTo(row);
    Redraw();
}

static void ChangeAmount(s32 by)
{
    s32 amount = sScreens->amount + by;

    amount = min(max(amount, 1), sScreens->most);
    if (amount == sScreens->amount)
        return;
    PlaySE(SE_SELECT);
    sScreens->amount = amount;
    Redraw();
}

static void PackThem(void)
{
    u32 good = GetSelected(), count = sScreens->amount;

    sScreens->mode = MODE_LIST;
    if (!Allotment_PackGoods(good, count))
    {
        PlaySE(SE_FAILURE);
        Redraw();
        Say(good, NULL, COMPOUND_STRING("There isn't enough room"), COMPOUND_STRING("in the Bag."));
        return;
    }
    PlaySE(SE_SUCCESS);
    SetList();
    Redraw();
    StringCopy(gStringVar3, GetItemName(Allotment_GetBagItem(good)));
    Say(good, NULL, Number(COMPOUND_STRING("{STR_VAR_3} ×{STR_VAR_1}"), count, 0), COMPOUND_STRING("went into the Bag."));
}

static void PressA(void)
{
    if (sScreens->tab == TAB_MIX)
    {
        if (sScreens->mixCount == ALLOTMENT_MIX_MAX)
            TryMix();
        else
            AddToMix();
        return;
    }
    if (sScreens->count == 0)
        return;
    switch (sScreens->tab)
    {
    case TAB_CROPS:
    case TAB_MADE:
        if (Allotment_GetBagItem(GetSelected()) == ITEM_NONE)
            return;
        PlaySE(SE_SELECT);
        StartAmount(gSaveBlock3Ptr->allotment.goods[GetSelected()]);
        Redraw();
        break;
    case TAB_MAKE:
        TryToMake();
        break;
    case TAB_JOBS:
        TryToCollect();
        break;
    case TAB_PITCH:
        TogglePitch();
        break;
    case TAB_SHOW:
        PlaySE(SE_SELECT);
        gSpecialVar_Result = GetSelected();
        Leave();
        break;
    }
}

static void HandleList(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        PressA();
    }
    else if (JOY_NEW(START_BUTTON) && sScreens->tab == TAB_MIX)
    {
        TryMix();
    }
    else if (JOY_NEW(START_BUTTON) && sScreens->tab == TAB_PITCH && CountOnPitch() != 0)
    {
        PlaySE(SE_SUCCESS);
        gSpecialVar_Result = TRUE;
        Leave();
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (sScreens->tab == TAB_MIX && sScreens->mixCount != 0)
        {
            sScreens->mixCount--;
            sScreens->mixResult = NO_ICON;
            SetList();
            Redraw();
            return;
        }
        Leave();
    }
    else if (JOY_NEW(L_BUTTON))
        ChangeTab(-1);
    else if (JOY_NEW(R_BUTTON))
        ChangeTab(1);
    else if (sScreens->tab == TAB_MIX)
    {
        if (JOY_REPEAT(DPAD_LEFT))
            MoveCursor(-1);
        else if (JOY_REPEAT(DPAD_RIGHT))
            MoveCursor(1);
    }
    else if (JOY_REPEAT(DPAD_UP))
        MoveCursor(-1);
    else if (JOY_REPEAT(DPAD_DOWN))
        MoveCursor(1);
    else if (sScreens->tab == TAB_PITCH && sScreens->count != 0)
    {
        if (JOY_NEW(DPAD_LEFT))
            ChangePrice(-1);
        else if (JOY_NEW(DPAD_RIGHT))
            ChangePrice(1);
    }
    else if (JOY_NEW(DPAD_LEFT))
        ChangeTab(-1);
    else if (JOY_NEW(DPAD_RIGHT))
        ChangeTab(1);
}

static void HandleAmount(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        if (sScreens->tab == TAB_MAKE)
            StartMaking();
        else
            PackThem();
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Allotment_SetBerry(ITEM_NONE);
        sScreens->mode = MODE_LIST;
        Redraw();
    }
    else if (JOY_REPEAT(DPAD_LEFT))
        ChangeAmount(-1);
    else if (JOY_REPEAT(DPAD_RIGHT))
        ChangeAmount(1);
    else if (JOY_REPEAT(DPAD_UP))
        ChangeAmount(10);
    else if (JOY_REPEAT(DPAD_DOWN))
        ChangeAmount(-10);
}

static void Close(u8 taskId)
{
    u32 reason = sScreens->exit;
    bool32 pitch = (sScreens->screen == ALLOTMENT_SCREEN_PITCH);

    DestroyTask(taskId);
    HideIcons(0, ICON_COUNT);
    FreeAllWindowBuffers();
    FREE_AND_SET_NULL(sScreens);
    if (reason == EXIT_BERRIES)
        ChooseBerryForMachine(CB2_BackFromBerries);
    else if (pitch && gSpecialVar_Result)
        SetMainCallback2(CB2_OpenPitch);
    else
        SetMainCallback2(CB2_ReturnToFieldContinueScript);
}

static void Task_Screens(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    if (sScreens->exit != EXIT_NONE)
    {
        Close(taskId);
        return;
    }
    switch (sScreens->mode)
    {
    case MODE_LIST:
        HandleList();
        break;
    case MODE_AMOUNT:
        HandleAmount();
        break;
    case MODE_FOUND:
        if (!IsFanfareTaskInactive())
            break;
        // fallthrough
    case MODE_MESSAGE:
        if (!JOY_NEW(A_BUTTON | B_BUTTON))
            break;
        PlaySE(SE_SELECT);
        if (sScreens->mode == MODE_FOUND)
            sScreens->mixCount = 0;
        sScreens->mixResult = NO_ICON;
        sScreens->mode = MODE_LIST;
        SetList();
        Redraw();
        break;
    }
}
