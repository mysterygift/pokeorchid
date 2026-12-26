// Orchid: a forest canopy, dappled light over the map (Galangal Forest; the owner's canopy B, 26 December 2026).
//
// Turned on per map by "canopy": true in its map.json (Porymap shows it as a custom attribute), which sets
// gMapHeader.canopy. The owner's picture, its blobs lifted whole onto a 128 x 128 tile that repeats
// (dev_scripts/galangal/canopy_gfx.py), is laid over the screen as 20 semi-transparent 64 x 64 sprites,
// as horizontal fog is. It is pinned to the ground and scrolls with the camera.
//
// The sprites have the people's priority and the lowest subpriority, so they are drawn under every person,
// shadow and field effect and over the map's middle and bottom layers: people stay untinted. Canopy maps
// keep their trees in those layers (gTileset_Galangal's COVERED copies of General's woods trees). Fog and
// other blending weather replace the canopy while they last. Its own blend is eva 8, evb 10.
#include "global.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "orchid_canopy.h"
#include "palette.h"
#include "sprite.h"
#include "constants/field_weather.h"

#define GFXTAG_CANOPY 0x12E0
#define PALTAG_CANOPY 0x12E0
#define CANOPY_EVA 8
#define CANOPY_EVB 10
#define NUM_CANOPY_COLS 5
#define NUM_CANOPY_ROWS 4
#define NUM_CANOPY_SPRITES (NUM_CANOPY_COLS * NUM_CANOPY_ROWS)

static const u32 sCanopyTiles[] = INCGFX_U32("graphics/field_effects/canopy/canopy.png", ".4bpp");
static const u16 sCanopyPalette[] = INCGFX_U16("graphics/field_effects/canopy/canopy.pal", ".gbapal");

static const struct OamData sOam_Canopy =
{
    .objMode = ST_OAM_OBJ_BLEND,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 2,
};

static const union AnimCmd sAnim_Canopy0[] = { ANIMCMD_FRAME(0, 1), ANIMCMD_END };
static const union AnimCmd sAnim_Canopy1[] = { ANIMCMD_FRAME(64, 1), ANIMCMD_END };
static const union AnimCmd sAnim_Canopy2[] = { ANIMCMD_FRAME(128, 1), ANIMCMD_END };
static const union AnimCmd sAnim_Canopy3[] = { ANIMCMD_FRAME(192, 1), ANIMCMD_END };
static const union AnimCmd *const sAnims_Canopy[] = { sAnim_Canopy0, sAnim_Canopy1, sAnim_Canopy2, sAnim_Canopy3 };

static void SpriteCB_Canopy(struct Sprite *sprite);

static const struct SpriteTemplate sSpriteTemplate_Canopy =
{
    .tileTag = GFXTAG_CANOPY,
    .paletteTag = PALTAG_CANOPY,
    .oam = &sOam_Canopy,
    .anims = sAnims_Canopy,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Canopy,
};

static EWRAM_DATA u8 sCanopySpriteIds[NUM_CANOPY_SPRITES] = {0};
static EWRAM_DATA bool8 sCanopyCreated = FALSE;

#define sCol    data[0]
#define sRow    data[1]
#define sFrame  data[2]

// Each sprite covers one 64 x 64 square of the screen, from just off its top left; which quarter of the tile
// it shows follows from where that square is on the ground.
static void SpriteCB_Canopy(struct Sprite *sprite)
{
    s32 ox = gSpriteCoordOffsetX, oy = gSpriteCoordOffsetY;
    s32 left = (ox & 63) - 64 + sprite->sCol * 64;
    s32 top = (oy & 63) - 64 + sprite->sRow * 64;
    u32 frame = ((sprite->sCol - 1 - (ox >> 6)) & 1) | (((sprite->sRow - 1 - (oy >> 6)) & 1) << 1);

    sprite->x = left + 32;
    sprite->y = top + 32;
    sprite->invisible = IsWeatherAlphaBlend();
    if (frame != sprite->sFrame)
    {
        sprite->sFrame = frame;
        StartSpriteAnim(sprite, frame);
    }
}

static void CreateCanopySprites(void)
{
    u32 i;
    struct SpriteSheet sheet = { .data = sCanopyTiles, .size = sizeof(sCanopyTiles), .tag = GFXTAG_CANOPY };
    struct SpritePalette pal = { .data = sCanopyPalette, .tag = PALTAG_CANOPY };

    if (LoadSpriteSheet(&sheet) == 0)
        return; // no room in sprite memory: no canopy this time, rather than a broken one
    LoadSpritePalette(&pal);
    for (i = 0; i < NUM_CANOPY_SPRITES; i++)
    {
        u8 spriteId = CreateSpriteAtEnd(&sSpriteTemplate_Canopy, 0, 0, 0xFF);
        sCanopySpriteIds[i] = spriteId;
        if (spriteId == MAX_SPRITES)
            continue;
        gSprites[spriteId].sCol = i % NUM_CANOPY_COLS;
        gSprites[spriteId].sRow = i / NUM_CANOPY_COLS;
        gSprites[spriteId].sFrame = 0xFF;
        gSprites[spriteId].coordOffsetEnabled = FALSE;
        SpriteCB_Canopy(&gSprites[spriteId]);
    }
    sCanopyCreated = TRUE;
}

static void DestroyCanopySprites(void)
{
    u32 i;
    for (i = 0; i < NUM_CANOPY_SPRITES; i++)
    {
        if (sCanopySpriteIds[i] != MAX_SPRITES)
            DestroySprite(&gSprites[sCanopySpriteIds[i]]);
    }
    FreeSpriteTilesByTag(GFXTAG_CANOPY);
    FreeSpritePaletteByTag(PALTAG_CANOPY);
    sCanopyCreated = FALSE;
}

// Called when the weather starts on a map load, after every sprite was cleared: the old ids mean nothing now.
void Canopy_Reset(void)
{
    sCanopyCreated = FALSE;
}

// Called every frame by the weather task.
void Canopy_Update(void)
{
    if (gMapHeader.canopy && !sCanopyCreated)
        CreateCanopySprites();
    else if (!gMapHeader.canopy && sCanopyCreated)
        DestroyCanopySprites();

    // The blend is shared with shadows and weather. Leave it alone during a screen fade (lighten or darken)
    // and while fog-like weather draws its own; otherwise keep the canopy's.
    if (sCanopyCreated && !IsWeatherAlphaBlend()
     && (GetGpuReg(REG_OFFSET_BLDCNT) & BLDCNT_EFFECT_EFF_MASK) == BLDCNT_EFFECT_BLEND)
    {
        SetGpuRegBits(REG_OFFSET_WININ, WININ_WIN0_CLR | WININ_WIN1_CLR);
        SetGpuRegBits(REG_OFFSET_WINOUT, WINOUT_WIN01_CLR);
        SetGpuRegBits(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_BD);
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(CANOPY_EVA, CANOPY_EVB));
    }
}
