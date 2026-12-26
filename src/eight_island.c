// Eight Island (docs/orchid/eight_island.md): Billy Billions, who buys the Abyssal Ruins' relics, and the Pokémon Fossil Lab.
#include "global.h"
#include "event_data.h"
#include "item.h"
#include "malloc.h"
#include "money.h"
#include "script_menu.h"
#include "string_util.h"
#include "strings.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/sevii.h"
#include "constants/species.h"

#define BILLY_SET ((1 << ARRAY_COUNT(sRelics)) - 1)

// Billy's prices; the Orchard Avenue antiques dealer pays half
static const struct { u16 item; u32 price; } sRelics[] = {
    {ITEM_RELIC_COPPER,  2000},
    {ITEM_RELIC_SILVER,  10000},
    {ITEM_RELIC_GOLD,    40000},
    {ITEM_RELIC_VASE,    60000},
    {ITEM_RELIC_BAND,    100000},
    {ITEM_RELIC_STATUE,  150000},
    {ITEM_RELIC_CROWN,   300000},
};

static const u16 sFossils[][2] = {
    {ITEM_HELIX_FOSSIL,  SPECIES_OMANYTE},
    {ITEM_DOME_FOSSIL,   SPECIES_KABUTO},
    {ITEM_HOLON_FOSSIL,  SPECIES_KABUTO_DELTA}, // Orchid G15: from the crystal cave under Holon Lake
    {ITEM_OLD_AMBER,     SPECIES_AERODACTYL},
    {ITEM_ROOT_FOSSIL,   SPECIES_LILEEP},
    {ITEM_CLAW_FOSSIL,   SPECIES_ANORITH},
    {ITEM_SKULL_FOSSIL,  SPECIES_CRANIDOS},
    {ITEM_ARMOR_FOSSIL,  SPECIES_SHIELDON},
    {ITEM_COVER_FOSSIL,  SPECIES_TIRTOUGA},
    {ITEM_PLUME_FOSSIL,  SPECIES_ARCHEN},
    {ITEM_JAW_FOSSIL,    SPECIES_TYRUNT},
    {ITEM_SAIL_FOSSIL,   SPECIES_AMAURA},
};

static const u16 sTops[] = {ITEM_FOSSILIZED_BIRD, ITEM_FOSSILIZED_FISH};
static const u16 sBottoms[] = {ITEM_FOSSILIZED_DRAKE, ITEM_FOSSILIZED_DINO};
static const u16 sHalves[2][2] = {
    {SPECIES_DRACOZOLT, SPECIES_ARCTOZOLT}, // the Bird on top
    {SPECIES_DRACOVISH, SPECIES_ARCTOVISH}, // the Fish on top
};

static void PushItem(u16 item)
{
    struct ListMenuItem entry;
    u8 *name = Alloc(ITEM_NAME_LENGTH + 1); // freed by the menu

    CopyItemName(item, name);
    entry.name = name;
    entry.id = item;
    MultichoiceDynamic_PushElement(entry);
}

static void PushCancel(void)
{
    struct ListMenuItem entry;
    u8 *name = Alloc(16);

    StringCopy(name, gText_Cancel2);
    entry.name = name;
    entry.id = MULTI_B_PRESSED;
    MultichoiceDynamic_PushElement(entry);
}

// VAR_0x8004: EIGHT_LIST_*. Pushes every held item of that list (each one's id is the item) and Cancel for dynmultistack.
// VAR_RESULT: how many there were; VAR_0x8008: the first of them
void EightIsland_PushHeld(void)
{
    u32 i, n = 0;

    gSpecialVar_0x8008 = ITEM_NONE;
    switch (gSpecialVar_0x8004)
    {
    case EIGHT_LIST_RELICS:
        for (i = 0; i < ARRAY_COUNT(sRelics); i++)
            if (CheckBagHasItem(sRelics[i].item, 1))
            {
                if (n++ == 0)
                    gSpecialVar_0x8008 = sRelics[i].item;
                PushItem(sRelics[i].item);
            }
        break;
    case EIGHT_LIST_FOSSILS:
        for (i = 0; i < ARRAY_COUNT(sFossils); i++)
            if (CheckBagHasItem(sFossils[i][0], 1))
            {
                if (n++ == 0)
                    gSpecialVar_0x8008 = sFossils[i][0];
                PushItem(sFossils[i][0]);
            }
        break;
    case EIGHT_LIST_TOPS:
    case EIGHT_LIST_BOTTOMS:
        for (i = 0; i < 2; i++)
        {
            u16 item = gSpecialVar_0x8004 == EIGHT_LIST_TOPS ? sTops[i] : sBottoms[i];
            if (CheckBagHasItem(item, 1))
            {
                if (n++ == 0)
                    gSpecialVar_0x8008 = item;
                PushItem(item);
            }
        }
        break;
    }
    if (n != 0)
        PushCancel();
    gSpecialVar_Result = n;
}

// VAR_0x8008 a fossil -> VAR_0x8009 what wakes up, STR_VAR_1 its name
void EightIsland_FossilSpecies(void)
{
    u32 i;

    gSpecialVar_0x8009 = SPECIES_NONE;
    for (i = 0; i < ARRAY_COUNT(sFossils); i++)
        if (sFossils[i][0] == gSpecialVar_0x8008)
            gSpecialVar_0x8009 = sFossils[i][1];
}

// VAR_0x8008 a top half, VAR_0x8009 a bottom half -> VAR_0x800A what they make; STR_VAR_1 and STR_VAR_3 the halves' short names
void EightIsland_JoinHalves(void)
{
    u32 top = gSpecialVar_0x8008 == ITEM_FOSSILIZED_FISH;
    u32 bottom = gSpecialVar_0x8009 == ITEM_FOSSILIZED_DINO;

    gSpecialVar_0x800A = sHalves[top][bottom];
    StringCopy(gStringVar1, top ? COMPOUND_STRING("Fish") : COMPOUND_STRING("Bird"));
    StringCopy(gStringVar3, bottom ? COMPOUND_STRING("Dino") : COMPOUND_STRING("Drake"));
}

// whether the Bag has any half at all, and of both kinds: VAR_RESULT 0 none, 1 only one kind, 2 both
void EightIsland_HalvesHeld(void)
{
    bool32 top = CheckBagHasItem(ITEM_FOSSILIZED_BIRD, 1) || CheckBagHasItem(ITEM_FOSSILIZED_FISH, 1);
    bool32 bottom = CheckBagHasItem(ITEM_FOSSILIZED_DRAKE, 1) || CheckBagHasItem(ITEM_FOSSILIZED_DINO, 1);

    gSpecialVar_Result = (top && bottom) ? 2 : ((top || bottom) ? 1 : 0);
}

static u32 RelicIndex(u16 item)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sRelics); i++)
        if (sRelics[i].item == item)
            return i;
    return 0;
}

// VAR_0x8008 a relic, VAR_0x8004 TRUE for the antiques dealer's half -> STR_VAR_2 the price, VAR_0x8009 the relic's place in the list
void EightIsland_RelicPrice(void)
{
    u32 i = RelicIndex(gSpecialVar_0x8008);
    u32 price = sRelics[i].price / (gSpecialVar_0x8004 ? 2 : 1);

    gSpecialVar_0x8009 = i;
    ConvertIntToDecimalStringN(gStringVar2, price, STR_CONV_MODE_LEFT_ALIGN, 7);
}

// sells VAR_0x8008. VAR_0x8004 TRUE: to the antiques dealer, for half. To Billy, it goes in his cases:
// VAR_RESULT TRUE when that makes a whole set, and the set is started again
void EightIsland_SellRelic(void)
{
    u32 i = RelicIndex(gSpecialVar_0x8008);
    u16 bits;

    RemoveBagItem(sRelics[i].item, 1);
    AddMoney(&gSaveBlock1Ptr->money, sRelics[i].price / (gSpecialVar_0x8004 ? 2 : 1));
    gSpecialVar_Result = FALSE;
    if (gSpecialVar_0x8004)
        return;
    bits = VarGet(VAR_SEVII_BILLY) | (1 << i);
    if ((bits & BILLY_SET) == BILLY_SET)
    {
        bits &= ~BILLY_SET;
        gSpecialVar_Result = TRUE;
    }
    VarSet(VAR_SEVII_BILLY, bits);
}

// VAR_0x8004 0: the left case (Copper, Silver, Gold, Vase), 1: the right (Band, Statue, Crown).
// gStringVar4 what the case says; VAR_RESULT how many relics are in it
void EightIsland_CaseContents(void)
{
    u32 i, n, from = gSpecialVar_0x8004 ? 4 : 0, to = gSpecialVar_0x8004 ? ARRAY_COUNT(sRelics) : 4;
    u32 have[4], count = 0;
    u16 bits = FlagGet(FLAG_EIGHT_BILLY_SET) ? BILLY_SET : VarGet(VAR_SEVII_BILLY);
    u8 *s = gStringVar4;

    for (i = from; i < to; i++)
        if (bits & (1 << i))
            have[count++] = i;
    gSpecialVar_Result = count;
    if (count == 0)
        return;
    if (count == 1)
    {
        s = StringCopy(s, COMPOUND_STRING("There's a "));
        s = StringCopy(s, GetItemName(sRelics[have[0]].item));
        StringCopy(s, COMPOUND_STRING(" inside,\nwith a label in Billy's handwriting."));
        return;
    }
    s = StringCopy(s, COMPOUND_STRING("There are relics inside, each with a\nlabel in Billy's handwriting.\p"));
    for (n = 0; n < count; n++)
    {
        if (n != 0)
            s = StringCopy(s, n == count - 1 ? COMPOUND_STRING(" and ") : (n == 2 ? COMPOUND_STRING(",\n") : COMPOUND_STRING(", ")));
        s = StringCopy(s, GetItemName(sRelics[have[n]].item));
    }
    StringCopy(s, COMPOUND_STRING("."));
}

// VAR_RESULT: whether the case VAR_0x8004 has anything in it (for its metatiles on load)
void EightIsland_CaseFull(void)
{
    u16 bits = FlagGet(FLAG_EIGHT_BILLY_SET) ? BILLY_SET : VarGet(VAR_SEVII_BILLY);

    gSpecialVar_Result = (bits & (gSpecialVar_0x8004 ? 0x70 : 0x0F)) != 0;
}
