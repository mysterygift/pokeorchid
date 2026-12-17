// Pokétopia Pass: a passport book that replaces the Frontier Pass.
// Design: dev_scripts/orchid_ui/DESIGN.md "Pokétopia Pass", mockups mock_pass.py, assets export_pass.py.
//
// Layers
//   BG0  two page windows (left / right page): parts blitted from parts.png + text      pr 0, pal 1
//   BG1  static spread art: the printed Pokétopia map (MAP, pal 2), or the inner-cover border + crest (pal 1)
//        and the pale photo backdrop (pal 2) on PASS                                    pr 1
//   BG2  the open book: leather, paper pages, gutter, security print, ribbon            pr 1, pal 0
//   BG3  Orchid grid backdrop, diagonal scroll                                           pr 3, pal 3
//   OBJ  index tabs (pr 1: between the pages, over the leather; under the cover OBJs), trainer photo (pr 1, cropped to its frame in software),
//        map markers / gold ring / brackets (pr 0), the new stamp landing on the page (pr 0, affine),
//        and the affine cover / page leaf: 2x3 OBJs sharing one matrix, pivot on the spine (pr 0, in front).
// Page turn: the content palettes fade to paper, a blank leaf flips over the spine, the new spread is swapped
// in while it is invisible, then fades back in. The book itself (pal 0) never fades.
// Stamps (look B, dev_scripts/orchid_ui/stamp_art.py) are parts in the page palette: slate ink = INK / INK_SOFT,
// gold ink = GOLD_DARK / GOLD, unearned = a faint PAPER_SHADE outline. A stamp you haven't seen yet lands on the
// page the first time the STAMPS spread opens (VAR_PASS_STAMPS_SEEN remembers which ones you have seen).
// Page text and parts go through a draw queue that runs within a per-frame time budget (a spread takes several
// frames to draw), so the leaf keeps flipping while the next spread is drawn; windows reach VRAM only when
// their page is complete.
#include "global.h"
#include "poketopia_pass.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "constants/vars.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "pokemon.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "trainer_card.h"
#include "trig.h"
#include "util.h"
#include "window.h"
#include "constants/flags.h"
#include "constants/orchid_ui.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/trainers.h"
#include "data/poketopia_pass.h"

static const u32 sBook_Gfx[] = INCGFX_U32("graphics/poketopia_pass/book.png", ".4bpp.smol");
static const u32 sBook_Tilemap[] = INCGFX_U32("graphics/poketopia_pass/book.bin", ".smolTM");
static const u32 sBookRight_Tilemap[] = INCGFX_U32("graphics/poketopia_pass/book_right.bin", ".smolTM");
static const u16 sBook_Pal[] = INCGFX_U16("graphics/poketopia_pass/book.pal", ".gbapal");
static const u16 sGrid_Pal[] = INCGFX_U16("graphics/poketopia_pass/grid.pal", ".gbapal");
static const u32 sMap_Gfx[] = INCGFX_U32("graphics/poketopia_pass/map.png", ".4bpp.smol");
static const u32 sMap_Tilemap[] = INCGFX_U32("graphics/poketopia_pass/map.bin", ".smolTM");
static const u32 sPhoto_Tilemap[] = INCGFX_U32("graphics/poketopia_pass/photo.bin", ".smolTM");
static const u16 sMap_Pal[] = INCGFX_U16("graphics/poketopia_pass/map.pal", ".gbapal");
static const u8 sParts_Gfx[] = INCGFX_U8("graphics/poketopia_pass/parts.png", ".4bpp");
static const u8 sCoverFront_Gfx[] = INCGFX_U8("graphics/poketopia_pass/cover_front.png", ".4bpp");
static const u8 sCoverInside_Gfx[] = INCGFX_U8("graphics/poketopia_pass/cover_inside.png", ".4bpp");
static const u8 sLeaf_Gfx[] = INCGFX_U8("graphics/poketopia_pass/leaf.png", ".4bpp");
static const u8 sTabs_Gfx[] = INCGFX_U8("graphics/poketopia_pass/tabs.png", ".4bpp");
static const u16 sTabs_Pal[] = INCGFX_U16("graphics/poketopia_pass/tabs.pal", ".gbapal");
static const u8 sCursor_Gfx[] = INCGFX_U8("graphics/poketopia_pass/cursor.png", ".4bpp");
static const u8 sMarkers_Gfx[] = INCGFX_U8("graphics/poketopia_pass/markers.png", ".4bpp");
static const u16 sMarkers_Pal[] = INCGFX_U16("graphics/poketopia_pass/markers.pal", ".gbapal");
static const u8 sStamps_Gfx[] = INCGFX_U8("graphics/poketopia_pass/stamps.png", ".4bpp");
static const u8 sHeadBrendan_Gfx[] = INCGFX_U8("graphics/pokenav/region_map/brendan_icon.png", ".4bpp");
static const u16 sHeadBrendan_Pal[] = INCGFX_U16("graphics/pokenav/region_map/brendan_icon.png", ".gbapal");
static const u8 sHeadMay_Gfx[] = INCGFX_U8("graphics/pokenav/region_map/may_icon.png", ".4bpp");
static const u16 sHeadMay_Pal[] = INCGFX_U16("graphics/pokenav/region_map/may_icon.png", ".gbapal");

// BG palettes
#define PAL_BOOK    0
#define PAL_PAGE    1   // a copy of the book palette that fades with the page content
#define PAL_MAP     2
#define PAL_GRID    3

#define TAG_BOOK        0x7B00  // cover front / cover inside / page leaf (one 320-tile slot, contents swapped)
#define TAG_TABS        0x7B01
#define TAG_TABS_GOLD   0x7B02
#define TAG_CURSOR      0x7B03  // gold ring + bracket corner (own palette: it fades with the content)
#define TAG_MARK_A      0x7B04
#define TAG_MARK_B      0x7B05
#define TAG_STAMP       0x7B06  // the stamp that lands (one 64x64 frame of stamps.png; the book palette)
#define TAG_HEAD        0x7B09
#define TAG_PHOTO       0x7B0A
#define TAG_BADGES_TOSA     0x7B0B
#define TAG_BADGES_SEVII    0x7B0C

#define BOOK_SLOT_SIZE  (64 * 320 / 2)
#define SEAM_OVERLAP    5       // Q8: 64 px * 5/256 = 1.25 px
#define DARK_RGB        RGB(2, 3, 5)

enum
{
    TAB_PASS,
    TAB_MAP,
    TAB_STAMPS,
    TAB_BADGES,
    TAB_COUNT,
};

enum
{
    WIN_LEFT,
    WIN_RIGHT,
};

enum
{
    SLOT_COVER_FRONT,
    SLOT_COVER_INSIDE,
    SLOT_LEAF,
};

enum
{
    STATE_OPEN_ZOOM,
    STATE_OPEN_SLIDE,
    STATE_OPEN_SWING,
    STATE_CONTENT_IN,
    STATE_IDLE,
    STATE_TURN_OUT,
    STATE_TURN_LEAF,
    STATE_TURN_IN,
    STATE_CLOSE_OUT,
    STATE_CLOSE_SWING,
    STATE_CLOSE_SHRINK,
    STATE_EXIT_FADE,
    STATE_CARD_FADE,
};

#define ZOOM_FRAMES     12
#define SLIDE_FRAMES    8
#define SWING_FRAMES    14
#define CONTENT_FRAMES  6
#define FADE_FRAMES     4
#define LEAF_FRAMES     14
#define CLOSE_OUT_FRAMES   3
#define CLOSE_SWING_FRAMES 12
#define SHRINK_FRAMES   8
#define GLIDE_FRAMES    6

#define COVER_X_CLOSED  (DISPLAY_WIDTH / 2 - PASS_COVER_W / 2)  // closed book, centred
#define COVER_X_DOCKED  (PASS_SPINE - 4)                        // closed book with its hinge on the spine
// trainer photo sprite top-left: centred on the frame, 4 px above it (mock_pass.spread_pass)
#define PHOTO_SPR_X (PASS_PHOTO_X + PASS_PHOTO_W / 2 - 32)
#define PHOTO_SPR_Y (PASS_PHOTO_Y - 4)
#define MAX_CONTENT_SPRITES 24
// BADGES: four to a row, Tosa's two rows over Sevii's two. The chosen one is drawn at twice its size on the right page
#define BADGE_REGIONS       2
#define BADGE_COLS          4
#define BADGE_BOX           22                      // the brackets around one
#define BADGE_TOP(region)   ((region) ? 86 : 28)    // a region's heading
#define BADGE_X(i)          (PASS_LPAGE_X0 + 8 + (i) % BADGE_COLS * 24)
#define BADGE_Y(i)          (BADGE_TOP((i) / NUM_BADGES) + 16 + (i) % NUM_BADGES / BADGE_COLS * 20)
#define BADGE_BIG_X         ((PASS_RPAGE_X0 + PASS_RPAGE_X1) / 2 + 1)
#define BADGE_BIG_Y         56
#define STAMP_TILES         (64 * 64 / 2)
#define THUD_LAND           4   // frame the stamp hits the page
#define THUD_FRAMES         22
#define MAX_OPS             72
#define STR_POOL_SIZE       640
#define QUEUE_BUDGET_LINES  110 // scanlines of work per frame (of 228)

enum
{
    OP_BLIT,
    OP_PRINT,
    OP_FILL,
    OP_CLEAR,
    OP_COPY,        // window -> VRAM
};

struct DrawOp
{
    u8 kind;
    u8 win;
    u8 a;           // part / font / fill colour
    s16 x, y;       // screen coordinates
    u16 w, h;
    const u8 *str;
    const u8 *colors;
};

struct PoketopiaPass
{
    u16 bg0Tilemap[32 * 32];
    u16 bg1Tilemap[32 * 32];
    u16 bg2Tilemap[32 * 32];
    u16 bg3Tilemap[32 * 32];
    void (*exitCallback)(void);
    u8 state;
    u8 frame;
    u8 tab;
    u8 nextTab;
    u8 gridTimer;
    u8 fadeCoeff;           // content palettes -> paper (0 = shown, 16 = blank page)
    u8 darkCoeff;           // cover / leaf palette -> dark
    bool8 turnForward;
    bool8 skipOpen;
    u8 slot;                // what the book slot holds (SLOT_*)
    const u8 *pendingSlotGfx;
    u8 bookIds[6];
    u8 bookMatrix;
    u8 tabIds[TAB_COUNT];
    u8 content[MAX_CONTENT_SPRITES];
    u8 contentCount;
    u8 photoId;
    u8 ringId;
    u8 bracketIds[4];
    u8 bigBadgeId;
    u8 bigBadgeMatrix;
    u8 shown[PASS_FACILITY_COUNT];   // stamp grade drawn on the STAMPS page (an unseen one lands later)
    u8 thudId;              // the landing stamp sprite, or MAX_SPRITES
    u8 thudFacility;
    u8 thudFrame;
    u8 thudMatrix;
    u8 thudCoeff;           // landing stamp palette -> paper
    u8 stampPal;
    u8 here;                // node index the player stands on, or 0xFF
    u8 cursor;
    u8 glideFrame;
    u16 restFrames;
    s16 curX, curY;         // cursor position (ring centre / bracket box top-left)
    s16 fromX, fromY;
    s16 toX, toY;
    u16 contentPalMask;     // OBJ palette slots that fade with the content (bits)
    u8 coverPal;
    // draw queue
    struct DrawOp ops[MAX_OPS];
    u8 opCount;
    u8 opHead;
    u16 poolUsed;
    u8 pool[STR_POOL_SIZE];
};

static EWRAM_DATA struct PoketopiaPass *sPass = NULL;
static EWRAM_DATA void (*sPassExitCallback)(void) = NULL;
static EWRAM_DATA u8 sPassLastTab = 0;          // 0 = not opened since power-on, else tab + 1
static EWRAM_DATA u8 sPassLastStamp = 0;
static EWRAM_DATA u8 sPassLastBadge = 0;

static void InitPass(bool32 skipOpen);
static void CB2_SetupPass(void);
static void CB2_Pass(void);
static void VBlankCB_Pass(void);
static void Task_Pass(u8 taskId);
static void DrawSpread(void);
static void ClearSpread(void);

// ---------------------------------------------------------------- templates
static const struct BgTemplate sBgTemplates[] =
{
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0 },
    { .bg = 1, .charBaseIndex = 2, .mapBaseIndex = 30, .screenSize = 0, .paletteMode = 0, .priority = 1, .baseTile = 0 },
    { .bg = 2, .charBaseIndex = 1, .mapBaseIndex = 29, .screenSize = 0, .paletteMode = 0, .priority = 1, .baseTile = 0 },
    { .bg = 3, .charBaseIndex = 1, .mapBaseIndex = 28, .screenSize = 0, .paletteMode = 0, .priority = 3, .baseTile = 0 },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_LEFT]  = { .bg = 0, .tilemapLeft = PASS_LWIN_X / 8, .tilemapTop = PASS_WIN_Y / 8, .width = 13, .height = 18, .paletteNum = PAL_PAGE, .baseBlock = 1 },
    [WIN_RIGHT] = { .bg = 0, .tilemapLeft = PASS_RWIN_X / 8, .tilemapTop = PASS_WIN_Y / 8, .width = 14, .height = 18, .paletteNum = PAL_PAGE, .baseBlock = 1 + 13 * 18 },
    DUMMY_WIN_TEMPLATE
};

static const u8 sColors_Header[] = {0, PC_WHITE, PC_LEATHER_DARK};
static const u8 sColors_Body[] = {0, PC_INK, PC_PAPER_SHADE};
static const u8 sColors_Label[] = {0, PC_LEATHER, PC_PRINT};
static const u8 sColors_Title[] = {0, PC_LEATHER_DARK, PC_PRINT};
static const u8 sColors_Soft[] = {0, PC_INK_SOFT, 0};
static const u8 sColors_Faint[] = {0, PC_PAPER_DARK, 0};
static const u8 sColors_Name[] = {0, PC_NAME_FG, PC_NAME_SH};
static const u8 sColors_OnGold[] = {0, PC_INK, PC_GOLD_DARK};

static const u8 sText_Poketopia[] = _("POKéTOPIA");
static const u8 sText_Pass[] = _("PASS");
static const u8 sText_Stamps[] = _("STAMPS");
static const u8 *const sText_Admits[] = {
    COMPOUND_STRING("This pass admits"), COMPOUND_STRING("the bearer to the"), COMPOUND_STRING("Tosa Battle Park."),
};
static const u8 sText_PassTitle[] = _("POKéTOPIA PASS");
static const u8 sText_Tosa[] = _("TOSA");
static const u8 sText_Name[] = _("NAME");
static const u8 sText_IdNo[] = _("ID No.");
static const u8 sText_Bp[] = _(" BP");
static const u8 sText_Of12[] = _("/12");
static const u8 sText_TrainerCard[] = _("Permit");
static const u8 sText_MrzHead[] = _("P<TOSA");
static const u8 sText_Brain[] = _("BRAIN");
static const u8 sText_YouAreHere[] = _("You are here");
static const u8 sText_TosaRail[] = _("Tosa Rail");
static const u8 sText_Unknown[] = _("???");
static const u8 sText_BeatBrain[] = _("Beat the Brain");
static const u8 sText_Rematch[] = _("Win a rematch");
static const u8 sText_Badges[] = _("BADGES");
static const u8 sText_Of8[] = _("/8");

struct PassBadge
{
    const u8 *name;
    const u8 *leader;
    const u8 *place;
};

static const u8 *const sBadgeRegions[BADGE_REGIONS] = { COMPOUND_STRING("TOSA"), COMPOUND_STRING("SEVII") };

static const struct PassBadge sBadges[BADGE_REGIONS * NUM_BADGES] =
{
    { COMPOUND_STRING("ORCHID"),   COMPOUND_STRING("Hana"),     COMPOUND_STRING("Timah") },
    { COMPOUND_STRING("TRIUMPH"),  COMPOUND_STRING("Meru"),     COMPOUND_STRING("Faber") },
    { COMPOUND_STRING("BELL"),     COMPOUND_STRING("Maria"),    COMPOUND_STRING("Bura") },
    { COMPOUND_STRING("TECTONIC"), COMPOUND_STRING("Tork"),     COMPOUND_STRING("Moongrove") },
    { COMPOUND_STRING("LAMP"),     COMPOUND_STRING("Mo"),       COMPOUND_STRING("Senoko") },
    { COMPOUND_STRING("PEARL"),    COMPOUND_STRING("Marina"),   COMPOUND_STRING("Corral") },
    { COMPOUND_STRING("PLAIN"),    COMPOUND_STRING("Larry"),    COMPOUND_STRING("Changu") },
    { COMPOUND_STRING("FROST"),    COMPOUND_STRING("Frea"),     COMPOUND_STRING("Inka") },
    { COMPOUND_STRING("ALLOY"),    COMPOUND_STRING("Celio"),    COMPOUND_STRING("One Island") },
    { COMPOUND_STRING("MIRAGE"),   COMPOUND_STRING("Lostelle"), COMPOUND_STRING("Two Island") },
    { COMPOUND_STRING("BRAMBLE"),  COMPOUND_STRING("Janine"),   COMPOUND_STRING("Three Island") },
    { COMPOUND_STRING("TUNDRA"),   COMPOUND_STRING("Lorelei"),  COMPOUND_STRING("Four Island") },
    { COMPOUND_STRING("WISP"),     COMPOUND_STRING("Morty"),    COMPOUND_STRING("Five Island") },
    { COMPOUND_STRING("CHITIN"),   COMPOUND_STRING("Lucy"),     COMPOUND_STRING("Six Island") },
    { COMPOUND_STRING("MONOLITH"), COMPOUND_STRING("Crag"),     COMPOUND_STRING("Seven Island") },
    { COMPOUND_STRING("APEX"),     COMPOUND_STRING("Lance"),    COMPOUND_STRING("Navel Rock") },
};
STATIC_ASSERT(NUM_SEVII_BADGES == NUM_BADGES, PassBadgeRegionsAreTheSameSize);

// ---------------------------------------------------------------- sprites
static const struct OamData sOam_64x64 = { .shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 0 };
static const struct OamData sOam_64x32 = { .shape = SPRITE_SHAPE(64x32), .size = SPRITE_SIZE(64x32), .priority = 0 };
static const struct OamData sOam_32x32 = { .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 0 };
static const struct OamData sOam_Tab = { .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 1 };
static const struct OamData sOam_16x16 = { .shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 0 };
static const struct OamData sOam_8x8 = { .shape = SPRITE_SHAPE(8x8), .size = SPRITE_SIZE(8x8), .priority = 0 };
static const struct OamData sOam_Photo = { .shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 1 };
static const struct OamData sOam_BigBadge = { .shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 0,
    .affineMode = ST_OAM_AFFINE_DOUBLE };
static const struct OamData sOam_Thud = { .shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 0,
    .affineMode = ST_OAM_AFFINE_DOUBLE };

#define FRAME_ANIM(n, t) static const union AnimCmd sAnim_##n[] = { ANIMCMD_FRAME(t, 0), ANIMCMD_END };
FRAME_ANIM(T0, 0) FRAME_ANIM(T16, 16) FRAME_ANIM(T32, 32) FRAME_ANIM(T64, 64) FRAME_ANIM(T128, 128)
FRAME_ANIM(T48, 48) FRAME_ANIM(T80, 80) FRAME_ANIM(T96, 96) FRAME_ANIM(T112, 112) FRAME_ANIM(T192, 192) FRAME_ANIM(T256, 256) FRAME_ANIM(T288, 288)
static const union AnimCmd *const sAnims_Book[] = { sAnim_T0, sAnim_T64, sAnim_T128, sAnim_T192, sAnim_T256, sAnim_T288 };
// PASS / MAP / STAMPS / BADGES, then the same, 3 px longer (selected)
static const union AnimCmd *const sAnims_Tabs[TAB_COUNT * 2] = { sAnim_T0, sAnim_T16, sAnim_T32, sAnim_T48, sAnim_T64, sAnim_T80, sAnim_T96, sAnim_T112 };

// the 2x3 group that makes up the cover / leaf (sprite top-left inside the 128x160 art, size)
static const u8 sBookCells[6][4] = { {0, 0, 64, 64}, {64, 0, 64, 64}, {0, 64, 64, 64}, {64, 64, 64, 64}, {0, 128, 64, 32}, {64, 128, 64, 32} };

#define SIMPLE_TEMPLATE(name, tag, pal, oamData, animTable) \
static const struct SpriteTemplate name = { .tileTag = tag, .paletteTag = pal, .oam = oamData, .anims = animTable, \
    .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy }

SIMPLE_TEMPLATE(sTemplate_Book64, TAG_BOOK, TAG_BOOK, &sOam_64x64, sAnims_Book);
SIMPLE_TEMPLATE(sTemplate_Book32, TAG_BOOK, TAG_BOOK, &sOam_64x32, sAnims_Book);
SIMPLE_TEMPLATE(sTemplate_Tab, TAG_TABS, TAG_TABS, &sOam_Tab, sAnims_Tabs);
SIMPLE_TEMPLATE(sTemplate_Ring, TAG_CURSOR, TAG_CURSOR, &sOam_32x32, gDummySpriteAnimTable);
SIMPLE_TEMPLATE(sTemplate_Bracket, TAG_CURSOR, TAG_CURSOR, &sOam_8x8, gDummySpriteAnimTable);
SIMPLE_TEMPLATE(sTemplate_Marker, TAG_MARK_A, TAG_MARK_A, &sOam_16x16, gDummySpriteAnimTable);
SIMPLE_TEMPLATE(sTemplate_Badge, TAG_BADGES_TOSA, TAG_BADGES_TOSA, &sOam_16x16, gDummySpriteAnimTable);
SIMPLE_TEMPLATE(sTemplate_BigBadge, TAG_BADGES_TOSA, TAG_BADGES_TOSA, &sOam_BigBadge, gDummySpriteAnimTable);
SIMPLE_TEMPLATE(sTemplate_Thud, TAG_STAMP, TAG_STAMP, &sOam_Thud, gDummySpriteAnimTable);
SIMPLE_TEMPLATE(sTemplate_Head, TAG_HEAD, TAG_HEAD, &sOam_16x16, gDummySpriteAnimTable);
SIMPLE_TEMPLATE(sTemplate_Photo, TAG_PHOTO, TAG_PHOTO, &sOam_Photo, gDummySpriteAnimTable);

// ---------------------------------------------------------------- maths (Q8)
static s32 EaseOut(s32 t)
{
    s32 u = 256 - t;
    return 256 - u * u * u / 65536;
}

static s32 EaseInOut(s32 t)
{
    return t * t * (768 - 2 * t) / 65536;
}

static s32 SinPi(s32 t) // sin(pi * t), t and result Q8
{
    return gSineTable[(t / 2) & 0xFF];
}

static s32 FrameT(u32 f, u32 n)
{
    return (s32)(f * 256 / n);
}

// ---------------------------------------------------------------- stamps
// Grades double as part offsets: stampPart / miniPart + SYM_* (the vanilla symbol flags back them).
enum { SYM_NONE, SYM_SILVER, SYM_GOLD };

static u32 SymbolState(u32 facility)
{
    if (FlagGet(sPassFacilities[facility].goldFlag))
        return SYM_GOLD;
    if (FlagGet(sPassFacilities[facility].silverFlag))
        return SYM_SILVER;
    return SYM_NONE;
}

// grade the player has already seen on the STAMPS page (bit f = silver, bit 8 + f = gold)
static u32 SeenState(u32 facility)
{
    u16 seen = VarGet(VAR_PASS_STAMPS_SEEN);
    if (seen & (1 << (8 + facility)))
        return SYM_GOLD;
    if (seen & (1 << facility))
        return SYM_SILVER;
    return SYM_NONE;
}

static void MarkSeen(u32 facility, u32 state)
{
    u16 seen = VarGet(VAR_PASS_STAMPS_SEEN);
    if (state >= SYM_SILVER)
        seen |= 1 << facility;
    if (state >= SYM_GOLD)
        seen |= 1 << (8 + facility);
    VarSet(VAR_PASS_STAMPS_SEEN, seen);
}

static u32 SymbolPoints(void)
{
    u32 i, n = 0;
    for (i = 0; i < PASS_FACILITY_COUNT; i++)
        n += SymbolState(i);
    return n;
}

// ---------------------------------------------------------------- badges (0 to 7 Tosa's, 8 to 15 Sevii's)
static bool32 HasBadge(u32 i)
{
    return FlagGet(i < NUM_BADGES ? FLAG_BADGE01_GET + i : FLAG_SEVII_BADGE01_GET + i - NUM_BADGES);
}

static u32 CountBadges(u32 region)
{
    u32 i, n = 0;
    for (i = 0; i < NUM_BADGES; i++)
        n += HasBadge(region * NUM_BADGES + i);
    return n;
}

// Sevii's half of the page stays out of sight until the first of its Badges, as it does on the Permit
static u32 CountBadgesShown(void)
{
    return CountBadges(1) ? BADGE_REGIONS * NUM_BADGES : NUM_BADGES;
}

static u32 PlayerTrainerId(void)
{
    return gSaveBlock2Ptr->playerTrainerId[0] | (gSaveBlock2Ptr->playerTrainerId[1] << 8);
}

// ---------------------------------------------------------------- page window drawing (screen coordinates)
static s32 WinX(u32 win, s32 x)
{
    return x - (win == WIN_LEFT ? PASS_LWIN_X : PASS_RWIN_X);
}

// ---------------------------------------------------------------- draw queue
static struct DrawOp *NewOp(u32 kind, u32 win)
{
    struct DrawOp *op;
    if (sPass->opCount >= MAX_OPS)
        return NULL;
    op = &sPass->ops[sPass->opCount++];
    memset(op, 0, sizeof(*op));
    op->kind = kind;
    op->win = win;
    return op;
}

static void QueueReset(void)
{
    sPass->opCount = sPass->opHead = 0;
    sPass->poolUsed = 0;
}

static bool32 QueueBusy(void)
{
    return sPass->opHead < sPass->opCount;
}

static void BlitPart(u32 win, u32 part, s32 x, s32 y)
{
    struct DrawOp *op = NewOp(OP_BLIT, win);
    if (op != NULL)
    {
        op->a = part;
        op->x = x;
        op->y = y;
    }
}

static void BlitPartCentred(u32 win, u32 part, s32 x, s32 y, s32 w, s32 h)
{
    const u16 *p = sPassParts[part];
    BlitPart(win, part, x + (w - p[2] + 1) / 2, y + (h - p[3] + 1) / 2);
}

static void Print(u32 win, u32 font, s32 x, s32 y, const u8 *colors, const u8 *str)
{
    u32 len = StringLength(str) + 1;
    struct DrawOp *op;

    if (sPass->poolUsed + len > STR_POOL_SIZE)
        return;
    op = NewOp(OP_PRINT, win);
    if (op == NULL)
        return;
    StringCopy(&sPass->pool[sPass->poolUsed], str);
    op->str = &sPass->pool[sPass->poolUsed];
    sPass->poolUsed += len;
    op->a = font;
    op->x = x;
    op->y = y;
    op->colors = colors;
}

static void FillRect(u32 win, u32 color, s32 x, s32 y, s32 w, s32 h)
{
    struct DrawOp *op = NewOp(OP_FILL, win);
    if (op != NULL)
    {
        op->a = color;
        op->x = x;
        op->y = y;
        op->w = w;
        op->h = h;
    }
}

static void ClearPage(u32 win)
{
    NewOp(OP_CLEAR, win);
}

static void CopyPage(u32 win)
{
    NewOp(OP_COPY, win);
}

static void PrintCentred(u32 win, u32 font, s32 cx, s32 y, const u8 *colors, const u8 *str)
{
    Print(win, font, cx - GetStringWidth(font, str, 0) / 2, y, colors, str);
}

static void PrintRight(u32 win, u32 font, s32 right, s32 y, const u8 *colors, const u8 *str)
{
    Print(win, font, right - GetStringWidth(font, str, 0), y, colors, str);
}

// "a\nb\nc" printed one line at a time, `pitch` px apart
static void PrintLines(u32 win, u32 font, s32 x, s32 y, s32 pitch, const u8 *colors, const u8 *str)
{
    u8 line[64];
    u32 n;

    while (*str != EOS)
    {
        for (n = 0; *str != EOS && *str != CHAR_NEWLINE && n < sizeof(line) - 1; n++)
            line[n] = *str++;
        line[n] = EOS;
        Print(win, font, x, y, colors, line);
        y += pitch;
        if (*str == CHAR_NEWLINE)
            str++;
    }
}

static void DrawHeader(u32 win, u32 pict, const u8 *title)
{
    s32 x = (win == WIN_LEFT) ? PASS_LPAGE_X0 + 3 : PASS_RPAGE_X0 + 4;
    u32 font = (GetStringWidth(FONT_NORMAL, title, 0) <= PASS_RPAGE_X1 - PASS_RPAGE_X0 - 31) ? FONT_NORMAL : FONT_NARROW;

    BlitPart(win, win == WIN_LEFT ? PART_HDR_L : PART_HDR_R, x, 12);
    BlitPartCentred(win, pict, x + 1, 13, 16, 13);
    Print(win, font, x + 21, 11, sColors_Header, title);
}

static void DrawCap(u32 win, u32 part, u32 pict, s32 x, s32 y)
{
    BlitPart(win, part, x, y);
    BlitPartCentred(win, pict, x + 1, y + 1, 18, sPassParts[part][3] - 2);
}

// ---------------------------------------------------------------- content sprites
static u8 AddContentSprite(const struct SpriteTemplate *template, s32 x, s32 y, u8 subpriority)
{
    u8 id = CreateSprite(template, x, y, subpriority);
    if (id != MAX_SPRITES && sPass->contentCount < MAX_CONTENT_SPRITES)
        sPass->content[sPass->contentCount++] = id;
    return id;
}

static void SetSpriteFrame(u8 id, u32 tileOffset, u16 tag)
{
    if (id == MAX_SPRITES)
        return;
    gSprites[id].oam.tileNum = GetSpriteTileStartByTag(gSprites[id].template->tileTag) + tileOffset;
    gSprites[id].oam.paletteNum = IndexOfSpritePaletteTag(tag);
}

static void DestroyContentSprites(void)
{
    u32 i;
    for (i = 0; i < sPass->contentCount; i++)
        DestroySprite(&gSprites[sPass->content[i]]);
    sPass->contentCount = 0;
    if (sPass->photoId != MAX_SPRITES)
        DestroySprite(&gSprites[sPass->photoId]);
    sPass->photoId = MAX_SPRITES;
    sPass->ringId = MAX_SPRITES;
    if (sPass->bigBadgeId != MAX_SPRITES)
        FreeOamMatrix(sPass->bigBadgeMatrix);
    sPass->bigBadgeId = MAX_SPRITES;
    memset(sPass->bracketIds, MAX_SPRITES, sizeof(sPass->bracketIds));
}

// ---------------------------------------------------------------- cursor
static void CursorTarget(u32 c, s16 *x, s16 *y)
{
    if (sPass->tab == TAB_MAP)
    {
        *x = sPassNodes[c][0];
        *y = sPassNodes[c][1];
    }
    else if (sPass->tab == TAB_BADGES)
    {
        *x = BADGE_X(c) - (BADGE_BOX - 16) / 2;
        *y = BADGE_Y(c) - (BADGE_BOX - 16) / 2;
    }
    else
    {
        *x = sPassCells[c][0] - 2;
        *y = sPassCells[c][1] - 2;
    }
}

static void UpdateCursorSprites(void)
{
    s32 x = sPass->curX, y = sPass->curY;

    if (sPass->ringId != MAX_SPRITES)
    {
        s32 bob = (sPass->glideFrame >= GLIDE_FRAMES && (sPass->restFrames / 8) % 2 == 1) ? 1 : 0;
        gSprites[sPass->ringId].x = x;
        gSprites[sPass->ringId].y = y - bob;
    }
    if (sPass->bracketIds[0] != MAX_SPRITES)
    {
        s32 w = PASS_CELL_W + 4, h = PASS_CELL_H + 4;
        if (sPass->tab == TAB_BADGES)
            w = h = BADGE_BOX;
        gSprites[sPass->bracketIds[0]].x = x + 4;
        gSprites[sPass->bracketIds[0]].y = y + 4;
        gSprites[sPass->bracketIds[1]].x = x + w - 8 + 4;
        gSprites[sPass->bracketIds[1]].y = y + 4;
        gSprites[sPass->bracketIds[2]].x = x + 4;
        gSprites[sPass->bracketIds[2]].y = y + h - 8 + 4;
        gSprites[sPass->bracketIds[3]].x = x + w - 8 + 4;
        gSprites[sPass->bracketIds[3]].y = y + h - 8 + 4;
    }
}

static void SnapCursor(void)
{
    CursorTarget(sPass->cursor, &sPass->toX, &sPass->toY);
    sPass->curX = sPass->fromX = sPass->toX;
    sPass->curY = sPass->fromY = sPass->toY;
    sPass->glideFrame = GLIDE_FRAMES;
    sPass->restFrames = 0;
    UpdateCursorSprites();
}

static void GlideCursorTo(u32 c)
{
    sPass->fromX = sPass->curX;
    sPass->fromY = sPass->curY;
    sPass->cursor = c;
    CursorTarget(c, &sPass->toX, &sPass->toY);
    sPass->glideFrame = 0;
    sPass->restFrames = 0;
}

static void StepCursor(void)
{
    if (sPass->glideFrame < GLIDE_FRAMES)
    {
        s32 t;
        sPass->glideFrame++;
        t = EaseOut(FrameT(sPass->glideFrame, GLIDE_FRAMES));
        sPass->curX = sPass->fromX + (sPass->toX - sPass->fromX) * t / 256;
        sPass->curY = sPass->fromY + (sPass->toY - sPass->fromY) * t / 256;
    }
    else if (sPass->restFrames < 0xFFFF)
    {
        sPass->restFrames++;
    }
    UpdateCursorSprites();
}

static void ExecOp(struct DrawOp *op)
{
    const u16 *p;

    switch (op->kind)
    {
    case OP_BLIT:
        p = sPassParts[op->a];
        BlitBitmapRectToWindow(op->win, sParts_Gfx, p[0], p[1], PASS_PARTS_W, PASS_PARTS_H,
                               WinX(op->win, op->x), op->y - PASS_WIN_Y, p[2], p[3]);
        break;
    case OP_PRINT:
        AddTextPrinterParameterized3(op->win, op->a, WinX(op->win, op->x), op->y - PASS_WIN_Y, op->colors, TEXT_SKIP_DRAW, op->str);
        break;
    case OP_FILL:
        FillWindowPixelRect(op->win, PIXEL_FILL(op->a), WinX(op->win, op->x), op->y - PASS_WIN_Y, op->w, op->h);
        break;
    case OP_CLEAR:
        FillWindowPixelBuffer(op->win, PIXEL_FILL(0));
        break;
    case OP_COPY:
        CopyWindowToVram(op->win, COPYWIN_GFX);
        break;
    }
}

// Runs queued ops until the frame's budget is spent (at least one op a frame).
static void ProcessDrawQueue(bool32 flush)
{
    u32 start = REG_VCOUNT;

    while (QueueBusy())
    {
        ExecOp(&sPass->ops[sPass->opHead++]);
        if (!flush && (REG_VCOUNT + 228 - start) % 228 > QUEUE_BUDGET_LINES)
            break;
    }
    if (!QueueBusy())
        QueueReset();
}

// ---------------------------------------------------------------- spreads
static void DrawPassSpread(void)
{
    u8 buf[32];
    u32 id = PlayerTrainerId(), serial = id * 7 % 1000000, i, n;
    s32 cx = (PASS_LPAGE_X0 + PASS_LPAGE_X1) / 2, sx = cx - (6 * 8 - 2) / 2;
    s32 fx = PASS_PHOTO_X, fy = PASS_PHOTO_Y, fw = PASS_PHOTO_W, fh = PASS_PHOTO_H, tx = fx + fw + 6;
    s32 rx0 = PASS_RPAGE_X0, rx1 = PASS_RPAGE_X1;

    // left: inner cover, perforated serial, crest
    for (i = 0, n = 100000; i < 6; i++, n /= 10)
        BlitPart(WIN_LEFT, PART_DIG_0 + serial / n % 10, sx + i * 8, 15);
    PrintCentred(WIN_LEFT, FONT_NORMAL, cx, 72, sColors_Title, sText_Poketopia);
    PrintCentred(WIN_LEFT, FONT_NORMAL, cx, 86, sColors_Label, sText_Pass);
    for (i = 0; i < ARRAY_COUNT(sText_Admits); i++)
        PrintCentred(WIN_LEFT, FONT_SMALL, cx, 104 + i * 11, sColors_Soft, sText_Admits[i]);

    // right: data page
    Print(WIN_RIGHT, FONT_SMALL, rx0 + 7, 9, sColors_Label, sText_PassTitle);
    PrintRight(WIN_RIGHT, FONT_SMALL, rx1 - 6, 9, sColors_Label, sText_Tosa);
    FillRect(WIN_RIGHT, PC_INK, fx - 1, fy - 1, fw + 2, 1);
    FillRect(WIN_RIGHT, PC_INK, fx - 1, fy + fh, fw + 2, 1);
    FillRect(WIN_RIGHT, PC_INK, fx - 1, fy, 1, fh);
    FillRect(WIN_RIGHT, PC_INK, fx + fw, fy, 1, fh);
    Print(WIN_RIGHT, FONT_SMALL, tx, fy - 4, sColors_Label, sText_Name);
    Print(WIN_RIGHT, FONT_NORMAL, tx, fy + 4, sColors_Name, gSaveBlock2Ptr->playerName);
    Print(WIN_RIGHT, FONT_SMALL, tx, fy + 20, sColors_Label, sText_IdNo);
    ConvertIntToDecimalStringN(buf, id, STR_CONV_MODE_LEADING_ZEROS, 5);
    Print(WIN_RIGHT, FONT_NORMAL, tx, fy + 28, sColors_Body, buf);

    DrawCap(WIN_RIGHT, PART_CAP15, PART_PICT_BP, rx0 + 6, 78);
    DrawCap(WIN_RIGHT, PART_CAP15, PART_PICT_STAMP, rx0 + 6, 95);
    StringCopy(ConvertIntToDecimalStringN(buf, gSaveBlock2Ptr->frontier.battlePoints, STR_CONV_MODE_LEFT_ALIGN, 5), sText_Bp);
    PrintRight(WIN_RIGHT, FONT_NORMAL, rx1 - 9, 77, sColors_Body, buf);
    StringCopy(ConvertIntToDecimalStringN(buf, SymbolPoints(), STR_CONV_MODE_LEFT_ALIGN, 2), sText_Of12);
    PrintRight(WIN_RIGHT, FONT_NORMAL, rx1 - 9, 94, sColors_Body, buf);

    // the page's only hotspot
    BlitPart(WIN_RIGHT, PART_BTN_SEL, rx0 + 6, 112);
    Print(WIN_RIGHT, FONT_NORMAL, rx0 + 6 + 5 + 11, 111, sColors_OnGold, sText_TrainerCard);

    // machine-readable zone (13 characters)
    StringCopy(buf, sText_MrzHead);
    StringAppend(buf, gSaveBlock2Ptr->playerName);
    for (n = StringLength(buf); n < 13; n++)
        buf[n] = CHAR_LESS_THAN;
    buf[13] = EOS;
    Print(WIN_RIGHT, FONT_SMALL, rx0 + 8, 124, sColors_Soft, buf);
    ConvertIntToDecimalStringN(buf, id, STR_CONV_MODE_LEADING_ZEROS, 5);
    buf[5] = buf[6] = CHAR_LESS_THAN;
    ConvertIntToDecimalStringN(buf + 7, gSaveBlock2Ptr->frontier.battlePoints % 10000, STR_CONV_MODE_LEADING_ZEROS, 4);
    for (n = 11; n < 13; n++)
        buf[n] = CHAR_LESS_THAN;
    buf[13] = EOS;
    Print(WIN_RIGHT, FONT_SMALL, rx0 + 8, 132, sColors_Soft, buf);

    // trainer photo: front pic OBJ behind the book, showing through the hole
    sPass->photoId = CreateSprite(&sTemplate_Photo, PHOTO_SPR_X + 32, PHOTO_SPR_Y + 32, 10);
}

static void DrawMapDetails(void)
{
    const struct PassNodeInfo *info = &sPassNodeInfo[sPass->cursor];
    s32 rx0 = PASS_RPAGE_X0;
    u32 k;

    ClearPage(WIN_RIGHT);
    DrawHeader(WIN_RIGHT, info->pict, info->name);
    PrintLines(WIN_RIGHT, FONT_NARROW, rx0 + 7, 30, 13, sColors_Body, info->desc);
    if (info->facility >= 0)
    {
        u32 st = SymbolState(info->facility);
        DrawCap(WIN_RIGHT, PART_CAP30, PART_PICT_STAMP, rx0 + 6, 72);
        for (k = 0; k < 2; k++)
        {
            bool32 have = (st == SYM_GOLD) || (st == SYM_SILVER && k == 0);
            // a small stamp (no name) for the silver and the gold grade, faint until earned
            BlitPart(WIN_RIGHT, sPassFacilities[info->facility].miniPart + (have ? SYM_SILVER + k : SYM_NONE),
                     rx0 + 31 + k * 30, 72 + 5);
        }
        DrawCap(WIN_RIGHT, PART_CAP30, PART_PICT_BRAIN, rx0 + 6, 106);
        Print(WIN_RIGHT, FONT_SMALL, rx0 + 30, 104, sColors_Label, sText_Brain);
        Print(WIN_RIGHT, FONT_NARROW, rx0 + 30, 115, sColors_Body, sPassFacilities[info->facility].brain);
    }
    else
    {
        s32 y = 72;
        if (sPass->cursor == sPass->here)
        {
            BlitPart(WIN_RIGHT, PART_GOLD15, rx0 + 6, 72);
            Print(WIN_RIGHT, FONT_NARROW, rx0 + 12, 71, sColors_OnGold, sText_YouAreHere);
            y = 90;
        }
        if (info->place == PASS_PLACE_GATE || info->place == PASS_PLACE_CORRAL)
        {
            DrawCap(WIN_RIGHT, PART_CAP15, PART_PICT_RAIL, rx0 + 6, y);
            Print(WIN_RIGHT, FONT_NARROW, rx0 + 30, y - 1, sColors_Body, sText_TosaRail);
        }
    }
    CopyPage(WIN_RIGHT);
}

static void DrawMapSpread(void)
{
    u32 i;
    u8 id;

    DrawHeader(WIN_LEFT, PART_PICT_MAP, sText_Poketopia);
    for (i = 0; i < PASS_NODE_COUNT; i++)
    {
        id = AddContentSprite(&sTemplate_Marker, sPassNodes[i][0], sPassNodes[i][1], 3);
        SetSpriteFrame(id, sPassNodeFrame[i] * 4, sPassNodes[i][2] ? TAG_MARK_B : TAG_MARK_A);
    }
    // the Battle Market sits off the island: a chevron on the map edge points along the rail line
    id = AddContentSprite(&sTemplate_Marker, PASS_MAP_X + 1 + 8, sPassNodes[PASS_NODE_COUNT - 1][1] - 5 + 8, 2);
    SetSpriteFrame(id, PASS_CHEVRON_FRAME * 4, TAG_MARK_A);
    if (sPass->here != 0xFF)
        AddContentSprite(&sTemplate_Head, sPassNodes[sPass->here][0] + 13, sPassNodes[sPass->here][1] - 6, 2);
    sPass->ringId = AddContentSprite(&sTemplate_Ring, 0, 0, 1);
    SnapCursor();
    DrawMapDetails();
}

static void DrawStampDetails(void)
{
    const struct PassFacility *f = &sPassFacilities[sPass->cursor];
    u32 st = sPass->shown[sPass->cursor], k;
    s32 rx0 = PASS_RPAGE_X0, mcx = (PASS_RPAGE_X0 + PASS_RPAGE_X1) / 2 + 1;

    ClearPage(WIN_RIGHT);
    DrawHeader(WIN_RIGHT, f->pict, f->name);
    BlitPart(WIN_RIGHT, f->stampPart + st, mcx - PASS_STAMP_W / 2, 29);
    if (st != SYM_NONE)
        PrintCentred(WIN_RIGHT, FONT_NARROW, mcx, 64, sColors_Body, f->stamp);
    else
        PrintCentred(WIN_RIGHT, FONT_NARROW, mcx, 64, sColors_Faint, sText_Unknown);
    // how to earn each: first Brain win = silver stamp, a later win = gold stamp
    for (k = 0; k < 2; k++)
    {
        s32 y = 84 + k * 20;
        bool32 have = (st == SYM_GOLD) || (st == SYM_SILVER && k == 0);
        BlitPart(WIN_RIGHT, PART_ROW17, rx0 + 6, y);
        BlitPart(WIN_RIGHT, PART_RSTAMP_N + (have ? SYM_SILVER + k : SYM_NONE), rx0 + 11, y + 4);
        Print(WIN_RIGHT, FONT_NARROW, rx0 + 26, y, have ? sColors_Label : sColors_Body, k ? sText_Rematch : sText_BeatBrain);
    }
    DrawCap(WIN_RIGHT, PART_CAP17, PART_PICT_BRAIN, rx0 + 6, 124);
    Print(WIN_RIGHT, FONT_NARROW, rx0 + 30, 124, sColors_Body, f->brain);
    CopyPage(WIN_RIGHT);
}

static void AddBrackets(void)
{
    u32 i;

    for (i = 0; i < 4; i++)
    {
        u8 id = AddContentSprite(&sTemplate_Bracket, 0, 0, 1);
        sPass->bracketIds[i] = id;
        if (id == MAX_SPRITES)
            continue;
        SetSpriteFrame(id, 16, TAG_CURSOR);
        gSprites[id].oam.matrixNum = ((i & 1) ? ST_OAM_HFLIP : 0) | ((i & 2) ? ST_OAM_VFLIP : 0);
    }
}

static void StampXY(u32 facility, s32 *x, s32 *y)
{
    *x = sPassCells[facility][0] + 1 + sPassStampNudge[facility][0];
    *y = sPassCells[facility][1] + 1 + sPassStampNudge[facility][1];
}

static void DrawStampsSpread(void)
{
    u32 i;

    DrawHeader(WIN_LEFT, PART_PICT_STAMP, sText_Stamps);
    for (i = 0; i < PASS_FACILITY_COUNT; i++)
    {
        s32 x, y;
        u32 st = SymbolState(i), seen = SeenState(i);

        // a grade you haven't seen yet lands on the page later (StartThud)
        sPass->shown[i] = seen < st ? seen : st;
        StampXY(i, &x, &y);
        BlitPart(WIN_LEFT, sPassFacilities[i].stampPart + sPass->shown[i], x, y);
    }
    AddBrackets();
    SnapCursor();
    DrawStampDetails();
}

// ---- BADGES
static void SetBadgeFrame(u8 id, u32 badge)
{
    u32 tag = (badge < NUM_BADGES) ? TAG_BADGES_TOSA : TAG_BADGES_SEVII;
    if (id == MAX_SPRITES)
        return;
    gSprites[id].oam.tileNum = GetSpriteTileStartByTag(tag) + badge % NUM_BADGES * 4;
    gSprites[id].oam.paletteNum = IndexOfSpritePaletteTag(tag);
}

static void DrawBadgeDetails(void)
{
    const struct PassBadge *badge = &sBadges[sPass->cursor];
    bool32 have = HasBadge(sPass->cursor);
    s32 rx0 = PASS_RPAGE_X0;

    ClearPage(WIN_RIGHT);
    DrawHeader(WIN_RIGHT, PART_PICT_BADGE, have ? badge->name : sText_Unknown);
    BlitPart(WIN_RIGHT, PART_BADGE_PLATE, BADGE_BIG_X - 24, BADGE_BIG_Y - 24);
    if (!have)
        BlitPart(WIN_RIGHT, PART_BADGE_NONE_BIG, BADGE_BIG_X - 16, BADGE_BIG_Y - 16);
    DrawCap(WIN_RIGHT, PART_CAP17, PART_PICT_BRAIN, rx0 + 6, 90);
    Print(WIN_RIGHT, FONT_NARROW, rx0 + 30, 90, sColors_Body, badge->leader);
    DrawCap(WIN_RIGHT, PART_CAP17, PART_PICT_CITY, rx0 + 6, 111);
    Print(WIN_RIGHT, FONT_NARROW, rx0 + 30, 111, sColors_Body, badge->place);
    CopyPage(WIN_RIGHT);

    if (sPass->bigBadgeId != MAX_SPRITES)
    {
        SetBadgeFrame(sPass->bigBadgeId, sPass->cursor);
        gSprites[sPass->bigBadgeId].x2 = have ? 0 : DISPLAY_WIDTH; // SetContentVisible looks after `invisible`
    }
}

static void DrawBadgesSpread(void)
{
    u32 i, count = CountBadgesShown();
    u8 buf[8];

    DrawHeader(WIN_LEFT, PART_PICT_BADGE, sText_Badges);
    for (i = 0; i < count; i++)
    {
        if (i % NUM_BADGES == 0)
        {
            u32 region = i / NUM_BADGES;
            Print(WIN_LEFT, FONT_SMALL, PASS_LPAGE_X0 + 6, BADGE_TOP(region), sColors_Label, sBadgeRegions[region]);
            StringCopy(ConvertIntToDecimalStringN(buf, CountBadges(region), STR_CONV_MODE_LEFT_ALIGN, 1), sText_Of8);
            PrintRight(WIN_LEFT, FONT_SMALL, PASS_LPAGE_X1 - 6, BADGE_TOP(region), sColors_Label, buf);
        }
        if (HasBadge(i))
            SetBadgeFrame(AddContentSprite(&sTemplate_Badge, BADGE_X(i) + 8, BADGE_Y(i) + 8, 3), i);
        else
            BlitPart(WIN_LEFT, PART_BADGE_NONE, BADGE_X(i), BADGE_Y(i));
    }
    sPass->bigBadgeId = AddContentSprite(&sTemplate_BigBadge, BADGE_BIG_X, BADGE_BIG_Y, 3);
    if (sPass->bigBadgeId != MAX_SPRITES)
    {
        sPass->bigBadgeMatrix = AllocOamMatrix();
        gSprites[sPass->bigBadgeId].oam.matrixNum = sPass->bigBadgeMatrix;
        gSprites[sPass->bigBadgeId].affineAnimPaused = TRUE;
        SetOamMatrix(sPass->bigBadgeMatrix, 0x80, 0, 0, 0x80);
    }
    AddBrackets();
    SnapCursor();
    DrawBadgeDetails();
}

// ---------------------------------------------------------------- new stamp
// Scale (Q8) and paper fade per frame: big and pale, lands at THUD_LAND with a 1 px jolt.
static const u16 sThudScale[] = {435, 371, 307, 241, 256};
static const u8 sThudFade[] = {11, 7, 3, 0, 0};
static const s8 sThudJolt[] = {0, 0, 0, 0, 1, -1, 0};

// First earned-but-unseen stamp lands on the page; returns FALSE when there is none.
static bool32 StartThud(void)
{
    u32 i, st;
    s32 x, y;

    if (sPass->thudId != MAX_SPRITES || sPass->tab != TAB_STAMPS)
        return FALSE;
    for (i = 0; i < PASS_FACILITY_COUNT; i++)
    {
        st = SymbolState(i);
        if (st > sPass->shown[i])
            break;
    }
    if (i == PASS_FACILITY_COUNT)
        return FALSE;
    CpuFastCopy(sStamps_Gfx + (i * 2 + st - SYM_SILVER) * STAMP_TILES,
                (void *)(OBJ_VRAM0 + GetSpriteTileStartByTag(TAG_STAMP) * TILE_SIZE_4BPP), STAMP_TILES);
    StampXY(i, &x, &y);
    sPass->thudId = CreateSprite(&sTemplate_Thud, x + PASS_STAMP_W / 2, y + PASS_STAMP_H / 2, 0);
    if (sPass->thudId == MAX_SPRITES)
        return FALSE;
    sPass->thudMatrix = AllocOamMatrix();
    gSprites[sPass->thudId].oam.matrixNum = sPass->thudMatrix;
    gSprites[sPass->thudId].affineAnimPaused = TRUE;
    sPass->thudFacility = i;
    sPass->thudFrame = 0;
    MarkSeen(i, st);
    if (sPass->cursor != i)
    {
        // the brackets follow the new stamp
        GlideCursorTo(i);
        sPassLastStamp = i;
        DrawStampDetails();
    }
    return TRUE;
}

static void EndThud(void)
{
    if (sPass->thudId == MAX_SPRITES)
        return;
    DestroySprite(&gSprites[sPass->thudId]);
    FreeOamMatrix(sPass->thudMatrix);
    sPass->thudId = MAX_SPRITES;
    sPass->thudCoeff = 0;
}

// TRUE while a stamp is landing (input waits)
static bool32 StepThud(void)
{
    u32 f, i;
    s32 x, y, sc;

    if (sPass->thudId == MAX_SPRITES)
        return FALSE;
    f = sPass->thudFrame++;
    i = sPass->thudFacility;
    sc = f < ARRAY_COUNT(sThudScale) ? sThudScale[f] : 256;
    SetOamMatrix(sPass->thudMatrix, 65536 / sc, 0, 0, 65536 / sc);
    sPass->thudCoeff = f < ARRAY_COUNT(sThudFade) ? sThudFade[f] : 0;
    StampXY(i, &x, &y);
    gSprites[sPass->thudId].y = y + PASS_STAMP_H / 2 + (f < ARRAY_COUNT(sThudJolt) ? sThudJolt[f] : 0);
    if (f == THUD_LAND)
    {
        PlaySE(SE_BALL_BOUNCE_1);
        // the page takes the stamp; the sprite stays on top until the window copy has landed
        sPass->shown[i] = SymbolState(i);
        FillRect(WIN_LEFT, 0, x, y, PASS_STAMP_W, PASS_STAMP_H);
        BlitPart(WIN_LEFT, sPassFacilities[i].stampPart + sPass->shown[i], x, y);
        CopyPage(WIN_LEFT);
        if (sPass->cursor == i)
            DrawStampDetails();
    }
    if (f >= THUD_FRAMES)
    {
        EndThud();
        return StartThud(); // the next unseen one, if any
    }
    return TRUE;
}

static void SetBookTilemap(const u32 *tilemap)
{
    DecompressDataWithHeaderWram(tilemap, sPass->bg2Tilemap);
    CopyBgTilemapBufferToVram(2);
}

static void ClearSpread(void)
{
    QueueReset();
    DestroyContentSprites();
    FillWindowPixelBuffer(WIN_LEFT, PIXEL_FILL(0));
    FillWindowPixelBuffer(WIN_RIGHT, PIXEL_FILL(0));
    CopyWindowToVram(WIN_LEFT, COPYWIN_GFX);
    CopyWindowToVram(WIN_RIGHT, COPYWIN_GFX);
    memset(sPass->bg1Tilemap, 0, sizeof(sPass->bg1Tilemap));
    CopyBgTilemapBufferToVram(1);
}

static void DrawSpread(void)
{
    ClearSpread();
    switch (sPass->tab)
    {
    case TAB_PASS:
        DecompressDataWithHeaderWram(sPhoto_Tilemap, sPass->bg1Tilemap);
        SetBookTilemap(sBook_Tilemap);
        sPass->cursor = 0;
        DrawPassSpread();
        CopyPage(WIN_RIGHT);
        break;
    case TAB_MAP:
        DecompressDataWithHeaderWram(sMap_Tilemap, sPass->bg1Tilemap);
        SetBookTilemap(sBook_Tilemap);
        sPass->cursor = (sPass->here != 0xFF) ? sPass->here : 0;
        DrawMapSpread();
        break;
    case TAB_STAMPS:
        SetBookTilemap(sBook_Tilemap);
        sPass->cursor = sPassLastStamp < PASS_FACILITY_COUNT ? sPassLastStamp : 0;
        DrawStampsSpread();
        break;
    case TAB_BADGES:
        SetBookTilemap(sBook_Tilemap);
        sPass->cursor = sPassLastBadge < CountBadgesShown() ? sPassLastBadge : 0;
        DrawBadgesSpread();
        break;
    }
    CopyBgTilemapBufferToVram(1);
    CopyPage(WIN_LEFT);
    sPassLastTab = sPass->tab + 1;
}

static void SetContentVisible(bool32 visible)
{
    u32 i;
    for (i = 0; i < sPass->contentCount; i++)
        gSprites[sPass->content[i]].invisible = !visible;
    if (sPass->photoId != MAX_SPRITES)
        gSprites[sPass->photoId].invisible = !visible;
    if (visible)
    {
        ShowBg(0);
        ShowBg(1);
    }
    else
    {
        HideBg(0);
        HideBg(1);
    }
}

// ---------------------------------------------------------------- tabs
static void UpdateTabs(bool32 visible)
{
    u32 i;
    for (i = 0; i < TAB_COUNT; i++)
    {
        struct Sprite *s = &gSprites[sPass->tabIds[i]];
        bool32 sel = (i == sPass->tab);
        s->x = PASS_TAB_X + 16;
        s->y = PASS_TAB_Y0 + i * PASS_TAB_PITCH + 16;
        StartSpriteAnimIfDifferent(s, i + (sel ? TAB_COUNT : 0));
        s->oam.paletteNum = IndexOfSpritePaletteTag(sel ? TAG_TABS_GOLD : TAG_TABS);
        s->invisible = !visible;
    }
}

// ---------------------------------------------------------------- the affine book group (cover / leaf)
static void Book_SetSlot(u32 slot)
{
    static const u8 *const gfx[] = { [SLOT_COVER_FRONT] = sCoverFront_Gfx, [SLOT_COVER_INSIDE] = sCoverInside_Gfx, [SLOT_LEAF] = sLeaf_Gfx };
    if (sPass->slot != slot)
    {
        sPass->slot = slot;
        sPass->pendingSlotGfx = gfx[slot];
    }
}

static void Book_Hide(void)
{
    u32 i;
    for (i = 0; i < 6; i++)
        gSprites[sPass->bookIds[i]].invisible = TRUE;
}

// art pixel (u, v) lands on screen at (ox + u * sx, oy + v * sy); all Q8, sx < 0 mirrors onto the left
static void Book_Transform(s32 ox, s32 oy, s32 sx, s32 sy)
{
    u32 i;

    if (sx > -4 && sx < 4)
    {
        Book_Hide();
        return;
    }
    for (i = 0; i < 6; i++)
    {
        struct Sprite *s = &gSprites[sPass->bookIds[i]];
        s32 uc = sBookCells[i][0] + sBookCells[i][2] / 2, vc = sBookCells[i][1] + sBookCells[i][3] / 2;
        s->x = (ox + uc * sx + 128) >> 8;
        s->y = (oy + vc * sy + 128) >> 8;
        s->invisible = FALSE;
    }
    // each sprite's centre is rounded on its own, so while scaled, sample ~1 px wider than placed: neighbours
    // overlap instead of leaving 1 px seams (unscaled axes stay exact)
    if (sx != 256 && sx != -256)
        sx += (sx > 0) ? SEAM_OVERLAP : -SEAM_OVERLAP;
    if (sy != 256)
        sy += SEAM_OVERLAP;
    SetOamMatrix(sPass->bookMatrix, 65536 / sx, 0, 0, 65536 / sy);
}

// uniform zoom about the closed cover's centre, the centre at (cx, cy) on screen
static void Book_Zoom(s32 cx, s32 cy, s32 z)
{
    Book_Transform(cx * 256 - PASS_COVER_W / 2 * z, cy * 256 - PASS_COVER_H / 2 * z, z, z);
}

// swing about a vertical hinge at x = pivot; the art keeps its vertical centre while it bulges by sy
static void Book_Swing(s32 pivot, s32 top, s32 h, s32 s, s32 sy)
{
    Book_Transform(pivot * 256, top * 256 + h * (256 - sy) / 2, s, sy);
}

static void SetDarken(u32 coeff)
{
    sPass->darkCoeff = coeff;
}

// ---------------------------------------------------------------- palettes
static void ApplyBlends(void)
{
    if (gPaletteFade.active)
        return;
    BlendPalettes((1 << PAL_PAGE) | (1 << PAL_MAP) | ((u32)sPass->contentPalMask << 16), sPass->fadeCoeff, PASS_PAPER_RGB);
    BlendPalette(OBJ_PLTT_ID(sPass->coverPal), 16, sPass->darkCoeff, DARK_RGB);
    BlendPalette(OBJ_PLTT_ID(sPass->stampPal), 16, max(sPass->fadeCoeff, sPass->thudCoeff), PASS_PAPER_RGB);
}

// The photo OBJ sits above the book: clear every pixel outside the passport frame.
static void CropPhoto(u8 *tiles)
{
    s32 x, y;
    s32 x0 = PASS_PHOTO_X - PHOTO_SPR_X, x1 = x0 + PASS_PHOTO_W, y0 = PASS_PHOTO_Y - PHOTO_SPR_Y, y1 = y0 + PASS_PHOTO_H;

    for (y = 0; y < 64; y++)
    {
        for (x = 0; x < 64; x++)
        {
            u8 *b;
            if (x >= x0 && x < x1 && y >= y0 && y < y1)
                continue;
            b = &tiles[((y / 8) * 8 + x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2];
            *b &= (x & 1) ? 0x0F : 0xF0;
        }
    }
}

static void LoadPassGraphics(void)
{
    u32 x, y;
    u16 nameColors[2];
    bool32 male = (gSaveBlock2Ptr->playerGender == MALE);
    u32 pic = FacilityClassToPicIndex(male ? FACILITY_CLASS_BRENDAN : FACILITY_CLASS_MAY);
    u8 *photo;
    struct SpriteSheet sheet;
    struct SpritePalette pal;
    static const struct SpriteSheet sheets[] =
    {
        { sCoverFront_Gfx, BOOK_SLOT_SIZE, TAG_BOOK },
        { sTabs_Gfx, 32 * 32 / 2 * TAB_COUNT * 2, TAG_TABS },
        { sCursor_Gfx, 32 * 40 / 2, TAG_CURSOR },
        { sMarkers_Gfx, 16 * 16 / 2 * 11, TAG_MARK_A },
        { sStamps_Gfx, STAMP_TILES, TAG_STAMP },
        { gTosaBadgeIcons_Gfx, 16 * 16 / 2 * NUM_BADGES, TAG_BADGES_TOSA },
        { gSeviiBadgeIcons_Gfx, 16 * 16 / 2 * NUM_SEVII_BADGES, TAG_BADGES_SEVII },
        {}
    };
    static const struct SpritePalette pals[] =
    {
        { sBook_Pal, TAG_BOOK },
        { sTabs_Pal, TAG_TABS },
        { sTabs_Pal + 16, TAG_TABS_GOLD },
        { sTabs_Pal + 16, TAG_CURSOR },
        { sMarkers_Pal, TAG_MARK_A },
        { sMarkers_Pal + 16, TAG_MARK_B },
        { sBook_Pal, TAG_STAMP },
        { gTosaBadgeIcons_Pal, TAG_BADGES_TOSA },
        { gSeviiBadgeIcons_Pal, TAG_BADGES_SEVII },
        {}
    };

    DecompressAndCopyTileDataToVram(2, sBook_Gfx, 0, 0, 0);
    DecompressAndCopyTileDataToVram(1, sMap_Gfx, 0, 0, 0);
    for (y = 0; y < 32; y++)
    {
        for (x = 0; x < 32; x++)
            sPass->bg3Tilemap[y * 32 + x] = (PASS_GRID_TILE + (x & 1) + (y & 1) * 2) | (PAL_GRID << 12);
    }
    LoadPalette(sBook_Pal, BG_PLTT_ID(PAL_BOOK), PLTT_SIZE_4BPP);
    LoadPalette(sBook_Pal, BG_PLTT_ID(PAL_PAGE), PLTT_SIZE_4BPP);
    LoadPalette(sMap_Pal, BG_PLTT_ID(PAL_MAP), PLTT_SIZE_4BPP);
    LoadPalette(sGrid_Pal, BG_PLTT_ID(PAL_GRID), PLTT_SIZE_4BPP);
    nameColors[0] = male ? ORCHID_NAME_MALE_FG : ORCHID_NAME_FEMALE_FG;
    nameColors[1] = male ? ORCHID_NAME_MALE_SHADOW : ORCHID_NAME_FEMALE_SHADOW;
    LoadPalette(nameColors, BG_PLTT_ID(PAL_PAGE) + PC_NAME_FG, sizeof(nameColors));

    LoadSpriteSheets(sheets);
    LoadSpritePalettes(pals);
    sheet.data = male ? sHeadBrendan_Gfx : sHeadMay_Gfx;
    sheet.size = 16 * 16 / 2;
    sheet.tag = TAG_HEAD;
    LoadSpriteSheet(&sheet);
    pal.data = male ? sHeadBrendan_Pal : sHeadMay_Pal;
    pal.tag = TAG_HEAD;
    LoadSpritePalette(&pal);
    // trainer photo: front pic decompressed into OBJ tiles
    photo = Alloc(0x1000);
    if (photo != NULL)
    {
        DecompressDataWithHeaderWram(GetTrainerFrontPicData(pic), photo);
        CropPhoto(photo);
        sheet.data = photo;
        sheet.size = 64 * 64 / 2;
        sheet.tag = TAG_PHOTO;
        LoadSpriteSheet(&sheet);
        Free(photo);
    }
    pal.data = GetTrainerFrontPicPalette(pic);
    pal.tag = TAG_PHOTO;
    LoadSpritePalette(&pal);

    sPass->coverPal = IndexOfSpritePaletteTag(TAG_BOOK);
    sPass->stampPal = IndexOfSpritePaletteTag(TAG_STAMP);
    sPass->contentPalMask = (1 << IndexOfSpritePaletteTag(TAG_CURSOR)) | (1 << IndexOfSpritePaletteTag(TAG_MARK_A))
                          | (1 << IndexOfSpritePaletteTag(TAG_MARK_B)) | (1 << IndexOfSpritePaletteTag(TAG_HEAD))
                          | (1 << IndexOfSpritePaletteTag(TAG_PHOTO)) | (1 << IndexOfSpritePaletteTag(TAG_BADGES_TOSA))
                          | (1 << IndexOfSpritePaletteTag(TAG_BADGES_SEVII));
}

static void CreatePassSprites(void)
{
    u32 i;

    for (i = 0; i < 6; i++)
    {
        bool32 tall = (sBookCells[i][3] == 64);
        u8 id = CreateSprite(tall ? &sTemplate_Book64 : &sTemplate_Book32, 0, 0, 0);
        struct Sprite *s = &gSprites[id];
        sPass->bookIds[i] = id;
        StartSpriteAnim(s, i);
        s->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        s->oam.matrixNum = sPass->bookMatrix;
        s->affineAnimPaused = TRUE;
        CalcCenterToCornerVec(s, tall ? SPRITE_SHAPE(64x64) : SPRITE_SHAPE(64x32),
                              tall ? SPRITE_SIZE(64x64) : SPRITE_SIZE(64x32), ST_OAM_AFFINE_DOUBLE);
        s->invisible = TRUE;
    }
    for (i = 0; i < TAB_COUNT; i++)
    {
        sPass->tabIds[i] = CreateSprite(&sTemplate_Tab, 0, 0, 5);
        StartSpriteAnim(&gSprites[sPass->tabIds[i]], i);
    }
    UpdateTabs(FALSE);
}

// ---------------------------------------------------------------- setup / teardown
void ShowPoketopiaPass(void (*exitCallback)(void))
{
    sPassExitCallback = exitCallback;
    InitPass(FALSE);
}

void CB2_ReturnToPoketopiaPass(void)
{
    sPassLastTab = TAB_PASS + 1;
    InitPass(TRUE);
}

static u32 PlayerNode(void)
{
    u32 i;
    for (i = 0; i < PASS_NODE_COUNT; i++)
    {
        if ((sPassNodeInfo[i].place == PASS_PLACE_GATE && gMapHeader.regionMapSectionId == MAPSEC_POKETOPIA_GATE)
         || (sPassNodeInfo[i].place == PASS_PLACE_CORRAL && gMapHeader.regionMapSectionId == MAPSEC_CORRAL_CITY))
            return i;
    }
    return 0xFF;
}

static void InitPass(bool32 skipOpen)
{
    sPass = AllocZeroed(sizeof(*sPass));
    sPass->exitCallback = sPassExitCallback;
    sPass->skipOpen = skipOpen;
    sPass->tab = (sPassLastTab == 0) ? TAB_PASS : sPassLastTab - 1;
    sPass->here = PlayerNode();
    sPass->photoId = MAX_SPRITES;
    sPass->ringId = MAX_SPRITES;
    sPass->slot = SLOT_COVER_FRONT;
    sPass->fadeCoeff = 16;
    memset(sPass->bracketIds, MAX_SPRITES, sizeof(sPass->bracketIds));
    sPass->thudId = MAX_SPRITES;
    sPass->bigBadgeId = MAX_SPRITES;
    gMain.state = 0;
    SetMainCallback2(CB2_SetupPass);
}

static void CB2_SetupPass(void)
{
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
        SetBgTilemapBuffer(0, sPass->bg0Tilemap);
        SetBgTilemapBuffer(1, sPass->bg1Tilemap);
        SetBgTilemapBuffer(2, sPass->bg2Tilemap);
        SetBgTilemapBuffer(3, sPass->bg3Tilemap);
        InitWindows(sWindowTemplates);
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
        LoadPassGraphics();
        gMain.state++;
        break;
    case 2:
        if (!FreeTempTileDataBuffersIfPossible())
            gMain.state++;
        break;
    case 3:
        sPass->bookMatrix = AllocOamMatrix();
        CreatePassSprites();
        PutWindowTilemap(WIN_LEFT);
        PutWindowTilemap(WIN_RIGHT);
        FillWindowPixelBuffer(WIN_LEFT, PIXEL_FILL(0));
        FillWindowPixelBuffer(WIN_RIGHT, PIXEL_FILL(0));
        CopyWindowToVram(WIN_LEFT, COPYWIN_FULL);
        CopyWindowToVram(WIN_RIGHT, COPYWIN_FULL);
        if (sPass->skipOpen)
        {
            // back from the trainer card: the open pass, no cover animation
            sPass->fadeCoeff = 0;
            DrawSpread();
            ProcessDrawQueue(TRUE);
            UpdateTabs(TRUE);
        }
        else
        {
            SetBookTilemap(sBookRight_Tilemap);
        }
        gMain.state++;
        break;
    case 4:
        for (u32 bg = 0; bg < 4; bg++)
        {
            // the field leaves its scroll in the BG registers
            ChangeBgX(bg, 0, BG_COORD_SET);
            ChangeBgY(bg, 0, BG_COORD_SET);
        }
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        ShowBg(3);
        if (sPass->skipOpen)
            ShowBg(2);
        CopyBgTilemapBufferToVram(0);
        CopyBgTilemapBufferToVram(1);
        CopyBgTilemapBufferToVram(2);
        CopyBgTilemapBufferToVram(3);
        gMain.state++;
        break;
    case 5:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, sPass->skipOpen ? RGB_WHITE : RGB_BLACK);
        SetVBlankCallback(VBlankCB_Pass);
        SetMainCallback2(CB2_Pass);
        sPass->state = sPass->skipOpen ? STATE_IDLE : STATE_OPEN_ZOOM;
        sPass->frame = 0;
        if (!sPass->skipOpen)
            Book_Zoom(DISPLAY_WIDTH / 2, PASS_COVER_Y + PASS_COVER_H / 2, 64);
        CreateTask(Task_Pass, 0);
        break;
    }
}

static void CB2_Pass(void)
{
    if ((++sPass->gridTimer & 3) == 0)
    {
        ChangeBgX(3, 1 << 8, BG_COORD_SUB);
        ChangeBgY(3, 1 << 8, BG_COORD_SUB);
    }
    RunTasks();
    RunTextPrinters();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_Pass(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    if (sPass->pendingSlotGfx != NULL)
    {
        CpuFastCopy(sPass->pendingSlotGfx, (void *)(OBJ_VRAM0 + GetSpriteTileStartByTag(TAG_BOOK) * TILE_SIZE_4BPP), BOOK_SLOT_SIZE);
        sPass->pendingSlotGfx = NULL;
    }
    TransferPlttBuffer();
}

static void FreePass(void)
{
    EndThud();
    DestroyContentSprites();
    FreeAllWindowBuffers();
    ResetSpriteData();
    FreeAllSpritePalettes();
    Free(sPass);
    sPass = NULL;
}

// ---------------------------------------------------------------- input
static void TurnPage(s32 delta)
{
    s32 next = sPass->tab + delta;
    if (next < 0 || next >= TAB_COUNT)
        return;
    sPass->nextTab = next;
    sPass->turnForward = (delta > 0);
    sPass->state = STATE_TURN_OUT;
    sPass->frame = 0;
    PlaySE(SE_RG_CARD_FLIPPING);
}

// D-pad hop to the nearest marker in that direction (within a 2:1 cone)
static void MapHop(s32 dx, s32 dy)
{
    s32 x0 = sPassNodes[sPass->cursor][0], y0 = sPassNodes[sPass->cursor][1], best = -1, bestScore = 0x7FFF;
    u32 i;

    for (i = 0; i < PASS_NODE_COUNT; i++)
    {
        s32 ex = sPassNodes[i][0] - x0, ey = sPassNodes[i][1] - y0, along, across, score;
        if (i == sPass->cursor)
            continue;
        along = ex * dx + ey * dy;
        across = abs(ex * dy - ey * dx);
        if (along <= 0 || across > along * 2)
            continue;
        score = along + across * 2;
        if (score < bestScore)
        {
            bestScore = score;
            best = i;
        }
    }
    if (best >= 0)
    {
        PlaySE(SE_SELECT);
        GlideCursorTo(best);
        QueueReset();
        DrawMapDetails();
    }
}

static void StampHop(s32 dx, s32 dy)
{
    s32 col = sPass->cursor % 2 + dx, row = sPass->cursor / 2 + dy;
    if (col < 0 || col > 1 || row < 0 || row > 2)
        return;
    PlaySE(SE_SELECT);
    GlideCursorTo(row * 2 + col);
    sPassLastStamp = sPass->cursor;
    QueueReset();
    DrawStampDetails();
}

static void BadgeHop(s32 dx, s32 dy)
{
    s32 col = sPass->cursor % BADGE_COLS + dx, row = sPass->cursor / BADGE_COLS + dy;
    if (col < 0 || col >= BADGE_COLS || row < 0 || row >= (s32)CountBadgesShown() / BADGE_COLS)
        return;
    PlaySE(SE_SELECT);
    GlideCursorTo(row * BADGE_COLS + col);
    sPassLastBadge = sPass->cursor;
    QueueReset();
    DrawBadgeDetails();
}

static void HandleInput(void)
{
    s32 dx = 0, dy = 0;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_RG_CARD_FLIP);
        sPass->state = STATE_CLOSE_OUT;
        sPass->frame = 0;
        return;
    }
    if (JOY_NEW(L_BUTTON))
    {
        TurnPage(-1);
        return;
    }
    if (JOY_NEW(R_BUTTON))
    {
        TurnPage(1);
        return;
    }
    if (JOY_NEW(DPAD_LEFT))
        dx = -1;
    else if (JOY_NEW(DPAD_RIGHT))
        dx = 1;
    else if (JOY_NEW(DPAD_UP))
        dy = -1;
    else if (JOY_NEW(DPAD_DOWN))
        dy = 1;

    switch (sPass->tab)
    {
    case TAB_PASS:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITE);
            sPass->state = STATE_CARD_FADE;
        }
        else if (dx)
        {
            TurnPage(dx);
        }
        break;
    case TAB_MAP:
        if (dx || dy)
            MapHop(dx, dy);
        break;
    case TAB_STAMPS:
        if (dx || dy)
            StampHop(dx, dy);
        break;
    case TAB_BADGES:
        if (dx || dy)
            BadgeHop(dx, dy);
        break;
    }
}

// ---------------------------------------------------------------- the main task
static void Task_Pass(u8 taskId)
{
    s32 t, s, sy;
    u32 f;

    ProcessDrawQueue(FALSE);
    if (sPass->state == STATE_IDLE || sPass->state == STATE_TURN_IN || sPass->state == STATE_CONTENT_IN)
        StepCursor();

    f = ++sPass->frame;
    switch (sPass->state)
    {
    case STATE_OPEN_ZOOM:
        // the closed pass zooms in at the centre (0.25 -> 1, small overshoot)
        t = FrameT(f, ZOOM_FRAMES);
        s = 64 + 192 * (256 + 46 * SinPi(t) * (256 - t) / 65536) / 256 * EaseOut(t) / 256;
        if (s > 271)
            s = 271;
        Book_Zoom(DISPLAY_WIDTH / 2, PASS_COVER_Y + PASS_COVER_H / 2, s);
        if (f >= ZOOM_FRAMES)
        {
            sPass->state = STATE_OPEN_SLIDE;
            sPass->frame = 0;
        }
        break;
    case STATE_OPEN_SLIDE:
        // slides right until its hinge sits on the spine
        t = EaseInOut(FrameT(f, SLIDE_FRAMES));
        s = COVER_X_CLOSED * 256 + (COVER_X_DOCKED - COVER_X_CLOSED) * t;
        Book_Transform(s, PASS_COVER_Y * 256, 256, 256);
        if (f >= SLIDE_FRAMES)
        {
            sPass->state = STATE_OPEN_SWING;
            sPass->frame = 0;
            // start drawing the first spread now, hidden, so it is ready when the cover lands
            DrawSpread();
            SetContentVisible(FALSE);
            SetBookTilemap(sBookRight_Tilemap);
            ShowBg(2);
            UpdateTabs(TRUE);
            PlaySE(SE_RG_CARD_OPEN);
        }
        break;
    case STATE_OPEN_SWING:
        // the cover swings open to the left: front 1 -> 0, then the inside 0 -> -1
        t = EaseInOut(FrameT(f, SWING_FRAMES));
        s = 256 - 2 * t;
        sy = 256 + 15 * SinPi(t) / 256;
        SetDarken(7 * (256 - abs(s)) / 256);
        if (s >= 0)
        {
            Book_Swing(COVER_X_DOCKED, PASS_COVER_Y, PASS_COVER_H, s, sy);
        }
        else
        {
            if (sPass->slot != SLOT_COVER_INSIDE)
            {
                Book_SetSlot(SLOT_COVER_INSIDE);
                Book_Hide(); // one frame while the inside art is copied in
            }
            else
            {
                Book_Swing(PASS_SPINE, PASS_COVER_Y, PASS_COVER_H, s, sy);
            }
        }
        if (f >= SWING_FRAMES)
        {
            Book_Hide();
            SetDarken(0);
            SetBookTilemap(sBook_Tilemap);
            SetContentVisible(TRUE);
            sPass->state = STATE_CONTENT_IN;
            sPass->frame = 0;
        }
        break;
    case STATE_CONTENT_IN:
        if (QueueBusy())
        {
            sPass->frame = 0; // blank pages until the spread is drawn
            break;
        }
        sPass->fadeCoeff = 16 - 16 * f / CONTENT_FRAMES;
        if (f >= CONTENT_FRAMES)
            sPass->state = STATE_IDLE;
        break;
    case STATE_IDLE:
        if (gPaletteFade.active || QueueBusy())
            break;
        if (StepThud() || StartThud())
            break;
        HandleInput();
        break;
    case STATE_TURN_OUT:
        sPass->fadeCoeff = 16 * f / FADE_FRAMES;
        if (f >= FADE_FRAMES)
        {
            // invisible now: swap the spread under the leaf, the gold tab jumps
            sPass->tab = sPass->nextTab;
            UpdateTabs(TRUE);
            Book_SetSlot(SLOT_LEAF);
            DrawSpread();
            sPass->state = STATE_TURN_LEAF;
            sPass->frame = 0;
        }
        break;
    case STATE_TURN_LEAF:
        t = EaseInOut(FrameT(f, LEAF_FRAMES));
        s = sPass->turnForward ? 256 - 2 * t : -256 + 2 * t;
        sy = 256 + 18 * SinPi(t) / 256;
        SetDarken(8 * (256 - abs(s)) / 256);
        if (f >= LEAF_FRAMES)
        {
            Book_Hide();
            SetDarken(0);
            sPass->frame = LEAF_FRAMES; // hold the blank spread until it is drawn
            if (!QueueBusy())
            {
                sPass->state = STATE_TURN_IN;
                sPass->frame = 0;
            }
        }
        else if (f == 1)
        {
            Book_Hide(); // the leaf art lands in VRAM this frame
        }
        else
        {
            Book_Swing(PASS_SPINE, PASS_PAGE_T, PASS_LEAF_H, s, sy);
        }
        break;
    case STATE_TURN_IN:
        sPass->fadeCoeff = 16 - 16 * f / FADE_FRAMES;
        if (f >= FADE_FRAMES)
            sPass->state = STATE_IDLE;
        break;
    case STATE_CLOSE_OUT:
        sPass->fadeCoeff = 16 * f / CLOSE_OUT_FRAMES;
        if (f >= CLOSE_OUT_FRAMES)
        {
            ClearSpread();
            SetBookTilemap(sBookRight_Tilemap);
            Book_SetSlot(SLOT_COVER_INSIDE);
            sPass->state = STATE_CLOSE_SWING;
            sPass->frame = 0;
        }
        break;
    case STATE_CLOSE_SWING:
        // the cover swings shut: inside -1 -> 0, then the front 0 -> 1
        t = EaseInOut(FrameT(f, CLOSE_SWING_FRAMES));
        s = -256 + 2 * t;
        sy = 256 + 15 * SinPi(t) / 256;
        SetDarken(7 * (256 - abs(s)) / 256);
        if (f == 1)
        {
            Book_Hide();
        }
        else if (s < 0)
        {
            Book_Swing(PASS_SPINE, PASS_COVER_Y, PASS_COVER_H, s, sy);
        }
        else if (sPass->slot != SLOT_COVER_FRONT)
        {
            Book_SetSlot(SLOT_COVER_FRONT);
            Book_Hide();
        }
        else
        {
            Book_Swing(COVER_X_DOCKED, PASS_COVER_Y, PASS_COVER_H, s < 4 ? 4 : s, sy);
        }
        if (f >= CLOSE_SWING_FRAMES)
        {
            HideBg(2);
            UpdateTabs(FALSE);
            sPass->state = STATE_CLOSE_SHRINK;
            sPass->frame = 0;
        }
        break;
    case STATE_CLOSE_SHRINK:
        // the closed book shrinks back to the middle and darkens
        t = FrameT(f, SHRINK_FRAMES);
        s = 256 - 192 * t / 256 * t / 256;
        SetDarken(13 * t / 256);
        Book_Zoom(COVER_X_DOCKED + PASS_COVER_W / 2 + (DISPLAY_WIDTH / 2 - COVER_X_DOCKED - PASS_COVER_W / 2) * EaseInOut(t) / 256,
                  PASS_COVER_Y + PASS_COVER_H / 2, s);
        if (f >= SHRINK_FRAMES)
        {
            ApplyBlends();
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            sPass->state = STATE_EXIT_FADE;
        }
        break;
    case STATE_EXIT_FADE:
        if (!gPaletteFade.active)
        {
            SetMainCallback2(sPass->exitCallback);
            DestroyTask(taskId);
            FreePass();
            return;
        }
        break;
    case STATE_CARD_FADE:
        if (!gPaletteFade.active)
        {
            DestroyTask(taskId);
            FreePass();
            ShowPlayerTrainerCard(CB2_ReturnToPoketopiaPass);
            return;
        }
        break;
    }
    ApplyBlends();
}
