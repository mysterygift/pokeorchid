// Orchid G7: Professor Palm's six quests. See include/research.h.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "quests.h"
#include "region_map.h"
#include "research.h"
#include "script.h"
#include "sprite.h"
#include "string_util.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"
#include "constants/vars.h"

#include "data/research_tasks.h"

STATIC_ASSERT(PALM_QUEST_COUNT <= RESEARCH_BIT_SENG_CALL, ResearchQuestsFitBelowTheOtherBits);

static EWRAM_DATA bool8 sResearchDirty = FALSE;

// The old 20 research tasks used the same two words: clear them once, the first time G7 looks at a save
static void MigrateSave(void)
{
    if ((gSaveBlock3Ptr->researchClaimed >> RESEARCH_BIT_LAYOUT_G7) & 1)
        return;
    gSaveBlock3Ptr->researchClaimed = 1u << RESEARCH_BIT_LAYOUT_G7;
    gSaveBlock3Ptr->researchNotified = 0;
}

static bool32 IsHeard(u32 id)
{
    MigrateSave();
    return (gSaveBlock3Ptr->researchClaimed >> id) & 1;
}

static bool32 IsIntroduced(u32 id)
{
    MigrateSave();
    return (gSaveBlock3Ptr->researchNotified >> id) & 1;
}

bool32 Research_IsUnlocked(void)
{
    return VarGet(VAR_ORCHID_RESEARCH) >= RESEARCH_UNLOCKED;
}

u32 Research_Count(void)
{
    return PALM_QUEST_COUNT;
}

const struct ResearchTask *Research_GetTask(u32 id)
{
    return &sResearchTasks[id];
}

// When each quest opens (the "When" column of the plan). Once open it stays open, even after the League.
static bool32 IsOpen(u32 id)
{
    switch (id)
    {
    case PALM_QUEST_TUNNELS:    return TRUE;                                    // after Hana (Palm's first call)
    case PALM_QUEST_POND:       return VarGet(VAR_NORTH_TOSA_RESERVE_STATE) >= 1; // after Maria: the Rangers let you in
    case PALM_QUEST_WARNING:    return FlagGet(FLAG_BADGE04_GET);               // after Tork
    case PALM_QUEST_FARM:       return FlagGet(FLAG_BADGE03_GET);               // any time after Maria
    case PALM_QUEST_SEA:        return FlagGet(FLAG_BADGE05_GET) && FlagGet(FLAG_RECEIVED_HM_SURF); // after Mo, with Surf
    case PALM_QUEST_LOOSE:      return FlagGet(FLAG_CHANGU_TOWER_MATT_DEFEATED); // after Matt in the control tower
    }
    return FALSE;
}

bool32 Research_IsVisible(u32 id)
{
    return Research_IsUnlocked() && (IsOpen(id) || IsHeard(id));
}

static bool32 IsCaught(u16 species)
{
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT);
}

static u32 CountSpecies(const struct ResearchTask *t)
{
    u32 n = 0;

    while (n < RESEARCH_MAX_SPECIES && t->species[n] != SPECIES_NONE)
        n++;
    return n;
}

u32 Research_GetSteps(u32 id, u16 *species)
{
    const struct ResearchTask *t = &sResearchTasks[id];
    u32 i, n;

    if (t->type != RESEARCH_CATCH_ALL || (n = CountSpecies(t)) < 2)
        return 0;
    for (i = 0; i < n; i++)
        species[i] = t->species[i];
    return n;
}

void Research_GetProgress(u32 id, u16 *done, u16 *total)
{
    const struct ResearchTask *t = &sResearchTasks[id];
    u32 i;

    *done = 0;
    *total = 1;
    switch (t->type)
    {
    case RESEARCH_CATCH_ALL:
        *total = CountSpecies(t);
        for (i = 0; i < *total; i++)
            *done += IsCaught(t->species[i]) ? 1 : 0;
        break;
    case RESEARCH_EVOLVE:
        *done = IsCaught(t->species[0]) ? 1 : 0;
        break;
    case RESEARCH_FARM:
        *done = (QuestMenu_GetSetQuestState(QUEST_FARM_HARVEST, FLAG_GET_COMPLETED)
              || QuestMenu_GetSetQuestState(QUEST_RANCH_BREED, FLAG_GET_COMPLETED)) ? 1 : 0;
        break;
    }
}

static bool32 IsComplete(u32 id)
{
    u16 done, total;

    Research_GetProgress(id, &done, &total);
    return total != 0 && done >= total;
}

u32 Research_GetState(u32 id)
{
    if (!Research_IsVisible(id))
        return RESEARCH_ST_LOCKED;
    if (IsHeard(id))
        return RESEARCH_ST_DONE;
    if (IsComplete(id))
        return RESEARCH_ST_REWARD;
    if (IsIntroduced(id))
        return RESEARCH_ST_ACTIVE;
    return RESEARCH_ST_NEW;
}

const u8 *Research_GetLocationName(u32 id, u8 *buffer)
{
    GetMapName(buffer, sResearchTasks[id].mapsec, 0);
    return buffer;
}

u32 Research_CountHeard(void)
{
    u32 id, n = 0;

    for (id = 0; id < PALM_QUEST_COUNT; id++)
        n += IsHeard(id) ? 1 : 0;
    return n;
}

static bool32 IsOutstanding(u32 id)
{
    return Research_IsVisible(id) && !IsHeard(id) && !IsComplete(id);
}

// An open quest still wants this species from this habitat (Habitats marks its well)
bool32 Research_IsSpeciesRequested(u16 species, mapsec_u16_t mapsec)
{
    u32 id, i;

    for (id = 0; id < PALM_QUEST_COUNT; id++)
    {
        const struct ResearchTask *t = &sResearchTasks[id];
        if (t->type != RESEARCH_CATCH_ALL || t->mapsec != mapsec || !IsOutstanding(id))
            continue;
        for (i = 0; i < CountSpecies(t); i++)
        {
            if (t->species[i] == species && !IsCaught(species))
                return TRUE;
        }
    }
    return FALSE;
}

bool32 Research_IsSectionRequested(mapsec_u16_t mapsec)
{
    u32 id;

    for (id = 0; id < PALM_QUEST_COUNT; id++)
    {
        if (sResearchTasks[id].type == RESEARCH_CATCH_ALL && sResearchTasks[id].mapsec == mapsec && IsOutstanding(id))
            return TRUE;
    }
    return FALSE;
}

// ---------------------------------------------------------------- specials (data/scripts/palm_quests.pory)
// VAR_0x8004 = quest (or RESEARCH_BIT_*): Palm has rung to start it
void PalmQuests_SetIntroduced(void)
{
    MigrateSave();
    gSaveBlock3Ptr->researchNotified |= 1u << gSpecialVar_0x8004;
}

// VAR_0x8004 = quest: Palm has heard the finding
void PalmQuests_SetHeard(void)
{
    MigrateSave();
    gSaveBlock3Ptr->researchClaimed |= 1u << gSpecialVar_0x8004;
    gSaveBlock3Ptr->researchNotified |= 1u << gSpecialVar_0x8004;
}

// VAR_RESULT = findings Palm has heard
void PalmQuests_CountHeard(void)
{
    gSpecialVar_Result = Research_CountHeard();
}

// VAR_RESULT = TRUE if Palm has heard quest VAR_0x8004
void PalmQuests_IsHeard(void)
{
    gSpecialVar_Result = IsHeard(gSpecialVar_0x8004);
}

// VAR_RESULT = TRUE if the player has just come off Stern's ship from Tiksi (Wavebreak Town's ON_TRANSITION)
void PalmQuests_IsBackFromTiksi(void)
{
    gSpecialVar_Result = gLastUsedWarp.mapGroup == MAP_GROUP(MAP_FURONG_VILLAGE)
                      && gLastUsedWarp.mapNum == MAP_NUM(MAP_FURONG_VILLAGE);
}

// ---------------------------------------------------------------- Palm's calls
// Called when something may have changed a quest (a catch); the field also looks every few seconds
void Research_MarkDirty(void)
{
    sResearchDirty = TRUE;
}

// No farm by the seventh Badge: Palm suggests Uncle Seng, once
static bool32 WantsSengCall(void)
{
    return FlagGet(FLAG_BADGE07_GET)
        && !((gSaveBlock3Ptr->researchNotified >> RESEARCH_BIT_SENG_CALL) & 1)
        && !QuestMenu_GetSetQuestState(QUEST_FARM_SOW, FLAG_GET_UNLOCKED)
        && !IsHeard(PALM_QUEST_FARM);
}

void Research_Update(void)
{
    u32 id;

    if (!Research_IsUnlocked())
        return;
    if (!sResearchDirty && (gMain.vblankCounter1 & 0xFF) != 0)
        return;
    // Palm only rings out of doors, and never over a scene
    if (ArePlayerFieldControlsLocked() || ScriptContext_IsEnabled() || gPaletteFade.active
     || !IsMapTypeOutdoors(gMapHeader.mapType))
        return;
    sResearchDirty = FALSE;
    MigrateSave();

    // a finding first: Palm wants to hear what you found
    for (id = 0; id < PALM_QUEST_COUNT; id++)
    {
        if (Research_GetState(id) == RESEARCH_ST_REWARD)
        {
            gSpecialVar_0x8004 = id;
            sResearchDirty = TRUE;  // look again once this call is over
            ScriptContext_SetupScript(PalmQuests_EventScript_Finding);
            return;
        }
    }
    for (id = 0; id < PALM_QUEST_COUNT; id++)
    {
        if (Research_GetState(id) == RESEARCH_ST_NEW)
        {
            gSpecialVar_0x8004 = id;
            sResearchDirty = TRUE;
            ScriptContext_SetupScript(PalmQuests_EventScript_Intro);
            return;
        }
    }
    if (WantsSengCall())
    {
        gSpecialVar_0x8004 = RESEARCH_BIT_SENG_CALL;
        ScriptContext_SetupScript(PalmQuests_EventScript_SengCall);
    }
}

// ---- The Ranger corners (dev_scripts/g7_palm_quests/install_corners.py) ----
// A clearing a Ranger opens after a quest: the hollow in North Tosa Reserve (the pond), the meadow in South Tosa Reserve
// (the farm). Its grass and pond use the wild header right after the map's own (src/data/wild_encounters.json).
static const struct { u16 map; u8 x0, y0, x1, y1; } sCorners[] = {
    { MAP_NORTH_TOSA_RESERVE, 4, 89, 15, 97 },
    { MAP_SOUTHTOSARESERVE, 32, 39, 45, 47 },
    // the shut woods behind a field move (dev_scripts/tosa_routes/woods.py); North Reserve's shares the hollow's table
    { MAP_SOUTH_TOSA_RESERVE2, 46, 0, 87, 17 },
    { MAP_NORTH_TOSA_RESERVE, 22, 56, 39, 93 },
    { MAP_SOUTH_TOSA_RESERVE3, 32, 46, 63, 79 },
    { MAP_EAST_TOSA_RESERVE3, 26, 28, 99, 49 },
    { MAP_EAST_TOSA_RESERVE, 54, 0, 89, 29 },
};

bool32 PalmQuests_InCorner(void)
{
    u32 i;
    s16 x, y;
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    PlayerGetDestCoords(&x, &y);
    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    for (i = 0; i < ARRAY_COUNT(sCorners); i++)
    {
        if (map == sCorners[i].map && x >= sCorners[i].x0 && x <= sCorners[i].x1 && y >= sCorners[i].y0 && y <= sCorners[i].y1)
            return TRUE;
    }
    return FALSE;
}

// Each corner's Ranger stands in its gap until Palm has heard that quest, then beside it (VAR_RESULT for the script)
void PalmQuests_CornerOpen(void)
{
    gSpecialVar_Result = IsHeard(gSpecialVar_0x8004);
}

// ---- The findings wall in the Kantu Falls visitor centre (dev_scripts/g7_palm_quests/install_wall.py) ----
// A pinned photo for each finding heard. The cards are tiles; the room has no palette to spare for six Pokemon, so each is
// a still sprite in its own colours, between the cards' two layers, so that it only shows through its card's window.
#include "data/palm_wall.h"

static void SpriteCB_WallPhoto(struct Sprite *sprite)
{
}

// ON_LOAD: the cards for the findings heard
void PalmQuests_DrawWall(void)
{
    u32 r, c, heard = gSaveBlock3Ptr->researchClaimed & ((1u << PALM_QUEST_COUNT) - 1);

    for (r = 0; r < PALM_WALL_ROWS; r++)
    {
        for (c = 0; c < PALM_WALL_COLS; c++)
            MapGridSetMetatileIdAt(PALM_WALL_X0 + c + MAP_OFFSET, r + MAP_OFFSET, sPalmWallMetatiles[heard][r][c] | MAPGRID_IMPASSABLE);
    }
}

// ON_RESUME (each time the room's sprites are made again): the Pokemon in them
void PalmQuests_ShowWallPhotos(void)
{
    u32 i, j;
    s16 x, y;

    SetSpritePosToMapCoords(MAP_OFFSET, MAP_OFFSET, &x, &y);
    for (i = 0; i < PALM_QUEST_COUNT; i++)
    {
        u8 spriteId;

        if (!IsHeard(i))
            continue;
        for (j = 0; j < MAX_SPRITES; j++)
        {
            if (gSprites[j].inUse && gSprites[j].callback == SpriteCB_WallPhoto && gSprites[j].data[0] == (s16)i)
                break;
        }
        if (j < MAX_SPRITES)
            continue;
        spriteId = CreateObjectGraphicsSprite(OBJ_EVENT_MON + sPalmWallPhotos[i].species, SpriteCB_WallPhoto,
                                              x + sPalmWallPhotos[i].x, y + sPalmWallPhotos[i].y, 0);
        if (spriteId == MAX_SPRITES)
            continue;
        gSprites[spriteId].data[0] = i;
        gSprites[spriteId].oam.priority = 2;     // over the backdrop (bottom layer), under the card (top layer)
        gSprites[spriteId].coordOffsetEnabled = TRUE;
        StartSpriteAnim(&gSprites[spriteId], 0);  // facing the room
        gSprites[spriteId].animPaused = TRUE;
    }
}
