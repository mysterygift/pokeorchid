// Made by dev_scripts/pinestamp_allotments/export_screens.py. Don't edit it here.
#define SCREENS_GRID_TILES 20 // two by two

enum
{
    GLYPH_BADGE_SPROUT,
    GLYPH_BADGE_HAMMER,
    GLYPH_BADGE_POT,
    GLYPH_BADGE_COINS,
    GLYPH_KEY_A,
    GLYPH_KEY_B,
    GLYPH_KEY_START,
    GLYPH_KEY_L,
    GLYPH_KEY_R,
    GLYPH_TAG_UP,
    GLYPH_TAG_DOWN,
    GLYPH_WELL,
    GLYPH_RESULT,
};

// In screens_glyphs.png: x, y, width, height
static const u8 sGlyphs[][4] =
{
    [GLYPH_BADGE_SPROUT] = {0, 0, 14, 12},
    [GLYPH_BADGE_HAMMER] = {16, 0, 14, 12},
    [GLYPH_BADGE_POT] = {32, 0, 14, 12},
    [GLYPH_BADGE_COINS] = {48, 0, 14, 12},
    [GLYPH_KEY_A] = {64, 0, 8, 8},
    [GLYPH_KEY_B] = {72, 0, 8, 8},
    [GLYPH_KEY_START] = {80, 0, 24, 8},
    [GLYPH_KEY_L] = {64, 8, 16, 8},
    [GLYPH_KEY_R] = {80, 8, 16, 8},
    [GLYPH_TAG_UP] = {0, 16, 18, 12},
    [GLYPH_TAG_DOWN] = {20, 16, 18, 12},
    [GLYPH_WELL] = {0, 31, 32, 32},
    [GLYPH_RESULT] = {39, 24, 38, 38},
};

static const u8 sGoods_hot_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/goods_hot.png", ".4bpp");
static const u16 sGoods_hot_Pal[] = INCGFX_U16("graphics/pinestamp_farm/goods_hot.png", ".gbapal");
static const u8 sGoods_cool_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/goods_cool.png", ".4bpp");
static const u16 sGoods_cool_Pal[] = INCGFX_U16("graphics/pinestamp_farm/goods_cool.png", ".gbapal");
static const u8 sGoods_warm_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/goods_warm.png", ".4bpp");
static const u16 sGoods_warm_Pal[] = INCGFX_U16("graphics/pinestamp_farm/goods_warm.png", ".gbapal");
static const u8 sGoods_berry_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/goods_berry.png", ".4bpp");
static const u16 sGoods_berry_Pal[] = INCGFX_U16("graphics/pinestamp_farm/goods_berry.png", ".gbapal");
static const u8 sGoods_pickles_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/goods_pickles.png", ".4bpp");
static const u16 sGoods_pickles_Pal[] = INCGFX_U16("graphics/pinestamp_farm/goods_pickles.png", ".gbapal");
static const u8 sGoods_strawberry_jam_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/goods_strawberry_jam.png", ".4bpp");
static const u16 sGoods_strawberry_jam_Pal[] = INCGFX_U16("graphics/pinestamp_farm/goods_strawberry_jam.png", ".gbapal");
static const u8 sGoods_berry_jam_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/goods_berry_jam.png", ".4bpp");
static const u16 sGoods_berry_jam_Pal[] = INCGFX_U16("graphics/pinestamp_farm/goods_berry_jam.png", ".gbapal");
static const u8 sGoods_milk_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/goods_milk.png", ".4bpp");
static const u16 sGoods_milk_Pal[] = INCGFX_U16("graphics/pinestamp_farm/goods_milk.png", ".gbapal");
static const u8 sGoods_nasi_lemak_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/goods_nasi_lemak.png", ".4bpp");
static const u16 sGoods_nasi_lemak_Pal[] = INCGFX_U16("graphics/pinestamp_farm/goods_nasi_lemak.png", ".gbapal");
static const u8 sGoods_kaya_toast_Gfx[] = INCGFX_U8("graphics/pinestamp_farm/goods_kaya_toast.png", ".4bpp");
static const u16 sGoods_kaya_toast_Pal[] = INCGFX_U16("graphics/pinestamp_farm/goods_kaya_toast.png", ".gbapal");

enum
{
    SHEET_HOT,
    SHEET_COOL,
    SHEET_WARM,
    SHEET_BERRY,
    SHEET_PICKLES,
    SHEET_STRAWBERRY_JAM,
    SHEET_BERRY_JAM,
    SHEET_MILK,
    SHEET_NASI_LEMAK,
    SHEET_KAYA_TOAST,
    SHEET_COUNT,
};

static const struct { const u8 *gfx; const u16 *pal; u16 size; } sSheets[SHEET_COUNT] =
{
    [SHEET_HOT] = {sGoods_hot_Gfx, sGoods_hot_Pal, sizeof(sGoods_hot_Gfx)},
    [SHEET_COOL] = {sGoods_cool_Gfx, sGoods_cool_Pal, sizeof(sGoods_cool_Gfx)},
    [SHEET_WARM] = {sGoods_warm_Gfx, sGoods_warm_Pal, sizeof(sGoods_warm_Gfx)},
    [SHEET_BERRY] = {sGoods_berry_Gfx, sGoods_berry_Pal, sizeof(sGoods_berry_Gfx)},
    [SHEET_PICKLES] = {sGoods_pickles_Gfx, sGoods_pickles_Pal, sizeof(sGoods_pickles_Gfx)},
    [SHEET_STRAWBERRY_JAM] = {sGoods_strawberry_jam_Gfx, sGoods_strawberry_jam_Pal, sizeof(sGoods_strawberry_jam_Gfx)},
    [SHEET_BERRY_JAM] = {sGoods_berry_jam_Gfx, sGoods_berry_jam_Pal, sizeof(sGoods_berry_jam_Gfx)},
    [SHEET_MILK] = {sGoods_milk_Gfx, sGoods_milk_Pal, sizeof(sGoods_milk_Gfx)},
    [SHEET_NASI_LEMAK] = {sGoods_nasi_lemak_Gfx, sGoods_nasi_lemak_Pal, sizeof(sGoods_nasi_lemak_Gfx)},
    [SHEET_KAYA_TOAST] = {sGoods_kaya_toast_Gfx, sGoods_kaya_toast_Pal, sizeof(sGoods_kaya_toast_Gfx)},
};

#define ICON_KAYA_TOAST ALLOTMENT_GOOD_COUNT

static const struct { u8 sheet, frame; } sIcons[ALLOTMENT_GOOD_COUNT + 1] =
{
    [ALLOTMENT_GOOD_CARROTS] = {SHEET_HOT, 0},
    [ALLOTMENT_GOOD_PAK_CHOI] = {SHEET_COOL, 0},
    [ALLOTMENT_GOOD_CABBAGES] = {SHEET_COOL, 1},
    [ALLOTMENT_GOOD_PUMPKINS] = {SHEET_HOT, 1},
    [ALLOTMENT_GOOD_STRAWBERRIES] = {SHEET_HOT, 2},
    [ALLOTMENT_GOOD_WHEAT] = {SHEET_WARM, 0},
    [ALLOTMENT_GOOD_SWEETCORN] = {SHEET_HOT, 3},
    [ALLOTMENT_GOOD_TOMATOES] = {SHEET_HOT, 4},
    [ALLOTMENT_GOOD_EGGANT_BERRIES] = {SHEET_BERRY, 0},
    [ALLOTMENT_GOOD_STRAW] = {SHEET_WARM, 1},
    [ALLOTMENT_GOOD_VEG_BOX] = {SHEET_HOT, 5},
    [ALLOTMENT_GOOD_PICKLES] = {SHEET_PICKLES, 0},
    [ALLOTMENT_GOOD_BASKET] = {SHEET_WARM, 2},
    [ALLOTMENT_GOOD_FLOUR] = {SHEET_COOL, 2},
    [ALLOTMENT_GOOD_BREAD] = {SHEET_WARM, 3},
    [ALLOTMENT_GOOD_PUMPKIN_TART] = {SHEET_WARM, 4},
    [ALLOTMENT_GOOD_STRAWBERRY_JAM] = {SHEET_STRAWBERRY_JAM, 0},
    [ALLOTMENT_GOOD_BERRY_JAM] = {SHEET_BERRY_JAM, 0},
    [ALLOTMENT_GOOD_CORN_KUEH] = {SHEET_WARM, 5},
    [ALLOTMENT_GOOD_SAMBAL] = {SHEET_BERRY, 1},
    [ALLOTMENT_GOOD_RICE] = {SHEET_WARM, 6},
    [ALLOTMENT_GOOD_RICE_FLOUR] = {SHEET_COOL, 3},
    [ALLOTMENT_GOOD_RICE_DUMPLINGS] = {SHEET_COOL, 4},
    [ALLOTMENT_GOOD_PUMPKIN_KUEH] = {SHEET_WARM, 7},
    [ALLOTMENT_GOOD_WOOL] = {SHEET_COOL, 5},
    [ALLOTMENT_GOOD_MILK] = {SHEET_MILK, 0},
    [ALLOTMENT_GOOD_EGGS] = {SHEET_WARM, 8},
    [ALLOTMENT_GOOD_FEED] = {SHEET_WARM, 9},
    [ALLOTMENT_GOOD_CHEESE] = {SHEET_HOT, 6},
    [ALLOTMENT_GOOD_CUSHION] = {SHEET_COOL, 6},
    [ALLOTMENT_GOOD_NASI_LEMAK] = {SHEET_NASI_LEMAK, 0},
    [ICON_KAYA_TOAST] = {SHEET_KAYA_TOAST, 0},
};
