// The herd's screens, opened at the barn or with Deng: everybody on the ranch, one of them at a time, who in the party could stay,
// and the pairs with their eggs. The same list is used to choose who's in a pair and who goes to a breeding order.
// Drawn first in dev_scripts/pinestamp_allotments/mock_phase8.py and mock_phase9.py, in the style of the farm's (src/allotment_screens.c), and
// with their pictures. This is only what's on the screen. Every rule is in src/ranch.c.
//
// Layers: BG3 grid, BG2 the header band and the tray, BG0 windows for everything that changes. The Pokémon and what they make are sprites.
#include "global.h"
#include "allotment.h"
#include "bg.h"
#include "clock.h"
#include "daycare.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_screen_effect.h"
#include "gpu_regs.h"
#include "item_icon.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "phone_ui.h"
#include "pokemon.h"
#include "ranch.h"
#include "ranch_shows.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"
#include "constants/allotment.h"
#include "constants/items.h"
#include "constants/ranch.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/vars.h"
#include "data/allotment_screens_layout.h"

static const u32 sBg_Gfx[] = INCGFX_U32("graphics/pinestamp_farm/screens_bg.png", ".4bpp.smol");
static const u32 sTray_Tilemap[] = INCGFX_U32("graphics/pinestamp_farm/screens_tray.bin", ".smolTM");
static const u32 sPlain_Tilemap[] = INCGFX_U32("graphics/pinestamp_farm/screens_plain.bin", ".smolTM");
static const u16 sBg_Pal[] = INCGFX_U16("graphics/pinestamp_farm/screens_bg.pal", ".gbapal");
static const u8 sGlyphs_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/screens_glyphs.png", ".4bpp");
static const u8 sEgg_Gfx[] = INCGFX_U8("graphics/pokemon/egg/hatch.png", ".4bpp"); // only the first picture of it, before it cracks
static const u16 sEgg_Pal[] = INCGFX_U16("graphics/pokemon/egg/normal.pal", ".gbapal");
static const u8 sRanchGlyphs_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/ranch_glyphs.png", ".4bpp");

#define TAG_WORK        0x7C30 // and the next RANCH_WORK_COUNT: what each of them makes
#define TAG_MON         0x7C40 // and the next ROWS: their pictures
#define TAG_EGG         0x7C50
#define PICTURE_PALETTE 15     // the rest are given out from the other end, and there are never more than eleven

#define ROWS            4
#define ROW_Y           34
#define ROW_H           20
#define LIST_BOTTOM     (ROW_Y + ROWS * ROW_H - 2)
#define TRAY_Y          112
#define TRAY_TEXT_X     47
#define TRAY_PLAIN_X    8
#define RIGHT           236
#define TAB_X           22
#define TAB_W           46
#define TAB_STEP        48
#define MON_SIZE        32
#define MON_ROWS        19 // of it that fit in a row
#define PAIR_Y          35 // the two pairs, one under the other
#define PAIR_STEP       39
#define PAIR_H          37
#define CHOOSE_Y        20 // the lists for choosing from, which have no tabs
#define CHOOSE_STEP     23
#define CHOOSE_BOTTOM   110
#define ICON_SIZE       0x200

#define RED_DARK        KIT_SPARE_A
#define RED             KIT_SPARE_B
#define RED_LIGHT       KIT_WHITE

enum { WIN_TITLE, WIN_BODY, WIN_TRAY };
enum { TAB_HERD, TAB_PARTY, TAB_PAIRS, TAB_COUNT };
enum { MODE_LIST, MODE_ANIMAL, MODE_MESSAGE, MODE_ACTIONS, MODE_FIRST, MODE_MATE, MODE_ORDER, MODE_SHOW };
enum { ACTION_HATCH, ACTION_TAKE, ACTION_SPLIT, ACTION_BACK, ACTION_COUNT }; // for a pair or an egg
enum { BUTTON_FEED, BUTTON_BRUSH, BUTTON_COLLECT, BUTTON_TAKE, BUTTON_COUNT };

// What a message goes back to
enum { THEN_LIST, THEN_ANIMAL };

#define NOBODY RANCH_NONE

struct HerdScreens
{
    u16 bg2Tilemap[32 * 32];
    u16 bg3Tilemap[32 * 32];
    u8 ALIGNED(4) picture[MON_SIZE * MON_SIZE / 2];
    u8 tab;
    u8 mode;
    u8 then;
    u8 cursor, top, count;
    u8 list[RANCH_HERD_COUNT];
    u8 button;
    u8 actions[ACTION_COUNT], actionCount, action;
    u8 nest;                // the pair that's being looked at, and its egg
    u8 egg;
    u8 first;               // half of a new pair
    u8 result;              // RANCH_SCREEN_*, for the script, and who it's about
    u8 who;
    bool8 leaveProduce;     // the player's been told that some of it won't fit
    bool8 exit;
    u8 gridTimer;
    u8 mons[ROWS];          // sprites
    u16 shown[ROWS];        // the graphics each one's showing
    u8 eggs[ROWS];
    u8 goods[ROWS + 1];     // what each has made. The last is the tray's, and the page's is the first
    u8 front;
};

static EWRAM_DATA struct HerdScreens *sHerd = NULL;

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

static const u8 *const sTabNames[TAB_COUNT] = {COMPOUND_STRING("Herd"), COMPOUND_STRING("Party"), COMPOUND_STRING("Pairs")};

static const u8 *const sButtons[BUTTON_COUNT] =
{
    [BUTTON_FEED]    = COMPOUND_STRING("Feed"),
    [BUTTON_BRUSH]   = COMPOUND_STRING("Brush"),
    [BUTTON_COLLECT] = COMPOUND_STRING("Collect"),
    [BUTTON_TAKE]    = COMPOUND_STRING("Take out"),
};

// Why one of the party can't come, in its row and then in the tray
static const struct { const u8 *tag, *line1, *line2; } sReasons[] =
{
    [RANCH_CAN_COME]       = {COMPOUND_STRING("Can come"),       COMPOUND_STRING("It keeps its moves, its level and"), COMPOUND_STRING("what it's holding. It's still yours.")},
    [RANCH_NOT_AN_EGG]     = {COMPOUND_STRING("Not hatched"),    COMPOUND_STRING("It'll have to hatch first."), NULL},
    [RANCH_NOT_FOR_RANCH]  = {COMPOUND_STRING("Not for a ranch"), COMPOUND_STRING("It wouldn't have much to do here."), NULL},
    [RANCH_HAS_MAIL]       = {COMPOUND_STRING("Holding mail"),   COMPOUND_STRING("Somebody's waiting for that letter!"), COMPOUND_STRING("Take it off first.")},
    [RANCH_LAST_TO_BATTLE] = {COMPOUND_STRING("Needed"),         COMPOUND_STRING("You'd have nobody left who could"), COMPOUND_STRING("battle.")},
    [RANCH_NO_ROOM]        = {COMPOUND_STRING("No room"),        COMPOUND_STRING("The paddock's full. Take somebody"), COMPOUND_STRING("else out first.")},
    [RANCH_NO_PADDOCK]     = {COMPOUND_STRING("No paddock"),     COMPOUND_STRING("There's no paddock to keep it in."), NULL},
};

static const u8 *const sActions[ACTION_COUNT] =
{
    [ACTION_HATCH] = COMPOUND_STRING("Hatch it"),
    [ACTION_TAKE]  = COMPOUND_STRING("Take the egg"),
    [ACTION_SPLIT] = COMPOUND_STRING("Split them up"),
    [ACTION_BACK]  = COMPOUND_STRING("Leave it"),
};

// Why one of the herd can't be in a pair
static const struct { const u8 *tag, *line1, *line2; } sMates[] =
{
    [RANCH_MATE_READY]  = {COMPOUND_STRING("Ready")},
    [RANCH_MATE_DENGS]  = {COMPOUND_STRING("Deng's"),    COMPOUND_STRING("It's still Deng's. Feed and brush"), COMPOUND_STRING("the pair of them on the same day.")},
    [RANCH_MATE_YOUNG]  = {COMPOUND_STRING("Too young"), COMPOUND_STRING("It's only just hatched! Give it a"), COMPOUND_STRING("day or two.")},
    [RANCH_MATE_TAKEN]  = {COMPOUND_STRING("In a pair"), COMPOUND_STRING("It's got a mate already. Split them"), COMPOUND_STRING("up first.")},
};

// Why one of them won't do for a breeding order
static const struct { const u8 *tag, *line1, *line2; } sOrderReasons[] =
{
    [RANCH_ORDER_FITS]       = {COMPOUND_STRING("Just right"),     COMPOUND_STRING("It's just what they're after. If it"), COMPOUND_STRING("goes, it goes for good.")},
    [RANCH_ORDER_NONE]       = {COMPOUND_STRING("Deng's"),         COMPOUND_STRING("It's still Deng's."), NULL},
    [RANCH_ORDER_OTHER_KIND] = {COMPOUND_STRING("Another kind"),   COMPOUND_STRING("That isn't who they asked for."), NULL},
    [RANCH_ORDER_NOT_BRED]   = {COMPOUND_STRING("Not from an egg"), COMPOUND_STRING("They want one that hatched from an"), COMPOUND_STRING("egg, not one that was caught.")},
    [RANCH_ORDER_STARS]      = {COMPOUND_STRING("Too few stars"),  COMPOUND_STRING("Brush it and feed it, and it might"), COMPOUND_STRING("just get there.")},
    [RANCH_ORDER_PAIRED]     = {COMPOUND_STRING("In a pair"),      COMPOUND_STRING("It's got a mate here. Split them up"), COMPOUND_STRING("first.")},
    [RANCH_ORDER_ITEM]       = {COMPOUND_STRING("Holding an item"), COMPOUND_STRING("Take it out, and have its item off"), COMPOUND_STRING("it first. They'd keep it!")},
    [RANCH_ORDER_PRODUCE]    = {COMPOUND_STRING("Collect first"),  COMPOUND_STRING("It's got something for you. Collect"), COMPOUND_STRING("that first.")},
};

// And how they'd do at a show
static const struct { const u8 *tag, *line1, *line2; } sShowReasons[] =
{
    [RANCH_SHOW_READY]       = {COMPOUND_STRING("Ready"),       COMPOUND_STRING("Fed, brushed and ready. It looks"), COMPOUND_STRING("very pleased with itself.")},
    [RANCH_SHOW_NOT_BRUSHED] = {COMPOUND_STRING("Not brushed"), COMPOUND_STRING("It can go in, but the judge likes"), COMPOUND_STRING("them brushed on the day.")},
    [RANCH_SHOW_HUNGRY]      = {COMPOUND_STRING("Hungry"),      COMPOUND_STRING("It didn't get anything to eat"), COMPOUND_STRING("yesterday. It isn't in the mood.")},
    [RANCH_SHOW_YOUNG]       = {COMPOUND_STRING("Too young"),   COMPOUND_STRING("It'd only fall asleep. Give it a"), COMPOUND_STRING("day or two.")},
    [RANCH_SHOW_DENGS]       = {COMPOUND_STRING("Deng's"),      COMPOUND_STRING("It's still Deng's."), NULL},
};

// What an animal does, when it isn't something to collect
static const u8 *const sJobs[RANCH_WORK_COUNT] =
{
    [RANCH_WORK_HAULAGE] = COMPOUND_STRING("Pulling carts"),
    [RANCH_WORK_HERDING] = COMPOUND_STRING("Herding"),
    [RANCH_WORK_SHOWS]   = COMPOUND_STRING("Shows"),
    [RANCH_WORK_COMPANY] = COMPOUND_STRING("Company"),
};

static void CB2_SetUp(void);
static void Task_Herd(u8 taskId);
static void Redraw(void);

// ---------------------------------------------------------------- what's in the list

static struct Pokemon *GetPartyMon(u32 slot)
{
    return &gParties[B_TRAINER_PLAYER][slot];
}

static void DrawPairs(void);
static void ShowAnimal(u32 row, u32 animal, s32 x, s32 y, s32 rows);

static u32 GetSelected(void)
{
    return sHerd->list[sHerd->cursor];
}

static void MoveTo(u32 row)
{
    sHerd->cursor = row;
    if (sHerd->cursor < sHerd->top)
        sHerd->top = sHerd->cursor;
    else if (sHerd->cursor >= sHerd->top + ROWS)
        sHerd->top = sHerd->cursor - ROWS + 1;
}

static void SetList(void)
{
    u32 i;

    sHerd->count = 0;
    if (sHerd->mode == MODE_FIRST || sHerd->mode == MODE_MATE || sHerd->mode == MODE_ORDER || sHerd->mode == MODE_SHOW)
    {
        for (i = 0; i < RANCH_HERD_COUNT; i++)
        {
            if (!Ranch_IsHere(i) || Ranch_IsEgg(i) || (sHerd->mode == MODE_MATE && i == sHerd->first)
             || (sHerd->mode == MODE_ORDER && Ranch_CheckOrder(i) == RANCH_ORDER_OTHER_KIND))
                continue;
            sHerd->list[sHerd->count++] = i;
        }
    }
    else if (sHerd->tab == TAB_PAIRS)
    {
        for (i = 0; i < RANCH_PAIR_COUNT; i++)
        {
            if (Ranch_GetNest(i) != RANCH_NEST_NONE)
                sHerd->list[sHerd->count++] = i;
        }
    }
    else if (sHerd->tab == TAB_HERD)
    {
        for (i = 0; i < RANCH_HERD_COUNT; i++)
        {
            if (Ranch_IsHere(i))
                sHerd->list[sHerd->count++] = i;
        }
    }
    else
    {
        for (i = 0; i < CalculatePlayerPartyCount(); i++)
            sHerd->list[sHerd->count++] = i;
    }
    if (sHerd->cursor >= sHerd->count)
        sHerd->cursor = (sHerd->count != 0) ? sHerd->count - 1 : 0;
    if (sHerd->top + ROWS > sHerd->count)
        sHerd->top = (sHerd->count > ROWS) ? sHerd->count - ROWS : 0;
    MoveTo(sHerd->cursor);
}

// ---------------------------------------------------------------- opening

static bool32 Open(void)
{
    DoTimeBasedEvents();
    gSpecialVar_Result = RANCH_SCREEN_CLOSED;
    sHerd = AllocZeroed(sizeof(*sHerd));
    if (sHerd == NULL) // straight back, still in black
    {
        SetMainCallback2(CB2_ReturnToFieldContinueScript);
        return FALSE;
    }
    gMain.state = 0;
    SetMainCallback2(CB2_SetUp);
    return TRUE;
}

// Scripts fade to black, then call one of these with waitstate. VAR_RESULT = RANCH_SCREEN_* afterwards, and VAR_0x8004 = who it's about
void Ranch_OpenHerdScreen(void)
{
    if (Open() && Ranch_CountHerd() == 0)
        sHerd->tab = TAB_PARTY;
}

// At the hatchery
void Ranch_OpenPairsScreen(void)
{
    if (Open())
        sHerd->tab = TAB_PAIRS;
}

// Who to put in the show
void Ranch_OpenShowScreen(void)
{
    if (Open())
        sHerd->mode = MODE_SHOW;
}

// Who to send to the breeding order
void Ranch_OpenOrderScreen(void)
{
    if (Open())
        sHerd->mode = MODE_ORDER;
}

static void VBlankCB_Herd(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Herd(void)
{
    if ((++sHerd->gridTimer & 3) == 0)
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

// The farm store's picture of what they make, or the Bag's for what goes there
static void LoadWorkIcons(void)
{
    u32 work;

    for (work = 1; work < RANCH_WORK_COUNT; work++)
    {
        if (Ranch_GetWorkGood(work) != ALLOTMENT_GOOD_NONE)
        {
            const u8 *gfx = sSheets[sIcons[Ranch_GetWorkGood(work)].sheet].gfx + ICON_SIZE * sIcons[Ranch_GetWorkGood(work)].frame;
            struct SpriteSheet sheet = {gfx, ICON_SIZE, TAG_WORK + work};
            struct SpritePalette palette = {sSheets[sIcons[Ranch_GetWorkGood(work)].sheet].pal, TAG_WORK + work};

            LoadSpriteSheet(&sheet);
            LoadSpritePalette(&palette);
        }
        else if (Ranch_GetWorkItem(work) != ITEM_NONE)
        {
            u32 spriteId = AddItemIconSprite(TAG_WORK + work, TAG_WORK + work, Ranch_GetWorkItem(work));

            if (spriteId != MAX_SPRITES) // its picture stays
                DestroySprite(&gSprites[spriteId]);
        }
    }
}

static const struct SpriteSheet sEggSheet = {sEgg_Gfx, ICON_SIZE, TAG_EGG};
static const struct SpritePalette sEggPalette = {sEgg_Pal, TAG_EGG};

static void LoadGfx(void)
{
    u32 i, x, y;

    DecompressAndCopyTileDataToVram(2, sBg_Gfx, 0, 0, 0);
    for (y = 0; y < 32; y++)
    {
        for (x = 0; x < 32; x++)
            sHerd->bg3Tilemap[y * 32 + x] = (SCREENS_GRID_TILES + (x & 1) + (y & 1) * 2) | (1 << 12);
    }
    LoadPalette(sBg_Pal, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
    LoadWorkIcons();
    LoadSpriteSheet(&sEggSheet);
    LoadSpritePalette(&sEggPalette);
    for (i = 0; i < ROWS; i++)
        sHerd->mons[i] = sHerd->eggs[i] = MAX_SPRITES;
    for (i = 0; i < ARRAY_COUNT(sHerd->goods); i++)
        sHerd->goods[i] = MAX_SPRITES;
    sHerd->front = MAX_SPRITES;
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
        SetBgTilemapBuffer(2, sHerd->bg2Tilemap);
        SetBgTilemapBuffer(3, sHerd->bg3Tilemap);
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
        ResetAllPicSprites();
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
        SetList();
        Redraw();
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
        SetVBlankCallback(VBlankCB_Herd);
        SetMainCallback2(CB2_Herd);
        CreateTask(Task_Herd, 0);
        break;
    }
}

// ---------------------------------------------------------------- sprites

static const struct OamData sOam_Icon = { .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 0 };

static u32 AddSprite(u32 tag, s32 x, s32 y)
{
    struct SpriteTemplate template =
    {
        .tileTag = tag, .paletteTag = tag, .oam = &sOam_Icon,
        .anims = gDummySpriteAnimTable, .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy,
    };

    return CreateSprite(&template, x, y, 0);
}

static void RemoveSprite(u8 *spriteId)
{
    if (*spriteId != MAX_SPRITES)
        DestroySprite(&gSprites[*spriteId]);
    *spriteId = MAX_SPRITES;
}

// What this kind of work makes, in `place`. x and y are its middle
static void ShowGood(u32 place, u32 work, s32 x, s32 y)
{
    RemoveSprite(&sHerd->goods[place]);
    if (Ranch_GetWorkGood(work) == ALLOTMENT_GOOD_NONE)
    {
        if (Ranch_GetWorkItem(work) == ITEM_NONE)
            return;
        x += 4, y += 4; // the Bag's pictures are 24 by 24, in the corner
    }
    sHerd->goods[place] = AddSprite(TAG_WORK + work, x, y);
}

static void HideMon(u32 row)
{
    if (sHerd->mons[row] == MAX_SPRITES)
        return;
    RemoveSprite(&sHerd->mons[row]);
    FreeSpriteTilesByTag(TAG_MON + row);
    FreeSpritePaletteByTag(TAG_MON + row);
    sHerd->shown[row] = 0;
}

static void HideMons(void)
{
    u32 i;

    for (i = 0; i < ROWS; i++)
    {
        HideMon(i);
        RemoveSprite(&sHerd->eggs[i]);
        RemoveSprite(&sHerd->goods[i]);
    }
}

static const u16 *GetOverworldPalette(u32 species, bool32 shiny, bool32 female)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];

    if (info->overworldPalette == NULL || info->overworldShinyPalette == NULL)
        return GetMonSpritePalFromSpecies(species, shiny, female);
#if P_GENDER_DIFFERENCES
    if (female && info->overworldPaletteFemale != NULL && info->overworldShinyPaletteFemale != NULL)
        return shiny ? info->overworldShinyPaletteFemale : info->overworldPaletteFemale;
#endif
    return shiny ? info->overworldShinyPalette : info->overworldPalette;
}

static u32 GetRowOfPixels(const u8 *gfx, u32 width, u32 x, u32 y)
{
    return *(const u32 *)(gfx + (y / 8 * width / 8 + x / 8) * TILE_SIZE_4BPP + y % 8 * 4);
}

// As much of the sprite that walks about as fits in the row: from the top of its head down. `rows` is how much that is. With enough
// room for all of it, its feet are at the bottom
static void ShowMon(u32 row, u32 species, bool32 shiny, bool32 female, s32 x, s32 y, s32 rows)
{
    const struct ObjectEventGraphicsInfo *info = NULL;
    u32 graphics = GetGraphicsIdForMon(species, shiny, female), width = MON_SIZE, height = MON_SIZE, tx, line, first, last, left, foot;
    const u8 *gfx = sEgg_Gfx;
    u8 *buffer = NULL;
    struct SpriteSheet sheet = {sHerd->picture, sizeof(sHerd->picture), TAG_MON + row};

    if (sHerd->mons[row] != MAX_SPRITES && sHerd->shown[row] == graphics)
        return;
    HideMon(row);
    if (species != SPECIES_EGG)
    {
        info = SpeciesToGraphicsInfo(species, shiny, female);
        if (info == NULL || info->images == NULL)
            return;
        gfx = info->images[0].data;
        width = info->width;
        height = info->height;
    }
    if (info != NULL && OW_GFX_COMPRESS && info->compressed)
    {
        buffer = Alloc(GetDecompressedDataSize(info->images->data));
        if (buffer == NULL)
            return;
        DecompressDataWithHeaderWram(info->images->data, buffer);
        gfx = buffer;
    }
    memset(sHerd->picture, 0, sizeof(sHerd->picture));
    left = (width > MON_SIZE) ? (width - MON_SIZE) / 2 : 0;
    for (first = 0; first < height - 1u; first++)
    {
        for (tx = 0; tx < MON_SIZE && GetRowOfPixels(gfx, width, left + tx, first) == 0; tx += 8)
            ;
        if (tx < MON_SIZE)
            break;
    }
    foot = min(rows, height - first);
    if (rows > MON_ROWS) // and no gap under them
    {
        for (last = first + foot - 1; last > first; last--)
        {
            for (tx = 0; tx < MON_SIZE && tx < width && GetRowOfPixels(gfx, width, left + tx, last) == 0; tx += 8)
                ;
            if (tx < MON_SIZE && tx < width)
                break;
        }
        foot = last - first + 1;
        y += rows - foot;
    }
    for (line = 0; line < foot; line++)
    {
        for (tx = 0; tx < MON_SIZE && tx < width; tx += 8)
            *(u32 *)(sHerd->picture + (line / 8 * 4 + tx / 8) * TILE_SIZE_4BPP + line % 8 * 4) = GetRowOfPixels(gfx, width, left + tx, first + line);
    }
    if (buffer != NULL)
        Free(buffer);
    LoadSpriteSheet(&sheet);
    LoadSpritePaletteWithTag(species == SPECIES_EGG ? sEgg_Pal : GetOverworldPalette(species, shiny, female), TAG_MON + row);
    sHerd->mons[row] = AddSprite(TAG_MON + row, x, y + MON_SIZE / 2);
    sHerd->shown[row] = graphics;
}

static void HidePicture(void)
{
    if (sHerd->front != MAX_SPRITES)
        FreeAndDestroyMonPicSprite(sHerd->front);
    sHerd->front = MAX_SPRITES;
}

// ---------------------------------------------------------------- pieces

static void Glyph(u32 win, u32 glyph, u32 x, u32 y)
{
    const u8 *g = sGlyphs[glyph];

    BlitBitmapRectToWindow(win, sGlyphs_Gfx, g[0], g[1], 128, 64, x, y, g[2], g[3]);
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
        FillWindowPixelRect(WIN_BODY, PIXEL_FILL(colour), cx - half, cy - 16 + y, 2 * half + 1, 1);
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
            FillWindowPixelRect(WIN_BODY, PIXEL_FILL(KIT_PANEL_DARK), x + 9 * i + 4, y - 16 + 5, 2, 1);
    }
}

static void Tag(s32 x, s32 y, s32 w, bool32 on, const u8 *text)
{
    static const u8 sOn[] = {0, KIT_WHITE, KIT_ACCENT_DARK};
    static const u8 sOff[] = {0, KIT_PANEL_DARK, KIT_PANEL_SHADE};

    if (on)
        PhoneUI_RoundBox(WIN_BODY, x, y - 16, w, 12, 3, KIT_ACCENT, KIT_INK, KIT_ACCENT_LIGHT, KIT_ACCENT_DARK, TRUE);
    Print(WIN_BODY, FONT_SMALL, x + (w - GetStringWidth(FONT_SMALL, text, 0)) / 2, y - 16 - 1, on ? sOn : sOff, text);
}

static const u8 *Number(const u8 *format, u32 a, u32 b)
{
    ConvertIntToDecimalStringN(gStringVar1, a, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, b, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar4, format);
    return gStringVar4;
}

static void DrawScroll(u32 x, s32 top, s32 bottom)
{
    s32 track = bottom - top - 2, height;

    if (sHerd->count <= ROWS)
        return;
    height = max(track * ROWS / sHerd->count, 6);
    PhoneUI_RoundBox(WIN_BODY, x, top - 16, 7, bottom - top, 2, KIT_PANEL_DARK, KIT_INK, KIT_PANEL_SHADE, KIT_PANEL_DARK, TRUE);
    PhoneUI_RoundBox(WIN_BODY, x + 1, top + 1 - 16 + (track - height) * sHerd->top / (sHerd->count - ROWS), 5, height, 1,
                     KIT_SELECT, KIT_INK, KIT_SELECT_LIGHT, KIT_SELECT_DARK, TRUE);
}

static void DrawHeader(const u8 *title, const u8 *right)
{
    FillWindowPixelBuffer(WIN_TITLE, PIXEL_FILL(0));
    BlitBitmapRectToWindow(WIN_TITLE, sRanchGlyphs_Gfx, 0, 0, 32, 16, 4, 2, 14, 12);
    Print(WIN_TITLE, FONT_NORMAL, 23, 0, sTitle, title);
    Print(WIN_TITLE, FONT_NORMAL, RIGHT - GetStringWidth(FONT_NORMAL, right, 0), 0, sTitle, right);
    CopyWindowToVram(WIN_TITLE, COPYWIN_GFX);
}

// There's nothing to see about pairs until Deng's talked about them
static u32 CountTabs(void)
{
    return Ranch_CountNests() != 0 ? TAB_COUNT : TAB_PAIRS;
}

static void DrawTabs(void)
{
    u32 i, x, count = CountTabs();

    Glyph(WIN_BODY, GLYPH_KEY_L, 4, 22 - 16);
    for (i = 0; i < count; i++)
    {
        bool32 on = (i == sHerd->tab);

        x = TAB_X + TAB_STEP * i;
        Panel(x, 18, TAB_W, 14, 4, on);
        TextMiddle(x + TAB_W / 2, 17, on ? sInk[1] : sSoft[0], sTabNames[i]);
    }
    Glyph(WIN_BODY, GLYPH_KEY_R, TAB_X + 4 + TAB_STEP * count, 22 - 16);
}

// ---------------------------------------------------------------- the tray

struct Hint { u8 key; const u8 *text; };

static const struct Hint sBack[] = {{GLYPH_KEY_B, COMPOUND_STRING("Back")}};

// `work`: whose produce to show a picture of. RANCH_WORK_NONE for no picture
static void DrawTray(u32 work, const u8 *title, const u8 *line1, const u8 *line2, const struct Hint *hints, u32 count)
{
    bool32 picture = Ranch_GetWorkGood(work) != ALLOTMENT_GOOD_NONE || Ranch_GetWorkItem(work) != ITEM_NONE;
    u32 x = picture ? TRAY_TEXT_X : TRAY_PLAIN_X, right = RIGHT;

    DecompressDataWithHeaderWram(picture ? sTray_Tilemap : sPlain_Tilemap, sHerd->bg2Tilemap);
    ScheduleBgCopyTilemapToVram(2);
    ShowGood(ROWS, picture ? work : RANCH_WORK_NONE, 20, 137);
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
static void Say(u32 work, u32 then, const u8 *line1, const u8 *line2)
{
    static const struct Hint sNext[] = {{GLYPH_KEY_A, COMPOUND_STRING("Next")}};

    sHerd->mode = MODE_MESSAGE;
    sHerd->then = then;
    DrawTray(work, NULL, line1, line2, sNext, ARRAY_COUNT(sNext));
}

// ---------------------------------------------------------------- the lists

static void ShowAnimal(u32 row, u32 animal, s32 x, s32 y, s32 rows)
{
    struct BoxPokemon *mon = Ranch_GetMon(animal);

    if (Ranch_IsEgg(animal)) // nobody can tell whose it is
        ShowMon(row, SPECIES_EGG, FALSE, FALSE, x, y, rows);
    else
        ShowMon(row, GetBoxMonData(mon, MON_DATA_SPECIES), GetBoxMonData(mon, MON_DATA_IS_SHINY), GetBoxMonGender(mon) == MON_FEMALE, x, y, rows);
}

static void DrawHerdRow(u32 row, u32 animal, s32 y, bool32 selected)
{
    u32 work = Ranch_GetAnimalsWork(animal), produce = gSaveBlock3Ptr->ranch.animals[animal].produce;
    u8 name[POKEMON_NAME_BUFFER_SIZE];

    ShowAnimal(row, animal, 22, y - 1, MON_ROWS);
    Ranch_GetName(animal, name);
    Text(40, y, sInk[selected], name);
    if (Ranch_IsEgg(animal))
    {
        if (Ranch_IsEggReady(animal))
            TextRight(220, y, sGreen[selected], COMPOUND_STRING("Ready to hatch!"));
        else
            TextRight(220, y, sSoft[selected], COMPOUND_STRING("Hatches tomorrow"));
        return;
    }
    Stars(112, y + 4, Ranch_GetStars(animal));
    if (gSaveBlock3Ptr->ranch.animals[animal].hungry)
    {
        TextRight(220, y, sRed[selected], COMPOUND_STRING("Hungry"));
    }
    else if (produce != 0)
    {
        ShowGood(row, work, 182, y + 8);
        Text(197, y, sInk[selected], Number(COMPOUND_STRING("×{STR_VAR_1}"), produce, 0));
    }
    else if (Ranch_IsYoung(animal))
    {
        TextRight(220, y, sSoft[selected], COMPOUND_STRING("Just hatched"));
    }
}

static void DrawPartyRow(u32 row, u32 slot, s32 y, bool32 selected)
{
    struct Pokemon *mon = GetPartyMon(slot);
    u32 reason = Ranch_CheckMon(slot);
    u8 name[POKEMON_NAME_BUFFER_SIZE];

    ShowMon(row, GetMonData(mon, MON_DATA_SPECIES_OR_EGG), IsMonShiny(mon), GetMonGender(mon) == MON_FEMALE, 22, y - 1, MON_ROWS);
    GetMonData(mon, MON_DATA_NICKNAME, name);
    StringGet_Nickname(name);
    Text(40, y, sInk[selected], name);
    TextRight(220, y, reason == RANCH_CAN_COME ? sGreen[selected] : reason == RANCH_NOT_FOR_RANCH ? sSoft[selected] : sRed[selected], sReasons[reason].tag);
}

static void DrawEggTray(bool32 ready, const struct Hint *hints, u32 count)
{
    if (ready)
        DrawTray(RANCH_WORK_NONE, COMPOUND_STRING("An egg"), COMPOUND_STRING("It's rocking about! Shall we"), COMPOUND_STRING("see who it is?"), hints, count);
    else
        DrawTray(RANCH_WORK_NONE, COMPOUND_STRING("An egg"), COMPOUND_STRING("There's an egg! It should"), COMPOUND_STRING("hatch tomorrow."), hints, count);
}

static void DrawHerdTray(void)
{
    static const struct Hint sChoose[] = {{GLYPH_KEY_A, COMPOUND_STRING("Choose")}};
    static const struct { const u8 *line1, *line2; } sRemarks[] =
    {
        [RANCH_REMARK_HUNGRY]      = {COMPOUND_STRING("It went without yesterday. Give it"), COMPOUND_STRING("something to eat!")},
        [RANCH_REMARK_READY]       = {COMPOUND_STRING("There's something to collect."), NULL},
        [RANCH_REMARK_FULL]        = {COMPOUND_STRING("It can't carry any more. Collect"), COMPOUND_STRING("what it's made!")},
        [RANCH_REMARK_HAPPY]       = {COMPOUND_STRING("Fed and brushed today, and it"), COMPOUND_STRING("loves it here.")},
        [RANCH_REMARK_WANTS_BRUSH] = {COMPOUND_STRING("It's been fed today. It'd love a"), COMPOUND_STRING("good brush, too.")},
        [RANCH_REMARK_WANTS_FEED]  = {COMPOUND_STRING("It hasn't been fed yet today."), NULL},
        [RANCH_REMARK_FINE]        = {COMPOUND_STRING("Fed and brushed today. It's"), COMPOUND_STRING("settling in nicely.")},
    };
    u32 animal, remark;
    u8 title[64];

    if (sHerd->count == 0)
    {
        DrawTray(RANCH_WORK_NONE, NULL, COMPOUND_STRING("There's nobody here yet. Press R to"), COMPOUND_STRING("see who in your party could stay."), NULL, 0);
        return;
    }
    animal = GetSelected();
    if (Ranch_IsEgg(animal))
    {
        DrawEggTray(Ranch_IsEggReady(animal), sChoose, ARRAY_COUNT(sChoose));
        return;
    }
    remark = Ranch_GetRemark(animal);
    StringCopy(gStringVar1, GetSpeciesName(GetBoxMonData(Ranch_GetMon(animal), MON_DATA_SPECIES)));
    ConvertIntToDecimalStringN(gStringVar2, GetLevelFromBoxMonExp(Ranch_GetMon(animal)), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(title, Ranch_IsOutside(animal) ? COMPOUND_STRING("{STR_VAR_1}, Lv {STR_VAR_2}, outside today") : COMPOUND_STRING("{STR_VAR_1}, Lv {STR_VAR_2}, in the barn"));
    DrawTray(RANCH_WORK_NONE, title, sRemarks[remark].line1, sRemarks[remark].line2, sChoose, ARRAY_COUNT(sChoose));
}

static void DrawPartyTray(void)
{
    static const struct Hint sLeave[] = {{GLYPH_KEY_A, COMPOUND_STRING("Leave here")}};
    u32 reason = Ranch_CheckMon(GetSelected());
    struct Pokemon *mon = GetPartyMon(GetSelected());
    u8 title[64];

    StringCopy(gStringVar1, GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES)));
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(mon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(title, COMPOUND_STRING("{STR_VAR_1}, Lv {STR_VAR_2}"));
    DrawTray(RANCH_WORK_NONE, reason == RANCH_NOT_AN_EGG ? COMPOUND_STRING("Egg") : title, sReasons[reason].line1, sReasons[reason].line2, sLeave, reason == RANCH_CAN_COME);
}

// ---------------------------------------------------------------- the pairs

static void DrawHeart(s32 cx, s32 cy, bool32 on)
{
    static const u8 sRows[] = {0x36, 0x7F, 0x7F, 0x3E, 0x1C, 0x08};
    u32 x, y;

    if (on)
        PhoneUI_RoundBox(WIN_BODY, cx - 11, cy - 9 - 16, 22, 18, 4, RED, KIT_INK, RED_LIGHT, RED_DARK, TRUE);
    else
        PhoneUI_RoundBox(WIN_BODY, cx - 11, cy - 9 - 16, 22, 18, 4, KIT_PANEL_DARK, KIT_INK, KIT_PANEL_SHADE, KIT_PANEL_DARK, TRUE);
    for (y = 0; y < ARRAY_COUNT(sRows); y++)
    {
        for (x = 0; x < 7; x++)
        {
            if ((sRows[y] >> x) & 1)
                FillWindowPixelRect(WIN_BODY, PIXEL_FILL(KIT_WHITE), cx - 3 + x, cy - 3 - 16 + y, 1, 1);
        }
    }
}

static u32 GetAnEggChance(u32 nest)
{
    return Ranch_GetEggChance(Ranch_GetParent(nest, 0), Ranch_GetParent(nest, 1));
}

static void DrawPairRow(u32 row, u32 nest, s32 y, bool32 selected)
{
    u32 i, state = Ranch_GetNest(nest), parent;
    u8 name[POKEMON_NAME_BUFFER_SIZE];

    for (i = 0; i < 2; i++)
    {
        s32 x = 10 + 130 * i;

        parent = Ranch_GetParent(nest, i);
        if (parent == NOBODY)
            continue;
        ShowAnimal(row * 2 + i, parent, x + 15, y + 2, PAIR_H - 5);
        Ranch_GetName(parent, name);
        Text(x + 32, y + 2, sInk[selected], name);
        Stars(x + 32, y + 21, Ranch_GetStars(parent));
    }
    if (state == RANCH_NEST_EGG || state == RANCH_NEST_READY)
    {
        if (Ranch_GetParent(nest, 0) == NOBODY)
        {
            Text(18, y + 10, sSoft[selected], COMPOUND_STRING("Their egg's still here."));
            sHerd->eggs[row] = AddSprite(TAG_EGG, 182, y + PAIR_H / 2);
        }
        else
        {
            sHerd->eggs[row] = AddSprite(TAG_EGG, 124, y + PAIR_H / 2);
        }
    }
    else if (state == RANCH_NEST_PAIR)
    {
        DrawHeart(124, y + 12, TRUE);
        ConvertIntToDecimalStringN(gStringVar1, GetAnEggChance(nest), STR_CONV_MODE_LEFT_ALIGN, 3);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1}%"));
        TextMiddle(124, y + 20, sInk[selected], gStringVar4);
    }
    else
    {
        DrawHeart(24, y + PAIR_H / 2, FALSE);
        Text(44, y + 10, sSoft[selected], COMPOUND_STRING("Nobody yet. Who'd get along?"));
    }
}

// "Bluebell and Dumpling"
static const u8 *GetPairsName(u32 nest)
{
    if (Ranch_GetParent(nest, 0) == NOBODY)
        return Number(COMPOUND_STRING("Pair {STR_VAR_1}"), nest + 1, 0);
    Ranch_GetName(Ranch_GetParent(nest, 0), gStringVar1);
    Ranch_GetName(Ranch_GetParent(nest, 1), gStringVar2);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} and {STR_VAR_2}"));
    return gStringVar4;
}

// What can be done about a pair, or an egg, across the top of the tray
static void DrawActions(void)
{
    static const struct Hint sHints[] = {{GLYPH_KEY_A, COMPOUND_STRING("Choose")}, {GLYPH_KEY_B, COMPOUND_STRING("Back")}};
    static const struct { const u8 *line1, *line2; } sSays[] =
    {
        [ACTION_HATCH] = {COMPOUND_STRING("It's ready! Shall we see who it is?"), NULL},
        [ACTION_TAKE]  = {COMPOUND_STRING("It'll hatch if you walk about with it."), NULL},
        [ACTION_SPLIT] = {COMPOUND_STRING("They'll both stay here. So will any egg."), NULL},
        [ACTION_BACK]  = {COMPOUND_STRING("It can wait as long as you like."), NULL},
    };
    u32 i, action = sHerd->actions[sHerd->action];
    s32 x = TRAY_PLAIN_X;

    DrawTray(RANCH_WORK_NONE, sHerd->nest == NOBODY ? COMPOUND_STRING("An egg") : GetPairsName(sHerd->nest), NULL, sSays[action].line1, sHints, ARRAY_COUNT(sHints));
    for (i = 0; i < sHerd->actionCount; i++)
    {
        const u8 *name = sActions[sHerd->actions[i]];
        u32 w = GetStringWidth(FONT_NARROW, name, 0) + 12;
        bool32 on = (i == sHerd->action);

        PhoneUI_RoundBox(WIN_TRAY, x, 131 - TRAY_Y, w, 14, 4, on ? KIT_SELECT : KIT_PANEL, KIT_INK, on ? KIT_SELECT_LIGHT : KIT_WHITE, on ? KIT_SELECT_DARK : KIT_PANEL_SHADE, TRUE);
        Print(WIN_TRAY, FONT_NARROW, x + 6, 130 - TRAY_Y, sInk[on], name);
        x += w + 4;
    }
    CopyWindowToVram(WIN_TRAY, COPYWIN_GFX);
}

static void DrawPairsTray(void)
{
    static const struct Hint sChoose[] = {{GLYPH_KEY_A, COMPOUND_STRING("Choose")}, {GLYPH_KEY_B, COMPOUND_STRING("Back")}};
    u32 nest = GetSelected();

    switch (Ranch_GetNest(nest))
    {
    case RANCH_NEST_EGG:
        DrawTray(RANCH_WORK_NONE, GetPairsName(nest), COMPOUND_STRING("There's an egg! It should"), COMPOUND_STRING("hatch tomorrow."), sChoose, ARRAY_COUNT(sChoose));
        break;
    case RANCH_NEST_READY:
        DrawTray(RANCH_WORK_NONE, GetPairsName(nest), COMPOUND_STRING("It's rocking about! Shall we"), COMPOUND_STRING("see who it is?"), sChoose, ARRAY_COUNT(sChoose));
        break;
    case RANCH_NEST_PAIR:
        if (Ranch_CountHerd() >= Ranch_GetCapacity())
            DrawTray(RANCH_WORK_NONE, GetPairsName(nest), COMPOUND_STRING("There's no room for an egg! Take"), COMPOUND_STRING("somebody out of the herd."), sChoose, ARRAY_COUNT(sChoose));
        else if (gSaveBlock3Ptr->ranch.animals[Ranch_GetParent(nest, 0)].hungry || gSaveBlock3Ptr->ranch.animals[Ranch_GetParent(nest, 1)].hungry)
            DrawTray(RANCH_WORK_NONE, GetPairsName(nest), COMPOUND_STRING("They both have to eat, or there"), COMPOUND_STRING("won't be an egg."), sChoose, ARRAY_COUNT(sChoose));
        else
            DrawTray(RANCH_WORK_NONE, GetPairsName(nest), COMPOUND_STRING("They get along! Look in each"), COMPOUND_STRING("morning to see if there's an egg."), sChoose, ARRAY_COUNT(sChoose));
        break;
    default:
        DrawTray(RANCH_WORK_NONE, GetPairsName(nest), COMPOUND_STRING("Choose two of the herd who'd"), COMPOUND_STRING("get along."), sChoose, ARRAY_COUNT(sChoose));
        break;
    }
}

static void DrawPairs(void)
{
    u32 i, pairs = 0;

    HideMons();
    for (i = 0; i < sHerd->count; i++)
        pairs += Ranch_GetParent(sHerd->list[i], 0) != NOBODY;
    DrawHeader(COMPOUND_STRING("THE HERD"), Number(COMPOUND_STRING("Pairs {STR_VAR_1}/{STR_VAR_2}"), pairs, Ranch_CountNests()));
    DrawTabs();
    for (i = 0; i < sHerd->count; i++)
    {
        Panel(6, PAIR_Y + PAIR_STEP * i, 228, PAIR_H, 4, i == sHerd->cursor);
        DrawPairRow(i, sHerd->list[i], PAIR_Y + PAIR_STEP * i, i == sHerd->cursor);
    }
    if (sHerd->mode != MODE_ACTIONS)
        DrawPairsTray();
}

// ---------------------------------------------------------------- choosing one of the herd

// For the selected one: a name for it, and what there is to say
static void DrawChooseTray(u32 animal)
{
    static const struct Hint sNext[] = {{GLYPH_KEY_A, COMPOUND_STRING("This one")}, {GLYPH_KEY_B, COMPOUND_STRING("Back")}};
    static const struct Hint sPair[] = {{GLYPH_KEY_A, COMPOUND_STRING("Pair up")}, {GLYPH_KEY_B, COMPOUND_STRING("Back")}};
    struct BoxPokemon *mon = Ranch_GetMon(animal);
    u32 gender = GetBoxMonGender(mon), state, chance;
    u8 title[64];

    StringCopy(gStringVar1, GetSpeciesName(GetBoxMonData(mon, MON_DATA_SPECIES)));
    ConvertIntToDecimalStringN(gStringVar2, GetLevelFromBoxMonExp(mon), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(title, gender == MON_GENDERLESS ? COMPOUND_STRING("{STR_VAR_1}, Lv {STR_VAR_2}")
                                  : gender == MON_MALE ? COMPOUND_STRING("{STR_VAR_1}, Lv {STR_VAR_2}, male") : COMPOUND_STRING("{STR_VAR_1}, Lv {STR_VAR_2}, female"));
    if (sHerd->mode == MODE_ORDER)
    {
        state = Ranch_CheckOrder(animal);
        DrawTray(RANCH_WORK_NONE, title, sOrderReasons[state].line1, sOrderReasons[state].line2, state == RANCH_ORDER_FITS ? sNext : &sNext[1], 1 + (state == RANCH_ORDER_FITS));
        return;
    }
    if (sHerd->mode == MODE_SHOW)
    {
        bool32 can;

        state = RanchShow_Check(animal);
        can = state <= RANCH_SHOW_NOT_BRUSHED;
        DrawTray(RANCH_WORK_NONE, title, sShowReasons[state].line1, sShowReasons[state].line2, can ? sNext : &sNext[1], 1 + can);
        return;
    }
    state = Ranch_CheckMate(animal);
    if (state != RANCH_MATE_READY)
    {
        DrawTray(RANCH_WORK_NONE, title, sMates[state].line1, sMates[state].line2, &sNext[1], 1);
        return;
    }
    if (sHerd->mode == MODE_FIRST)
    {
        DrawTray(RANCH_WORK_NONE, title, COMPOUND_STRING("Then we'll see who it gets along"), COMPOUND_STRING("with."), sNext, ARRAY_COUNT(sNext));
        return;
    }
    chance = Ranch_GetEggChance(sHerd->first, animal);
    if (chance == 0)
    {
        DrawTray(RANCH_WORK_NONE, title, COMPOUND_STRING("They don't much like each other."), NULL, &sPair[1], 1);
        return;
    }
    ConvertIntToDecimalStringN(gStringVar1, chance, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar4, chance == 80 || chance == 88 ? COMPOUND_STRING("there's an {STR_VAR_1}% chance of an egg.") : COMPOUND_STRING("there's a {STR_VAR_1}% chance of an egg."));
    DrawTray(RANCH_WORK_NONE, title, COMPOUND_STRING("They get along! Each morning"), gStringVar4, sPair, ARRAY_COUNT(sPair));
}

static void DrawChooseRow(u32 row, u32 animal, s32 y, bool32 selected)
{
    u8 name[POKEMON_NAME_BUFFER_SIZE];
    u32 state, chance;

    ShowAnimal(row, animal, 22, y, MON_ROWS);
    Ranch_GetName(animal, name);
    Text(40, y + 2, sInk[selected], name);
    Stars(sHerd->mode == MODE_ORDER || sHerd->mode == MODE_SHOW ? 96 : 112, y + 6, Ranch_GetStars(animal));
    if (sHerd->mode == MODE_ORDER)
    {
        state = Ranch_CheckOrder(animal);
        TextRight(220, y + 2, state == RANCH_ORDER_FITS ? sGreen[selected] : state == RANCH_ORDER_NOT_BRED ? sSoft[selected] : sRed[selected], sOrderReasons[state].tag);
        return;
    }
    if (sHerd->mode == MODE_SHOW)
    {
        state = RanchShow_Check(animal);
        TextRight(220, y + 2, state == RANCH_SHOW_READY ? sGreen[selected] : state == RANCH_SHOW_NOT_BRUSHED ? sSoft[selected] : sRed[selected], sShowReasons[state].tag);
        return;
    }
    state = Ranch_CheckMate(animal);
    if (state != RANCH_MATE_READY)
    {
        TextRight(220, y + 2, sRed[selected], sMates[state].tag);
        return;
    }
    if (sHerd->mode == MODE_FIRST)
        return;
    chance = Ranch_GetEggChance(sHerd->first, animal);
    if (chance == 0)
    {
        TextRight(220, y + 2, sSoft[selected], COMPOUND_STRING("Won't pair"));
        return;
    }
    ConvertIntToDecimalStringN(gStringVar1, chance, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1}%"));
    TextRight(220, y + 2, sGreen[selected], gStringVar4);
}

static void DrawChoose(void)
{
    u32 i;
    u8 title[64];

    HidePicture();
    HideMons();
    if (sHerd->mode == MODE_MATE)
    {
        Ranch_GetName(sHerd->first, gStringVar1);
        StringExpandPlaceholders(title, COMPOUND_STRING("WHO WITH {STR_VAR_1}?"));
    }
    else
    {
        StringCopy(title, sHerd->mode == MODE_ORDER ? COMPOUND_STRING("FOR THE ORDER") : sHerd->mode == MODE_SHOW ? COMPOUND_STRING("FOR THE SHOW") : COMPOUND_STRING("WHO'S FIRST?"));
    }
    DrawHeader(title, gText_EmptyString2);
    for (i = 0; i < ROWS && sHerd->top + i < sHerd->count; i++)
    {
        bool32 selected = (sHerd->top + i == sHerd->cursor);

        Panel(8, CHOOSE_Y + CHOOSE_STEP * i, 218, CHOOSE_STEP - 2, 4, selected);
        DrawChooseRow(i, sHerd->list[sHerd->top + i], CHOOSE_Y + CHOOSE_STEP * i, selected);
    }
    DrawScroll(230, CHOOSE_Y, CHOOSE_BOTTOM);
    if (sHerd->count != 0)
        DrawChooseTray(GetSelected());
    else if (sHerd->mode == MODE_ORDER)
        DrawTray(RANCH_WORK_NONE, NULL, COMPOUND_STRING("There's nobody like that in the herd"), COMPOUND_STRING("just now."), sBack, ARRAY_COUNT(sBack));
    else
        DrawTray(RANCH_WORK_NONE, NULL, COMPOUND_STRING("There's nobody else here."), NULL, sBack, ARRAY_COUNT(sBack));
}

// ---------------------------------------------------------------- the herd and the party

static void DrawList(void)
{
    u32 i;
    s32 y;
    bool32 selected;

    HidePicture();
    if (sHerd->tab == TAB_PAIRS)
    {
        DrawPairs();
        return;
    }
    DrawHeader(COMPOUND_STRING("THE HERD"), Number(COMPOUND_STRING("{STR_VAR_1}/{STR_VAR_2}"), Ranch_CountHerd(), Ranch_GetCapacity()));
    DrawTabs();
    for (i = 0; i < ROWS; i++)
    {
        RemoveSprite(&sHerd->goods[i]);
        RemoveSprite(&sHerd->eggs[i]);
        if (sHerd->top + i >= sHerd->count)
        {
            HideMon(i);
            continue;
        }
        y = ROW_Y + ROW_H * i;
        selected = (sHerd->top + i == sHerd->cursor);
        Panel(8, y, 218, ROW_H - 1, 4, selected);
        if (sHerd->tab == TAB_HERD)
            DrawHerdRow(i, sHerd->list[sHerd->top + i], y + 1, selected);
        else
            DrawPartyRow(i, sHerd->list[sHerd->top + i], y + 1, selected);
    }
    DrawScroll(230, ROW_Y, LIST_BOTTOM);
    if (sHerd->tab == TAB_HERD)
        DrawHerdTray();
    else
        DrawPartyTray();
}

// ---------------------------------------------------------------- one of them

static void DrawBar(s32 x, s32 y, s32 w, u32 part, u32 whole)
{
    s32 full = (w - 2) * part / whole;

    PhoneUI_RoundBox(WIN_BODY, x, y - 16, w, 8, 2, KIT_PANEL_DARK, KIT_INK, KIT_PANEL_SHADE, KIT_PANEL_DARK, TRUE);
    if (full > 2)
        PhoneUI_RoundBox(WIN_BODY, x, y - 16, full + 2, 8, 2, KIT_ACCENT, KIT_INK, KIT_ACCENT_LIGHT, KIT_ACCENT_DARK, TRUE);
}

static void DrawAnimalTray(u32 animal)
{
    static const struct Hint sHints[BUTTON_COUNT][2] =
    {
        [BUTTON_FEED]    = {{GLYPH_KEY_A, COMPOUND_STRING("Feed")},     {GLYPH_KEY_B, COMPOUND_STRING("Back")}},
        [BUTTON_BRUSH]   = {{GLYPH_KEY_A, COMPOUND_STRING("Brush")},    {GLYPH_KEY_B, COMPOUND_STRING("Back")}},
        [BUTTON_COLLECT] = {{GLYPH_KEY_A, COMPOUND_STRING("Collect")},  {GLYPH_KEY_B, COMPOUND_STRING("Back")}},
        [BUTTON_TAKE]    = {{GLYPH_KEY_A, COMPOUND_STRING("Take out")}, {GLYPH_KEY_B, COMPOUND_STRING("Back")}},
    };
    const struct RanchAnimal *state = &gSaveBlock3Ptr->ranch.animals[animal];
    u32 work = Ranch_GetAnimalsWork(animal);
    const u8 *title, *line1, *line2 = NULL;
    bool32 able = TRUE;

    switch (sHerd->button)
    {
    case BUTTON_FEED:
        title = Number(COMPOUND_STRING("Feed in the bin: {STR_VAR_1}"), gSaveBlock3Ptr->ranch.feed, 0);
        StringCopy(gStringVar3, title);
        title = gStringVar3;
        able = !state->fed && gSaveBlock3Ptr->ranch.feed != 0;
        if (state->fed)
            line1 = COMPOUND_STRING("It's had its feed for today.");
        else if (!able)
            line1 = COMPOUND_STRING("The bin's empty. Deng sells feed,"), line2 = COMPOUND_STRING("or you can make it from wheat.");
        else
            line1 = COMPOUND_STRING("One feed lasts it all day. It needs"), line2 = COMPOUND_STRING("that to make anything.");
        break;
    case BUTTON_BRUSH:
        title = COMPOUND_STRING("Brush");
        able = !state->brushed;
        if (state->brushed)
            line1 = COMPOUND_STRING("It's been brushed today, and it's"), line2 = COMPOUND_STRING("very pleased with itself.");
        else
            line1 = COMPOUND_STRING("Once a day. The better it knows"), line2 = COMPOUND_STRING("you, the more stars it'll have.");
        break;
    case BUTTON_COLLECT:
        able = state->produce != 0;
        title = COMPOUND_STRING("Collect");
        if (sJobs[work] != NULL)
        {
            title = sJobs[work];
            if (Ranch_IsYoung(animal))
                line1 = COMPOUND_STRING("It's only just hatched! It'll start"), line2 = COMPOUND_STRING("work in a day or two.");
            else if (work == RANCH_WORK_COMPANY)
                line1 = COMPOUND_STRING("It doesn't make anything, but it"), line2 = COMPOUND_STRING("gets along with nearly anybody.");
            else if (work == RANCH_WORK_HERDING)
                line1 = COMPOUND_STRING("It rounds the others up, so you can"), line2 = COMPOUND_STRING("collect from everybody at once.");
            else
                line1 = COMPOUND_STRING("There's no work like that here yet."), line2 = COMPOUND_STRING("It's happy just to be outside.");
        }
        else if (Ranch_IsYoung(animal))
        {
            line1 = COMPOUND_STRING("It's only just hatched! It'll start"), line2 = COMPOUND_STRING("work in a day or two.");
        }
        else if (!able)
        {
            line1 = COMPOUND_STRING("There's nothing to collect yet."), line2 = COMPOUND_STRING("Look in again tomorrow.");
        }
        else if (Ranch_GetWorkGood(work) != ALLOTMENT_GOOD_NONE)
        {
            line1 = COMPOUND_STRING("It goes into the farm store,"), line2 = COMPOUND_STRING("ready for the market.");
        }
        else
        {
            line1 = COMPOUND_STRING("It goes straight into the Bag.");
        }
        DrawTray(sJobs[work] == NULL ? work : RANCH_WORK_NONE, title, line1, line2, able ? sHints[BUTTON_COLLECT] : &sHints[BUTTON_COLLECT][1], 1 + able);
        return;
    default:
        title = COMPOUND_STRING("Take out");
        able = Ranch_CheckTake(animal) == RANCH_CAN_GO;
        switch (Ranch_CheckTake(animal))
        {
        case RANCH_CAN_GO:
            line1 = COMPOUND_STRING("It'll join your party, just as it is."), line2 = COMPOUND_STRING("You can bring it back any time.");
            if (Ranch_GetPairOf(animal) != RANCH_NONE)
                line2 = COMPOUND_STRING("It won't be in its pair any more.");
            break;
        case RANCH_STILL_DENGS:
            line1 = COMPOUND_STRING("It's still Deng's. Feed and brush"), line2 = COMPOUND_STRING("the pair of them on the same day.");
            break;
        default:
            line1 = COMPOUND_STRING("Your party's full.");
            break;
        }
        break;
    }
    DrawTray(RANCH_WORK_NONE, title, line1, line2, able ? sHints[sHerd->button] : &sHints[sHerd->button][1], 1 + able);
}

static void DrawAnimal(void)
{
    u32 i, animal = GetSelected(), species, work = Ranch_GetAnimalsWork(animal);
    struct BoxPokemon *mon = Ranch_GetMon(animal);
    const struct RanchAnimal *state = &gSaveBlock3Ptr->ranch.animals[animal];
    u8 name[POKEMON_NAME_BUFFER_SIZE];
    u8 *end;

    species = GetBoxMonData(mon, MON_DATA_SPECIES);
    HideMons();
    Ranch_GetName(animal, name);
    DrawHeader(name, Number(COMPOUND_STRING("Lv {STR_VAR_1}"), GetLevelFromBoxMonExp(mon), 0));
    Panel(6, 20, 92, 74, 4, FALSE);
    Disc(52, 49, 26, KIT_INK);
    Disc(52, 49, 25, KIT_WHITE);
    if (sHerd->front == MAX_SPRITES)
    {
        u32 spriteId = CreateMonPicSprite(species, GetBoxMonData(mon, MON_DATA_IS_SHINY), GetBoxMonData(mon, MON_DATA_PERSONALITY), TRUE, 52, 48, PICTURE_PALETTE, TAG_NONE);

        if (spriteId < MAX_SPRITES)
            sHerd->front = spriteId;
    }
    TextMiddle(52, 77, sInk[0], GetSpeciesName(species));
    Panel(104, 20, 130, 74, 4, FALSE);
    Text(112, 21, sSoft[0], COMPOUND_STRING("Quality"));
    Stars(168, 25, Ranch_GetStars(animal));
    Text(112, 39, sSoft[0], COMPOUND_STRING("Friendship"));
    DrawBar(170, 43, 56, GetBoxMonData(mon, MON_DATA_FRIENDSHIP), MAX_FRIENDSHIP);
    Text(112, 57, sSoft[0], COMPOUND_STRING("Today"));
    Tag(148, 59, 34, state->fed || state->hungry, state->hungry ? COMPOUND_STRING("Hungry") : COMPOUND_STRING("Fed"));
    Tag(186, 59, 42, state->brushed, COMPOUND_STRING("Brushed"));
    if (sJobs[work] != NULL)
    {
        Text(112, 75, sSoft[0], COMPOUND_STRING("Job"));
        Text(148, 75, sInk[0], sJobs[work]);
    }
    else
    {
        Text(112, 75, sSoft[0], COMPOUND_STRING("Ready"));
        if (state->produce != 0)
        {
            end = ConvertIntToDecimalStringN(gStringVar4, state->produce, STR_CONV_MODE_LEFT_ALIGN, 2);
            *end++ = CHAR_SPACE;
            StringCopy(end, Ranch_GetProduceName(work, state->produce));
            Text(148, 75, sInk[0], gStringVar4);
        }
        else
        {
            Text(148, 75, sSoft[0], !Ranch_IsYoung(animal) ? COMPOUND_STRING("Nothing yet") : state->daysToWork == 1 ? COMPOUND_STRING("Starts tomorrow") : COMPOUND_STRING("Starts in 2 days"));
        }
    }
    for (i = 0; i < BUTTON_COUNT; i++)
    {
        Panel(6 + 57 * i, 97, 55, 14, 4, i == sHerd->button);
        TextMiddle(6 + 57 * i + 27, 96, sInk[i == sHerd->button], sButtons[i]);
    }
    DrawAnimalTray(animal);
}

static void Redraw(void)
{
    FillWindowPixelBuffer(WIN_BODY, PIXEL_FILL(0));
    if (sHerd->mode == MODE_ANIMAL)
        DrawAnimal();
    else if (sHerd->mode == MODE_FIRST || sHerd->mode == MODE_MATE || sHerd->mode == MODE_ORDER || sHerd->mode == MODE_SHOW)
        DrawChoose();
    else
        DrawList();
    if (sHerd->mode == MODE_ACTIONS)
        DrawActions();
    CopyWindowToVram(WIN_BODY, COPYWIN_GFX);
}

// ---------------------------------------------------------------- input

static void ChangeTab(s32 by)
{
    PlaySE(SE_SELECT);
    sHerd->tab = (sHerd->tab + CountTabs() + by) % CountTabs();
    sHerd->cursor = sHerd->top = 0;
    HideMons();
    SetList();
    Redraw();
}

static void GoTo(u32 mode)
{
    sHerd->mode = mode;
    sHerd->cursor = sHerd->top = 0;
    HideMons();
    SetList();
    Redraw();
}

static void MoveCursor(s32 by)
{
    s32 row = sHerd->cursor + by;

    if (row < 0 || row >= sHerd->count)
        return;
    PlaySE(SE_SELECT);
    HidePicture();
    sHerd->leaveProduce = FALSE;
    MoveTo(row);
    Redraw();
}

// VAR_0x8005 stays out of it, as the script's waiting
static void LeaveSelected(void)
{
    u8 name[POKEMON_NAME_BUFFER_SIZE];

    if (Ranch_CheckMon(GetSelected()) != RANCH_CAN_COME)
    {
        PlaySE(SE_FAILURE);
        return;
    }
    GetMonData(GetPartyMon(GetSelected()), MON_DATA_NICKNAME, name);
    StringGet_Nickname(name);
    Ranch_LeaveMon(GetSelected());
    PlaySE(SE_SUCCESS);
    SetList();
    Redraw();
    StringCopy(gStringVar1, name);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} trotted off to have"));
    Say(RANCH_WORK_NONE, THEN_LIST, gStringVar4, COMPOUND_STRING("a look at its new home."));
}

static void TakeSelected(void)
{
    u32 animal = GetSelected();
    u8 name[POKEMON_NAME_BUFFER_SIZE];

    if (Ranch_CheckTake(animal) != RANCH_CAN_GO)
    {
        PlaySE(SE_FAILURE);
        return;
    }
    Ranch_Collect(animal);
    if (gSaveBlock3Ptr->ranch.animals[animal].produce != 0 && !sHerd->leaveProduce)
    {
        PlaySE(SE_FAILURE);
        sHerd->leaveProduce = TRUE;
        Redraw();
        Say(RANCH_WORK_NONE, THEN_ANIMAL, COMPOUND_STRING("There isn't room for what it's made."), COMPOUND_STRING("Take it out now, and that's lost."));
        return;
    }
    Ranch_GetName(animal, name);
    Ranch_TakeMon(animal);
    PlaySE(SE_SUCCESS);
    HidePicture();
    sHerd->leaveProduce = FALSE;
    sHerd->mode = MODE_LIST;
    SetList();
    Redraw();
    StringCopy(gStringVar1, name);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} joined your party!"));
    Say(RANCH_WORK_NONE, THEN_LIST, gStringVar4, NULL);
}

static void CollectSelected(void)
{
    u32 animal = GetSelected(), work = Ranch_GetAnimalsWork(animal), count, waiting = gSaveBlock3Ptr->ranch.animals[animal].produce;
    u8 *end;

    if (waiting == 0)
    {
        PlaySE(SE_FAILURE);
        return;
    }
    count = Ranch_Collect(animal);
    Redraw();
    if (count == 0)
    {
        PlaySE(SE_FAILURE);
        Say(work, THEN_ANIMAL, Ranch_GetWorkGood(work) != ALLOTMENT_GOOD_NONE ? COMPOUND_STRING("There's no room in the store.") : COMPOUND_STRING("There's no room in the Bag."), NULL);
        return;
    }
    PlaySE(SE_SUCCESS);
    end = ConvertIntToDecimalStringN(gStringVar4, count, STR_CONV_MODE_LEFT_ALIGN, 2);
    *end++ = CHAR_SPACE;
    StringCopy(StringCopy(end, Ranch_GetProduceName(work, count)), COMPOUND_STRING(" collected!"));
    Say(work, THEN_ANIMAL, gStringVar4, count == waiting ? NULL : COMPOUND_STRING("There wasn't room for the rest."));
}

static void CareForSelected(u32 care)
{
    if (Ranch_CareFor(GetSelected(), care) != RANCH_CARE_DONE)
    {
        PlaySE(SE_FAILURE);
        return;
    }
    PlaySE(care == RANCH_CARE_FEED ? SE_USE_ITEM : SE_M_CHARM);
    Redraw();
}

// Out, with something for the script to do: RANCH_SCREEN_*, and the number in the herd it's about
static void Leave(u32 result, u32 who)
{
    sHerd->result = result;
    sHerd->who = who;
    sHerd->exit = TRUE;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

// `nest` is NOBODY for an egg on its own
static void OpenActions(u32 nest, u32 egg)
{
    PlaySE(SE_SELECT);
    sHerd->nest = nest;
    sHerd->egg = egg;
    sHerd->action = sHerd->actionCount = 0;
    if (egg != NOBODY && Ranch_IsEggReady(egg))
        sHerd->actions[sHerd->actionCount++] = ACTION_HATCH;
    if (egg != NOBODY)
        sHerd->actions[sHerd->actionCount++] = ACTION_TAKE;
    if (nest != NOBODY && Ranch_GetParent(nest, 0) != NOBODY)
        sHerd->actions[sHerd->actionCount++] = ACTION_SPLIT;
    if (sHerd->actionCount == 1)
        sHerd->actions[sHerd->actionCount++] = ACTION_BACK;
    sHerd->mode = MODE_ACTIONS;
    Redraw();
}

static void TakeEgg(void)
{
    if (Ranch_CheckTake(sHerd->egg) != RANCH_CAN_GO)
    {
        PlaySE(SE_FAILURE);
        Say(RANCH_WORK_NONE, THEN_LIST, COMPOUND_STRING("Your party's full. There's no room for"), COMPOUND_STRING("an egg."));
        return;
    }
    Ranch_TakeMon(sHerd->egg);
    PlaySE(SE_SUCCESS);
    HideMons();
    sHerd->mode = MODE_LIST;
    SetList();
    Redraw();
    Say(RANCH_WORK_NONE, THEN_LIST, COMPOUND_STRING("You took the egg. It's lovely and"), COMPOUND_STRING("warm."));
}

static void HandleActions(void)
{
    if (JOY_NEW(B_BUTTON) || (JOY_NEW(A_BUTTON) && sHerd->actions[sHerd->action] == ACTION_BACK))
    {
        PlaySE(SE_SELECT);
        sHerd->mode = MODE_LIST;
        Redraw();
    }
    else if (JOY_NEW(A_BUTTON))
    {
        switch (sHerd->actions[sHerd->action])
        {
        case ACTION_HATCH:
            PlaySE(SE_SELECT);
            Leave(RANCH_SCREEN_HATCH, sHerd->egg);
            break;
        case ACTION_TAKE:
            TakeEgg();
            break;
        case ACTION_SPLIT:
            PlaySE(SE_SELECT);
            Ranch_SplitPair(sHerd->nest);
            sHerd->mode = MODE_LIST;
            SetList();
            Redraw();
            Say(RANCH_WORK_NONE, THEN_LIST, COMPOUND_STRING("They've gone back to the others."), NULL);
            break;
        }
    }
    else if (JOY_REPEAT(DPAD_LEFT) || JOY_REPEAT(DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        sHerd->action = (sHerd->action + (JOY_REPEAT(DPAD_RIGHT) ? 1 : sHerd->actionCount - 1)) % sHerd->actionCount;
        DrawActions();
    }
}

static void ChooseFirst(void)
{
    if (Ranch_CheckMate(GetSelected()) != RANCH_MATE_READY)
    {
        PlaySE(SE_FAILURE);
        return;
    }
    PlaySE(SE_SELECT);
    sHerd->first = GetSelected();
    GoTo(MODE_MATE);
}

static void ChooseMate(void)
{
    u32 mate = GetSelected(), first = sHerd->first;

    if (Ranch_CheckMate(mate) != RANCH_MATE_READY || !Ranch_SetPair(sHerd->nest, first, mate))
    {
        PlaySE(SE_FAILURE);
        return;
    }
    PlaySE(SE_M_CHARM);
    GoTo(MODE_LIST);
    MoveTo(sHerd->nest);
    Redraw();
    GetPairsName(sHerd->nest);
    StringCopy(gStringVar1, gStringVar4);
    Say(RANCH_WORK_NONE, THEN_LIST, gStringVar1, COMPOUND_STRING("went off to look at the straw."));
}

static void HandleChoose(void)
{
    if (JOY_NEW(A_BUTTON) && sHerd->count != 0)
    {
        if (sHerd->mode == MODE_FIRST)
        {
            ChooseFirst();
        }
        else if (sHerd->mode == MODE_MATE)
        {
            ChooseMate();
        }
        else if (sHerd->mode == MODE_SHOW ? RanchShow_Check(GetSelected()) <= RANCH_SHOW_NOT_BRUSHED : Ranch_CheckOrder(GetSelected()) == RANCH_ORDER_FITS)
        {
            PlaySE(SE_SELECT);
            Leave(RANCH_SCREEN_CHOSE, GetSelected());
        }
        else
        {
            PlaySE(SE_FAILURE);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (sHerd->mode == MODE_ORDER || sHerd->mode == MODE_SHOW)
            Leave(RANCH_SCREEN_CLOSED, 0);
        else
            GoTo(sHerd->mode == MODE_MATE ? MODE_FIRST : MODE_LIST);
    }
    else if (JOY_REPEAT(DPAD_UP))
        MoveCursor(-1);
    else if (JOY_REPEAT(DPAD_DOWN))
        MoveCursor(1);
}

static void HandleAnimal(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        switch (sHerd->button)
        {
        case BUTTON_FEED:
            CareForSelected(RANCH_CARE_FEED);
            break;
        case BUTTON_BRUSH:
            CareForSelected(RANCH_CARE_BRUSH);
            break;
        case BUTTON_COLLECT:
            CollectSelected();
            break;
        case BUTTON_TAKE:
            TakeSelected();
            break;
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sHerd->mode = MODE_LIST;
        sHerd->leaveProduce = FALSE;
        Redraw();
    }
    else if (JOY_REPEAT(DPAD_LEFT) || JOY_REPEAT(DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        sHerd->button = (sHerd->button + (JOY_REPEAT(DPAD_RIGHT) ? 1 : BUTTON_COUNT - 1)) % BUTTON_COUNT;
        Redraw();
    }
    else if (JOY_REPEAT(DPAD_UP))
        MoveCursor(-1);
    else if (JOY_REPEAT(DPAD_DOWN))
        MoveCursor(1);
}

static void HandleList(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        if (sHerd->count == 0)
            return;
        if (sHerd->tab == TAB_PARTY)
        {
            LeaveSelected();
            return;
        }
        if (sHerd->tab == TAB_PAIRS)
        {
            u32 nest = GetSelected();

            if (Ranch_GetNest(nest) == RANCH_NEST_EMPTY)
            {
                PlaySE(SE_SELECT);
                sHerd->nest = nest;
                GoTo(MODE_FIRST);
            }
            else
            {
                OpenActions(nest, Ranch_GetEgg(nest));
            }
            return;
        }
        if (Ranch_IsEgg(GetSelected()))
        {
            OpenActions(NOBODY, GetSelected());
            return;
        }
        PlaySE(SE_SELECT);
        sHerd->mode = MODE_ANIMAL;
        sHerd->button = BUTTON_FEED;
        Redraw();
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Leave(RANCH_SCREEN_CLOSED, 0);
    }
    else if (JOY_NEW(L_BUTTON) || JOY_NEW(DPAD_LEFT))
        ChangeTab(-1);
    else if (JOY_NEW(R_BUTTON) || JOY_NEW(DPAD_RIGHT))
        ChangeTab(1);
    else if (JOY_REPEAT(DPAD_UP))
        MoveCursor(-1);
    else if (JOY_REPEAT(DPAD_DOWN))
        MoveCursor(1);
}

// The paddock's drawn again before anybody can see it
static void FieldCB_BackFromHerd(void)
{
    Ranch_ShowAnimals();
    FieldCB_ContinueScript();
}

static void Close(u8 taskId)
{
    u32 i;

    DestroyTask(taskId);
    HidePicture();
    HideMons();
    gSpecialVar_Result = sHerd->result;
    if (sHerd->result != RANCH_SCREEN_CLOSED)
        gSpecialVar_0x8004 = sHerd->who;
    for (i = 0; i < ARRAY_COUNT(sHerd->goods); i++)
        RemoveSprite(&sHerd->goods[i]);
    FreeAllWindowBuffers();
    FREE_AND_SET_NULL(sHerd);
    Ranch_HerdChanged();
    gFieldCallback = FieldCB_BackFromHerd;
    SetMainCallback2(CB2_ReturnToField);
}

static void Task_Herd(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    if (sHerd->exit)
    {
        Close(taskId);
        return;
    }
    switch (sHerd->mode)
    {
    case MODE_LIST:
        HandleList();
        break;
    case MODE_ANIMAL:
        HandleAnimal();
        break;
    case MODE_ACTIONS:
        HandleActions();
        break;
    case MODE_FIRST:
    case MODE_MATE:
    case MODE_ORDER:
    case MODE_SHOW:
        HandleChoose();
        break;
    case MODE_MESSAGE:
        if (!JOY_NEW(A_BUTTON | B_BUTTON))
            break;
        PlaySE(SE_SELECT);
        sHerd->mode = (sHerd->then == THEN_ANIMAL) ? MODE_ANIMAL : MODE_LIST;
        SetList();
        Redraw();
        break;
    }
}
