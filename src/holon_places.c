#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "holon_places.h"
#include "overworld.h"
#include "script.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/holon_places.h"
#include "constants/map_groups.h"
#include "constants/vars.h"
#include "constants/weather.h"

// Orchid G15: Holon's places (dev_scripts/g15_holon). Mirage Forest's weather, Holon Lake's pillars and domes, the crystal cave's light,
// the dragons' hollow's iron bands, and Ashfall Cave's boulders that sink into the lava. Every puzzle here was proved in the mockups
// (mockups/forest.py, lake.py, caves.py, volcano.py check): their rules must match these.

static bool32 IsMap(u32 map)
{
    return gSaveBlock1Ptr->location.mapGroup == (map >> 8) && gSaveBlock1Ptr->location.mapNum == (map & 0xFF);
}

// Keeps a square's collision and elevation; changes only what's drawn there
static void SetDrawn(s32 x, s32 y, u32 metatile)
{
    u32 collision = MapGridGetCollisionAt(x + MAP_OFFSET, y + MAP_OFFSET);
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, metatile | PACK_COLLISION(collision));
}

// ---------------------------------------------------------------- Mirage Forest's weather
// VAR_HOLON_FOREST_WEATHER (the Adventurer's, at the camp): 0 clear, 1 sun, 2 rain, 3 hail. Each weather's squares, where they differ
// from clear weather's, as whole map cells (metatile, collision and elevation); the maps themselves are drawn in clear weather.
struct HolonForestCell
{
    u8 mapNum;
    u8 weather;
    u8 x, y;
    u16 cell;
    u16 clear;
};

#include "data/holon_forest_weather.h"

static const u8 sForestWeathers[] = {WEATHER_SUNNY, WEATHER_DROUGHT, WEATHER_RAIN, WEATHER_SNOW};

static bool32 InForest(void)
{
    return IsMap(MAP_HOLON_MIRAGE_FOREST) || IsMap(MAP_HOLON_MIRAGE_FOREST_NORTH)
        || IsMap(MAP_HOLON_MIRAGE_FOREST_EAST) || IsMap(MAP_HOLON_MIRAGE_FOREST_SOUTH);
}

// ON_TRANSITION of the four forest maps
void HolonForest_SetWeather(void)
{
    u32 w = VarGet(VAR_HOLON_FOREST_WEATHER);
    SetSavedWeather(sForestWeathers[w < ARRAY_COUNT(sForestWeathers) ? w : 0]);
}

// ON_LOAD of the four forest maps, and the Adventurer's menu (with redraw)
static void LayForestWeather(void)
{
    u32 i, w = VarGet(VAR_HOLON_FOREST_WEATHER);

    if (!InForest() || gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_HOLON_MIRAGE_FOREST))
        return;
    for (i = 0; i < ARRAY_COUNT(sHolonForestWeather); i++)   // clear weather's first, then this weather's, as a square can differ in more than one
    {
        const struct HolonForestCell *c = &sHolonForestWeather[i];
        if (c->mapNum == gSaveBlock1Ptr->location.mapNum)
            MapGridSetMetatileEntryAt(c->x + MAP_OFFSET, c->y + MAP_OFFSET, c->clear);
    }
    for (i = 0; i < ARRAY_COUNT(sHolonForestWeather); i++)
    {
        const struct HolonForestCell *c = &sHolonForestWeather[i];
        if (c->mapNum == gSaveBlock1Ptr->location.mapNum && c->weather == w)
            MapGridSetMetatileEntryAt(c->x + MAP_OFFSET, c->y + MAP_OFFSET, c->cell);
    }
}

void HolonForest_LayWeather(void)
{
    LayForestWeather();
}

// the Adventurer: gSpecialVar_0x8004 is the new weather; the forest changes round you
void HolonForest_ChangeWeather(void)
{
    VarSet(VAR_HOLON_FOREST_WEATHER, gSpecialVar_0x8004);
    LayForestWeather();
    DrawWholeMapView();
    SetWeather(sForestWeathers[gSpecialVar_0x8004 < ARRAY_COUNT(sForestWeathers) ? gSpecialVar_0x8004 : 0]);
}

// ---------------------------------------------------------------- Holon Lake
// Three pillars, tuned strongest first, then the steady one, then the faint one (VAR_HOLON_LAKE_PILLARS counts them; 4 and 5 are the east
// dome's, below). One out of turn
// and all three go dark again. Tuned, the sphere glows and the west dome opens; the crystal cave's light opens the east dome.
static const u8 sPillars[][2] =
{
    {HOLON_PILLAR_STRONG_X, HOLON_PILLAR_STRONG_Y},
    {HOLON_PILLAR_STEADY_X, HOLON_PILLAR_STEADY_Y},
    {HOLON_PILLAR_FAINT_X, HOLON_PILLAR_FAINT_Y},
};

static void DrawPillar(u32 i, bool32 lit)
{
    SetDrawn(sPillars[i][0], sPillars[i][1], lit ? HOLON_PILLAR_LIT_TOP : HOLON_PILLAR_TOP);
    SetDrawn(sPillars[i][0], sPillars[i][1] + 1, lit ? HOLON_PILLAR_LIT_MID : HOLON_PILLAR_MID);
    SetDrawn(sPillars[i][0], sPillars[i][1] + 2, lit ? HOLON_PILLAR_LIT_FOOT : HOLON_PILLAR_FOOT);
}

static void OpenDome(u32 x, u32 y)
{
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, HOLON_DOME_OPEN_TOP | MAPGRID_COLLISION_MASK);
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + 1 + MAP_OFFSET, HOLON_DOME_OPEN_FOOT);
}

// ON_LOAD of Holon Lake
void HolonLake_Lay(void)
{
    u32 i, tuned = FlagGet(FLAG_HOLON_PILLARS_TUNED) ? ARRAY_COUNT(sPillars) : min(VarGet(VAR_HOLON_LAKE_PILLARS), ARRAY_COUNT(sPillars));

    for (i = 0; i < ARRAY_COUNT(sPillars); i++)
        DrawPillar(i, i < tuned);
    if (FlagGet(FLAG_HOLON_PILLARS_TUNED))
        OpenDome(HOLON_DOME_WEST_X, HOLON_DOME_WEST_Y);
    if (VarGet(VAR_HOLON_LAKE_PILLARS) >= 5)   // 4: the crystal cave lit, the beam not yet seen crossing the lake; 5: seen
        OpenDome(HOLON_DOME_EAST_X, HOLON_DOME_EAST_Y);
}

// a pillar's script: gSpecialVar_0x8004 is the pillar (0 strong, 1 steady, 2 faint). VAR_RESULT: 0 out of turn (all dark again),
// 1 lit, 2 the last one (all three tuned), 3 already lit
void HolonLake_Tune(void)
{
    u32 i, n = VarGet(VAR_HOLON_LAKE_PILLARS);

    if (FlagGet(FLAG_HOLON_PILLARS_TUNED) || gSpecialVar_0x8004 < n)
    {
        gSpecialVar_Result = 3;
        return;
    }
    if (gSpecialVar_0x8004 != n)
    {
        VarSet(VAR_HOLON_LAKE_PILLARS, 0);
        for (i = 0; i < ARRAY_COUNT(sPillars); i++)
            DrawPillar(i, FALSE);
        gSpecialVar_Result = 0;
    }
    else
    {
        VarSet(VAR_HOLON_LAKE_PILLARS, ++n);
        DrawPillar(gSpecialVar_0x8004, TRUE);
        gSpecialVar_Result = (n == ARRAY_COUNT(sPillars)) ? 2 : 1;
    }
    DrawWholeMapView();
}

void HolonLake_OpenWestDome(void)
{
    OpenDome(HOLON_DOME_WEST_X, HOLON_DOME_WEST_Y);
    DrawWholeMapView();
}

void HolonLake_OpenEastDome(void)
{
    OpenDome(HOLON_DOME_EAST_X, HOLON_DOME_EAST_Y);
    DrawWholeMapView();
}

// ---------------------------------------------------------------- the crystal cave
// The sphere's light comes in at the doorway and runs north. Each crystal turns it a quarter, one way or the other; press A on one and
// it turns the other way. VAR_HOLON_CRYSTAL_POSES has a bit for each crystal turned from where it started. Rock stops the light.
#include "data/holon_crystal.h"

#define CRYSTAL_DOOR_X 15
#define CRYSTAL_DOOR_Y 24
#define MAX_BEAM 160

static EWRAM_DATA u8 sBeamX[MAX_BEAM] = {0};
static EWRAM_DATA u8 sBeamY[MAX_BEAM] = {0};
static EWRAM_DATA u16 sBeamUnder[MAX_BEAM] = {0};
static EWRAM_DATA u8 sBeamCount = 0;

static bool32 CrystalSlash(u32 i)
{
    return sCrystals[i].slash != ((VarGet(VAR_HOLON_CRYSTAL_POSES) >> i) & 1);
}

static s32 CrystalAt(s32 x, s32 y)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sCrystals); i++)
        if (sCrystals[i].x == x && sCrystals[i].y == y)
            return i;
    return -1;
}

static void PutBeam(s32 x, s32 y, u32 metatile)
{
    if (sBeamCount >= MAX_BEAM)
        return;
    sBeamX[sBeamCount] = x;
    sBeamY[sBeamCount] = y;
    sBeamUnder[sBeamCount] = MapGridGetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET);
    sBeamCount++;
    SetDrawn(x, y, metatile);
}

// -> whether the light reaches the big crystal
static bool32 TraceCrystalLight(bool32 draw)
{
    s32 x = CRYSTAL_DOOR_X, y = CRYSTAL_DOOR_Y, dx = 0, dy = -1, t, i, step;
    bool32 lit[ARRAY_COUNT(sCrystals)] = {0}, reached = FALSE;

    if (draw)
    {
        while (sBeamCount > 0)
        {
            sBeamCount--;
            SetDrawn(sBeamX[sBeamCount], sBeamY[sBeamCount], sBeamUnder[sBeamCount]);
        }
    }
    for (step = 0; step < 200; step++)
    {
        x += dx;
        y += dy;
        if (x < 0 || y < 0 || x >= CRYSTAL_W || y >= CRYSTAL_H || sCrystalRock[y][x] == '#')
            break;
        i = CrystalAt(x, y);
        if (i >= 0)
        {
            lit[i] = TRUE;
            if (CrystalSlash(i))
                t = -dy, dy = -dx, dx = t;  // "/": north turns east, east turns north
            else
                t = dy, dy = dx, dx = t;    // "\": north turns west, east turns south
            continue;
        }
        if (x >= HOLON_CRYSTAL_GOAL_X && x <= HOLON_CRYSTAL_GOAL_X + 1 && y >= HOLON_CRYSTAL_GOAL_Y && y <= HOLON_CRYSTAL_GOAL_Y + 1)
        {
            reached = TRUE;
            break;
        }
        if (draw)
            PutBeam(x, y, dx == 0 ? HOLON_CRYSTAL_BEAM_V : HOLON_CRYSTAL_BEAM_H);
    }
    if (draw)
    {
        for (i = 0; i < (s32)ARRAY_COUNT(sCrystals); i++)
            SetDrawn(sCrystals[i].x, sCrystals[i].y, CrystalSlash(i) ? (lit[i] ? HOLON_CRYSTAL_PRISMS1 : HOLON_CRYSTAL_PRISMS0)
                                                                     : (lit[i] ? HOLON_CRYSTAL_PRISMB1 : HOLON_CRYSTAL_PRISMB0));
        SetDrawn(HOLON_CRYSTAL_GOAL_X, HOLON_CRYSTAL_GOAL_Y, reached ? HOLON_CRYSTAL_TARGET1_0_0 : HOLON_CRYSTAL_TARGET0_0_0);
        SetDrawn(HOLON_CRYSTAL_GOAL_X + 1, HOLON_CRYSTAL_GOAL_Y, reached ? HOLON_CRYSTAL_TARGET1_1_0 : HOLON_CRYSTAL_TARGET0_1_0);
        SetDrawn(HOLON_CRYSTAL_GOAL_X, HOLON_CRYSTAL_GOAL_Y + 1, reached ? HOLON_CRYSTAL_TARGET1_0_1 : HOLON_CRYSTAL_TARGET0_0_1);
        SetDrawn(HOLON_CRYSTAL_GOAL_X + 1, HOLON_CRYSTAL_GOAL_Y + 1, reached ? HOLON_CRYSTAL_TARGET1_1_1 : HOLON_CRYSTAL_TARGET0_1_1);
    }
    return reached;
}

// ON_LOAD of the crystal cave
void HolonCrystal_Lay(void)
{
    sBeamCount = 0;
    TraceCrystalLight(TRUE);
}

// a crystal's script: gSpecialVar_0x8004 is the crystal (0-3). VAR_RESULT: whether the light now reaches the big crystal
void HolonCrystal_Turn(void)
{
    VarSet(VAR_HOLON_CRYSTAL_POSES, VarGet(VAR_HOLON_CRYSTAL_POSES) ^ (1 << gSpecialVar_0x8004));
    gSpecialVar_Result = TraceCrystalLight(TRUE);
    DrawWholeMapView();
}

// ---------------------------------------------------------------- the dragons' hollow
// Iron bands pull you the way their grain runs (forced walking). Turn a stone Nosepass round and the field flips: they all turn, and every band pulls the other way.
// The hollow starts in field A each time you come in.
// VAR_TEMP_1 is the field: 0 as the map is drawn (every Nosepass's nose north), 1 turned round (noses south, every band the other
// way). It's laid from the map's own cells, so it holds after a battle (ON_RESUME) and resets with the temp vars on the way in.
static u32 HollowBandFlipped(u32 m)
{
    switch (m)
    {
    case HOLON_MAG_N: return HOLON_MAG_S;
    case HOLON_MAG_S: return HOLON_MAG_N;
    case HOLON_MAG_E: return HOLON_MAG_W;
    case HOLON_MAG_W: return HOLON_MAG_E;
    }
    return m;
}

static void LayHollow(void)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    bool32 turned = VarGet(VAR_TEMP_1) & 1;
    s32 x, y;

    for (y = 0; y < layout->height; y++)
    {
        for (x = 0; x < layout->width; x++)
        {
            u32 drawn = layout->map[x + y * layout->width] & MAPGRID_METATILE_ID_MASK;
            u32 to = turned ? HollowBandFlipped(drawn) : drawn;
            if (to != drawn || MapGridGetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET) != drawn)
                SetDrawn(x, y, to);
        }
    }
}

void HolonHollow_Lay(void)
{
    LayHollow();
}

// The statue the player talked to has already spun round (its script). Every other Nosepass turns with it, and so do the ones not
// on screen yet: their templates, for when they appear.
void HolonHollow_Flip(void)
{
    u32 i, type;

    VarSet(VAR_TEMP_1, !(VarGet(VAR_TEMP_1) & 1));
    type = (VarGet(VAR_TEMP_1) & 1) ? MOVEMENT_TYPE_FACE_DOWN : MOVEMENT_TYPE_FACE_UP;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *obj = &gObjectEvents[i];
        if (obj->active && obj->graphicsId == OBJ_EVENT_GFX_NOSEPASS_STATUE)
        {
            SetTrainerMovementType(obj, type);
            ObjectEventTurn(obj, type == MOVEMENT_TYPE_FACE_DOWN ? DIR_SOUTH : DIR_NORTH);
        }
    }
    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        if (gSaveBlock1Ptr->objectEventTemplates[i].graphicsId == OBJ_EVENT_GFX_NOSEPASS_STATUE)
            gSaveBlock1Ptr->objectEventTemplates[i].movementType = type;
    }
    LayHollow();
    DrawWholeMapView();
}

// ---------------------------------------------------------------- Ashfall Cave's boulders
// A boulder pushed onto lava sinks, and its top is a stepping stone. Each floor's puzzle starts again when you come in from above; come
// up from the floor below and the stones lie where the puzzle's answer puts them, so the way back is always open (volcano.py check).
// The stones on the floor are kept in VAR_TEMP_1 to VAR_TEMP_3 (x | y << 8 | 0x8000) for ON_LOAD and ON_RESUME; each boulder's object
// is hidden by FLAG_TEMP_1 + its number.
static const struct { u16 map; u8 downX, downY; u8 count; u8 stones[2][2]; } sAshfallFloors[] =
{
    {MAP_ASHFALL_CAVE_B1F, 9, 3, 1, {{9, 5}}},
    {MAP_ASHFALL_CAVE_B3F, 5, 3, 2, {{5, 8}, {7, 4}}},
};

static s32 AshfallFloor(void)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sAshfallFloors); i++)
        if (IsMap(sAshfallFloors[i].map))
            return i;
    return -1;
}

static bool32 IsLava(u32 metatile)
{
    return metatile == ASHFALL_LAVA_L || metatile == ASHFALL_LAVA_M || metatile == ASHFALL_LAVA_R;
}

// x, y in map squares (no offset)
static void SinkStone(s32 x, s32 y)
{
    u32 m = MapGridGetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET), sunk;

    if (m == ASHFALL_LAVA_L)
        sunk = ASHFALL_SUNK_L;
    else if (m == ASHFALL_LAVA_R)
        sunk = ASHFALL_SUNK_R;
    else if (m == ASHFALL_LAVA_M)
        sunk = ASHFALL_SUNK_M;
    else
        return;
    MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, sunk | PACK_ELEVATION(3));
}

static void LayStones(void)
{
    u32 i;
    for (i = 0; i < 3; i++)
    {
        u16 v = VarGet(VAR_TEMP_1 + i);
        if (v & 0x8000)
            SinkStone(v & 0xFF, (v >> 8) & 0x7F);
    }
}

// ON_TRANSITION of B1F and B3F
void Ashfall_Arrive(void)
{
    s32 f = AshfallFloor();
    u32 i;

    if (f < 0 || gSaveBlock1Ptr->pos.x != sAshfallFloors[f].downX || gSaveBlock1Ptr->pos.y != sAshfallFloors[f].downY)
        return;
    for (i = 0; i < sAshfallFloors[f].count; i++)
    {
        VarSet(VAR_TEMP_1 + i, sAshfallFloors[f].stones[i][0] | (sAshfallFloors[f].stones[i][1] << 8) | 0x8000);
        FlagSet(FLAG_TEMP_1 + i);
    }
}

// ON_LOAD and ON_RESUME of B1F and B3F
void Ashfall_LayStones(void)
{
    if (AshfallFloor() >= 0)
        LayStones();
}

// TryPushBoulder (field_player_avatar.c): a boulder may go onto lava here
bool32 Ashfall_BoulderCanSink(s32 x, s32 y)
{
    return AshfallFloor() >= 0 && IsLava(MapGridGetMetatileIdAt(x, y));
}

// PushBoulder_End: a boulder that came to rest on lava sinks
void Ashfall_BoulderPushed(struct ObjectEvent *boulder)
{
    s32 x = boulder->currentCoords.x, y = boulder->currentCoords.y;
    u32 i;

    if (AshfallFloor() < 0 || !IsLava(MapGridGetMetatileIdAt(x, y)))
        return;
    SinkStone(x - MAP_OFFSET, y - MAP_OFFSET);
    for (i = 0; i < 3; i++)
    {
        if (!(VarGet(VAR_TEMP_1 + i) & 0x8000))
        {
            VarSet(VAR_TEMP_1 + i, (x - MAP_OFFSET) | ((y - MAP_OFFSET) << 8) | 0x8000);
            break;
        }
    }
    RemoveObjectEventByLocalIdAndMap(boulder->localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);   // sets its FLAG_TEMP_n
    CurrentMapDrawMetatileAt(x, y);
}
