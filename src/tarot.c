// Cassia's table at the Juran City casino (docs/orchid/battle_garden_and_cassia.md, include/tarot.h).
//
// The cards are sprites, 64x96 each: a frame in Cassia's colours (two sprites, 64x64 over 64x32) and the Pokémon in its own
// palette over the frame's panel, drawn by dev_scripts/cassia_table/tarot.py. They're dealt over whatever is on screen: the
// casino room before a battle (a special the script waits for, under its own message box), or the battle scene every three
// turns (a callnative, under the battle's message box). If the sprites can't all be loaded, the rule still holds: the card is
// only named.
#include "global.h"
#include "battle.h"
#include "battle_message.h"
#include "battle_scripts.h"
#include "battle_util.h"
#include "event_data.h"
#include "main.h"
#include "palette.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "tarot.h"
#include "text.h"
#include "constants/battle.h"
#include "constants/songs.h"

#define TAG_BACK_TOP    0x5A70
#define TAG_BACK_FOOT   0x5A71
#define TAG_BACK_PAL    0x5A72
#define TAG_POINTER     0x5A73
#define TAG_FACE_TOP    0x5A78 // + slot
#define TAG_FACE_FOOT   0x5A7B
#define TAG_MON         0x5A7E
#define TAG_FACE_PAL    0x5A81
#define TAG_MON_PAL     0x5A84

#define CARD_X(slot)    (24 + (slot) * 68)
#define FIELD_CARD_Y    14
#define BATTLE_CARD_Y   8
#define LIFT            5 // the one you picked rises a little

struct TarotCardArt
{
    const u32 *frame; // 64x96: 64 tiles over 32
    const u16 *framePal;
    const u32 *mon;   // 64x64, drawn at (0, 13)
    const u16 *monPal;
};

// tarot.py install writes these: the card face (frame and name plate) and its Pokémon, apart, so each fits a sprite palette
static const u32 sCard00_Gfx[] = INCGFX_U32("graphics/tarot/card_00.png", ".4bpp");
static const u16 sCard00_Pal[] = INCGFX_U16("graphics/tarot/card_00.png", ".gbapal");
static const u32 sMon00_Gfx[] = INCGFX_U32("graphics/tarot/mon_00.png", ".4bpp");
static const u16 sMon00_Pal[] = INCGFX_U16("graphics/tarot/mon_00.png", ".gbapal");
static const u32 sCard01_Gfx[] = INCGFX_U32("graphics/tarot/card_01.png", ".4bpp");
static const u16 sCard01_Pal[] = INCGFX_U16("graphics/tarot/card_01.png", ".gbapal");
static const u32 sMon01_Gfx[] = INCGFX_U32("graphics/tarot/mon_01.png", ".4bpp");
static const u16 sMon01_Pal[] = INCGFX_U16("graphics/tarot/mon_01.png", ".gbapal");
static const u32 sCard02_Gfx[] = INCGFX_U32("graphics/tarot/card_02.png", ".4bpp");
static const u16 sCard02_Pal[] = INCGFX_U16("graphics/tarot/card_02.png", ".gbapal");
static const u32 sMon02_Gfx[] = INCGFX_U32("graphics/tarot/mon_02.png", ".4bpp");
static const u16 sMon02_Pal[] = INCGFX_U16("graphics/tarot/mon_02.png", ".gbapal");
static const u32 sCard03_Gfx[] = INCGFX_U32("graphics/tarot/card_03.png", ".4bpp");
static const u16 sCard03_Pal[] = INCGFX_U16("graphics/tarot/card_03.png", ".gbapal");
static const u32 sMon03_Gfx[] = INCGFX_U32("graphics/tarot/mon_03.png", ".4bpp");
static const u16 sMon03_Pal[] = INCGFX_U16("graphics/tarot/mon_03.png", ".gbapal");
static const u32 sCard04_Gfx[] = INCGFX_U32("graphics/tarot/card_04.png", ".4bpp");
static const u16 sCard04_Pal[] = INCGFX_U16("graphics/tarot/card_04.png", ".gbapal");
static const u32 sMon04_Gfx[] = INCGFX_U32("graphics/tarot/mon_04.png", ".4bpp");
static const u16 sMon04_Pal[] = INCGFX_U16("graphics/tarot/mon_04.png", ".gbapal");
static const u32 sCard05_Gfx[] = INCGFX_U32("graphics/tarot/card_05.png", ".4bpp");
static const u16 sCard05_Pal[] = INCGFX_U16("graphics/tarot/card_05.png", ".gbapal");
static const u32 sMon05_Gfx[] = INCGFX_U32("graphics/tarot/mon_05.png", ".4bpp");
static const u16 sMon05_Pal[] = INCGFX_U16("graphics/tarot/mon_05.png", ".gbapal");
static const u32 sCard06_Gfx[] = INCGFX_U32("graphics/tarot/card_06.png", ".4bpp");
static const u16 sCard06_Pal[] = INCGFX_U16("graphics/tarot/card_06.png", ".gbapal");
static const u32 sMon06_Gfx[] = INCGFX_U32("graphics/tarot/mon_06.png", ".4bpp");
static const u16 sMon06_Pal[] = INCGFX_U16("graphics/tarot/mon_06.png", ".gbapal");
static const u32 sCard07_Gfx[] = INCGFX_U32("graphics/tarot/card_07.png", ".4bpp");
static const u16 sCard07_Pal[] = INCGFX_U16("graphics/tarot/card_07.png", ".gbapal");
static const u32 sMon07_Gfx[] = INCGFX_U32("graphics/tarot/mon_07.png", ".4bpp");
static const u16 sMon07_Pal[] = INCGFX_U16("graphics/tarot/mon_07.png", ".gbapal");
static const u32 sCard08_Gfx[] = INCGFX_U32("graphics/tarot/card_08.png", ".4bpp");
static const u16 sCard08_Pal[] = INCGFX_U16("graphics/tarot/card_08.png", ".gbapal");
static const u32 sMon08_Gfx[] = INCGFX_U32("graphics/tarot/mon_08.png", ".4bpp");
static const u16 sMon08_Pal[] = INCGFX_U16("graphics/tarot/mon_08.png", ".gbapal");
static const u32 sCard09_Gfx[] = INCGFX_U32("graphics/tarot/card_09.png", ".4bpp");
static const u16 sCard09_Pal[] = INCGFX_U16("graphics/tarot/card_09.png", ".gbapal");
static const u32 sMon09_Gfx[] = INCGFX_U32("graphics/tarot/mon_09.png", ".4bpp");
static const u16 sMon09_Pal[] = INCGFX_U16("graphics/tarot/mon_09.png", ".gbapal");
static const u32 sCard10_Gfx[] = INCGFX_U32("graphics/tarot/card_10.png", ".4bpp");
static const u16 sCard10_Pal[] = INCGFX_U16("graphics/tarot/card_10.png", ".gbapal");
static const u32 sMon10_Gfx[] = INCGFX_U32("graphics/tarot/mon_10.png", ".4bpp");
static const u16 sMon10_Pal[] = INCGFX_U16("graphics/tarot/mon_10.png", ".gbapal");
static const u32 sCard11_Gfx[] = INCGFX_U32("graphics/tarot/card_11.png", ".4bpp");
static const u16 sCard11_Pal[] = INCGFX_U16("graphics/tarot/card_11.png", ".gbapal");
static const u32 sMon11_Gfx[] = INCGFX_U32("graphics/tarot/mon_11.png", ".4bpp");
static const u16 sMon11_Pal[] = INCGFX_U16("graphics/tarot/mon_11.png", ".gbapal");
static const u32 sCard12_Gfx[] = INCGFX_U32("graphics/tarot/card_12.png", ".4bpp");
static const u16 sCard12_Pal[] = INCGFX_U16("graphics/tarot/card_12.png", ".gbapal");
static const u32 sMon12_Gfx[] = INCGFX_U32("graphics/tarot/mon_12.png", ".4bpp");
static const u16 sMon12_Pal[] = INCGFX_U16("graphics/tarot/mon_12.png", ".gbapal");
static const u32 sCard13_Gfx[] = INCGFX_U32("graphics/tarot/card_13.png", ".4bpp");
static const u16 sCard13_Pal[] = INCGFX_U16("graphics/tarot/card_13.png", ".gbapal");
static const u32 sMon13_Gfx[] = INCGFX_U32("graphics/tarot/mon_13.png", ".4bpp");
static const u16 sMon13_Pal[] = INCGFX_U16("graphics/tarot/mon_13.png", ".gbapal");
static const u32 sCard14_Gfx[] = INCGFX_U32("graphics/tarot/card_14.png", ".4bpp");
static const u16 sCard14_Pal[] = INCGFX_U16("graphics/tarot/card_14.png", ".gbapal");
static const u32 sMon14_Gfx[] = INCGFX_U32("graphics/tarot/mon_14.png", ".4bpp");
static const u16 sMon14_Pal[] = INCGFX_U16("graphics/tarot/mon_14.png", ".gbapal");
static const u32 sCard15_Gfx[] = INCGFX_U32("graphics/tarot/card_15.png", ".4bpp");
static const u16 sCard15_Pal[] = INCGFX_U16("graphics/tarot/card_15.png", ".gbapal");
static const u32 sMon15_Gfx[] = INCGFX_U32("graphics/tarot/mon_15.png", ".4bpp");
static const u16 sMon15_Pal[] = INCGFX_U16("graphics/tarot/mon_15.png", ".gbapal");
static const u32 sCard16_Gfx[] = INCGFX_U32("graphics/tarot/card_16.png", ".4bpp");
static const u16 sCard16_Pal[] = INCGFX_U16("graphics/tarot/card_16.png", ".gbapal");
static const u32 sMon16_Gfx[] = INCGFX_U32("graphics/tarot/mon_16.png", ".4bpp");
static const u16 sMon16_Pal[] = INCGFX_U16("graphics/tarot/mon_16.png", ".gbapal");
static const u32 sCard17_Gfx[] = INCGFX_U32("graphics/tarot/card_17.png", ".4bpp");
static const u16 sCard17_Pal[] = INCGFX_U16("graphics/tarot/card_17.png", ".gbapal");
static const u32 sMon17_Gfx[] = INCGFX_U32("graphics/tarot/mon_17.png", ".4bpp");
static const u16 sMon17_Pal[] = INCGFX_U16("graphics/tarot/mon_17.png", ".gbapal");

static const struct TarotCardArt sArt[TAROT_CARD_COUNT] =
{
    {sCard00_Gfx, sCard00_Pal, sMon00_Gfx, sMon00_Pal},
    {sCard01_Gfx, sCard01_Pal, sMon01_Gfx, sMon01_Pal},
    {sCard02_Gfx, sCard02_Pal, sMon02_Gfx, sMon02_Pal},
    {sCard03_Gfx, sCard03_Pal, sMon03_Gfx, sMon03_Pal},
    {sCard04_Gfx, sCard04_Pal, sMon04_Gfx, sMon04_Pal},
    {sCard05_Gfx, sCard05_Pal, sMon05_Gfx, sMon05_Pal},
    {sCard06_Gfx, sCard06_Pal, sMon06_Gfx, sMon06_Pal},
    {sCard07_Gfx, sCard07_Pal, sMon07_Gfx, sMon07_Pal},
    {sCard08_Gfx, sCard08_Pal, sMon08_Gfx, sMon08_Pal},
    {sCard09_Gfx, sCard09_Pal, sMon09_Gfx, sMon09_Pal},
    {sCard10_Gfx, sCard10_Pal, sMon10_Gfx, sMon10_Pal},
    {sCard11_Gfx, sCard11_Pal, sMon11_Gfx, sMon11_Pal},
    {sCard12_Gfx, sCard12_Pal, sMon12_Gfx, sMon12_Pal},
    {sCard13_Gfx, sCard13_Pal, sMon13_Gfx, sMon13_Pal},
    {sCard14_Gfx, sCard14_Pal, sMon14_Gfx, sMon14_Pal},
    {sCard15_Gfx, sCard15_Pal, sMon15_Gfx, sMon15_Pal},
    {sCard16_Gfx, sCard16_Pal, sMon16_Gfx, sMon16_Pal},
    {sCard17_Gfx, sCard17_Pal, sMon17_Gfx, sMon17_Pal},
};

static const u32 sBack_Gfx[] = INCGFX_U32("graphics/tarot/back.png", ".4bpp");
static const u16 sBack_Pal[] = INCGFX_U16("graphics/tarot/back.png", ".gbapal");
static const u32 sPointer_Gfx[] = INCGFX_U32("graphics/casino/pointer.png", ".4bpp");
static const u16 sPointer_Pal[] = INCGFX_U16("graphics/casino/pointer.pal", ".gbapal");

static const u8 *const sNames[TAROT_CARD_COUNT] =
{
    [TAROT_FOOL]           = COMPOUND_STRING("The Fool"),
    [TAROT_MAGICIAN]       = COMPOUND_STRING("The Magician"),
    [TAROT_HIGH_PRIESTESS] = COMPOUND_STRING("The High Priestess"),
    [TAROT_EMPRESS]        = COMPOUND_STRING("The Empress"),
    [TAROT_EMPEROR]        = COMPOUND_STRING("The Emperor"),
    [TAROT_HIEROPHANT]     = COMPOUND_STRING("The Hierophant"),
    [TAROT_LOVERS]         = COMPOUND_STRING("The Lovers"),
    [TAROT_CHARIOT]        = COMPOUND_STRING("The Chariot"),
    [TAROT_STRENGTH]       = COMPOUND_STRING("Strength"),
    [TAROT_HERMIT]         = COMPOUND_STRING("The Hermit"),
    [TAROT_WHEEL]          = COMPOUND_STRING("Wheel of Fortune"),
    [TAROT_DEATH]          = COMPOUND_STRING("Death"),
    [TAROT_TOWER]          = COMPOUND_STRING("The Tower"),
    [TAROT_STAR]           = COMPOUND_STRING("The Star"),
    [TAROT_MOON]           = COMPOUND_STRING("The Moon"),
    [TAROT_SUN]            = COMPOUND_STRING("The Sun"),
    [TAROT_JUDGEMENT]      = COMPOUND_STRING("Judgement"),
    [TAROT_WORLD]          = COMPOUND_STRING("The World"),
};

// What Cassia says once you've picked, after "Ahh... <the card>." (dev_scripts/cassia_table/tarot.py, LINES)
static const u8 *const sLines[TAROT_CARD_COUNT] =
{
    [TAROT_FOOL]           = COMPOUND_STRING("Everything's upside down, and you\nlook so pleased about it."),
    [TAROT_MAGICIAN]       = COMPOUND_STRING("Whatever you're holding, it's only\nfor show now."),
    [TAROT_HIGH_PRIESTESS] = COMPOUND_STRING("She knows what you'll do next.\nSo do I."),
    [TAROT_EMPRESS]        = COMPOUND_STRING("Let the garden do the work\nfor once."),
    [TAROT_EMPEROR]        = COMPOUND_STRING("He hates to be kept waiting.\nMind the sand."),
    [TAROT_HIEROPHANT]     = COMPOUND_STRING("Feet on the ground, everyone.\nThose are the rules."),
    [TAROT_LOVERS]         = COMPOUND_STRING("Be kind to each other.\nA little, anyway."),
    [TAROT_CHARIOT]        = COMPOUND_STRING("Somebody's in a hurry."),
    [TAROT_STRENGTH]       = COMPOUND_STRING("Hit where it hurts, and it'll\nhurt twice."),
    [TAROT_HERMIT]         = COMPOUND_STRING("Nobody leaves.\nMake yourself comfortable."),
    [TAROT_WHEEL]          = COMPOUND_STRING("Why stop at one?"),
    [TAROT_DEATH]          = COMPOUND_STRING("Don't look so worried.\nIt only means change."),
    [TAROT_TOWER]          = COMPOUND_STRING("Everything topples, and the\nslowest go first."),
    [TAROT_STAR]           = COMPOUND_STRING("Something gentle, for a change."),
    [TAROT_MOON]           = COMPOUND_STRING("Nothing's quite where it seems\ntonight."),
    [TAROT_SUN]            = COMPOUND_STRING("Bright, isn't it?\nTry not to squint."),
    [TAROT_JUDGEMENT]      = COMPOUND_STRING("Whatever you build up,\nit won't last."),
    [TAROT_WORLD]          = COMPOUND_STRING("Mine, I'm afraid. All of it."),
};

// Cards that would fight over the same thing are never dealt together
static const u8 sGroup[TAROT_CARD_COUNT] =
{
    [TAROT_EMPEROR] = 1, [TAROT_SUN] = 1,                                // weather
    [TAROT_HIGH_PRIESTESS] = 2, [TAROT_EMPRESS] = 2, [TAROT_STAR] = 2,   // terrain
};

struct TarotState
{
    bool8 active;     // a run at the table: the next battles are tarot battles
    bool8 cassia;     // the next battle is hers: every pick is The World
    bool8 dealtInField;
    u8 rules[TAROT_MAX_RULES];
    u8 pending[TAROT_MAX_RULES]; // turned but not yet put in (BS_TarotNextRule)
    u8 pendingCount, pendingNext;
    // the deal on screen
    u8 dealt[3];
    u8 cursor, picked;
    u8 state;
    u16 timer;
    u8 baseY;
    bool8 inBattle;
    struct Sprite *back[3][2];
    struct Sprite *face[3][3];
    struct Sprite *pointer;
};

static EWRAM_DATA struct TarotState sTarot = {0};
static EWRAM_DATA u8 sTarotText[200] = {0};

static const struct OamData sOam_64x64 = {.shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 0};
static const struct OamData sOam_64x32 = {.shape = SPRITE_SHAPE(64x32), .size = SPRITE_SIZE(64x32), .priority = 0};
static const struct OamData sOam_16x16 = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 0};

// ---------------------------------------------------------------- the rules held

bool32 Tarot_IsActive(void)
{
    return sTarot.active;
}

bool32 Tarot_HasRule(enum TarotCard card)
{
    u32 i;

    if (!sTarot.active)
        return FALSE;
    for (i = 0; i < TAROT_MAX_RULES; i++)
    {
        if (sTarot.rules[i] == card)
            return TRUE;
    }
    return FALSE;
}

bool32 Tarot_HasRules(void)
{
    return sTarot.active && sTarot.rules[0] != TAROT_NONE;
}

const u8 *Tarot_GetName(enum TarotCard card)
{
    return sNames[card < TAROT_CARD_COUNT ? card : 0];
}

static void ClearRules(void)
{
    sTarot.rules[0] = sTarot.rules[1] = TAROT_NONE;
    sTarot.pendingCount = sTarot.pendingNext = 0;
}

// The cards turned this deal become the rules: the one picked, or for Wheel of Fortune and The World the other two
static void TakeRules(void)
{
    u32 i, n = 0;
    u32 card = sTarot.dealt[sTarot.picked];

    ClearRules();
    if (card == TAROT_WHEEL || card == TAROT_WORLD)
    {
        for (i = 0; i < 3; i++)
        {
            if (i != sTarot.picked)
                sTarot.rules[n++] = sTarot.dealt[i];
        }
    }
    else
    {
        sTarot.rules[n++] = card;
    }
    for (i = 0; i < n; i++)
        sTarot.pending[i] = sTarot.rules[i];
    sTarot.pendingCount = n;
}

// Three different cards, no two from the same group. Cassia's own battles never deal the Wheel, and the one you pick is The World
static void Deal(void)
{
    u32 i, j, card;
    u8 groups = 0;

    for (i = 0; i < 3; i++)
    {
        do
        {
            card = Random() % TAROT_CARD_COUNT;
            if (card == TAROT_WORLD || (sTarot.cassia && card == TAROT_WHEEL))
                continue;
            if (sGroup[card] && (groups & (1 << sGroup[card])))
                continue;
            for (j = 0; j < i; j++)
            {
                if (sTarot.dealt[j] == card)
                    break;
            }
            if (j == i)
                break;
        } while (TRUE);
        sTarot.dealt[i] = card;
        if (sGroup[card])
            groups |= 1 << sGroup[card];
    }
}

// ---------------------------------------------------------------- sprites

static struct Sprite *AddSprite(const struct OamData *oam, u16 tileTag, u16 palTag, s32 x, s32 y, u32 subpriority)
{
    struct SpriteTemplate template = {
        .tileTag = tileTag,
        .paletteTag = palTag,
        .oam = oam,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    };
    u32 id = CreateSprite(&template, x, y, subpriority);

    return id == MAX_SPRITES ? NULL : &gSprites[id];
}

static bool32 Load(const u32 *gfx, u32 tiles, u16 tag)
{
    struct SpriteSheet sheet = {.data = gfx, .size = tiles * TILE_SIZE_4BPP, .tag = tag};

    if (GetSpriteTileStartByTag(tag) != 0xFFFF)
        FreeSpriteTilesByTag(tag);
    LoadSpriteSheet(&sheet);
    return GetSpriteTileStartByTag(tag) != 0xFFFF;
}

static bool32 LoadPal(const u16 *pal, u16 tag)
{
    struct SpritePalette palette = {.data = pal, .tag = tag};

    if (IndexOfSpritePaletteTag(tag) != 0xFF)
        FreeSpritePaletteByTag(tag);
    return LoadSpritePalette(&palette) != 0xFF;
}

static void RemoveBack(u32 slot)
{
    u32 i;

    for (i = 0; i < 2; i++)
    {
        if (sTarot.back[slot][i] != NULL)
            DestroySprite(sTarot.back[slot][i]);
        sTarot.back[slot][i] = NULL;
    }
}

static void ShowBacks(void)
{
    u32 slot;
    bool32 loaded = Load(sBack_Gfx, 64, TAG_BACK_TOP) && Load(sBack_Gfx + 64 * TILE_SIZE_4BPP / 4, 32, TAG_BACK_FOOT) && LoadPal(sBack_Pal, TAG_BACK_PAL);

    for (slot = 0; slot < 3; slot++)
    {
        if (!loaded)
            continue;
        sTarot.back[slot][0] = AddSprite(&sOam_64x64, TAG_BACK_TOP, TAG_BACK_PAL, CARD_X(slot) + 32, sTarot.baseY + 32, 2);
        sTarot.back[slot][1] = AddSprite(&sOam_64x32, TAG_BACK_FOOT, TAG_BACK_PAL, CARD_X(slot) + 32, sTarot.baseY + 80, 2);
    }
    if (loaded && Load(sPointer_Gfx, 4, TAG_POINTER) && LoadPal(sPointer_Pal, TAG_POINTER))
        sTarot.pointer = AddSprite(&sOam_16x16, TAG_POINTER, TAG_POINTER, CARD_X(1) + 32, sTarot.baseY + 92, 0);
}

// Turns the card in this slot face up. FALSE if there was no room for it (it stays face down, and is only named)
static bool32 ShowFace(u32 slot)
{
    const struct TarotCardArt *art = &sArt[sTarot.dealt[slot]];
    s32 x = CARD_X(slot) + 32, y = sTarot.baseY - (slot == sTarot.picked ? LIFT : 0);

    if (!Load(art->frame, 64, TAG_FACE_TOP + slot) || !Load(art->frame + 64 * TILE_SIZE_4BPP / 4, 32, TAG_FACE_FOOT + slot)
     || !Load(art->mon, 64, TAG_MON + slot) || !LoadPal(art->framePal, TAG_FACE_PAL + slot) || !LoadPal(art->monPal, TAG_MON_PAL + slot))
        return FALSE;
    RemoveBack(slot);
    sTarot.face[slot][0] = AddSprite(&sOam_64x64, TAG_FACE_TOP + slot, TAG_FACE_PAL + slot, x, y + 32, 2);
    sTarot.face[slot][1] = AddSprite(&sOam_64x32, TAG_FACE_FOOT + slot, TAG_FACE_PAL + slot, x, y + 80, 2);
    sTarot.face[slot][2] = AddSprite(&sOam_64x64, TAG_MON + slot, TAG_MON_PAL + slot, x, y + 13 + 32, 1);
    PlaySE(SE_CARD);
    return TRUE;
}

static void RemoveAll(void)
{
    u32 slot, i;

    for (slot = 0; slot < 3; slot++)
    {
        RemoveBack(slot);
        for (i = 0; i < 3; i++)
        {
            if (sTarot.face[slot][i] != NULL)
                DestroySprite(sTarot.face[slot][i]);
            sTarot.face[slot][i] = NULL;
        }
        FreeSpriteTilesByTag(TAG_FACE_TOP + slot);
        FreeSpriteTilesByTag(TAG_FACE_FOOT + slot);
        FreeSpriteTilesByTag(TAG_MON + slot);
        FreeSpritePaletteByTag(TAG_FACE_PAL + slot);
        FreeSpritePaletteByTag(TAG_MON_PAL + slot);
    }
    if (sTarot.pointer != NULL)
        DestroySprite(sTarot.pointer);
    sTarot.pointer = NULL;
    FreeSpriteTilesByTag(TAG_BACK_TOP);
    FreeSpriteTilesByTag(TAG_BACK_FOOT);
    FreeSpriteTilesByTag(TAG_POINTER);
    FreeSpritePaletteByTag(TAG_BACK_PAL);
    FreeSpritePaletteByTag(TAG_POINTER);
}

static void StartDeal(u8 baseY, bool32 inBattle)
{
    memset(sTarot.back, 0, sizeof(sTarot.back));
    memset(sTarot.face, 0, sizeof(sTarot.face));
    sTarot.pointer = NULL;
    sTarot.baseY = baseY;
    sTarot.inBattle = inBattle;
    sTarot.cursor = 1;
    sTarot.picked = 0xFF;
    sTarot.timer = 0;
    Deal();
    ShowBacks();
    PlaySE(SE_BALL_TRAY_ENTER);
}

// Left and right move the pointer, A picks (once canPick: Cassia has finished asking). TRUE once a card is picked (and turned)
static bool32 HandlePick(bool32 canPick)
{
    sTarot.timer++;
    if (sTarot.pointer != NULL)
    {
        sTarot.pointer->x = CARD_X(sTarot.cursor) + 32;
        sTarot.pointer->y = sTarot.baseY + 92 + ((sTarot.timer / 16) & 1);
    }
    if (JOY_NEW(DPAD_LEFT) && sTarot.cursor > 0)
    {
        sTarot.cursor--;
        PlaySE(SE_SELECT);
    }
    else if (JOY_NEW(DPAD_RIGHT) && sTarot.cursor < 2)
    {
        sTarot.cursor++;
        PlaySE(SE_SELECT);
    }
    else if (canPick && JOY_NEW(A_BUTTON))
    {
        sTarot.picked = sTarot.cursor;
        if (sTarot.cassia)
            sTarot.dealt[sTarot.picked] = TAROT_WORLD; // the deck was hers all along
        if (sTarot.pointer != NULL)
            DestroySprite(sTarot.pointer);
        sTarot.pointer = NULL;
        if (!ShowFace(sTarot.picked))
            PlaySE(SE_CARD);
        TakeRules();
        return TRUE;
    }
    return FALSE;
}

static bool32 PickedTurnsMore(void)
{
    u32 card = sTarot.dealt[sTarot.picked];
    return card == TAROT_WHEEL || card == TAROT_WORLD;
}

static void TurnTheOthers(void)
{
    u32 i;

    for (i = 0; i < 3; i++)
    {
        if (i != sTarot.picked)
            ShowFace(i);
    }
}

// "Cassia: Ahh... The Sun.\pBright, isn't it?\nTry not to squint."
static void BufferPickedLine(u8 *dst)
{
    u32 card = sTarot.dealt[sTarot.picked];

    dst = StringCopy(dst, COMPOUND_STRING("Cassia: Ahh… "));
    dst = StringCopy(dst, sNames[card]);
    dst = StringCopy(dst, COMPOUND_STRING(".\p"));
    StringCopy(dst, sLines[card]);
}

// "Cassia turned over The Sun and The Moon."
static void BufferOthers(u8 *dst)
{
    u32 i, n = 0;

    dst = StringCopy(dst, COMPOUND_STRING("Cassia turned over "));
    for (i = 0; i < 3; i++)
    {
        if (i == sTarot.picked)
            continue;
        if (n++)
            dst = StringCopy(dst, COMPOUND_STRING("\nand "));
        dst = StringCopy(dst, sNames[sTarot.dealt[i]]);
    }
    StringCopy(dst, COMPOUND_STRING(" too."));
}

// ---------------------------------------------------------------- the deal before a battle: specials (data/maps/JuranCasino_Table)

// VAR_0x8004: TRUE for Cassia's own battle
void Tarot_StartRun(void)
{
    sTarot.active = TRUE;
    sTarot.cassia = gSpecialVar_0x8004;
    sTarot.dealtInField = FALSE;
    ClearRules();
}

void Tarot_EndRun(void)
{
    sTarot.active = FALSE;
    sTarot.cassia = FALSE;
    ClearRules();
}

static void Task_FieldDeal(u8 taskId)
{
    if (HandlePick(TRUE))
    {
        sTarot.dealtInField = TRUE;
        gSpecialVar_Result = sTarot.dealt[sTarot.picked];
        gSpecialVar_0x8005 = PickedTurnsMore();
        StringCopy(gStringVar1, sNames[gSpecialVar_Result]);
        StringCopy(gStringVar2, sLines[gSpecialVar_Result]);
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

// waitstate. VAR_RESULT = the card, VAR_0x8005 = TRUE if more cards are turned (Tarot_FieldTurnOthers), STR_VAR_1 its name,
// STR_VAR_2 Cassia's line
void Tarot_FieldDeal(void)
{
    StartDeal(FIELD_CARD_Y, FALSE);
    CreateTask(Task_FieldDeal, 80);
}

// STR_VAR_3 = "The Sun and The Moon"
void Tarot_FieldTurnOthers(void)
{
    u32 i, n = 0;
    u8 *dst = gStringVar3;

    TurnTheOthers();
    for (i = 0; i < 3; i++)
    {
        if (i == sTarot.picked)
            continue;
        if (n++)
            dst = StringCopy(dst, COMPOUND_STRING(" and "));
        dst = StringCopy(dst, sNames[sTarot.dealt[i]]);
    }
}

void Tarot_FieldEndDeal(void)
{
    RemoveAll();
}

// ---------------------------------------------------------------- in battle

void Tarot_BattleStart(void)
{
    sTarot.state = 0;
    // the cards turned before the battle are put in at its start, with their messages
    if (sTarot.dealtInField)
    {
        u32 i;
        for (i = 0; i < TAROT_MAX_RULES && sTarot.rules[i] != TAROT_NONE; i++)
            sTarot.pending[i] = sTarot.rules[i];
        sTarot.pendingCount = i;
        sTarot.pendingNext = 0;
    }
    sTarot.dealtInField = FALSE;
}

bool32 Tarot_NeedsFirstDraw(void)
{
    return sTarot.active && !Tarot_HasRules();
}

static bool32 IsTerrainCard(u32 card, u32 terrain)
{
    return (card == TAROT_HIGH_PRIESTESS && terrain == B_TERRAIN_PSYCHIC)
        || (card == TAROT_EMPRESS && terrain == B_TERRAIN_GRASSY)
        || (card == TAROT_STAR && terrain == B_TERRAIN_MISTY);
}

void Tarot_ClearFieldEffects(void)
{
    u32 i;

    for (i = 0; i < TAROT_MAX_RULES; i++)
    {
        u32 card = sTarot.rules[i];
        switch (card)
        {
        case TAROT_FOOL:       gFieldStatuses &= ~STATUS_FIELD_WONDER_ROOM; break;
        case TAROT_MAGICIAN:   gFieldStatuses &= ~STATUS_FIELD_MAGIC_ROOM; break;
        case TAROT_HIEROPHANT: gFieldStatuses &= ~STATUS_FIELD_GRAVITY; break;
        case TAROT_TOWER:      gFieldStatuses &= ~STATUS_FIELD_TRICK_ROOM; break;
        case TAROT_EMPEROR:
            if ((gBattleWeather & B_WEATHER_SANDSTORM) && gBattleStruct->weatherDuration == 0)
                gBattleWeather = B_WEATHER_NONE;
            break;
        case TAROT_SUN:
            if ((gBattleWeather & B_WEATHER_SUN_NORMAL) && gBattleStruct->weatherDuration == 0)
                gBattleWeather = B_WEATHER_NONE;
            break;
        case TAROT_HIGH_PRIESTESS:
        case TAROT_EMPRESS:
        case TAROT_STAR:
            if (IsTerrainCard(card, gFieldTimers.terrain) && gFieldTimers.terrainTimer == 0)
                gFieldTimers.terrain = B_TERRAIN_NONE;
            break;
        }
    }
    ClearRules();
}

static void SetTerrain(u32 terrain)
{
    u32 i;

    gFieldTimers.terrain = terrain;
    gFieldTimers.terrainTimer = 0; // until the next draw
    for (i = 0; i < gBattlersCount; i++)
        gBattleMons[i].volatiles.terrainAbilityDone = FALSE;
}

// Puts a rule's effect on the field. Rooms, terrain and weather last until the next draw
static void PutIn(u32 card)
{
    u32 i;

    switch (card)
    {
    case TAROT_FOOL:           gFieldStatuses |= STATUS_FIELD_WONDER_ROOM; gFieldTimers.wonderRoomTimer = 0; break;
    case TAROT_MAGICIAN:       gFieldStatuses |= STATUS_FIELD_MAGIC_ROOM; gFieldTimers.magicRoomTimer = 0; break;
    case TAROT_HIEROPHANT:     gFieldStatuses |= STATUS_FIELD_GRAVITY; gFieldTimers.gravityTimer = 0; break;
    case TAROT_TOWER:          gFieldStatuses |= STATUS_FIELD_TRICK_ROOM; gFieldTimers.trickRoomTimer = 0; break;
    case TAROT_HIGH_PRIESTESS: SetTerrain(B_TERRAIN_PSYCHIC); break;
    case TAROT_EMPRESS:        SetTerrain(B_TERRAIN_GRASSY); break;
    case TAROT_STAR:           SetTerrain(B_TERRAIN_MISTY); break;
    case TAROT_EMPEROR:
        gBattleWeather = B_WEATHER_SANDSTORM;
        gBattleStruct->weatherDuration = 0;
        break;
    case TAROT_SUN:
        gBattleWeather = B_WEATHER_SUN_NORMAL;
        gBattleStruct->weatherDuration = 0;
        break;
    case TAROT_DEATH:
        for (i = 0; i < gBattlersCount; i++)
        {
            if (!IsBattlerAlive(i) || gBattleMons[i].volatiles.perishSong)
                continue;
            gBattleMons[i].volatiles.perishSong = TRUE;
            gBattleMons[i].volatiles.perishSongTimer = 3;
        }
        break;
    }
}

// callnative BS_TarotNextRule / .4byte done: the next rule turned, put in, with its message ready for printfromtable
void BS_TarotNextRule(void)
{
    const u8 *done = T1_READ_PTR(gBattlescriptCurrInstr + 5);
    u32 card;

    if (sTarot.pendingNext >= sTarot.pendingCount)
    {
        sTarot.pendingCount = sTarot.pendingNext = 0;
        gBattlescriptCurrInstr = done;
        return;
    }
    card = sTarot.pending[sTarot.pendingNext++];
    PutIn(card);
    gBattleCommunication[MULTISTRING_CHOOSER] = card;
    gBattlescriptCurrInstr += 9;
}

enum
{
    DRAW_START,
    DRAW_PICK,
    DRAW_SAID,
    DRAW_OTHERS,
    DRAW_LOOK,
};

// callnative BS_TarotDraw: Cassia deals over the battle, you pick, she names it. The old rules come off first
void BS_TarotDraw(void)
{
    switch (sTarot.state)
    {
    case DRAW_START:
        Tarot_ClearFieldEffects();
        StartDeal(BATTLE_CARD_Y, TRUE);
        BattlePutTextOnWindow(COMPOUND_STRING("Cassia: Which card speaks to you?"), B_WIN_MSG);
        sTarot.state = DRAW_PICK;
        return;
    case DRAW_PICK:
        if (!HandlePick(!IsTextPrinterActiveOnWindow(B_WIN_MSG)))
            return;
        BufferPickedLine(sTarotText);
        BattlePutTextOnWindow(sTarotText, B_WIN_MSG);
        sTarot.state = DRAW_SAID;
        return;
    case DRAW_SAID:
        if (IsTextPrinterActiveOnWindow(B_WIN_MSG))
            return;
        sTarot.timer = 0;
        if (PickedTurnsMore())
        {
            TurnTheOthers();
            BufferOthers(sTarotText);
            BattlePutTextOnWindow(sTarotText, B_WIN_MSG);
            sTarot.state = DRAW_OTHERS;
        }
        else
        {
            sTarot.state = DRAW_LOOK;
        }
        return;
    case DRAW_OTHERS:
        if (IsTextPrinterActiveOnWindow(B_WIN_MSG))
            return;
        sTarot.timer = 0;
        sTarot.state = DRAW_LOOK;
        return;
    case DRAW_LOOK:
        if (++sTarot.timer < 50 && !JOY_NEW(A_BUTTON | B_BUTTON))
            return;
        RemoveAll();
        sTarot.state = DRAW_START;
        gBattlescriptCurrInstr += 5;
        return;
    }
}
