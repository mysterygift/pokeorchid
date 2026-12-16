#include "global.h"
#include "bg.h"
#include "casino_games.h"
#include "casino_rules.h"
#include "coins.h"
#include "decompress.h"
#include "field_screen_effect.h"
#include "gpu_regs.h"
#include "main.h"
#include "m4a.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "trig.h"
#include "window.h"
#include "constants/coins.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "data/casino_games.h"

#define CANVAS_WIDTH  30
#define CANVAS_HEIGHT 20
#define CANVAS_TILES  (CANVAS_WIDTH * CANVAS_HEIGHT)

// Background palettes: 0 to 4 the table's, 5 to 10 the wheel's
#define FRAME_PAL  13
#define CANVAS_PAL 14
#define TEXT_PAL   15

#define WINDOW_TILE (CANVAS_TILES + 1)
#define FRAME_TILE  (WINDOW_TILE + 28 * 4)

#define MAX_SPARKLES 8

struct Canvas
{
    u8 ALIGNED(4) pixels[CANVAS_TILES * TILE_SIZE_4BPP];
    u16 maps[2][BG_SCREEN_SIZE / 2];
    u8 dirtyFrom, dirtyTo; // rows of tiles to copy at the next blank, if from < to
    u8 glyphs[256]; // which of sCapitals a character is, plus one
    u32 *underRules; // what the page of rules is covering
    u8 hidden[MAX_SPRITES];
    struct Sprite *credit[4];
    struct Sprite *payout[4];
    struct Sprite *sparkles[MAX_SPARKLES];
    u8 countTimer;
    u8 windowId;
    bool8 quitting;
    bool8 drawn; // nothing's half done, so it can be copied
};

EWRAM_DATA struct CasinoScreen *gCasino = NULL;
static EWRAM_DATA struct Canvas *sCanvas = NULL;
static EWRAM_DATA const struct CasinoGame *sGame = NULL;

static const u16 sCanvas_Pal[] = INCGFX_U16("graphics/casino/ui.pal", ".gbapal");

static const u32 sDigits_Gfx[]     = INCGFX_U32("graphics/casino/digits.png", ".4bpp");
static const u32 sSparkle_Gfx[]    = INCGFX_U32("graphics/casino/sparkle.png", ".4bpp");
static const u32 sChips_Gfx[]      = INCGFX_U32("graphics/casino/chips.png", ".4bpp");
static const u32 sChipShadow_Gfx[] = INCGFX_U32("graphics/casino/chip_shadow.png", ".4bpp");
static const u32 sDice_Gfx[]       = INCGFX_U32("graphics/casino/dice.png", ".4bpp");
static const u32 sCup_Gfx[]        = INCGFX_U32("graphics/casino/cup.png", ".4bpp");
static const u32 sCupShadow_Gfx[]  = INCGFX_U32("graphics/casino/cup_shadow.png", ".4bpp");
static const u32 sPeople_Gfx[]     = INCGFX_U32("graphics/casino/people.png", ".4bpp");
static const u32 sPointer_Gfx[]    = INCGFX_U32("graphics/casino/pointer.png", ".4bpp");
static const u32 sCards_Gfx[]      = INCGFX_U32("graphics/casino/cards.png", ".4bpp");

static const struct
{
    const u32 *gfx;
    u8 frames, tiles; // tiles in a frame
    u8 shape, size;
    u8 width, height;
} sSheets[NUM_CASINO_SHEETS] =
{
    [SHEET_DIGITS]      = {sDigits_Gfx,     10,  2, SPRITE_SHAPE(8x16),  SPRITE_SIZE(8x16),   8, 16},
    [SHEET_SPARKLE]     = {sSparkle_Gfx,     1,  1, SPRITE_SHAPE(8x8),   SPRITE_SIZE(8x8),    8,  8},
    [SHEET_CHIP]        = {sChips_Gfx,       9,  8, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 32, 16},
    [SHEET_CHIP_SHADOW] = {sChipShadow_Gfx,  4,  8, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 32, 16},
    [SHEET_DIE]         = {sDice_Gfx,        6,  4, SPRITE_SHAPE(16x16), SPRITE_SIZE(16x16), 16, 16},
    [SHEET_CUP]         = {sCup_Gfx,         1, 16, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 32, 32},
    [SHEET_CUP_SHADOW]  = {sCupShadow_Gfx,   3,  8, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 32, 16},
    [SHEET_PEOPLE]      = {sPeople_Gfx,      3,  8, SPRITE_SHAPE(16x32), SPRITE_SIZE(16x32), 16, 32},
    [SHEET_POINTER]     = {sPointer_Gfx,     1,  4, SPRITE_SHAPE(16x16), SPRITE_SIZE(16x16), 16, 16},
    [SHEET_CARD]        = {sCards_Gfx,      53, 16, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 32, 32},
};

static const struct SpriteFrameImage sCardImage = {sCards_Gfx, 16 * TILE_SIZE_4BPP};

#define SHEET_TAG 0x5200
#define PAL_TAG   0x5300

static const u16 sDigits_Pal[]  = INCGFX_U16("graphics/casino/digits.pal", ".gbapal");
static const u16 sChips_Pal[]   = INCGFX_U16("graphics/casino/chips.pal", ".gbapal");
static const u16 sCup_Pal[]     = INCGFX_U16("graphics/casino/cup.pal", ".gbapal");
static const u16 sDice_Pal[]    = INCGFX_U16("graphics/casino/dice.pal", ".gbapal");
static const u16 sDiceDim_Pal[] = INCGFX_U16("graphics/casino/dice_dim.pal", ".gbapal");
static const u16 sDiceHot_Pal[] = INCGFX_U16("graphics/casino/dice_hot.pal", ".gbapal");
static const u16 sMei_Pal[]     = INCGFX_U16("graphics/casino/mei.pal", ".gbapal");
static const u16 sHouse_Pal[]   = INCGFX_U16("graphics/casino/house.pal", ".gbapal");
static const u16 sRex_Pal[]     = INCGFX_U16("graphics/casino/rex.pal", ".gbapal");
static const u16 sPointer_Pal[] = INCGFX_U16("graphics/casino/pointer.pal", ".gbapal");
static const u16 sCards_Pal[]   = INCGFX_U16("graphics/casino/cards.pal", ".gbapal");
static const u16 sJack_Pal[]    = INCGFX_U16("graphics/casino/cards_j.pal", ".gbapal");
static const u16 sQueen_Pal[]   = INCGFX_U16("graphics/casino/cards_q.pal", ".gbapal");
static const u16 sKing_Pal[]    = INCGFX_U16("graphics/casino/cards_k.pal", ".gbapal");

static const u16 *const sSpritePals[NUM_CASINO_PALS] =
{
    [CASINO_PAL_DIGITS]  = sDigits_Pal,
    [CASINO_PAL_CHIPS]   = sChips_Pal,
    [CASINO_PAL_CUP]     = sCup_Pal,
    [CASINO_PAL_DIE]     = sDice_Pal,
    [CASINO_PAL_DIE_DIM] = sDiceDim_Pal,
    [CASINO_PAL_DIE_HOT] = sDiceHot_Pal,
    [CASINO_PAL_MEI]     = sMei_Pal,
    [CASINO_PAL_HOUSE]   = sHouse_Pal,
    [CASINO_PAL_REX]     = sRex_Pal,
    [CASINO_PAL_POINTER] = sPointer_Pal,
    [CASINO_PAL_CARD]    = sCards_Pal,
    [CASINO_PAL_JACK]    = sJack_Pal,
    [CASINO_PAL_QUEEN]   = sQueen_Pal,
    [CASINO_PAL_KING]    = sKing_Pal,
};

// The canvas has two blocks of tiles, the table the third, the wheel the fourth. Maps go after the table's tiles
static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 22, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0},
    {.bg = 1, .charBaseIndex = 2, .mapBaseIndex = 23, .screenSize = 0, .paletteMode = 0, .priority = 2, .baseTile = 0},
    {.bg = 2, .charBaseIndex = 3, .mapBaseIndex = 21, .screenSize = 0, .paletteMode = 1, .priority = 3, .baseTile = 0},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    {.bg = 0, .tilemapLeft = 1, .tilemapTop = 15, .width = 28, .height = 4, .paletteNum = TEXT_PAL, .baseBlock = WINDOW_TILE},
    DUMMY_WIN_TEMPLATE,
};

static const u8 sText_NoCoins[] = _("You don't have enough COINS.\nCome back with at least 10!");

static void CB2_LoadCasino(void);
static void CB2_Casino(void);
static void CreateCounters(void);
static void UpdateCounters(void);

// ---- The canvas

static inline void PutPixel(s32 x, s32 y, u32 color)
{
    if ((u32)x < CANVAS_WIDTH * 8 && (u32)y < CANVAS_HEIGHT * 8)
    {
        u32 *row = &((u32 *)sCanvas->pixels)[(y / 8 * CANVAS_WIDTH + x / 8) * 8 + y % 8];
        u32 shift = x % 8 * 4;
        *row = (*row & ~(0xF << shift)) | color << shift;
    }
}

// Part of a row in one colour, eight pixels at a time
static void PutRow(s32 x0, s32 x1, s32 y, u32 color)
{
    u32 *row, left, right;

    x0 = max(x0, 0);
    x1 = min(x1, CANVAS_WIDTH * 8 - 1);
    if (x0 > x1 || (u32)y >= CANVAS_HEIGHT * 8)
        return;
    row = &((u32 *)sCanvas->pixels)[(y / 8 * CANVAS_WIDTH + x0 / 8) * 8 + y % 8];
    color *= 0x11111111;
    left = 0xFFFFFFFF << (x0 % 8 * 4);
    right = 0xFFFFFFFF >> (28 - x1 % 8 * 4);
    if (x0 / 8 == x1 / 8)
    {
        left &= right;
        *row = (*row & ~left) | (color & left);
        return;
    }
    *row = (*row & ~left) | (color & left);
    for (x0 = x0 / 8 + 1, row += 8; x0 < x1 / 8; x0++, row += 8)
        *row = color;
    *row = (*row & ~right) | (color & right);
}

static void MarkDirty(s32 y0, s32 y1)
{
    y0 = max(y0, 0) / 8;
    y1 = min(y1, CANVAS_HEIGHT * 8 - 1) / 8 + 1;
    if (sCanvas->dirtyFrom >= sCanvas->dirtyTo)
    {
        sCanvas->dirtyFrom = y0;
        sCanvas->dirtyTo = y1;
    }
    else
    {
        sCanvas->dirtyFrom = min(sCanvas->dirtyFrom, y0);
        sCanvas->dirtyTo = max(sCanvas->dirtyTo, y1);
    }
}

void Casino_Rect(s32 x0, s32 y0, s32 x1, s32 y1, u32 color)
{
    s32 y;

    for (y = y0; y <= y1; y++)
        PutRow(x0, x1, y, color);
    MarkDirty(y0, y1);
}

void Casino_Box(s32 x0, s32 y0, s32 x1, s32 y1, u32 color, u32 edge, s32 corner)
{
    s32 y;

    for (y = y0; y <= y1; y++)
    {
        s32 b = min(y - y0, y1 - y), cut = max(corner - b, 0);
        PutRow(x0 + cut, x1 - cut, y, edge);
        if (b != 0)
            PutRow(x0 + cut + 1, x1 - cut - 1, y, color);
    }
    MarkDirty(y0, y1);
}

u32 Casino_TextWidth(const u8 *str)
{
    u32 width = 0;

    for (; *str != EOS; str++)
    {
        if (sCanvas->glyphs[*str] != 0)
            width += sCapitals[sCanvas->glyphs[*str] - 1].width + 1;
    }
    return width == 0 ? 0 : width - 1;
}

static void DrawBits(s32 x, s32 y, u32 bits, u32 color)
{
    for (; bits != 0; bits >>= 1, x++)
    {
        if (bits & 1)
            PutPixel(x, y, color);
    }
}

// With an edge, the pixels round each letter instead of the letter
static void DrawText(s32 x, s32 y, const u8 *str, u32 color, bool32 isEdge)
{
    s32 j;

    for (; *str != EOS; str++)
    {
        u32 glyph = sCanvas->glyphs[*str];
        const u8 *rows;
        if (glyph == 0)
            continue;
        rows = sCapitals[glyph - 1].rows;
        if (isEdge)
        {
            for (j = -1; j <= 7; j++)
            {
                u32 bits = (j >= 1 ? rows[j - 1] : 0) | (j >= 0 && j <= 6 ? rows[j] : 0) | (j <= 5 ? rows[j + 1] : 0);
                DrawBits(x - 1, y + j, bits | bits << 1 | bits << 2, color);
            }
        }
        else
        {
            for (j = 0; j < 7; j++)
                DrawBits(x, y + j, rows[j], color);
        }
        x += sCapitals[glyph - 1].width + 1;
    }
}

void Casino_Text(s32 x, s32 y, const u8 *str, u32 color, u32 edge)
{
    if (edge != 0)
        DrawText(x, y, str, edge, TRUE);
    DrawText(x, y, str, color, FALSE);
    MarkDirty(y - 1, y + 7);
}

void Casino_TextMiddle(s32 x, s32 y, const u8 *str, u32 color, u32 edge)
{
    Casino_Text(x - Casino_TextWidth(str) / 2, y, str, color, edge);
}

void Casino_TextRight(s32 x, s32 y, const u8 *str, u32 color, u32 edge)
{
    Casino_Text(x - Casino_TextWidth(str), y, str, color, edge);
}

void Casino_Number(s32 x, s32 y, s32 n, u32 color, u32 edge)
{
    u8 text[8];

    ConvertIntToDecimalStringN(text, n, STR_CONV_MODE_LEFT_ALIGN, 5);
    Casino_TextRight(x, y, text, color, edge);
}

void Casino_Picture(s32 x, s32 y, const u8 *pixels, u32 width, u32 height)
{
    u32 i, j;

    for (j = 0; j < height; j++)
    {
        for (i = 0; i < width; i++)
        {
            if (pixels[j * width + i] != 0)
                PutPixel(x + i, y + j, pixels[j * width + i]);
        }
    }
    MarkDirty(y, y + height);
}

void Casino_ClearPanel(void)
{
    Casino_Rect(179, 34, 237, 133, 0);
}

void Casino_PanelBet(void)
{
    u8 text[12], *end;

    Casino_Rect(179, 34, 237, 74, 0);
    Casino_TextMiddle(208, 37, COMPOUND_STRING("YOUR BET"), UI_AMBER, UI_BLACK);
    end = StringCopy(text, COMPOUND_STRING("{LEFT_ARROW} "));
    end = ConvertIntToDecimalStringN(end, gCasino->bet, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringCopy(end, COMPOUND_STRING(" {RIGHT_ARROW}"));
    Casino_TextMiddle(208, 51, text, UI_WHITE, UI_BLACK);
    Casino_TextMiddle(208, 65, COMPOUND_STRING("10 TO 100"), UI_SILVER, UI_BLACK);
}

static s32 DrawHint(s32 x, const u8 *key, const u8 *what)
{
    static const u8 sCut[] = {4, 2, 1, 1, 0, 0, 0, 1, 1, 2, 4}; // round ends, as on the slot machine
    s32 j, a, b;

    if (key == NULL)
        return x;
    a = Casino_TextWidth(key) + 10;
    b = Casino_TextWidth(what) + 11;
    x -= a + b + 3;
    for (j = 0; j < ARRAY_COUNT(sCut); j++)
    {
        s32 end = x + a + b - 1 - sCut[j];
        bool32 isEdge = j == 0 || j == ARRAY_COUNT(sCut) - 1, isSlope = j == 1 || j == 2 || j == 8 || j == 9;
        Casino_Rect(x + sCut[j], 147 + j, x + a, 147 + j, UI_INK);
        Casino_Rect(x + a + 1, 147 + j, end, 147 + j, isEdge ? UI_RUST : UI_ORANGE);
        Casino_Rect(end - isSlope, 147 + j, end, 147 + j, UI_RUST);
    }
    Casino_Text(x + 5, 149, key, UI_WHITE, 0);
    Casino_Text(x + a + 6, 149, what, UI_WHITE, UI_RUST);
    return x;
}

void Casino_Bar(const u8 *key1, const u8 *what1, const u8 *key2, const u8 *what2, const u8 *key3, const u8 *what3)
{
    Casino_Rect(48, 144, 239, 159, 0);
    DrawHint(DrawHint(DrawHint(238, key3, what3), key2, what2), key1, what1);
}

// ---- Sprites

void Casino_PlaceSprite(struct Sprite *sprite, enum CasinoSheet sheet, s32 x, s32 y)
{
    sprite->x = x + sSheets[sheet].width / 2;
    sprite->y = y + sSheets[sheet].height / 2;
}

struct Sprite *Casino_AddSprite(enum CasinoSheet sheet, enum CasinoPal pal, u32 frame, s32 x, s32 y, u32 subpriority)
{
    struct OamData oam = {0};
    struct SpriteTemplate template = {0};
    struct Sprite *sprite;
    u32 id;

    oam.shape = sSheets[sheet].shape;
    oam.size = sSheets[sheet].size;
    oam.priority = 1;
    template.tileTag = sheet == SHEET_CARD ? TAG_NONE : SHEET_TAG + sheet;
    template.paletteTag = PAL_TAG + pal;
    template.oam = &oam;
    template.anims = gDummySpriteAnimTable;
    template.images = sheet == SHEET_CARD ? &sCardImage : NULL;
    template.affineAnims = gDummySpriteAffineAnimTable;
    template.callback = SpriteCallbackDummy;
    id = CreateSpriteUnchecked(&template, 0, 0, subpriority);
    if (id == MAX_SPRITES)
        return NULL;
    sprite = &gSprites[id];
    sprite->template = &gDummySpriteTemplate; // this one won't outlive this function
    Casino_PlaceSprite(sprite, sheet, x, y);
    if (sheet != SHEET_CARD)
        Casino_SetFrame(sprite, sheet, frame);
    return sprite;
}

void Casino_SetFrame(struct Sprite *sprite, enum CasinoSheet sheet, u32 frame)
{
    if (sprite != NULL)
        sprite->oam.tileNum = sprite->sheetTileStart + frame * sSheets[sheet].tiles;
}

void Casino_SetPal(struct Sprite *sprite, enum CasinoPal pal)
{
    if (sprite != NULL)
        sprite->oam.paletteNum = IndexOfSpritePaletteTag(PAL_TAG + pal);
}

void Casino_RemoveSprite(struct Sprite **sprite)
{
    if (*sprite != NULL)
    {
        Casino_StopTurning(*sprite);
        DestroySprite(*sprite);
        *sprite = NULL;
    }
}

void Casino_LetTurn(struct Sprite *sprite)
{
    u32 matrix = AllocOamMatrix();

    if (matrix == 0xFF)
        return;
    sprite->oam.matrixNum = matrix;
    sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, ST_OAM_AFFINE_DOUBLE);
    SetOamMatrix(matrix, 0x100, 0, 0, 0x100);
}

void Casino_StopTurning(struct Sprite *sprite)
{
    if (sprite->oam.affineMode == ST_OAM_AFFINE_OFF)
        return;
    FreeOamMatrix(sprite->oam.matrixNum);
    sprite->oam.matrixNum = 0;
    sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
    CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, ST_OAM_AFFINE_OFF);
}

s32 Casino_Ease(s32 from, s32 to, s32 t, s32 length)
{
    if (t >= length)
        return to;
    if (t <= 0)
        return from;
    t = t * 256 / length;
    t = t * t / 256 * (3 * 256 - 2 * t) / 256;
    return from + (to - from) * t / 256;
}

#define sFromX    data[0]
#define sFromY    data[1]
#define sToX      data[2]
#define sToY      data[3]
#define sTime     data[4]
#define sLength   data[5]

static void SpriteCB_Glide(struct Sprite *sprite)
{
    sprite->sTime++;
    sprite->x = Casino_Ease(sprite->sFromX, sprite->sToX, sprite->sTime, sprite->sLength);
    sprite->y = Casino_Ease(sprite->sFromY, sprite->sToY, sprite->sTime, sprite->sLength);
    if (sprite->sTime >= sprite->sLength)
        sprite->callback = SpriteCallbackDummy;
}

void Casino_Glide(struct Sprite *sprite, enum CasinoSheet sheet, s32 x, s32 y, u32 frames, u32 delay)
{
    if (sprite == NULL)
        return;
    sprite->sFromX = sprite->x;
    sprite->sFromY = sprite->y;
    sprite->sToX = x + sSheets[sheet].width / 2;
    sprite->sToY = y + sSheets[sheet].height / 2;
    sprite->sTime = -(s32)delay;
    sprite->sLength = frames;
    sprite->callback = SpriteCB_Glide;
}

bool32 Casino_IsGliding(const struct Sprite *sprite)
{
    return sprite != NULL && sprite->callback == SpriteCB_Glide;
}

s32 Casino_Sin(u32 angle)
{
    s32 from = gSineTable[angle >> 8 & 0xFF], to = gSineTable[(angle >> 8 & 0xFF) + 1];
    return from + (to - from) * (s32)(angle & 0xFF) / 256;
}

void Casino_Turn(struct Sprite *sprite, s32 angle, s32 wide, s32 tall)
{
    s32 sin = Casino_Sin(angle), cos = Casino_Sin(angle + 0x4000);

    if (sprite->oam.affineMode == ST_OAM_AFFINE_OFF)
        return;
    SetOamMatrix(sprite->oam.matrixNum, cos * 256 / wide, sin * 256 / wide, -sin * 256 / tall, cos * 256 / tall);
}

// A stack of chips, the biggest at the bottom: gold is 100, blue 50 and red 10. foot is the cloth under the middle of it
void Casino_StackChips(struct Sprite **chips, u32 coins, s32 x, s32 foot, u32 subpriority)
{
    static const u8 sWorth[] = {100, 50, 10}, sFrame[] = {6, 3, 0};
    static const s8 sLean[] = {0, 1, 0, -1, 0}; // nobody stacks them dead straight
    u32 n = 0, i = 0;

    Casino_ClearChips(chips);
    while (n < CHIPS_IN_STACK && i < ARRAY_COUNT(sWorth))
    {
        bool32 isLast;
        if (coins < sWorth[i])
        {
            i++;
            continue;
        }
        coins -= sWorth[i];
        isLast = coins < 10 || n == CHIPS_IN_STACK - 1;
        chips[n] = Casino_AddSprite(SHEET_CHIP, CASINO_PAL_CHIPS, sFrame[i] + (isLast ? 0 : 1 + n % 2), x - 16 + sLean[n], foot - 5 - (n + 1) * 4, subpriority - n);
        n++;
    }
    if (n != 0)
        chips[CHIPS_IN_STACK] = Casino_AddSprite(SHEET_CHIP_SHADOW, CASINO_PAL_CUP, min(n, 4) - 1, x - 14, foot - 7, subpriority + 1);
}

void Casino_ClearChips(struct Sprite **chips)
{
    u32 i;

    for (i = 0; i <= CHIPS_IN_STACK; i++)
        Casino_RemoveSprite(&chips[i]);
}

void Casino_LoadCard(struct Sprite *sprite, u32 card)
{
    static const u8 sCourt[] = {CASINO_PAL_JACK, CASINO_PAL_QUEEN, CASINO_PAL_KING};
    u32 rank = CARD_RANK(card);

    RequestSpriteCopy((const u8 *)sCards_Gfx + card * 16 * TILE_SIZE_4BPP, (u8 *)OBJ_VRAM0 + sprite->oam.tileNum * TILE_SIZE_4BPP, 16 * TILE_SIZE_4BPP);
    Casino_SetPal(sprite, card < CARDS_IN_DECK && rank >= 10 ? sCourt[rank - 10] : CASINO_PAL_CARD);
}

void Casino_GreyPal(enum CasinoPal pal)
{
    u16 colors[16];
    u32 i;

    for (i = 0; i < 16; i++)
    {
        u32 color = sSpritePals[pal][i], grey = (GET_R(color) + GET_G(color) + GET_B(color)) / 4;
        colors[i] = RGB2(grey, grey, grey + 1);
    }
    LoadPalette(colors, OBJ_PLTT_ID(IndexOfSpritePaletteTag(PAL_TAG + pal)), PLTT_SIZE_4BPP);
}

void Casino_RestorePal(enum CasinoPal pal)
{
    LoadPalette(sSpritePals[pal], OBJ_PLTT_ID(IndexOfSpritePaletteTag(PAL_TAG + pal)), PLTT_SIZE_4BPP);
}

static void SpriteCB_Sparkle(struct Sprite *sprite)
{
    sprite->invisible = (++sprite->data[0] & 31) >= 16;
}

void Casino_Sparkle(const u8 (*places)[2], u32 count)
{
    u32 i;

    Casino_StopSparkling();
    for (i = 0; i < count && i < MAX_SPARKLES; i++)
    {
        sCanvas->sparkles[i] = Casino_AddSprite(SHEET_SPARKLE, CASINO_PAL_CHIPS, 0, places[i][0] - 1, places[i][1] - 1, 0);
        if (sCanvas->sparkles[i] != NULL)
        {
            sCanvas->sparkles[i]->data[0] = i * 9;
            sCanvas->sparkles[i]->callback = SpriteCB_Sparkle;
        }
    }
}

void Casino_StopSparkling(void)
{
    u32 i;

    for (i = 0; i < MAX_SPARKLES; i++)
        Casino_RemoveSprite(&sCanvas->sparkles[i]);
}

// ---- Coins

static void CreateCounters(void)
{
    u32 i;

    for (i = 0; i < 4; i++)
    {
        sCanvas->credit[i] = Casino_AddSprite(SHEET_DIGITS, CASINO_PAL_DIGITS, 0, 178 + i * 7, 15, 0);
        sCanvas->payout[i] = Casino_AddSprite(SHEET_DIGITS, CASINO_PAL_DIGITS, 0, 210 + i * 7, 15, 0);
    }
}

static void ShowDigits(struct Sprite **digits, u32 n)
{
    s32 i;

    for (i = 3; i >= 0; i--)
    {
        digits[i]->invisible = n == 0 && i != 3;
        Casino_SetFrame(digits[i], SHEET_DIGITS, n % 10);
        n /= 10;
    }
}

static u32 StepTowards(u32 from, u32 to)
{
    u32 step = (from < to ? to - from : from - to) / 12 + 1;
    return from < to ? from + step : from > to ? from - step : to;
}

static void UpdateCounters(void)
{
    if (Casino_IsCounting() && ++sCanvas->countTimer % 3 == 0)
    {
        if (gCasino->shownCoins < GetCoins() && sCanvas->countTimer % 6 == 0)
            PlaySE(SE_PIN);
        gCasino->shownCoins = StepTowards(gCasino->shownCoins, GetCoins());
        gCasino->shownRight = StepTowards(gCasino->shownRight, gCasino->right);
    }
    ShowDigits(sCanvas->credit, gCasino->shownCoins);
    ShowDigits(sCanvas->payout, gCasino->shownRight);
}

bool32 Casino_IsCounting(void)
{
    return gCasino->shownCoins != GetCoins() || gCasino->shownRight != gCasino->right;
}

void Casino_HurryCounters(void)
{
    gCasino->shownCoins = GetCoins();
    gCasino->shownRight = gCasino->right;
}

bool32 Casino_ChooseBet(void)
{
    u32 most = Casino_MaxBet(GetCoins()), bet = min(gCasino->bet, most);

    if (JOY_REPEAT(DPAD_RIGHT | DPAD_UP) && bet < most)
        bet += CASINO_BET_STEP;
    else if (JOY_REPEAT(DPAD_LEFT | DPAD_DOWN) && bet > CASINO_MIN_BET)
        bet -= CASINO_BET_STEP;
    if (bet == gCasino->bet)
        return FALSE;
    gCasino->bet = bet;
    PlaySE(SE_SELECT);
    return TRUE;
}

void Casino_TakeCoins(u32 coins)
{
    RemoveCoins(coins);
    PlaySE(SE_SHOP);
}

bool32 Casino_PayCoins(u32 coins)
{
    bool32 fits = GetCoins() + coins <= MAX_COINS;

    AddCoins(coins);
    return fits;
}

// ---- The page of rules, over the table. Whatever's under it is put back

static void State_Rules(void);
static EWRAM_DATA void (*sStateUnderRules)(void) = NULL;

bool32 Casino_OpenRules(void)
{
    u32 i;

    if (sGame->rules == NULL || !JOY_NEW(SELECT_BUTTON))
        return FALSE;
    sCanvas->underRules = Alloc(sizeof(sCanvas->pixels));
    if (sCanvas->underRules == NULL)
        return FALSE;
    CpuFastCopy(sCanvas->pixels, sCanvas->underRules, sizeof(sCanvas->pixels));
    for (i = 0; i < MAX_SPRITES; i++)
    {
        sCanvas->hidden[i] = gSprites[i].inUse && gSprites[i].oam.priority == 0 && !gSprites[i].invisible;
        if (sCanvas->hidden[i])
            gSprites[i].invisible = TRUE;
    }
    PlaySE(SE_SELECT);
    Casino_Box(3, 15, 172, 140, UI_GREY, UI_BLACK, 2);
    for (i = 0; sGame->rules[i] != NULL; i++)
        Casino_Text(11, 22 + i * 12, sGame->rules[i], i == 0 ? UI_AMBER : UI_WHITE, UI_BLACK);
    Casino_Bar(COMPOUND_STRING("SELECT"), COMPOUND_STRING("BACK"), NULL, NULL, NULL, NULL);
    sStateUnderRules = gCasino->state;
    gCasino->state = State_Rules;
    return TRUE;
}

static void State_Rules(void)
{
    u32 i;

    if (!JOY_NEW(SELECT_BUTTON | A_BUTTON | B_BUTTON))
        return;
    PlaySE(SE_SELECT);
    CpuFastCopy(sCanvas->underRules, sCanvas->pixels, sizeof(sCanvas->pixels));
    FREE_AND_SET_NULL(sCanvas->underRules);
    MarkDirty(0, DISPLAY_HEIGHT - 1);
    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (sCanvas->hidden[i])
            gSprites[i].invisible = FALSE;
    }
    gCasino->state = sStateUnderRules; // and not Casino_Go, which would start it over
}

// ---- Not enough coins to play: says so in the game's own message box, and leaves

void Casino_State_NoCoins(void)
{
    if (gCasino->timer == 0)
    {
        sCanvas->windowId = 0;
        DrawStdFrameWithCustomTileAndPalette(sCanvas->windowId, FALSE, FRAME_TILE, FRAME_PAL);
        AddTextPrinterParameterized(sCanvas->windowId, FONT_NORMAL, sText_NoCoins, 0, 1, TEXT_SKIP_DRAW, NULL);
        PutWindowTilemap(sCanvas->windowId);
        CopyWindowToVram(sCanvas->windowId, COPYWIN_FULL);
        PlaySE(SE_BOO);
    }
    else if (gCasino->timer > 10 && JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Casino_Quit();
    }
}

// ---- The way in and out

void Casino_Go(void (*state)(void))
{
    gCasino->state = state;
    gCasino->timer = 0xFFFF; // 0 once this frame is done
}

static void VBlankCB_Casino(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    if (sCanvas->drawn && sCanvas->dirtyFrom < sCanvas->dirtyTo)
    {
        u32 row = CANVAS_WIDTH * TILE_SIZE_4BPP;
        DmaCopy32(3, &sCanvas->pixels[sCanvas->dirtyFrom * row], BG_CHAR_ADDR(0) + sCanvas->dirtyFrom * row, (sCanvas->dirtyTo - sCanvas->dirtyFrom) * row);
        sCanvas->dirtyFrom = sCanvas->dirtyTo = 0;
    }
}

static void Task_FadeToCasino(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        SetMainCallback2(CB2_LoadCasino);
        gMain.state = 0;
        DestroyTask(taskId);
    }
}

void Casino_Open(const struct CasinoGame *game)
{
    sGame = game;
    LockPlayerFieldControls();
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    CreateTask(Task_FadeToCasino, 0);
}

static void CB2_LoadCasino(void)
{
    u32 i;

    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        ScanlineEffect_Stop();
        SetVBlankHBlankCallbacksToNull();
        ResetVramOamAndBgCntRegs();
        ResetAllBgsCoordinates();
        ResetPaletteFade();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetTasks();
        ResetTempTileDataBuffers();
        break;
    case 1:
        gCasino = AllocZeroed(sizeof(*gCasino));
        sCanvas = AllocZeroed(sizeof(*sCanvas));
        gCasino->work = AllocZeroed(sGame->workSize);
        gCasino->shownCoins = GetCoins();
        gCasino->bet = min(50, Casino_MaxBet(GetCoins()));
        for (i = 0; i < ARRAY_COUNT(sCapitals); i++)
            sCanvas->glyphs[sCapitals[i].code] = i + 1;
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(sGame->hasWheel ? 1 : 0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        for (i = 0; i < 2; i++)
            SetBgTilemapBuffer(i, sCanvas->maps[i]);
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        break;
    case 2:
        LoadPalette(sGame->palette, BG_PLTT_ID(0), 5 * PLTT_SIZE_4BPP);
        LoadPalette(sCanvas_Pal, BG_PLTT_ID(CANVAS_PAL), PLTT_SIZE_4BPP);
        LoadUserWindowBorderGfx(0, FRAME_TILE, BG_PLTT_ID(FRAME_PAL));
        Menu_LoadStdPalAt(BG_PLTT_ID(TEXT_PAL));
        DecompressAndCopyTileDataToVram(1, sGame->tiles, 0, 0, 0);
        break;
    case 3:
        if (FreeTempTileDataBuffersIfPossible())
            return;
        for (i = 0; i < CANVAS_TILES; i++)
            sCanvas->maps[0][i / CANVAS_WIDTH * 32 + i % CANVAS_WIDTH] = i | CANVAS_PAL << 12;
        CpuCopy16(sGame->map, sCanvas->maps[1], BG_SCREEN_SIZE);
        CopyBgTilemapBufferToVram(0);
        CopyBgTilemapBufferToVram(1);
        break;
    case 4:
        for (i = 0; i < NUM_CASINO_SHEETS; i++)
        {
            if (sGame->sheets & (1 << i))
            {
                struct SpriteSheet sheet = {sSheets[i].gfx, sSheets[i].frames * sSheets[i].tiles * TILE_SIZE_4BPP, SHEET_TAG + i};
                LoadSpriteSheet(&sheet);
            }
        }
        for (i = 0; i < NUM_CASINO_PALS; i++)
        {
            if (sGame->pals & (1 << i))
            {
                struct SpritePalette pal = {sSpritePals[i], PAL_TAG + i};
                LoadSpritePalette(&pal);
            }
        }
        gAffineAnimsDisabled = TRUE; // the matrices are set by hand
        break;
    case 5:
        CreateCounters();
        MarkDirty(0, DISPLAY_HEIGHT - 1);
        sGame->open();
        UpdateCounters();
        AnimateSprites();
        BuildOamBuffer();
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        Casino_Go(sGame->state);
        gCasino->timer = 0;
        break;
    case 6:
        SetGpuReg(REG_OFFSET_DISPCNT, (sGame->hasWheel ? DISPCNT_MODE_1 : DISPCNT_MODE_0) | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        ShowBg(0);
        ShowBg(1);
        if (sGame->hasWheel)
            ShowBg(2);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        EnableInterrupts(INTR_FLAG_VBLANK);
        SetVBlankCallback(VBlankCB_Casino);
        SetMainCallback2(CB2_Casino);
        return;
    }
    gMain.state++;
}

static void CB2_Casino(void)
{
    sCanvas->drawn = FALSE;
    RunTasks();
    if (!gPaletteFade.active && !sCanvas->quitting)
    {
        gCasino->state();
        if (gCasino->state != State_Rules)
            gCasino->timer++;
    }
    if (sGame->everyFrame != NULL)
        sGame->everyFrame();
    UpdateCounters();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
    if (sCanvas != NULL)
        sCanvas->drawn = TRUE;
}

static void Task_Quit(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    // Nobody should sit in the dark until a jingle ends. The casino's music is only paused under it, so let that go on
    if (!IsFanfareTaskInactive())
    {
        m4aSongNumStop(MUS_SLOTS_WIN);
        m4aSongNumStop(MUS_SLOTS_JACKPOT);
        m4aMPlayContinue(&gMPlayInfo_BGM);
    }
    SetVBlankCallback(NULL);
    DestroyTask(taskId);
    FreeAllWindowBuffers();
    ResetVramOamAndBgCntRegs();
    ResetAllBgsCoordinates();
    ResetPaletteFade();
    ResetSpriteData(); // which lets affine animations run again
    FreeAllSpritePalettes();
    Free(gCasino->work);
    TRY_FREE_AND_SET_NULL(sCanvas->underRules);
    FREE_AND_SET_NULL(gCasino);
    FREE_AND_SET_NULL(sCanvas);
    gFieldCallback = FieldCB_ContinueScriptHandleMusic;
    SetMainCallback2(CB2_ReturnToField);
}

void Casino_Quit(void)
{
    if (sCanvas->quitting)
        return;
    sCanvas->quitting = TRUE;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    CreateTask(Task_Quit, 0);
}
