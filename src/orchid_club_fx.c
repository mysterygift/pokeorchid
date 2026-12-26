// Battle Club in-battle lighting: the beat and the vibe made visible.
//
// The club backdrop (BATTLE_ENVIRONMENT_CLUB) is drawn in its LIT colours, one palette per vibe light.
// Darkness is a BLDY darken on BG3 + the backdrop colour only, so the tray, healthboxes and Pokémon
// are never dimmed. Encore's spotlight sprite, used the way Encore uses it (an OBJ window the colour
// effect skips), shows the lit club through two cones. A DROP flashes, shakes and throws Flatter's
// confetti; a crowd cheer gets Encore's clapping hands. A small HUD shows the beat now and next.
//
// Everything pauses while any battle animation runs (they share these registers) and fades back in
// after. Design review: "Battle Club Effects Review" artifact, round 2.
#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_main.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "main.h"
#include "palette.h"
#include "random.h"
#include "sound.h"
#include "sprite.h"
#include "test_runner.h"
#include "trig.h"
#include "orchid_battle.h"
#include "orchid_club.h"
#include "orchid_club_fx.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "data/orchid_club_fx_palettes.h"

#define TAG_CLUB_SPOT     0x5C10
#define TAG_CLUB_CONFETTI 0x5C11
#define TAG_CLUB_HAND     0x5C12
#define TAG_CLUB_HUD      0x5C13

#define CONFETTI_COUNT 18
#define CALM_FRAMES    4   // quiet frames after an animation before the lights come back
#define FADE_FRAMES    8
#define CLAP_FRAMES    36  // three claps
#define FLASH_FRAMES   5
#define CLUB_BG_PAL    2   // BG palette of the backdrop

#define BLDCNT_DARK  (BLDCNT_TGT1_BG3 | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN)
#define BLDCNT_FLASH (BLDCNT_TGT1_BG3 | BLDCNT_TGT1_BD | BLDCNT_TGT1_OBJ | BLDCNT_EFFECT_LIGHTEN)
#define WINOUT_IDLE  (WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR | WINOUT_WINOBJ_BG_ALL | WINOUT_WINOBJ_OBJ | WINOUT_WINOBJ_CLR)
#define WINOUT_SPOT  (WINOUT_IDLE & ~WINOUT_WINOBJ_CLR) // no darkness inside the cones

#define HUD_W 61
#define HUD_H 14
#define HUD_X 177 // left edge on screen
#define HUD_Y 1

static const u8 sDarkness[] = {[ORCHID_BEAT_QUIET] = 10, [ORCHID_BEAT_LOUD] = 8, [ORCHID_BEAT_DROP] = 4};
static const s8 sShake[FLASH_FRAMES] = {2, -2, 1, -1, 0};

struct ClubFx
{
    u8 on:1;           // this battle is a Club battle
    u8 started:1;      // the first turn has begun
    u8 lit:1;          // our sprites and registers are up
    u8 flashPending:1;
    u8 clapPending:1;
    u8 ledPhase:1;
    u8 hudPulse:1;
    u8 hudDirty:1;
    u8 lights;
    u8 turn;
    u8 beat;
    u8 next;
    u8 calm;
    u8 fade;
    u8 flash;          // frames of flash left
    u8 clap;           // frames of clapping left
    u8 groove;         // groove shown on the HUD
    u16 timer;
    u8 coneIds[2];
    u8 confettiIds[CONFETTI_COUNT];
    u8 handIds[2];
    u8 hudId;
};

static EWRAM_DATA struct ClubFx sFx = {0};
static EWRAM_DATA u32 sHudGfx[0x400 / 4] = {0}; // 64x32, 4bpp

// ---------------------------------------------------------------- graphics

static const union AffineAnimCmd sAffineAnim_FoeCone[] =
{
    AFFINEANIMCMD_FRAME(0x155, 0x108, 0, 0), // from the lamp over the foe's stage to just past it
    AFFINEANIMCMD_END,
};
static const union AffineAnimCmd sAffineAnim_PlayerCone[] =
{
    AFFINEANIMCMD_FRAME(0x1EA, 0x1C6, 0, 0),
    AFFINEANIMCMD_END,
};
static const union AffineAnimCmd *const sAffineAnims_FoeCone[] = {sAffineAnim_FoeCone};
static const union AffineAnimCmd *const sAffineAnims_PlayerCone[] = {sAffineAnim_PlayerCone};

// the cone's apex hangs from a truss lamp (y 12); x, y are the sprite centres
static const s16 sConePos[2][2] = {{180, 45}, {70, 69}};

static const struct SpriteTemplate sConeTemplates[2] =
{
    {
        .tileTag = TAG_CLUB_SPOT,
        .paletteTag = TAG_NONE,
        .oam = &gOamData_AffineDouble_ObjNormal_64x64,
        .anims = gDummySpriteAnimTable,
        .affineAnims = sAffineAnims_FoeCone,
        .callback = SpriteCallbackDummy,
    },
    {
        .tileTag = TAG_CLUB_SPOT,
        .paletteTag = TAG_NONE,
        .oam = &gOamData_AffineDouble_ObjNormal_64x64,
        .anims = gDummySpriteAnimTable,
        .affineAnims = sAffineAnims_PlayerCone,
        .callback = SpriteCallbackDummy,
    },
};

static const struct OamData sOam_Confetti =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 2, // behind the healthboxes
};

static const struct SpriteTemplate sConfettiTemplate =
{
    .tileTag = TAG_CLUB_CONFETTI,
    .paletteTag = TAG_CLUB_CONFETTI,
    .oam = &sOam_Confetti,
    .anims = gDummySpriteAnimTable,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct OamData sOam_Hand =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 1,
};

static const struct SpriteTemplate sHandTemplate =
{
    .tileTag = TAG_CLUB_HAND,
    .paletteTag = TAG_CLUB_HAND,
    .oam = &sOam_Hand,
    .anims = gDummySpriteAnimTable,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct OamData sOam_Hud =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .shape = SPRITE_SHAPE(64x32),
    .size = SPRITE_SIZE(64x32),
    .priority = 0,
};

static const struct SpriteTemplate sHudTemplate =
{
    .tileTag = TAG_CLUB_HUD,
    .paletteTag = TAG_CLUB_HUD,
    .oam = &sOam_Hud,
    .anims = gDummySpriteAnimTable,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

// The existing move-animation art, loaded under our own tags so an animation can never free it
static const struct CompressedSpriteSheet sSpotSheet = {gBattleAnimSpriteGfx_Spotlight, 0x800, TAG_CLUB_SPOT};
static const struct CompressedSpriteSheet sConfettiSheet = {gBattleAnimSpriteGfx_Confetti, 0x180, TAG_CLUB_CONFETTI};
static const struct SpritePalette sConfettiPalette = {gBattleAnimSpritePal_Confetti, TAG_CLUB_CONFETTI};
static const struct CompressedSpriteSheet sHandSheet = {gBattleAnimSpriteGfx_TagHand, 0x400, TAG_CLUB_HAND};
static const struct SpritePalette sHandPalette = {gBattleAnimSpritePal_Finger, TAG_CLUB_HAND};

// HUD colours
enum
{
    HUD_CLEAR, HUD_INK, HUD_FACE, HUD_DIM, HUD_WHITE,
    HUD_QUIET, HUD_LOUD, HUD_DROP, HUD_QUIET_DIM, HUD_LOUD_DIM, HUD_DROP_DIM, HUD_PALE,
};

static const u16 sHudPalette[16] =
{
    [HUD_CLEAR]     = RGB(0, 0, 0),
    [HUD_INK]       = RGB(3, 3, 4),
    [HUD_FACE]      = RGB(6, 5, 9),
    [HUD_DIM]       = RGB(11, 10, 14),
    [HUD_WHITE]     = RGB(31, 31, 31),
    [HUD_QUIET]     = RGB(14, 22, 31),
    [HUD_LOUD]      = RGB(31, 12, 23),
    [HUD_DROP]      = RGB(31, 27, 8),
    [HUD_QUIET_DIM] = RGB(10, 14, 21),
    [HUD_LOUD_DIM]  = RGB(19, 10, 16),
    [HUD_DROP_DIM]  = RGB(19, 17, 8),
    [HUD_PALE]      = RGB(31, 31, 25),
};

static const struct SpritePalette sHudSpritePalette = {sHudPalette, TAG_CLUB_HUD};

// a note (quiet), a speaker (LOUD), an arrow onto a line (DROP); bit 7 = leftmost pixel
static const u8 sBeatIcons[][8] =
{
    [ORCHID_BEAT_QUIET] = {0x0C, 0x0A, 0x09, 0x08, 0x38, 0x78, 0x30, 0x00},
    [ORCHID_BEAT_LOUD]  = {0x10, 0x34, 0xE2, 0xEA, 0xEA, 0xE2, 0x34, 0x10},
    [ORCHID_BEAT_DROP]  = {0x18, 0x18, 0x18, 0xFE, 0x7C, 0x38, 0x10, 0xFF},
};

// ---------------------------------------------------------------- the HUD

static void HudPixel(u32 x, u32 y, u32 color)
{
    u8 *b = (u8 *)sHudGfx + ((y / 8) * 8 + x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2;

    if (x & 1)
        *b = (*b & 0x0F) | (color << 4);
    else
        *b = (*b & 0xF0) | color;
}

static void HudRect(u32 x0, u32 y0, u32 x1, u32 y1, u32 color) // inclusive
{
    u32 x, y;

    for (y = y0; y <= y1; y++)
        for (x = x0; x <= x1; x++)
            HudPixel(x, y, color);
}

static void HudIcon(u32 x, u32 beat, u32 color)
{
    u32 i, j;

    for (j = 0; j < 8; j++)
        for (i = 0; i < 8; i++)
            if (sBeatIcons[beat][j] & (0x80 >> i))
                HudPixel(x + i, 3 + j, color);
}

static void DrawHud(void)
{
    u32 i, color;

    memset(sHudGfx, 0, sizeof(sHudGfx));
    HudRect(1, 0, HUD_W - 2, HUD_H - 1, HUD_INK); // rounded panel
    HudRect(0, 1, HUD_W - 1, HUD_H - 2, HUD_INK);
    HudRect(1, 1, HUD_W - 2, HUD_H - 2, HUD_FACE);

    // now: boxed, the box pulsing white on LOUD / DROP
    HudRect(2, 1, 13, HUD_H - 2, (sFx.hudPulse && sFx.beat != ORCHID_BEAT_QUIET) ? HUD_WHITE : HUD_DIM);
    HudRect(3, 2, 12, HUD_H - 3, HUD_INK);
    HudIcon(4, sFx.beat, HUD_QUIET + sFx.beat);

    // then: next
    HudPixel(15, 5, HUD_DIM);
    HudPixel(16, 6, HUD_DIM);
    HudPixel(15, 7, HUD_DIM);
    HudIcon(19, sFx.next, HUD_QUIET_DIM + sFx.next);

    // groove: six pips, the crowd's favour when full
    for (i = 0; i < 6; i++)
    {
        if (sFx.groove >= 6)
            color = HUD_PALE;
        else
            color = (i < sFx.groove) ? HUD_DROP : HUD_DIM;
        HudRect(30 + i * 5, 5, 32 + i * 5, 8, color);
    }

    if (IndexOfSpriteTileTag(TAG_CLUB_HUD) != 0xFF) // IndexOfSpriteTileTag gives 0xFF for a tag with no sheet
        CpuCopy32(sHudGfx, (void *)(OBJ_VRAM0 + GetSpriteTileStartByTag(TAG_CLUB_HUD) * TILE_SIZE_4BPP), sizeof(sHudGfx));
    sFx.hudDirty = FALSE;
}

// ---------------------------------------------------------------- sprites

static bool32 SpriteIs(u8 spriteId, const struct SpriteTemplate *template)
{
    return spriteId < MAX_SPRITES && gSprites[spriteId].inUse && gSprites[spriteId].template == template;
}

static void Destroy(u8 *spriteId, const struct SpriteTemplate *template)
{
    if (SpriteIs(*spriteId, template))
    {
        if (gSprites[*spriteId].oam.affineMode & ST_OAM_AFFINE_ON_MASK)
            FreeSpriteOamMatrix(&gSprites[*spriteId]);
        DestroySprite(&gSprites[*spriteId]);
    }
    *spriteId = MAX_SPRITES;
}

static bool32 LightsOut(void)
{
    return sFx.lights == ORCHID_LIGHTS_LIGHTS_OUT;
}

static bool32 MotionOn(void)
{
    return !gSaveBlock2Ptr->optionsBattleSceneOff;
}

static void SetLedPhase(u32 phase)
{
    u32 i;
    static const u8 sPairs[][2] = {{CLUB_SLOT_FLOOR_A, CLUB_SLOT_FLOOR_B}, {CLUB_SLOT_HAZE_A, CLUB_SLOT_HAZE_B}};

    if (sFx.ledPhase == phase)
        return;
    sFx.ledPhase = phase;
    for (i = 0; i < ARRAY_COUNT(sPairs); i++)
    {
        u32 a = BG_PLTT_ID(CLUB_BG_PAL) + sPairs[i][0], b = BG_PLTT_ID(CLUB_BG_PAL) + sPairs[i][1];
        u16 t = gPlttBufferUnfaded[a];
        gPlttBufferUnfaded[a] = gPlttBufferFaded[a] = gPlttBufferUnfaded[b];
        gPlttBufferUnfaded[b] = gPlttBufferFaded[b] = t;
    }
}

static void StopClap(void)
{
    Destroy(&sFx.handIds[0], &sHandTemplate);
    Destroy(&sFx.handIds[1], &sHandTemplate);
    FreeSpriteTilesByTag(TAG_CLUB_HAND);
    FreeSpritePaletteByTag(TAG_CLUB_HAND);
    sFx.clap = 0;
}

static void Unlight(void)
{
    u32 i;

    if (!sFx.lit)
        return;
    sFx.lit = FALSE;
    sFx.fade = 0;
    sFx.calm = 0;
    Destroy(&sFx.coneIds[0], &sConeTemplates[0]);
    Destroy(&sFx.coneIds[1], &sConeTemplates[1]);
    for (i = 0; i < CONFETTI_COUNT; i++)
        Destroy(&sFx.confettiIds[i], &sConfettiTemplate);
    Destroy(&sFx.hudId, &sHudTemplate);
    StopClap();
    FreeSpriteTilesByTag(TAG_CLUB_SPOT);
    FreeSpriteTilesByTag(TAG_CLUB_CONFETTI);
    FreeSpritePaletteByTag(TAG_CLUB_CONFETTI);
    FreeSpriteTilesByTag(TAG_CLUB_HUD);
    FreeSpritePaletteByTag(TAG_CLUB_HUD);
    SetLedPhase(0);
    // only hand back registers that are still ours
    if (GetGpuReg(REG_OFFSET_BLDCNT) == BLDCNT_DARK || GetGpuReg(REG_OFFSET_BLDCNT) == BLDCNT_FLASH)
    {
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDY, 0);
    }
    if (GetGpuReg(REG_OFFSET_WINOUT) == WINOUT_SPOT)
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_IDLE);
    if (sFx.flash)
    {
        gBattle_BG3_X = 0;
        gSpriteCoordOffsetX = 0;
        sFx.flash = 0;
        sFx.flashPending = TRUE; // flash once the lights are back
    }
}

static void Light(void)
{
    u32 i;

    sFx.lit = TRUE;
    sFx.fade = 0;
    sFx.coneIds[0] = sFx.coneIds[1] = sFx.hudId = MAX_SPRITES;
    sFx.handIds[0] = sFx.handIds[1] = MAX_SPRITES;
    for (i = 0; i < CONFETTI_COUNT; i++)
        sFx.confettiIds[i] = MAX_SPRITES;

    if (!LightsOut())
    {
        LoadCompressedSpriteSheet(&sSpotSheet);
        for (i = 0; i < 2; i++)
        {
            sFx.coneIds[i] = CreateSprite(&sConeTemplates[i], sConePos[i][0], sConePos[i][1], 0);
            if (sFx.coneIds[i] < MAX_SPRITES)
            {
                gSprites[sFx.coneIds[i]].oam.objMode = ST_OAM_OBJ_WINDOW;
                gSprites[sFx.coneIds[i]].invisible = TRUE;
            }
        }
    }
    LoadCompressedSpriteSheet(&sConfettiSheet);
    LoadSpritePalette(&sConfettiPalette);
    for (i = 0; i < CONFETTI_COUNT; i++)
    {
        sFx.confettiIds[i] = CreateSprite(&sConfettiTemplate, 0, -16, 0);
        if (sFx.confettiIds[i] < MAX_SPRITES)
        {
            gSprites[sFx.confettiIds[i]].invisible = TRUE;
            gSprites[sFx.confettiIds[i]].data[3] = gSprites[sFx.confettiIds[i]].oam.tileNum;
        }
    }
    LoadSpriteSheet(&(const struct SpriteSheet){sHudGfx, sizeof(sHudGfx), TAG_CLUB_HUD});
    LoadSpritePalette(&sHudSpritePalette);
    sFx.hudId = CreateSprite(&sHudTemplate, HUD_X + 32, HUD_Y + 16, 0);
    sFx.hudDirty = TRUE;
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJWIN_ON); // as the battle sets it; some animations toggle it off
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_SPOT);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_DARK);
    SetGpuReg(REG_OFFSET_BLDY, 0);
}

// The bag or party screen resets every sprite; notice and rebuild.
static bool32 SpritesIntact(void)
{
    return SpriteIs(sFx.hudId, &sHudTemplate) && IndexOfSpriteTileTag(TAG_CLUB_HUD) != 0xFF;
}

static void ForgetSprites(void)
{
    u32 i;

    sFx.lit = FALSE;
    sFx.fade = 0;
    sFx.clap = 0;
    sFx.coneIds[0] = sFx.coneIds[1] = sFx.hudId = MAX_SPRITES;
    sFx.handIds[0] = sFx.handIds[1] = MAX_SPRITES;
    for (i = 0; i < CONFETTI_COUNT; i++)
        sFx.confettiIds[i] = MAX_SPRITES;
    sFx.ledPhase = 0; // the backdrop palette was reloaded too
}

static void StartClap(void)
{
    u32 i;

    sFx.clapPending = FALSE;
    if (!MotionOn())
        return;
    LoadCompressedSpriteSheet(&sHandSheet);
    LoadSpritePalette(&sHandPalette);
    for (i = 0; i < 2; i++)
    {
        sFx.handIds[i] = CreateSprite(&sHandTemplate, i == 0 ? 70 : 74, 64, 1);
        if (sFx.handIds[i] < MAX_SPRITES)
        {
            gSprites[sFx.handIds[i]].oam.tileNum += 16; // the side-on hand Encore claps with
            if (i == 0)
                gSprites[sFx.handIds[i]].oam.matrixNum = ST_OAM_HFLIP;
        }
    }
    sFx.clap = CLAP_FRAMES;
}

static void UpdateClap(void)
{
    u32 k = (CLAP_FRAMES - sFx.clap) % 12;
    s32 gap = (k < 6) ? 12 - k * 2 : (k - 6) * 2;

    if (SpriteIs(sFx.handIds[0], &sHandTemplate))
        gSprites[sFx.handIds[0]].x2 = -gap;
    if (SpriteIs(sFx.handIds[1], &sHandTemplate))
        gSprites[sFx.handIds[1]].x2 = gap;
    if (k == 6)
        PlaySE(SE_M_ENCORE);
    if (--sFx.clap == 0)
        StopClap();
}

static void UpdateConfetti(bool32 raining)
{
    u32 i;

    for (i = 0; i < CONFETTI_COUNT; i++)
    {
        struct Sprite *s;

        if (!SpriteIs(sFx.confettiIds[i], &sConfettiTemplate))
            continue;
        s = &gSprites[sFx.confettiIds[i]];
        if (s->invisible || s->y > DISPLAY_HEIGHT - 44) // under the tray: start again at the top
        {
            if (!raining)
            {
                s->invisible = TRUE;
                continue;
            }
            if (s->invisible && (Random2() % 4) != 0)
                continue; // stagger the first fall
            s->invisible = FALSE;
            s->x = Random2() % DISPLAY_WIDTH;
            s->y = -8 - (Random2() % 24);
            s->data[0] = Random2() % 12;
            s->data[1] = Random2() % 256;
            s->data[2] = 1 + (Random2() % 2);
        }
        s->y += s->data[2];
        s->data[1] += 6;
        s->x2 = Sin(s->data[1] & 0xFF, 4);
        if ((sFx.timer & 3) == 0)
            s->data[0] = (s->data[0] + 1) % 12;
        s->oam.tileNum = s->data[3] + s->data[0];
    }
}

static s32 Sway(void)
{
    u32 t = sFx.timer % 80; // Encore's sway: about 9 px each way, 80 frames a cycle

    if (t < 20)
        return t * 8 / 20;
    if (t < 60)
        return 8 - (t - 20) * 16 / 40;
    return -8 + (t - 60) * 8 / 20;
}

// ---------------------------------------------------------------- per frame

static bool32 IsCalm(void)
{
    u16 bldcnt = GetGpuReg(REG_OFFSET_BLDCNT);

    return gMain.callback2 == BattleMainCB2
        && !gAnimScriptActive
        && !gPaletteFade.active
        && (bldcnt == 0 || bldcnt == BLDCNT_DARK || bldcnt == BLDCNT_FLASH);
}

void OrchidClubFx_Update(void)
{
    u32 i, darkness, groove;
    bool32 cones;

    if (!sFx.on || !sFx.started)
        return;
    if (gBattleOutcome != 0)
    {
        Unlight();
        sFx.on = FALSE;
        return;
    }
    if (sFx.lit && !SpritesIntact())
        ForgetSprites();
    if (!IsCalm())
    {
        Unlight();
        sFx.calm = 0;
        return;
    }
    if (sFx.calm < CALM_FRAMES)
    {
        sFx.calm++;
        return;
    }
    if (!sFx.lit)
        Light();
    sFx.timer++;
    if (sFx.fade < FADE_FRAMES)
        sFx.fade++;

    groove = min(gOrchidBattleResult.groove, 6);
    if (groove != sFx.groove)
    {
        sFx.groove = groove;
        sFx.hudDirty = TRUE;
    }
    if (sFx.hudPulse != ((sFx.timer & (sFx.beat == ORCHID_BEAT_DROP ? 8 : 16)) == 0))
    {
        sFx.hudPulse ^= 1;
        sFx.hudDirty = TRUE;
    }
    if (sFx.hudDirty)
        DrawHud();

    // the DROP: a flash, a shake, then the darkness lifts
    if (sFx.flashPending && sFx.fade >= FADE_FRAMES)
    {
        sFx.flashPending = FALSE;
        if (MotionOn())
            sFx.flash = FLASH_FRAMES;
    }
    if (sFx.flash)
    {
        i = FLASH_FRAMES - sFx.flash;
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_IDLE);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_FLASH);
        SetGpuReg(REG_OFFSET_BLDY, i < 2 ? 14 - i * 6 : 0);
        gBattle_BG3_X = (u16)sShake[i];
        gSpriteCoordOffsetX = sShake[i];
        if (--sFx.flash == 0)
        {
            gBattle_BG3_X = 0;
            gSpriteCoordOffsetX = 0;
        }
    }
    else
    {
        darkness = min(sDarkness[sFx.beat] + (LightsOut() ? 3 : 0), 16);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_SPOT);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_DARK);
        SetGpuReg(REG_OFFSET_BLDY, darkness * sFx.fade / FADE_FRAMES);
    }

    // Encore's spotlights on LOUD and DROP
    cones = (sFx.beat != ORCHID_BEAT_QUIET) && !LightsOut();
    for (i = 0; i < 2; i++)
    {
        if (!SpriteIs(sFx.coneIds[i], &sConeTemplates[i]))
            continue;
        gSprites[sFx.coneIds[i]].invisible = !cones;
        gSprites[sFx.coneIds[i]].x2 = MotionOn() ? (i == 0 ? Sway() : -Sway()) : 0;
    }

    // the LED floor: still when quiet, swaps every 16 frames on LOUD, every 8 on a DROP
    if (sFx.beat == ORCHID_BEAT_QUIET || !MotionOn())
        SetLedPhase(0);
    else
        SetLedPhase((sFx.timer / (sFx.beat == ORCHID_BEAT_DROP ? 8 : 16)) & 1);

    UpdateConfetti(sFx.beat == ORCHID_BEAT_DROP && MotionOn());

    if (sFx.clapPending && sFx.clap == 0)
        StartClap();
    if (sFx.clap)
        UpdateClap();
}

// ---------------------------------------------------------------- hooks

bool32 OrchidClubFx_UseBackdrop(void)
{
    return (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        && !(gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_RECORDED_LINK))
        && OrchidClub_IsActive();
}

// LoadBattleEnvironmentGfx: this battle's vibe colours over the default palette
void OrchidClubFx_LoadPalette(void)
{
    u32 lights = OrchidClubFx_UseBackdrop() ? OrchidClub_GetLights(OrchidBattle_GetRunBattle()) : ORCHID_LIGHTS_DEFAULT;

    LoadPalette(sClubLightPalettes[lights], BG_PLTT_ID(CLUB_BG_PAL), PLTT_SIZE_4BPP);
    sFx.ledPhase = 0;
}

// OrchidBattle_Init (battle start)
void OrchidClubFx_Init(bool32 club)
{
    memset(&sFx, 0, sizeof(sFx));
    sFx.on = club && !gTestRunnerEnabled;
    sFx.lights = club ? OrchidClub_GetLights(OrchidBattle_GetRunBattle()) : ORCHID_LIGHTS_DEFAULT;
    ForgetSprites();
}

// Every hand-off to action selection: a new turn, and maybe a DROP
void OrchidClubFx_TurnStart(void)
{
    u32 turn = gBattleTurnCounter;

    if (!sFx.on)
        return;
    if (!sFx.started || turn != sFx.turn)
    {
        sFx.beat = OrchidBattle_GetClubBeat(turn);
        sFx.next = OrchidBattle_GetClubBeat(turn + 1);
        if (sFx.beat == ORCHID_BEAT_DROP)
            sFx.flashPending = TRUE;
        sFx.hudDirty = TRUE;
    }
    sFx.turn = turn;
    sFx.started = TRUE;
}

// LaunchBattleAnimation: animations own the blend and window registers
void OrchidClubFx_Suspend(void)
{
    if (sFx.on)
        Unlight();
}

// A loud move landed on the DROP
void OrchidClubFx_RequestFlash(void)
{
    if (sFx.on)
        sFx.flashPending = TRUE;
}

// The crowd cheers
void OrchidClubFx_Cheer(void)
{
    if (sFx.on)
        sFx.clapPending = TRUE;
}
