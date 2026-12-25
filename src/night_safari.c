// Orchid: the Night Safari's berry feeders (dev_scripts/night_safari; the rules are the ones on the owner's review page).
// Two feeders stand by the grass on each of the four trails. A berry in the tray feeds five visitors, then the tray is empty:
// a berry that resists a type (Kasib for Ghost and so on) draws half the Pokémon met in that grass from the trail's Pokémon
// of that type and a few that only ever come to feeders; any other berry doubles how often Pokémon appear there. If nothing
// on the trail has the type, nothing comes and the berry stays put. Each trail also has a rare patch, reached over a rope
// bridge, where every Pokémon is one of the trail's two rarest. Every feeder empties when the visit starts and ends.
// Each feeder is a byte of VAR_NIGHT_SAFARI_FEEDERS_1 to _4 (the Trick House's old variables): berry in the low 5 bits
// (a type, or BERRY_PLAIN), visitors left in the top 3.
#include "global.h"
#include "night_safari.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "item_menu.h"
#include "pokemon.h"
#include "random.h"
#include "safari_zone.h"
#include "wild_encounter.h"
#include "constants/hold_effects.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"
#include "constants/vars.h"

#define BERRY_PLAIN    31
#define VISITORS       5
#define BERRY_OF(s)    ((s) & 0x1F)
#define VISITORS_OF(s) ((s) >> 5)
#define FEEDER_ONLY    6
#define FEEDER_ONLY_MIN_LEVEL 32
#define FEEDER_ONLY_MAX_LEVEL 36

struct NightSafariRect { u8 x0, y0, x1, y1; };
struct NightSafariFeeder { u16 map; u8 x, y; u16 empty, full; struct NightSafariRect patch; };
struct NightSafariPatch { u16 map; struct NightSafariRect patch; };

#include "data/night_safari_feeders.h"

static const u16 sTrails[] = {MAP_NIGHT_SAFARI_RIVERBANK_TRAIL, MAP_NIGHT_SAFARI_RAINFOREST_TRAIL,
                              MAP_NIGHT_SAFARI_GRASSLAND_TRAIL, MAP_NIGHT_SAFARI_RIDGE_TRAIL};

// the Pokémon that only ever come to feeders, by trail
static const u16 sFeederOnly[ARRAY_COUNT(sTrails)][FEEDER_ONLY] =
{
    {SPECIES_LOMBRE, SPECIES_MASQUERAIN, SPECIES_TOXICROAK, SPECIES_QUAGSIRE, SPECIES_ARAQUANID, SPECIES_LUMINEON},
    {SPECIES_SHIINOTIC, SPECIES_ARIADOS, SPECIES_ORANGURU, SPECIES_NOCTOWL, SPECIES_SWOOBAT, SPECIES_TOUCANNON},
    {SPECIES_LIEPARD, SPECIES_STANTLER, SPECIES_GIRAFARIG, SPECIES_ZORUA, SPECIES_NOIBAT, SPECIES_MORPEKO},
    {SPECIES_SNEASEL, SPECIES_ABSOL, SPECIES_MURKROW, SPECIES_ROCKRUFF, SPECIES_CLEFAIRY, SPECIES_MIENFOO},
};

static bool32 IsOnMap(u16 map)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(map) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(map);
}

static bool32 IsIn(const struct NightSafariRect *r, s32 x, s32 y)
{
    return x >= r->x0 && x <= r->x1 && y >= r->y0 && y <= r->y1;
}

static u32 GetFeeder(u32 i)
{
    return (VarGet(VAR_NIGHT_SAFARI_FEEDERS_1 + i / 2) >> (8 * (i % 2))) & 0xFF;
}

static void SetFeeder(u32 i, u32 state)
{
    u32 var = VAR_NIGHT_SAFARI_FEEDERS_1 + i / 2, shift = 8 * (i % 2);

    VarSet(var, (VarGet(var) & ~(0xFF << shift)) | (state << shift));
}

static void DrawFeeder(u32 i)
{
    const struct NightSafariFeeder *f = &sNightSafariFeeders[i];

    MapGridSetMetatileIdAt(f->x + MAP_OFFSET, f->y - 1 + MAP_OFFSET, VISITORS_OF(GetFeeder(i)) ? f->full : f->empty);
}

void NightSafari_ClearFeeders(void)
{
    u32 i;

    for (i = 0; i < NIGHT_SAFARI_FEEDER_COUNT / 2; i++)
        VarSet(VAR_NIGHT_SAFARI_FEEDERS_1 + i, 0);
}

// on loading a trail, the trays show full or empty
void NightSafari_DrawFeeders(void)
{
    u32 i;

    for (i = 0; i < NIGHT_SAFARI_FEEDER_COUNT; i++)
        if (IsOnMap(sNightSafariFeeders[i].map))
            DrawFeeder(i);
}

// VAR_0x8004: the feeder the player faces. VAR_RESULT: 0 empty, 1 stocked, 2 not on a visit (so nothing to feed)
void NightSafari_GetFeederInFront(void)
{
    s16 x, y;
    u32 i;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    gSpecialVar_0x8004 = 0;
    for (i = 0; i < NIGHT_SAFARI_FEEDER_COUNT; i++)
    {
        const struct NightSafariFeeder *f = &sNightSafariFeeders[i];
        if (IsOnMap(f->map) && f->x + MAP_OFFSET == x && f->y + MAP_OFFSET == y)
            gSpecialVar_0x8004 = i;
    }
    if (!GetSafariZoneFlag())
        gSpecialVar_Result = 2;
    else
        gSpecialVar_Result = VISITORS_OF(GetFeeder(gSpecialVar_0x8004)) != 0;
}

// the berry in gSpecialVar_ItemId goes in feeder VAR_0x8004
void NightSafari_StockFeeder(void)
{
    u32 berry = BERRY_PLAIN;

    if (GetItemHoldEffect(gSpecialVar_ItemId) == HOLD_EFFECT_RESIST_BERRY)
        berry = GetItemHoldEffectParam(gSpecialVar_ItemId);
    if (berry == TYPE_NONE || berry >= BERRY_PLAIN)
        berry = BERRY_PLAIN;
    SetFeeder(gSpecialVar_0x8004, berry | (VISITORS << 5));
    DrawFeeder(gSpecialVar_0x8004);
}

static s32 GetTrail(void)
{
    u32 i;

    if (gMapHeader.regionMapSectionId != MAPSEC_NIGHT_SAFARI || !GetSafariZoneFlag())
        return -1;
    for (i = 0; i < ARRAY_COUNT(sTrails); i++)
        if (IsOnMap(sTrails[i]))
            return i;
    return -1;
}

// the stocked feeder whose grass the player stands in, or -1
static s32 GetFeederHere(void)
{
    u32 i;
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    if (GetTrail() < 0)
        return -1;
    for (i = 0; i < NIGHT_SAFARI_FEEDER_COUNT; i++)
    {
        const struct NightSafariFeeder *f = &sNightSafariFeeders[i];
        if (IsOnMap(f->map) && IsIn(&f->patch, x, y) && VISITORS_OF(GetFeeder(i)) != 0)
            return i;
    }
    return -1;
}

static void FeedVisitor(u32 i)
{
    u32 state = GetFeeder(i), left = VISITORS_OF(state) - 1;

    SetFeeder(i, left ? (BERRY_OF(state) | (left << 5)) : 0);
    DrawFeeder(i);
}

// a plain berry: twice as many Pokémon in its grass
u32 NightSafari_EncounterRate(u32 rate)
{
    s32 i = GetFeederHere();

    if (i >= 0 && BERRY_OF(GetFeeder(i)) == BERRY_PLAIN)
        return rate * 2;
    return rate;
}

static bool32 HasType(u16 species, u32 type)
{
    return GetSpeciesType(species, 0) == type || GetSpeciesType(species, 1) == type;
}

static u8 RandomLevel(u8 min, u8 max)
{
    if (max < min)
        SWAP(min, max, max);
    return min + Random() % (max - min + 1);
}

// TRUE if a feeder or a rare patch chooses the Pokémon met on this step of grass, from the trail's own `mons`
bool32 NightSafari_ChooseMon(const struct WildPokemon *mons, u32 count, u16 *species, u8 *level)
{
    s32 trail = GetTrail(), i;
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;
    u16 candidates[16];
    u8 minLevels[16], maxLevels[16];
    u32 n = 0, k, j, berry;

    if (trail < 0)
        return FALSE;

    for (k = 0; k < ARRAY_COUNT(sNightSafariRarePatches); k++)
    {
        if (IsOnMap(sNightSafariRarePatches[k].map) && IsIn(&sNightSafariRarePatches[k].patch, x, y))
        {
            k = count - 1 - Random() % 2;
            *species = mons[k].species;
            *level = RandomLevel(mons[k].minLevel, mons[k].maxLevel);
            return TRUE;
        }
    }

    i = GetFeederHere();
    if (i < 0)
        return FALSE;
    berry = BERRY_OF(GetFeeder(i));
    if (berry == BERRY_PLAIN)
    {
        FeedVisitor(i);     // the Pokémon is the usual kind; there are just more of them
        return FALSE;
    }

    for (k = 0; k < count && n < ARRAY_COUNT(candidates); k++)
    {
        if (!HasType(mons[k].species, berry))
            continue;
        for (j = 0; j < n && candidates[j] != mons[k].species; j++)
            ;
        if (j == n)
        {
            candidates[n] = mons[k].species;
            minLevels[n] = mons[k].minLevel;
            maxLevels[n++] = mons[k].maxLevel;
        }
        else
        {
            minLevels[j] = min(minLevels[j], mons[k].minLevel);
            maxLevels[j] = max(maxLevels[j], mons[k].maxLevel);
        }
    }
    for (k = 0; k < FEEDER_ONLY && n < ARRAY_COUNT(candidates); k++)
    {
        if (HasType(sFeederOnly[trail][k], berry))
        {
            candidates[n] = sFeederOnly[trail][k];
            minLevels[n] = FEEDER_ONLY_MIN_LEVEL;
            maxLevels[n++] = FEEDER_ONLY_MAX_LEVEL;
        }
    }
    if (n == 0 || Random() % 2)    // nothing here likes it, or this one came anyway
        return FALSE;

    k = Random() % n;
    *species = candidates[k];
    *level = RandomLevel(minLevels[k], maxLevels[k]);
    FeedVisitor(i);
    return TRUE;
}
