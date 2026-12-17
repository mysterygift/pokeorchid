// The Pinestamp allotments: a bed of crops the player sows, waters and harvests, the market that buys them, and the
// cottage with its bed and work table (docs/orchid/pinestamp_allotments.md).
// State is gSaveBlock3Ptr->allotment. The numbers are in src/data/allotment.h, the words in
// data/maps/PinestampAllotments/scripts.pory and the map in dev_scripts/pinestamp_allotments/install_map.py.
// Crops are map blocks, not object events: 48 of those wouldn't fit in a game that allows 16 at once.
#include "global.h"
#include "allotment.h"
#include "clock.h"
#include "cottage.h"
#include "data.h"
#include "decoration.h"
#include "decoration_inventory.h"
#include "event_data.h"
#include "event_scripts.h"
#include "fake_rtc.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "item.h"
#include "item_menu.h"
#include "juran_casino.h"
#include "kitakami.h"
#include "line_break.h"
#include "malloc.h"
#include "menu.h"
#include "money.h"
#include "new_game.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokemon.h"
#include "orchard_avenue.h"
#include "random.h"
#include "ranch.h"
#include "ranch_town.h"
#include "rtc.h"
#include "script_menu.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "window.h"
#include "constants/decorations.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/layouts.h"
#include "constants/metatile_labels.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/script_menu.h"
#include "constants/siirtc.h"
#include "constants/trainers.h"
#include "data/allotment.h"
#include "data/allotment_terraces.h"

#define NO_PLOT ALLOTMENT_PLOT_COUNT
#define NO_TERRACE 0xFF
#define PLOTS_PER_ROW (ALLOTMENT_PLOTS_PER_BED / 2)
#define PHONE_TEXT_WIDTH 208

struct AllotmentRect { u8 x0, y0, x1, y1; };

struct AllotmentExtras
{
    u8 seeds;           // saved from what was picked
    u8 surprise;        // the crop that came up as well: the same one all over the bed
    u8 surpriseCount;
    u8 areSeeds:1;      // the surprise is
    u8 growingAgain:1;
};

// Each bed's first plot, at the back left. Its front row is two cells further down, with a walk behind each row.
static const struct Coords8 sBeds[] =
{
    {32, 21},
    {19, 22},
    { 6, 21},
    {10, 34},
};

// The piece of land each bed is on
static const u8 sBedLand[] = {ALLOTMENT_LAND_NONE, ALLOTMENT_LAND_BRUSH, ALLOTMENT_LAND_ROCKS, ALLOTMENT_LAND_TREES};

// The overgrown land, in the order it gets cleared (LAND in dev_scripts/pinestamp_allotments/world.py)
static const struct AllotmentRect sLand[] =
{
    {14, 14, 27, 29},   // light brush
    { 2,  2, 23, 13},   // tall brush
    { 0, 14, 13, 29},   // brush and rocks
    { 2, 30, 28, 39},   // big old trees
    {24,  0, 25, 12},   // a rockfall on the north path
};

STATIC_ASSERT(ARRAY_COUNT(sBeds) == ALLOTMENT_BED_COUNT && ARRAY_COUNT(sBedLand) == ALLOTMENT_BED_COUNT, AllotmentBedsFitTheSave);
STATIC_ASSERT(ARRAY_COUNT(sLand) == ALLOTMENT_LAND_COUNT - 1, AllotmentLandIsAllMapped);
STATIC_ASSERT(ALLOTMENT_GOOD_COUNT <= ALLOTMENT_GOOD_CAPACITY, AllotmentGoodsFitTheSave);
STATIC_ASSERT(ALLOTMENT_GOOD_COUNT <= ALLOTMENT_SELL_EVERYTHING, AllotmentGoodsFitTheMenu);
STATIC_ASSERT(ALLOTMENT_CROP_COUNT <= ALLOTMENT_SEED_CAPACITY, AllotmentSeedsFitTheSave);
STATIC_ASSERT(ALLOTMENT_GOOD_COUNT <= ALLOTMENT_GOOD_CAPACITY - ALLOTMENT_CROP_COUNT, AllotmentTycoonsCropsFitTheSave); // see CountSold
STATIC_ASSERT(KITCHEN_BUYS < 8, AllotmentKitchenFitsTheSave);
STATIC_ASSERT(OFFER_MARKETS < 8 && UNDERCUT_MARKETS < 7 && SIGNED_MARKETS < 7, AllotmentMarketsFitTheSave);
STATIC_ASSERT(GRIP_SOLD_OFF_A_DAY < 4, AllotmentGripSoldOffFitsTheSave);
STATIC_ASSERT(ALLOTMENT_RESIDENT_COUNT <= 8, AllotmentResidentsFitTheDailyBits);
STATIC_ASSERT(ALLOTMENT_PERK_COUNT <= 16, AllotmentPerksFitTheSave);
STATIC_ASSERT(ALLOTMENT_RESIDENT_COUNT * 2 <= 16, AllotmentFurnitureFitsTheSave);
STATIC_ASSERT(ALLOTMENT_UPGRADE_COUNT <= 16, AllotmentUpgradesFitTheSave);
STATIC_ASSERT(ALLOTMENT_RECIPE_COUNT <= 32, AllotmentRecipesFitTheSave);
STATIC_ASSERT(ARRAY_COUNT(sMulches) <= 16, AllotmentMulchesFitTheSave);
STATIC_ASSERT(RICE_MINUTES < 1 << 12, AllotmentRiceFitsTheSave);
STATIC_ASSERT(LAYOUT_PINESTAMP_TERRACES_REBUILT4 == LAYOUT_PINESTAMP_TERRACES + ALLOTMENT_TERRACE_COUNT, AllotmentTerracesHaveALayoutEach);

enum { NOT_BUILT, BUILT, ANYTIME };

// Things to look at that come and go. What was on the farm from the start has an ordinary event
struct AllotmentPlace
{
    struct AllotmentRect rect;
    u8 land;
    u8 upgrade;
    u8 built;
};

static const struct AllotmentPlace sPlaces[ALLOTMENT_PLACE_NONE] =
{
    [ALLOTMENT_PLACE_BED2_MARKER]     = {{24, 27, 24, 27}, ALLOTMENT_LAND_BRUSH, 0, ANYTIME},
    [ALLOTMENT_PLACE_BED3_MARKER]     = {{11, 26, 11, 26}, ALLOTMENT_LAND_ROCKS, 0, ANYTIME},
    [ALLOTMENT_PLACE_BARN_SPOT]       = {{ 7,  6,  7,  6}, ALLOTMENT_LAND_YARD,  ALLOTMENT_UPGRADE_BARN, NOT_BUILT},
    [ALLOTMENT_PLACE_GREENHOUSE_SPOT] = {{24, 34, 24, 34}, ALLOTMENT_LAND_TREES, ALLOTMENT_UPGRADE_GREENHOUSE, NOT_BUILT},
    [ALLOTMENT_PLACE_SHED]            = {{15,  7, 17,  9}, ALLOTMENT_LAND_YARD,  0, ANYTIME},
    [ALLOTMENT_PLACE_COMPOST]         = {{20, 10, 21, 10}, ALLOTMENT_LAND_YARD,  ALLOTMENT_UPGRADE_COMPOST, BUILT},
    [ALLOTMENT_PLACE_BARN]            = {{ 5,  3,  9,  6}, ALLOTMENT_LAND_YARD,  ALLOTMENT_UPGRADE_BARN, BUILT},
    [ALLOTMENT_PLACE_GREENHOUSE]      = {{23, 32, 25, 34}, ALLOTMENT_LAND_TREES, ALLOTMENT_UPGRADE_GREENHOUSE, BUILT},
    [ALLOTMENT_PLACE_PUMP]            = {{ 2, 10,  2, 10}, ALLOTMENT_LAND_YARD,  ALLOTMENT_UPGRADE_SPRINKLERS, BUILT},
    [ALLOTMENT_PLACE_SCARECROW]       = {{27, 25, 27, 25}, ALLOTMENT_LAND_BRUSH, ALLOTMENT_UPGRADE_SCARECROW, BUILT},
    [ALLOTMENT_PLACE_WEST_ROAD]       = {{ 0, 14,  0, 17}, ALLOTMENT_LAND_ROCKS, 0, ANYTIME},
    [ALLOTMENT_PLACE_TRACTOR]         = {{ 5, 11,  7, 11}, ALLOTMENT_LAND_YARD,  ALLOTMENT_UPGRADE_TRACTOR, BUILT},
};

// What each upgrade puts on the map, out of PinestampAllotments_Built. The sprinklers are on the beds as well
// (UPGRADES in dev_scripts/pinestamp_allotments/stages.py)
static const struct { u8 upgrade; struct AllotmentRect rect; } sUpgradeRects[] =
{
    {ALLOTMENT_UPGRADE_SCARECROW,  {27, 24, 27, 25}},
    {ALLOTMENT_UPGRADE_SHED,       {14,  9, 14,  9}},
    {ALLOTMENT_UPGRADE_SHED,       {18,  9, 18,  9}},
    {ALLOTMENT_UPGRADE_SHED,       {20,  7, 21,  7}},
    {ALLOTMENT_UPGRADE_COMPOST,    {20,  9, 21, 10}},
    {ALLOTMENT_UPGRADE_BARN,       { 3,  2, 11,  7}},
    {ALLOTMENT_UPGRADE_SPRINKLERS, { 2,  9,  2, 10}},
    {ALLOTMENT_UPGRADE_GREENHOUSE, {22, 31, 26, 34}},
    {ALLOTMENT_UPGRADE_TRACTOR,    { 5, 11,  7, 11}},
};

static u32 GetToday(void);
static u32 GetPlotState(u32 plot);
static void GetPlotPosition(u32 plot, s32 *x, s32 *y);
static void AddSeeds(u32 crop, u32 count);
static bool32 IsTycoonTrading(void);
static void MoveGrip(s32 by);
static bool32 IsGrown(u32 good);
static u32 CountPaddies(u32 stage);
static void MoveGripBySale(u32 buyer, u32 count);
static u32 HalveIfHurt(u32 points);

static EWRAM_DATA u8 sPlot = 0;             // the plot being talked to
static EWRAM_DATA struct AllotmentExtras sExtras = {0}; // what the mulch added to this harvest
static EWRAM_DATA u16 sSown = 0;            // what was just sown in its bed, a bit per plot
static EWRAM_DATA bool8 sGathered = FALSE;  // everybody's at the rockfall the next time the farm loads
static EWRAM_DATA u32 sGrownAhead = 0;      // minutes the beds have had already, out of the next Allotment_TimeUpdate
static EWRAM_DATA bool8 sChanged = FALSE;   // something has grown since the plots were last drawn
static EWRAM_DATA u8 sResident = 0;         // the person being talked to
static EWRAM_DATA u16 sBerry = ITEM_NONE;   // what's going in the jam. ITEM_NONE = not chosen yet
static EWRAM_DATA struct AllotmentPitch sPitch = {0};
static EWRAM_DATA u8 sHeartsWindow = 0;
static EWRAM_DATA bool8 sHeartsShown = FALSE;

// ---------------------------------------------------------------- growing

static struct AllotmentPlot *GetPlot(u32 plot)
{
    return &gSaveBlock3Ptr->allotment.plots[plot];
}

static bool32 IsGrowing(const struct AllotmentPlot *plot)
{
    return plot->crop != ALLOTMENT_GOOD_NONE && plot->stage < ALLOTMENT_STAGE_RIPE;
}

static const struct AllotmentMulch *GetMulch(const struct AllotmentPlot *plot)
{
    return &sMulches[min(plot->mulch, ARRAY_COUNT(sMulches) - 1)];
}

static u32 GetStageMinutes(const struct AllotmentPlot *plot)
{
    u32 minutes = sCrops[plot->crop].minutes / ALLOTMENT_STAGE_RIPE * GetMulch(plot)->timePercent / 100;

    return plot->compost ? minutes * COMPOST_PERCENT / 100 : minutes;
}

bool32 Allotment_HasUpgrade(u32 upgrade)
{
    return (gSaveBlock3Ptr->allotment.upgrades >> upgrade) & 1;
}

bool32 Allotment_IsLandClear(u32 land)
{
    return land == ALLOTMENT_LAND_NONE || (gSaveBlock3Ptr->allotment.land >> land) & 1;
}

bool32 Allotment_IsBedClear(u32 bed)
{
    return Allotment_IsLandClear(sBedLand[bed]);
}

u32 Allotment_GetStoreLimit(void)
{
    return Allotment_HasUpgrade(ALLOTMENT_UPGRADE_BARN) ? BARN_LIMIT : STORE_LIMIT;
}

// Something Uncle Seng teaches. It counts whenever it's done, even before he's asked
static void LearnLesson(u32 lesson)
{
    gSaveBlock3Ptr->allotment.lessonsDone |= 1 << lesson;
}

bool32 Allotment_Plant(u32 plot, u32 crop)
{
    u8 *seeds = &gSaveBlock3Ptr->allotment.seeds[crop];
    struct AllotmentPlot *new = GetPlot(plot);

    if (new->crop != ALLOTMENT_GOOD_NONE || crop == ALLOTMENT_GOOD_NONE || crop >= ALLOTMENT_CROP_COUNT || *seeds == 0)
        return FALSE;
    (*seeds)--;
    *new = (struct AllotmentPlot){.crop = crop, .mulch = new->mulch};
    if (Allotment_HasUpgrade(ALLOTMENT_UPGRADE_GREENHOUSE))
    {
        new->watered = 1 << ALLOTMENT_STAGE_SEEDLING; // it was looked after in there
        new->stage = ALLOTMENT_STAGE_YOUNG;
    }
    if (Allotment_HasUpgrade(ALLOTMENT_UPGRADE_SPRINKLERS))
        new->watered |= 1 << new->stage;
    new->minutesLeft = GetStageMinutes(new);
    LearnLesson(ALLOTMENT_LESSON_SOW);
    return TRUE;
}

// On a plot that's just been sown
bool32 Allotment_AddCompost(u32 plot)
{
    u8 *compost = &gSaveBlock3Ptr->allotment.compost;

    if (*compost == 0 || GetPlot(plot)->compost || !IsGrowing(GetPlot(plot)))
        return FALSE;
    (*compost)--;
    GetPlot(plot)->compost = TRUE;
    GetPlot(plot)->minutesLeft = GetStageMinutes(GetPlot(plot));
    return TRUE;
}

// Returns how much compost it made
u32 Allotment_MakeCompost(u32 good, u32 count)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    count = min(min(count, farm->goods[good]) / GOODS_PER_COMPOST, COMPOST_LIMIT - farm->compost);
    farm->goods[good] -= count * GOODS_PER_COMPOST;
    farm->compost += count;
    return count;
}

bool32 Allotment_IsWatered(u32 plot)
{
    return (GetPlot(plot)->watered >> GetPlot(plot)->stage) & 1;
}

// With the right mulch, the water that's in the soil will last until the crop's ripe
static void KeepDamp(struct AllotmentPlot *plot)
{
    u32 stage;

    if (!GetMulch(plot)->staysWet || !IsGrowing(plot) || !((plot->watered >> plot->stage) & 1))
        return;
    for (stage = plot->stage; stage < STAGES_TO_WATER; stage++)
        plot->watered |= 1 << stage;
}

// On bare soil or a growing crop. Once a crop, and what's already grown has grown
bool32 Allotment_SpreadMulch(u32 plot, u32 mulch)
{
    struct AllotmentPlot *this = GetPlot(plot);

    if (this->mulch != 0 || mulch == 0 || mulch >= ARRAY_COUNT(sMulches) || (this->crop != ALLOTMENT_GOOD_NONE && !IsGrowing(this)))
        return FALSE;
    this->mulch = mulch;
    if (IsGrowing(this))
        this->minutesLeft = max(this->minutesLeft * GetMulch(this)->timePercent / 100, 1);
    KeepDamp(this);
    return TRUE;
}

// Once a stage
bool32 Allotment_Water(u32 plot)
{
    if (!IsGrowing(GetPlot(plot)) || Allotment_IsWatered(plot))
        return FALSE;
    GetPlot(plot)->watered |= 1 << GetPlot(plot)->stage;
    KeepDamp(GetPlot(plot));
    LearnLesson(ALLOTMENT_LESSON_WATER);
    return TRUE;
}

u32 Allotment_GetYield(u32 plot)
{
    const struct AllotmentCrop *crop = &sCrops[GetPlot(plot)->crop];
    u32 stage, waterings = 0, yield;

    for (stage = 0; stage < STAGES_TO_WATER; stage++)
        waterings += (GetPlot(plot)->watered >> stage) & 1;
    yield = crop->yieldDry + (crop->yieldWatered - crop->yieldDry) * waterings / STAGES_TO_WATER;
    if (GetPlot(plot)->crop != ALLOTMENT_GOOD_NONE
     && Allotment_HasPerk(sEasyHeirlooms[GetPlot(plot)->crop] ? ALLOTMENT_PERK_HEIRLOOM : ALLOTMENT_PERK_HEIRLOOM_ALL))
        yield++;
    yield += GetMulch(GetPlot(plot))->picks + GetMulch(GetPlot(plot))->picksPerWatering * waterings;
    if (GetPlot(plot)->nibbled && yield > 1)
        yield--;
    return yield;
}

// Returns how many didn't fit
u32 Allotment_AddGoods(u32 good, u32 count)
{
    u8 *goods = &gSaveBlock3Ptr->allotment.goods[good];
    u32 added = min(count, Allotment_GetStoreLimit() - min(*goods, Allotment_GetStoreLimit()));

    *goods += added;
    return count - added;
}

// Whether there were that many
bool32 Allotment_TakeGoods(u32 good, u32 count)
{
    if (gSaveBlock3Ptr->allotment.goods[good] < count)
        return FALSE;
    gSaveBlock3Ptr->allotment.goods[good] -= count;
    return TRUE;
}

// Whatever else the mulch gives: seeds, something nobody sowed, or the same crop over again. Leaves the plot as it should be
static void TakeExtras(struct AllotmentPlot *plot)
{
    const struct AllotmentMulch *mulch = GetMulch(plot);
    u32 crop = plot->crop;

    if (mulch->savesSeeds)
    {
        AddSeeds(crop, 1);
        sExtras.seeds++;
    }
    if (mulch->surprises && Random() % SURPRISE_CHANCE == 0)
    {
        if (sExtras.surprise == ALLOTMENT_GOOD_NONE)
        {
            sExtras.surprise = (crop - 1 + RandomUniform(RNG_NONE, 1, ALLOTMENT_CROP_COUNT - 2)) % (ALLOTMENT_CROP_COUNT - 1) + 1; // any but the one sown
            sExtras.areSeeds = Random() % 2;
        }
        if (sExtras.areSeeds)
            AddSeeds(sExtras.surprise, SURPRISE_COUNT);
        else
            Allotment_AddGoods(sExtras.surprise, SURPRISE_COUNT); // like the straw, it's no loss if it doesn't fit
        sExtras.surpriseCount += SURPRISE_COUNT;
    }
    if (mulch->growsAgain)
    {
        *plot = (struct AllotmentPlot){.crop = crop, .stage = ALLOTMENT_STAGE_YOUNG, .watered = 1 << ALLOTMENT_STAGE_SEEDLING, .compost = plot->compost};
        if (Allotment_HasUpgrade(ALLOTMENT_UPGRADE_SPRINKLERS))
            plot->watered |= 1 << ALLOTMENT_STAGE_YOUNG;
        plot->minutesLeft = GetStageMinutes(plot);
        sExtras.growingAgain = TRUE;
        return;
    }
    *plot = (struct AllotmentPlot){0};
}

// The number picked, or 0 if the crop isn't ripe or the store can't take all of it
u32 Allotment_Harvest(u32 plot)
{
    u32 crop = GetPlot(plot)->crop, count = Allotment_GetYield(plot);

    if (crop == ALLOTMENT_GOOD_NONE || IsGrowing(GetPlot(plot))
     || gSaveBlock3Ptr->allotment.goods[crop] + count > Allotment_GetStoreLimit())
        return 0;
    Allotment_AddGoods(crop, count);
    if (crop == ALLOTMENT_GOOD_WHEAT)
        Allotment_AddGoods(ALLOTMENT_GOOD_STRAW, 1); // a bonus, so it's no loss if it doesn't fit
    TakeExtras(GetPlot(plot));
    LearnLesson(ALLOTMENT_LESSON_HARVEST);
    return count;
}

u32 Allotment_GetMinutesToRipe(u32 plot)
{
    if (!IsGrowing(GetPlot(plot)))
        return 0;
    return GetPlot(plot)->minutesLeft + (ALLOTMENT_STAGE_RIPE - 1 - GetPlot(plot)->stage) * GetStageMinutes(GetPlot(plot));
}

static void GrowStage(struct AllotmentPlot *plot)
{
    plot->stage++;
    if (IsGrowing(plot))
    {
        plot->minutesLeft = GetStageMinutes(plot);
        if (Allotment_HasUpgrade(ALLOTMENT_UPGRADE_SPRINKLERS))
            plot->watered |= 1 << plot->stage;
    }
    else
    {
        plot->minutesLeft = 0;
        // Never while the player's still being taught
        if (gSaveBlock3Ptr->allotment.lesson == ALLOTMENT_LESSON_COUNT && !Allotment_HasUpgrade(ALLOTMENT_UPGRADE_SCARECROW)
         && !GetMulch(plot)->noNibbling && Random() % NIBBLE_CHANCE == 0)
            plot->nibbled = TRUE;
    }
    sChanged = TRUE;
}

static void GrowBeds(u32 minutes)
{
    u32 i, left;

    for (i = 0; i < ALLOTMENT_PLOT_COUNT; i++)
    {
        struct AllotmentPlot *plot = GetPlot(i);

        for (left = minutes; IsGrowing(plot) && left != 0;)
        {
            if (left < plot->minutesLeft)
            {
                plot->minutesLeft -= left;
                break;
            }
            left -= plot->minutesLeft;
            GrowStage(plot);
        }
    }
}

// For the ranch's field hands (src/ranch_hands.c), who come round every night: the beds as they were at the midnight that many nights
// ago, 1 being last night's. UpdatePerMinute's still to come, with all of the time that's passed, so this much is taken off it
void Allotment_GrowBedsUntil(u32 nights)
{
    const struct Time *last = &gSaveBlock2Ptr->lastBerryTreeUpdate;
    s32 grown = (last->days * 24 + last->hours) * 60 + last->minutes + sGrownAhead;
    s32 minutes = (s32)(GetToday() - nights + 1) * 24 * 60 - grown;

    if (minutes <= 0)
        return;
    GrowBeds(minutes);
    sGrownAhead += minutes;
}

// Sows again whatever's been picked, as long as there are seeds, and picks nothing that won't fit in the store. `beds` is a bit per bed,
// `most` how many plots they've time for, and `percent` how much of what was picked they leave in the store
void Allotment_HandTends(u32 beds, u32 most, u32 percent)
{
    u32 i, stage, crop, count;
    u16 picked[ALLOTMENT_CROP_COUNT] = {0};

    for (i = 0; i < ALLOTMENT_PLOT_COUNT && most != 0; i++)
    {
        struct AllotmentPlot *plot = GetPlot(i);
        bool32 busy = FALSE;

        if (!((beds >> (i / ALLOTMENT_PLOTS_PER_BED)) & 1) || !Allotment_IsLandClear(sBedLand[i / ALLOTMENT_PLOTS_PER_BED]))
            continue;
        crop = plot->crop;
        count = Allotment_Harvest(i);
        if (count != 0)
        {
            picked[crop] += count;
            Allotment_Plant(i, crop);
            busy = TRUE;
        }
        for (stage = plot->stage; IsGrowing(plot) && stage < STAGES_TO_WATER; stage++) // they'll be back with the can before it needs it again
        {
            busy |= !((plot->watered >> stage) & 1);
            plot->watered |= 1 << stage;
        }
        if (busy)
            most--, sChanged = TRUE;
    }
    for (crop = 1; crop < ALLOTMENT_CROP_COUNT; crop++)
    {
        if (picked[crop] > 1)
            gSaveBlock3Ptr->allotment.goods[crop] -= picked[crop] - picked[crop] * percent / 100;
    }
    memset(&sExtras, 0, sizeof(sExtras)); // nobody's there to be told
}

// From UpdatePerMinute, with however long has passed: a minute, or a week with the game switched off
void Allotment_TimeUpdate(u32 minutes)
{
    u32 i;
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    farm->awakeMinutes = min(farm->awakeMinutes + min(minutes, AWAKE_MINUTES), AWAKE_MINUTES);
    for (i = 0; i < ALLOTMENT_JOB_COUNT; i++)
        farm->jobs[i].minutesLeft -= min(minutes, farm->jobs[i].minutesLeft);

    GrowBeds(minutes - min(sGrownAhead, minutes));
    sGrownAhead = 0;

    for (i = 0; i < ALLOTMENT_PADDY_COUNT; i++)
    {
        u32 stage = Allotment_GetPaddyStage(i);

        farm->paddies[i].minutesLeft -= min(minutes, farm->paddies[i].minutesLeft);
        if (Allotment_GetPaddyStage(i) != stage)
            sChanged = TRUE;
    }
}

// ---------------------------------------------------------------- the rice terraces

// Four terraces up the north path, put right one at a time from the bottom. Each has a strip of rice either side of the stair.
// Rice isn't like the crops in the beds: it's planted and cut a strip at a time, stands in water so nobody has to water it,
// and has no seeds, so it stays out of the market's whims and the tycoon's contract

bool32 Allotment_HasPaddy(u32 paddy)
{
    return paddy / 2 < gSaveBlock3Ptr->allotment.terraces;
}

// ALLOTMENT_PADDY_*
u32 Allotment_GetPaddyStage(u32 paddy)
{
    const struct AllotmentPaddy *strip = &gSaveBlock3Ptr->allotment.paddies[paddy];

    if (!strip->planted)
        return ALLOTMENT_PADDY_BARE;
    if (strip->minutesLeft == 0)
        return ALLOTMENT_PADDY_RIPE;
    return strip->minutesLeft > RICE_MINUTES / 2 ? ALLOTMENT_PADDY_SEEDLINGS : ALLOTMENT_PADDY_YOUNG;
}

bool32 Allotment_PlantPaddy(u32 paddy)
{
    if (!Allotment_HasPaddy(paddy) || Allotment_GetPaddyStage(paddy) != ALLOTMENT_PADDY_BARE)
        return FALSE;
    gSaveBlock3Ptr->allotment.paddies[paddy] = (struct AllotmentPaddy){.planted = TRUE, .minutesLeft = RICE_MINUTES};
    LearnLesson(ALLOTMENT_LESSON_SOW);
    return TRUE;
}

// Returns how much there was. Like the crops, it stays where it is until there's room for all of it
u32 Allotment_CutPaddy(u32 paddy)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    if (Allotment_GetPaddyStage(paddy) != ALLOTMENT_PADDY_RIPE || farm->goods[ALLOTMENT_GOOD_RICE] + RICE_YIELD > Allotment_GetStoreLimit())
        return 0;
    farm->paddies[paddy] = (struct AllotmentPaddy){0};
    Allotment_AddGoods(ALLOTMENT_GOOD_RICE, RICE_YIELD);
    LearnLesson(ALLOTMENT_LESSON_HARVEST);
    Kitakami_CutRice();
    return RICE_YIELD;
}

u32 Allotment_GetTerracePrice(void)
{
    return gSaveBlock3Ptr->allotment.terraces == 0 ? 0 : TERRACE_PRICE;
}

// The next one up. Returns ALLOTMENT_BUY_DONE, _NO_MONEY, or _NO_ROOM when they've all been put right
u32 Allotment_RebuildTerrace(void)
{
    u32 price = Allotment_GetTerracePrice();

    if (gSaveBlock3Ptr->allotment.terraces >= ALLOTMENT_TERRACE_COUNT || !Allotment_IsLandClear(ALLOTMENT_LAND_ROCKFALL))
        return ALLOTMENT_BUY_NO_ROOM;
    if (!IsEnoughMoney(&gSaveBlock1Ptr->money, price))
        return ALLOTMENT_BUY_NO_MONEY;
    RemoveMoney(&gSaveBlock1Ptr->money, price);
    gSaveBlock3Ptr->allotment.terraces++;
    return ALLOTMENT_BUY_DONE;
}

// How many strips are at a stage
static u32 CountPaddies(u32 stage)
{
    u32 paddy, count = 0;

    for (paddy = 0; paddy < gSaveBlock3Ptr->allotment.terraces * 2; paddy++)
        count += (Allotment_GetPaddyStage(paddy) == stage);
    return count;
}

// Until the first strip that's growing is ready. 0 if none are
static u32 GetMinutesToRice(void)
{
    u32 paddy, minutes, first = 0;

    for (paddy = 0; paddy < ALLOTMENT_PADDY_COUNT; paddy++)
    {
        minutes = gSaveBlock3Ptr->allotment.paddies[paddy].minutesLeft;
        if (minutes != 0 && (first == 0 || minutes < first))
            first = minutes;
    }
    return first;
}

// ALLOTMENT_PATH_*. It takes everybody in town to shift the rocks, and they need the road clear to stand on
u32 Allotment_GetNorthPath(void)
{
    if (Allotment_IsLandClear(ALLOTMENT_LAND_ROCKFALL))
        return ALLOTMENT_PATH_OPEN;
    if (Allotment_IsLandClear(ALLOTMENT_LAND_BRUSH) && Allotment_CountFriends(PATH_HEARTS) == ALLOTMENT_RESIDENT_COUNT)
        return ALLOTMENT_PATH_READY;
    return ALLOTMENT_PATH_SHUT;
}

// ---------------------------------------------------------------- land and upgrades

void Allotment_ClearLand(u32 land)
{
    gSaveBlock3Ptr->allotment.land |= 1 << land;
}

// Whether its land is clear and it isn't already there
bool32 Allotment_CanBuild(u32 upgrade)
{
    return !Allotment_HasUpgrade(upgrade) && Allotment_IsLandClear(sUpgrades[upgrade].land)
        && (upgrade != ALLOTMENT_UPGRADE_TRACTOR || Allotment_HasUpgrade(ALLOTMENT_UPGRADE_BARN));
}

void Allotment_Build(u32 upgrade)
{
    u32 plot;

    if (upgrade == ALLOTMENT_UPGRADE_EXTENSION && !Allotment_HasUpgrade(upgrade))
        Cottage_PackAway(); // the player still has it all, and can lay the new room out from scratch
    gSaveBlock3Ptr->allotment.upgrades |= 1 << upgrade;
    if (upgrade == ALLOTMENT_UPGRADE_SPRINKLERS)
    {
        for (plot = 0; plot < ALLOTMENT_PLOT_COUNT; plot++)
            Allotment_Water(plot);
    }
}

// The first Pokémon in the party that could clear this piece. ALLOTMENT_HELPER_*, and its slot if there is one
u32 Allotment_FindHelperFor(u32 land, u32 *slot)
{
    u32 i, species, level, best = 0;

    *slot = PARTY_SIZE;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        if (species == SPECIES_NONE || species == SPECIES_EGG)
            continue;
        level = GetMonData(mon, MON_DATA_LEVEL);
        switch (land)
        {
        case ALLOTMENT_LAND_BRUSH:
            if (!MonKnowsMove(mon, MOVE_CUT))
                continue;
            break;
        case ALLOTMENT_LAND_YARD:
            if (species != SPECIES_SCYTHER && species != SPECIES_SCIZOR) // a Scizor hasn't forgotten how
                continue;
            break;
        case ALLOTMENT_LAND_ROCKS:
            if (species != SPECIES_SCIZOR)
                continue;
            break;
        case ALLOTMENT_LAND_TREES:
            if (species != SPECIES_SCIZOR)
                continue;
            if (level < SCIZOR_LEVEL)
            {
                if (level > best)
                    *slot = i, best = level;
                continue;
            }
            break;
        default:
            continue;
        }
        *slot = i;
        return ALLOTMENT_HELPER_READY;
    }
    return *slot == PARTY_SIZE ? ALLOTMENT_HELPER_NONE : ALLOTMENT_HELPER_TOO_LOW;
}

// ---------------------------------------------------------------- the market

// The day the market's next held, counting today
u32 Allotment_GetNextMarketDay(u32 day, u32 weekday)
{
    while (weekday != WEEKDAY_WED && weekday != WEEKDAY_SAT)
    {
        weekday = (weekday + 1) % WEEKDAY_COUNT;
        day++;
    }
    return day;
}

// The crops that fetch more and less than usual. They follow from the date, so there's nothing to save, and the notice
// board always agrees with the stalls
void Allotment_GetDemand(u32 day, u32 *wanted, u32 *glut)
{
    rng_value_t rng = LocalRandomSeed((GetTrainerId(gSaveBlock2Ptr->playerTrainerId) ^ 0x5EED) + day * 7919);
    u32 crops = ALLOTMENT_CROP_COUNT - 1;

    *wanted = LocalRandom(&rng) % crops;
    *glut = (*wanted + 1 + LocalRandom(&rng) % (crops - 1)) % crops + 1;
    (*wanted)++;
}

static u32 GetToday(void)
{
    RtcCalcLocalTime();
    return gLocalTime.days;
}

// What's been sold today, to the stalls or to the tycoon. His are kept at the end of the same list, past the last of the goods
static u8 *CountSold(u32 good, u32 buyer)
{
    return &gSaveBlock3Ptr->allotment.sold[buyer == ALLOTMENT_BUYER_TYCOON ? ALLOTMENT_GOOD_CAPACITY - ALLOTMENT_CROP_COUNT + good : good];
}

static u32 GetSoldToday(u32 good, u32 buyer)
{
    return gSaveBlock3Ptr->allotment.soldDay == GetToday() ? *CountSold(good, buyer) : 0;
}

// How many more of a good a buyer will take. Only the tycoon, the hotel's kitchen and the cargo hall ever say no
static u32 GetRoomFor(u32 good, u32 buyer)
{
    if (buyer == ALLOTMENT_BUYER_KITCHEN) // whatever it is, and only what somebody could eat
    {
        if (gSaveBlock3Ptr->allotment.casino != JURAN_CASINO_REOPENED || !(sGoods[good].buyers & ~BUYER(FLORIST)))
            return 0;
        return KITCHEN_BUYS - min(gSaveBlock3Ptr->allotment.kitchenSold, KITCHEN_BUYS);
    }
    if (buyer == ALLOTMENT_BUYER_CARGO) // and they'll fly anything but hay
        return good == ALLOTMENT_GOOD_FEED || good == ALLOTMENT_GOOD_STRAW ? 0 : RanchTown_GetCargoRoom();
    if (buyer != ALLOTMENT_BUYER_TYCOON)
        return UINT_MAX;
    if (good >= ALLOTMENT_CROP_COUNT || gSaveBlock3Ptr->allotment.contract != ALLOTMENT_CONTRACT_SIGNED)
        return 0;
    return TYCOON_BUYS - min(GetSoldToday(good, buyer), TYCOON_BUYS);
}

static bool32 IsBoughtBy(u32 good, u32 buyer)
{
    if (buyer == ALLOTMENT_BUYER_TYCOON || buyer == ALLOTMENT_BUYER_KITCHEN || buyer == ALLOTMENT_BUYER_CARGO)
        return GetRoomFor(good, buyer) != 0;
    return buyer == ALLOTMENT_BUYER_MERCHANT || (sGoods[good].buyers >> buyer) & 1;
}

// What the player has in the store that this buyer would take today
static u32 CountSellable(u32 good, u32 buyer)
{
    return IsBoughtBy(good, buyer) ? min(gSaveBlock3Ptr->allotment.goods[good], GetRoomFor(good, buyer)) : 0;
}

// ALLOTMENT_STALL_COUNT for a buyer the player can't go into business with
static u32 GetStallOf(u32 buyer)
{
    u32 stall;

    for (stall = 0; stall < ALLOTMENT_STALL_COUNT && sStalls[stall].buyer != buyer; stall++)
        ;
    return stall;
}

static bool32 IsPartnerOf(u32 buyer)
{
    u32 stall = GetStallOf(buyer);

    return stall != ALLOTMENT_STALL_COUNT && gSaveBlock3Ptr->allotment.stakes[stall] >= ALLOTMENT_STAKE_PARTNER;
}

// What a stall pays, how much it wants and what it takes each come from one function, this and the next one and
// Allotment_GetCut. Anything else that moves the market belongs in those three, and nowhere else

// For one of a good on a day, until they've had enough
u32 Allotment_GetStallPrice(u32 good, u32 buyer, u32 day)
{
    u32 stall, wanted, glut, price = sGoods[good].price * sBuyerPercents[buyer] / 100;

    if (buyer == ALLOTMENT_BUYER_PITCH) // the best of what the stalls that take it would pay, friends' and partners' prices and all
    {
        for (stall = 0, price = 0; stall < ALLOTMENT_BUYER_MERCHANT; stall++)
        {
            if ((sGoods[good].buyers >> stall) & 1)
                price = max(price, Allotment_GetStallPrice(good, stall, day));
        }
        return price;
    }
    if (buyer == ALLOTMENT_BUYER_CARGO) // a quarter more than that
        return Allotment_GetStallPrice(good, ALLOTMENT_BUYER_PITCH, day) * sBuyerPercents[buyer] / 100;
    if (buyer == ALLOTMENT_BUYER_MERCHANT || buyer == ALLOTMENT_BUYER_KITCHEN)
        return price;
    if (buyer == ALLOTMENT_BUYER_TYCOON) // whatever the rest of the market's doing
        return Allotment_IsPaidWell() ? price : sGoods[good].price * TYCOON_LOW_PERCENT / 100;
    if (IsPartnerOf(buyer))
        price = price * PARTNER_PERCENT / 100;
    if (IsTycoonTrading() && gSaveBlock3Ptr->allotment.contract == ALLOTMENT_CONTRACT_REFUSED)
        price = price * GRATITUDE_PERCENT / 100;
    Allotment_GetDemand(day, &wanted, &glut);
    if (good == wanted)
        price = price * WANTED_PERCENT / 100;
    else if (good == glut)
        price = price * GLUT_PERCENT / 100;
    return price;
}

// How many of each good it takes before that's enough
u32 Allotment_GetFullPriceCount(u32 buyer)
{
    if (buyer == ALLOTMENT_BUYER_MERCHANT || buyer == ALLOTMENT_BUYER_KITCHEN || buyer == ALLOTMENT_BUYER_PITCH || buyer == ALLOTMENT_BUYER_CARGO)
        return UINT_MAX;
    if (buyer == ALLOTMENT_BUYER_TYCOON)
        return TYCOON_BUYS;
    return Allotment_GetGripBand() >= ALLOTMENT_GRIP_FEWER ? TIGHT_PRICE_COUNT : RanchTown_GetFullPriceCount();
}

// What `buyer` pays for `count` more of a good today
u32 Allotment_GetSalePrice(u32 good, u32 buyer, u32 count)
{
    u32 i, total = 0;
    u32 full = Allotment_GetStallPrice(good, buyer, GetToday());
    u32 sold = GetSoldToday(good, buyer);

    for (i = 0; i < count; i++)
        total += (sold + i < Allotment_GetFullPriceCount(buyer)) ? full : full * ENOUGH_PERCENT / 100;
    return total;
}

// Returns what it came to
u32 Allotment_Sell(u32 good, u32 buyer, u32 count)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    u32 day = GetToday(), price;

    count = min(count, CountSellable(good, buyer));
    if (count == 0)
        return 0;
    price = Allotment_GetSalePrice(good, buyer, count);
    farm->goods[good] -= count;
    if (buyer == ALLOTMENT_BUYER_KITCHEN) // it isn't the market, so the stalls want as much as ever
    {
        farm->kitchenSold += count;
        farm->earned += price;
        RanchTown_AddSale(price, KITCHEN_WORTH);
    }
    else if (buyer == ALLOTMENT_BUYER_CARGO) // nor is this, and it does nothing for the town either
    {
        RanchTown_LoadCargo(count);
        farm->earned += price;
    }
    else if (buyer != ALLOTMENT_BUYER_MERCHANT)
    {
        if (farm->soldDay != day)
        {
            memset(farm->sold, 0, sizeof(farm->sold));
            farm->soldDay = day;
            farm->gripSoldOff = 0;
        }
        *CountSold(good, buyer) = min(*CountSold(good, buyer) + count, 255);
        farm->earned += price;
        LearnLesson(ALLOTMENT_LESSON_SELL);
        MoveGripBySale(buyer, count);
        if (buyer != ALLOTMENT_BUYER_TYCOON)
            RanchTown_AddSale(price, 100);
    }
    if (good == ALLOTMENT_GOOD_WOOL)
        Ranch_DidQuest(RANCH_QUEST_WOOL);
    AddMoney(&gSaveBlock1Ptr->money, price);
    return price;
}

// For the ranch's stall keepers, at the end of a market the player may have been to as well. Up to `most` of a good, leaving `keep` in the
// store, and only while the stall's still paying in full. Nobody buys what there's too much of. Returns how many. The money's the ranch's
u32 Allotment_HandSells(u32 good, u32 day, u32 most, u32 keep)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    u32 buyer = Allotment_GetBestStall(good, day), full = Allotment_GetFullPriceCount(buyer), wanted, glut, count;

    Allotment_GetDemand(day, &wanted, &glut);
    if (good == glut || buyer == ALLOTMENT_BUYER_MERCHANT || farm->goods[good] <= keep)
        return 0;
    if (farm->soldDay != day)
    {
        memset(farm->sold, 0, sizeof(farm->sold));
        farm->soldDay = day;
        farm->gripSoldOff = 0;
    }
    count = min(min(most, farm->goods[good] - keep), full - min(*CountSold(good, buyer), full));
    farm->goods[good] -= count;
    *CountSold(good, buyer) += count;
    return count;
}

// And for its drivers, to the cargo hall: whatever there's room for, at any time of the year
u32 Allotment_HandLoads(u32 good, u32 most, u32 keep)
{
    u8 *goods = &gSaveBlock3Ptr->allotment.goods[good];
    u32 count = *goods <= keep ? 0 : min(min(most, *goods - keep), GetRoomFor(good, ALLOTMENT_BUYER_CARGO));

    *goods -= count;
    RanchTown_LoadCargo(count);
    return count;
}

// What a stall pays for one when the market has nothing to do with it. 0 if it doesn't buy them. ALLOTMENT_BUYER_PITCH for the plain price
u32 Allotment_GetPlainPrice(u32 good, u32 buyer)
{
    if (buyer != ALLOTMENT_BUYER_PITCH && !((sGoods[good].buyers >> buyer) & 1))
        return 0;
    return sGoods[good].price * sBuyerPercents[buyer] / 100;
}

// ---------------------------------------------------------------- stakes

// What the player's paid for their share of a stall
u32 Allotment_GetStakePaid(u32 stall)
{
    u32 stake, paid = 0;

    for (stake = 1; stake <= gSaveBlock3Ptr->allotment.stakes[stall]; stake++)
        paid += sStakePrices[stake];
    return paid;
}

// A co-owner's share of what a stall took on a market day
u32 Allotment_GetCut(u32 stall, u32 day)
{
    rng_value_t rng = LocalRandomSeed((GetTrainerId(gSaveBlock2Ptr->playerTrainerId) ^ 0x57A11) + day * 7919 + stall);
    u32 percent = 100 - TAKINGS_VARY + LocalRandom(&rng) % (2 * TAKINGS_VARY + 1);
    u32 cut = sStalls[stall].takings * percent / 100 * CUT_PERCENT / 100;

    if (Allotment_GetGripBand() < ALLOTMENT_GRIP_SHUT)
        return cut;
    return sStalls[stall].buyer == ALLOTMENT_BUYER_KUEH ? 0 : cut * SQUEEZED_CUT / 100; // the cart never opened
}

// They're put by for the player at the end of every market, up to a point. `days` is how many have just gone by. The tycoon's
// grip is still what it was on the last of those days, as nothing else moves it
static void PutByCuts(u32 days)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    u32 stall, i, weekday, today = GetToday();

    for (i = min(days, MARKETS_HELD * WEEKDAY_COUNT / 2); i != 0; i--) // two markets a week
    {
        weekday = (GetDayOfWeek() + MARKETS_HELD * WEEKDAY_COUNT - i) % WEEKDAY_COUNT;
        if (weekday != WEEKDAY_WED && weekday != WEEKDAY_SAT)
            continue;
        for (stall = 0; stall < ALLOTMENT_STALL_COUNT; stall++)
        {
            if (farm->stakes[stall] >= ALLOTMENT_STAKE_CO_OWNER)
                farm->takings[stall] = min(farm->takings[stall] + Allotment_GetCut(stall, today - i), sStalls[stall].takings * CUT_PERCENT / 100 * MARKETS_HELD);
        }
    }
}

// Returns ALLOTMENT_BUY_DONE or ALLOTMENT_BUY_NO_MONEY. There's nothing more to buy after co-owner
u32 Allotment_BuyInto(u32 stall)
{
    u8 *stake = &gSaveBlock3Ptr->allotment.stakes[stall];

    if (*stake + 1 >= ALLOTMENT_STAKE_COUNT || !IsEnoughMoney(&gSaveBlock1Ptr->money, sStakePrices[*stake + 1]))
        return ALLOTMENT_BUY_NO_MONEY;
    RanchTown_Begin(); // before this counts
    RemoveMoney(&gSaveBlock1Ptr->money, sStakePrices[*stake + 1]);
    (*stake)++;
    RanchTown_AddSale(sStakePrices[*stake], 100);
    if (*stake == ALLOTMENT_STAKE_CO_OWNER)
        MoveGrip(-GRIP_PER_STAKE);
    return ALLOTMENT_BUY_DONE;
}

// ---------------------------------------------------------------- making things

bool32 Allotment_KnowsRecipe(u32 recipe)
{
    if (recipe == ALLOTMENT_RECIPE_RICE_FLOUR) // nobody needs telling, but there's no rice without a terrace
        return gSaveBlock3Ptr->allotment.terraces != 0;
    if (recipe == ALLOTMENT_RECIPE_FEED) // and nobody to feed before the ranch opens
        return Ranch_IsRoadOpen();
    return sRecipes[recipe].known || (gSaveBlock3Ptr->allotment.recipesKnown >> recipe) & 1;
}

// Returns whether it's new
bool32 Allotment_LearnRecipe(u32 recipe)
{
    if (recipe == ALLOTMENT_RECIPE_NONE || Allotment_KnowsRecipe(recipe))
        return FALSE;
    gSaveBlock3Ptr->allotment.recipesKnown |= 1 << recipe;
    return TRUE;
}

// The next thing this stall has to teach somebody with the player's stake in it. They know it from then on
u32 Allotment_LearnFrom(u32 stall)
{
    u32 i, stake = gSaveBlock3Ptr->allotment.stakes[stall];

    for (i = 0; i < ARRAY_COUNT(sStalls[stall].partnerRecipes) && stake >= ALLOTMENT_STAKE_PARTNER; i++)
    {
        if (Allotment_LearnRecipe(sStalls[stall].partnerRecipes[i]))
            return sStalls[stall].partnerRecipes[i];
    }
    if (stake >= ALLOTMENT_STAKE_CO_OWNER && Allotment_LearnRecipe(sStalls[stall].bestRecipe))
        return sStalls[stall].bestRecipe;
    return ALLOTMENT_RECIPE_NONE;
}

// Whether there's anywhere to make it. One kitchen will do for anything that's cooked
static bool32 HasMaker(u32 maker)
{
    u32 stall;

    if (maker == ALLOTMENT_MAKER_TABLE)
        return TRUE;
    if (maker == ALLOTMENT_MAKER_MILL)
        return Allotment_HasUpgrade(ALLOTMENT_UPGRADE_BARN);
    if (Allotment_HasUpgrade(ALLOTMENT_UPGRADE_KITCHEN))
        return TRUE;
    for (stall = 0; stall < ALLOTMENT_STALL_COUNT; stall++)
    {
        if (gSaveBlock3Ptr->allotment.stakes[stall] != ALLOTMENT_STAKE_NONE)
            return TRUE;
    }
    return FALSE;
}

const u8 *Allotment_GetRecipeTitle(u32 recipe)
{
    if (sRecipes[recipe].title != NULL)
        return sRecipes[recipe].title;
    return sRecipes[recipe].good != ALLOTMENT_GOOD_NONE ? sGoods[sRecipes[recipe].good].title : GetItemName(sRecipes[recipe].item);
}

// ALLOTMENT_MIX_*. `goods` may have the same thing more than once. The recipe's only set if there is one
u32 Allotment_MixGoods(const u8 *goods, u32 count, u32 *found)
{
    u32 i, recipe, good, total, result = ALLOTMENT_MIX_MISS;
    u8 counts[ALLOTMENT_GOOD_COUNT] = {0};

    for (i = 0; i < count; i++)
        counts[goods[i]]++;
    for (recipe = 1; recipe < ALLOTMENT_RECIPE_COUNT; recipe++)
    {
        u8 needs[ALLOTMENT_GOOD_COUNT] = {0};
        bool32 sameThings = TRUE, sameCounts = TRUE;

        for (i = 0, total = 0; i < RECIPE_NEEDS; i++)
        {
            needs[sRecipes[recipe].needs[i].good] += sRecipes[recipe].needs[i].count;
            total += sRecipes[recipe].needs[i].count;
        }
        if (total < 2 || total > ALLOTMENT_MIX_MAX || sRecipes[recipe].berries != 0 || recipe == ALLOTMENT_RECIPE_HAY) // Deng's to teach
            continue;
        for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
        {
            sameThings &= ((needs[good] != 0) == (counts[good] != 0));
            sameCounts &= (needs[good] == counts[good]);
        }
        if (sameCounts)
        {
            *found = recipe;
            return Allotment_LearnRecipe(recipe) ? ALLOTMENT_MIX_LEARNT : ALLOTMENT_MIX_KNOWN;
        }
        if (sameThings)
            result = ALLOTMENT_MIX_CLOSE;
    }
    return result;
}

// Of the kind the player's chosen, or the kind there's most of
static u32 CountBerries(void)
{
    u32 berry, most = 0;

    if (sBerry != ITEM_NONE)
        return CountTotalItemQuantityInBag(sBerry);
    for (berry = 1; berry <= NUM_BERRIES; berry++)
        most = max(most, CountTotalItemQuantityInBag(BerryTypeToItemId(berry)));
    return most;
}

u32 Allotment_CountCanMake(u32 recipe)
{
    u32 i, count = ALLOTMENT_JOB_MAX;

    if (sRecipes[recipe].berries != 0)
        count = min(count, CountBerries() / sRecipes[recipe].berries);
    for (i = 0; i < RECIPE_NEEDS; i++)
    {
        if (sRecipes[recipe].needs[i].count != 0)
            count = min(count, gSaveBlock3Ptr->allotment.goods[sRecipes[recipe].needs[i].good] / sRecipes[recipe].needs[i].count);
    }
    return count;
}

// How many come out of one lot
u32 Allotment_CountMade(u32 recipe)
{
    return max(sRecipes[recipe].makes, 1);
}

static struct AllotmentJob *GetFreeJob(void)
{
    u32 i;

    for (i = 0; i < ALLOTMENT_JOB_COUNT; i++)
    {
        if (gSaveBlock3Ptr->allotment.jobs[i].recipe == ALLOTMENT_RECIPE_NONE)
            return &gSaveBlock3Ptr->allotment.jobs[i];
    }
    return NULL;
}

u32 Allotment_GetJobMinutes(u32 recipe, u32 count)
{
    u32 minutes = sRecipes[recipe].minutes * count;

    if (sRecipes[recipe].maker == ALLOTMENT_MAKER_TABLE && Allotment_HasPerk(ALLOTMENT_PERK_TABLE))
        return minutes * TABLE_PERCENT / 100;
    return minutes;
}

bool32 Allotment_StartJob(u32 recipe, u32 count)
{
    u32 i;
    struct AllotmentJob *job = GetFreeJob();

    if (job == NULL || count == 0 || count > Allotment_CountCanMake(recipe) || !Allotment_KnowsRecipe(recipe)
     || !HasMaker(sRecipes[recipe].maker) || (sRecipes[recipe].berries != 0 && sBerry == ITEM_NONE))
        return FALSE;
    if (sRecipes[recipe].berries != 0)
        RemoveBagItem(sBerry, sRecipes[recipe].berries * count);
    for (i = 0; i < RECIPE_NEEDS; i++)
        gSaveBlock3Ptr->allotment.goods[sRecipes[recipe].needs[i].good] -= sRecipes[recipe].needs[i].count * count;
    *job = (struct AllotmentJob){.recipe = recipe, .count = count * Allotment_CountMade(recipe), .minutesLeft = Allotment_GetJobMinutes(recipe, count)};
    return TRUE;
}

// What the miller gives back for some wheat, after keeping a share
u32 Allotment_GetFlourFor(u32 wheat)
{
    return wheat * (6 - (Allotment_HasPerk(ALLOTMENT_PERK_MILLER_FLOUR) ? MILLER_SIXTHS_FRIEND : MILLER_SIXTHS)) / 6;
}

// There and then. Returns ALLOTMENT_SWAP_*
u32 Allotment_Grind(u32 wheat)
{
    u8 *goods = gSaveBlock3Ptr->allotment.goods;
    u32 flour = Allotment_GetFlourFor(wheat);

    if (wheat < MILLER_BATCH || goods[ALLOTMENT_GOOD_WHEAT] < wheat)
        return ALLOTMENT_SWAP_NOT_ENOUGH;
    if (goods[ALLOTMENT_GOOD_FLOUR] + flour > Allotment_GetStoreLimit())
        return ALLOTMENT_SWAP_NO_ROOM;
    goods[ALLOTMENT_GOOD_WHEAT] -= wheat;
    goods[ALLOTMENT_GOOD_FLOUR] += flour;
    return ALLOTMENT_SWAP_DONE;
}

// ---------------------------------------------------------------- friends

u32 Allotment_GetHearts(u32 resident)
{
    return gSaveBlock3Ptr->allotment.friendship[resident] / POINTS_PER_HEART;
}

void Allotment_AddFriendship(u32 resident, u32 points)
{
    u8 *friendship = &gSaveBlock3Ptr->allotment.friendship[resident];
    *friendship = min(*friendship + points, ALLOTMENT_FRIENDSHIP_MAX);
}

bool32 Allotment_HasPerk(u32 perk)
{
    return perk == ALLOTMENT_PERK_NONE || Allotment_GetHearts(sPerks[perk].resident) >= sPerks[perk].hearts;
}

// How many people have this many hearts or more
u32 Allotment_CountFriends(u32 hearts)
{
    u32 resident, count = 0;

    for (resident = 0; resident < ALLOTMENT_RESIDENT_COUNT; resident++)
        count += (Allotment_GetHearts(resident) >= hearts);
    return count;
}

// A perk this person hasn't mentioned yet. From then on it's been heard
u32 Allotment_TakePerkNews(u32 resident)
{
    u32 perk;
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    for (perk = ALLOTMENT_PERK_NONE + 1; perk < ALLOTMENT_PERK_COUNT; perk++)
    {
        if (sPerks[perk].resident == resident && Allotment_HasPerk(perk) && !((farm->perksHeard >> perk) & 1))
        {
            farm->perksHeard |= 1 << perk;
            return perk;
        }
    }
    return ALLOTMENT_PERK_NONE;
}

// Whether it came straight out of the ground. Rice has its own number, after the goods that were there before it
static bool32 IsGrown(u32 good)
{
    return good < ALLOTMENT_CROP_COUNT || good == ALLOTMENT_GOOD_RICE;
}

// What the animals give, before anything's made of it
static bool32 IsProduce(u32 good)
{
    return good == ALLOTMENT_GOOD_WOOL || good == ALLOTMENT_GOOD_MILK || good == ALLOTMENT_GOOD_EGGS;
}

static bool32 IsGiftable(u32 good)
{
    return sGoods[good].order != 0 && gSaveBlock3Ptr->allotment.goods[good] != 0;
}

bool32 Allotment_CanGive(u32 resident)
{
    u32 good;

    if ((gSaveBlock3Ptr->allotment.giftedToday >> resident) & 1)
        return FALSE;
    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        if (IsGiftable(good))
            return TRUE;
    }
    return FALSE;
}

// One of a good. Returns ALLOTMENT_GIFT_*
u32 Allotment_Give(u32 resident, u32 good)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    farm->goods[good]--;
    farm->giftedToday |= 1 << resident;
    if (good == sResidents[resident].favourite)
    {
        Allotment_AddFriendship(resident, HalveIfHurt(FAVOURITE_POINTS));
        return ALLOTMENT_GIFT_FAVOURITE;
    }
    if (!IsGrown(good) && !IsProduce(good))
    {
        Allotment_AddFriendship(resident, HalveIfHurt(MADE_GIFT_POINTS));
        return ALLOTMENT_GIFT_MADE;
    }
    Allotment_AddFriendship(resident, HalveIfHurt(CROP_GIFT_POINTS));
    return ALLOTMENT_GIFT_CROP;
}

// ---------------------------------------------------------------- orders

static struct AllotmentOrder *GetOrderFrom(u32 resident)
{
    u32 i;

    for (i = 0; i < ALLOTMENT_ORDER_COUNT; i++)
    {
        struct AllotmentOrder *order = &gSaveBlock3Ptr->allotment.orders[i];

        if (order->good != ALLOTMENT_GOOD_NONE && order->resident == resident)
            return order;
    }
    return NULL;
}

static bool32 IsOrdered(u32 good)
{
    u32 i;

    for (i = 0; i < ALLOTMENT_ORDER_COUNT; i++)
    {
        if (gSaveBlock3Ptr->allotment.orders[i].good == good)
            return TRUE;
    }
    return FALSE;
}

u32 Allotment_GetOrderPrice(const struct AllotmentOrder *order)
{
    return sGoods[order->good].price * order->count * ORDER_PERCENT / 100;
}

// Nobody asks for something the player couldn't make
bool32 Allotment_CanBeOrdered(u32 good)
{
    u32 recipe;

    if (sGoods[good].order == 0)
        return FALSE;
    if (good == ALLOTMENT_GOOD_RICE)
        return gSaveBlock3Ptr->allotment.terraces != 0;
    if (good < ALLOTMENT_CROP_COUNT)
        return TRUE;
    if ((good == ALLOTMENT_GOOD_RICE_DUMPLINGS || good == ALLOTMENT_GOOD_PUMPKIN_KUEH) && gSaveBlock3Ptr->allotment.terraces == 0)
        return FALSE; // a co-owner can know these before there's any rice
    if (good == ALLOTMENT_GOOD_WOOL || good == ALLOTMENT_GOOD_CUSHION)
    {
        if (!Ranch_HasWorker(RANCH_WORK_WOOL))
            return FALSE;
    }
    else if (good == ALLOTMENT_GOOD_MILK || good == ALLOTMENT_GOOD_CHEESE)
    {
        if (!Ranch_HasWorker(RANCH_WORK_MILK))
            return FALSE;
    }
    else if (good == ALLOTMENT_GOOD_EGGS || good == ALLOTMENT_GOOD_NASI_LEMAK)
    {
        if (!Ranch_HasWorker(RANCH_WORK_EGGS))
            return FALSE;
    }
    if (IsProduce(good))
        return TRUE;
    if (!((gSaveBlock3Ptr->allotment.lessonsDone >> ALLOTMENT_LESSON_MAKE) & 1))
        return FALSE;
    for (recipe = 1; recipe < ALLOTMENT_RECIPE_COUNT; recipe++)
    {
        if (sRecipes[recipe].good == good)
            return Allotment_KnowsRecipe(recipe) && HasMaker(sRecipes[recipe].maker);
    }
    return FALSE;
}

// The most anybody asks for at once
u32 Allotment_GetOrderSize(u32 good)
{
    return sGoods[good].order;
}

// If there's room on the board: from somebody who isn't waiting for anything, for a good nobody else has asked for
void Allotment_PostOrder(void)
{
    u32 i, good, resident, most;
    struct AllotmentOrder *order = NULL;

    for (i = 0; i < ALLOTMENT_ORDER_COUNT && order == NULL; i++)
    {
        if (gSaveBlock3Ptr->allotment.orders[i].good == ALLOTMENT_GOOD_NONE)
            order = &gSaveBlock3Ptr->allotment.orders[i];
    }
    if (order == NULL)
        return;
    // With three orders at most, there's always a good and a person left over
    do
    {
        good = 1 + Random() % (ALLOTMENT_GOOD_COUNT - 1);
    } while (!Allotment_CanBeOrdered(good) || IsOrdered(good));
    do
    {
        resident = Random() % ALLOTMENT_RESIDENT_COUNT;
    } while (GetOrderFrom(resident) != NULL);

    most = RanchTown_GetOrderSize(sGoods[good].order);
    *order = (struct AllotmentOrder)
    {
        .good = good,
        .count = most - Random() % ((most + 1) / 2), // at least half
        .resident = resident,
        .daysLeft = ORDER_DAYS_MIN + Random() % (ORDER_DAYS_MAX - ORDER_DAYS_MIN + 1),
    };
}

// Whether it could be filled. The money, the friendship and the stamps come with it
bool32 Allotment_FillOrder(u32 resident)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    struct AllotmentOrder *order = GetOrderFrom(resident);

    if (order == NULL || farm->goods[order->good] < order->count)
        return FALSE;
    farm->goods[order->good] -= order->count;
    AddMoney(&gSaveBlock1Ptr->money, Allotment_GetOrderPrice(order));
    Allotment_AddFriendship(resident, ORDER_POINTS);
    farm->stamps = min(farm->stamps + (Allotment_HasPerk(ALLOTMENT_PERK_STAMPS_DOUBLE) ? 2 : 1), 255);
    *order = (struct AllotmentOrder){0};
    MoveGrip(-GRIP_PER_ORDER);
    RanchTown_FilledOrder();
    return TRUE;
}

// From DoDailyEvents, with however many days have passed
void Allotment_NewDay(u32 days)
{
    u32 i;
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    farm->chattedToday = 0;
    farm->giftedToday = 0;
    farm->treatedToday = 0;
    farm->shoppersServed = 0;
    farm->shownToday = FALSE;
    Allotment_PlanFestival();
    PutByCuts(days);
    if (Allotment_GetNextMarketDay(0, (GetDayOfWeek() + WEEKDAY_COUNT - (days - 1) % WEEKDAY_COUNT) % WEEKDAY_COUNT) < days)
        farm->kitchenSold = 0; // there's been a market day, or it's one today
    JuranCasino_NewDay(days);
    Kitakami_NewDay();
    for (i = 0; i < ALLOTMENT_ORDER_COUNT; i++)
    {
        if (farm->orders[i].daysLeft < days)
            farm->orders[i] = (struct AllotmentOrder){0};
        else
            farm->orders[i].daysLeft -= days;
    }
    // Nobody orders from a farm that hasn't grown anything yet
    if ((farm->lessonsDone >> ALLOTMENT_LESSON_HARVEST) & 1)
    {
        for (i = 0; i < min(RanchTown_GetOrders(days), ALLOTMENT_ORDER_COUNT); i++)
            Allotment_PostOrder();
    }
}

// ---------------------------------------------------------------- the player's pitch
// Shoppers come to it one at a time, for the rest of the day's. What each of them's like follows from the date and how many have
// been, so packing up and opening again doesn't change them

static bool32 IsTycoonGone(void)
{
    return gSaveBlock3Ptr->allotment.state == ALLOTMENT_STATE_STARTED && gSaveBlock3Ptr->allotment.casino >= JURAN_CASINO_GONE;
}

bool32 Allotment_HasPitch(void)
{
    return IsTycoonGone();
}

// Still to come today
u32 Allotment_CountShoppers(void)
{
    u32 most = Allotment_GetFestival() == ALLOTMENT_FESTIVAL_TODAY ? FESTIVAL_SHOPPERS : RanchTown_GetShoppers();

    return most - min(gSaveBlock3Ptr->allotment.shoppersServed, most);
}

// For one, at an ALLOTMENT_PRICE_*
u32 Allotment_GetPitchPrice(u32 good, u32 price)
{
    return Allotment_GetStallPrice(good, ALLOTMENT_BUYER_PITCH, GetToday()) * sPitchPrices[price].percent / 100;
}

// Percent of shoppers who'd pay it
u32 Allotment_GetPitchChance(u32 good, u32 price)
{
    u32 wanted, glut;
    s32 chance = sPitchPrices[price].chance;

    Allotment_GetDemand(GetToday(), &wanted, &glut);
    if (good == wanted)
        chance += WANTED_CHANCE;
    else if (good == glut)
        chance -= WANTED_CHANCE;
    return min(chance, 100);
}

// The next one to come. `pitch` is what's on it. Returns ALLOTMENT_SHOPPER_*, and nobody's paid anything yet
u32 Allotment_NextShopper(const struct AllotmentPitch *pitch, struct AllotmentShopper *shopper)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    rng_value_t rng = LocalRandomSeed((GetTrainerId(gSaveBlock2Ptr->playerTrainerId) ^ 0xB07E5) + GetToday() * 7919 + farm->shoppersServed);
    u32 i, good, most, count = 0;
    u8 slots[ALLOTMENT_PITCH_GOODS];

    for (i = 0; i < ALLOTMENT_PITCH_GOODS; i++)
    {
        if (pitch->goods[i] != ALLOTMENT_GOOD_NONE && farm->goods[pitch->goods[i]] != 0)
            slots[count++] = i;
    }
    *shopper = (struct AllotmentShopper){0};
    if (count == 0 || Allotment_CountShoppers() == 0)
        return ALLOTMENT_SHOPPER_NONE;
    i = slots[LocalRandom(&rng) % count];
    good = pitch->goods[i];
    most = max(sGoods[good].order / 2, 1); // nobody at a stall wants a whole order
    shopper->good = good;
    shopper->count = min(1 + LocalRandom(&rng) % most, farm->goods[good]);
    shopper->price = Allotment_GetPitchPrice(good, pitch->prices[i]);
    if (LocalRandom(&rng) % 100 < Allotment_GetPitchChance(good, pitch->prices[i]))
        return ALLOTMENT_SHOPPER_BUYS;
    if (pitch->prices[i] == ALLOTMENT_PRICE_LOW || LocalRandom(&rng) % 100 >= HAGGLE_CHANCE)
        return ALLOTMENT_SHOPPER_LEAVES;
    shopper->price = Allotment_GetPitchPrice(good, pitch->prices[i] - 1);
    return ALLOTMENT_SHOPPER_HAGGLES;
}

// That one's been, whether or not they bought it. Returns what they paid
u32 Allotment_ServeShopper(const struct AllotmentShopper *shopper, bool32 sold)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    u32 count = sold ? min(shopper->count, farm->goods[shopper->good]) : 0;

    farm->shoppersServed = min(farm->shoppersServed + 1, FESTIVAL_SHOPPERS);
    farm->goods[shopper->good] -= count;
    farm->earned += count * shopper->price;
    AddMoney(&gSaveBlock1Ptr->money, count * shopper->price);
    RanchTown_AddSale(count * shopper->price, 100);
    return count * shopper->price;
}

// ---------------------------------------------------------------- the harvest festival
// On a market day, once the tycoon's gone and the player owns a share of every stall. The first waits for them, however many
// markets that takes, and after that there's one every FESTIVAL_DAYS

static bool32 HasEveryStake(void)
{
    u32 stall;

    for (stall = 0; stall < ALLOTMENT_STALL_COUNT; stall++)
    {
        if (gSaveBlock3Ptr->allotment.stakes[stall] < ALLOTMENT_STAKE_CO_OWNER)
            return FALSE;
    }
    return TRUE;
}

// Keeps festivalDay up to date. Called every day, and whenever somebody asks about it
void Allotment_PlanFestival(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    u32 today = GetToday();

    if (!IsTycoonGone() || !HasEveryStake())
        return;
    if (farm->festivalDay == 0) // not today, even on a market day: they've nothing ready
        farm->festivalDay = Allotment_GetNextMarketDay(today + 1, (GetDayOfWeek() + 1) % WEEKDAY_COUNT);
    else if (farm->festivalDay < today && !farm->festivalHeld)
        farm->festivalDay = Allotment_GetNextMarketDay(today, GetDayOfWeek());
    while (farm->festivalDay < today)
        farm->festivalDay += FESTIVAL_DAYS;
}

// ALLOTMENT_FESTIVAL_*
u32 Allotment_GetFestival(void)
{
    if (!IsTycoonGone())
        return ALLOTMENT_FESTIVAL_NONE;
    Allotment_PlanFestival();
    if (gSaveBlock3Ptr->allotment.festivalDay == 0)
        return ALLOTMENT_FESTIVAL_STAKES;
    return gSaveBlock3Ptr->allotment.festivalDay == GetToday() ? ALLOTMENT_FESTIVAL_TODAY : ALLOTMENT_FESTIVAL_PLANNED;
}

// ALLOTMENT_SHOW_*. They take turns
u32 Allotment_GetShowClass(void)
{
    return gSaveBlock3Ptr->allotment.festivalDay / FESTIVAL_DAYS % ALLOTMENT_SHOW_COUNT;
}

// Whether a good could be entered in it. Nobody gives a rosette for a sack of flour
bool32 Allotment_IsForShow(u32 good, u32 class)
{
    if (sGoods[good].order == 0 || good == ALLOTMENT_GOOD_BASKET || good == ALLOTMENT_GOOD_CUSHION || IsProduce(good))
        return FALSE;
    if (good == ALLOTMENT_GOOD_PICKLES || good == ALLOTMENT_GOOD_STRAWBERRY_JAM || good == ALLOTMENT_GOOD_BERRY_JAM)
        return class == ALLOTMENT_SHOW_JARS;
    return class == (IsGrown(good) || good == ALLOTMENT_GOOD_VEG_BOX ? ALLOTMENT_SHOW_GROWN : ALLOTMENT_SHOW_COOKED);
}

// Takes the entry, and pays the prize. Returns ALLOTMENT_ROSETTE_*
u32 Allotment_EnterShow(u32 good)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    rng_value_t rng = LocalRandomSeed((GetTrainerId(gSaveBlock2Ptr->playerTrainerId) ^ 0x60D1E) + GetToday() * 7919 + good);
    u32 i, score, rosette = 0, best = 0;

    for (i = 1; i < ALLOTMENT_GOOD_COUNT; i++)
    {
        // The ranch's cooking is worth so much that everything else would score less than it used to
        if (i != ALLOTMENT_GOOD_CHEESE && i != ALLOTMENT_GOOD_NASI_LEMAK && Allotment_IsForShow(i, Allotment_GetShowClass()))
            best = max(best, sGoods[i].price);
    }
    score = min(sGoods[good].price * SHOW_WORTH / best, SHOW_WORTH) + LocalRandom(&rng) % (SHOW_MOOD + 1);
    while (score < sRosettes[rosette].score)
        rosette++;
    farm->goods[good]--;
    farm->shownToday = TRUE;
    AddMoney(&gSaveBlock1Ptr->money, sRosettes[rosette].prize);
    return rosette;
}

// After `caught` Goldeen: whether the net stands another
bool32 Allotment_ScoopGoldeen(u32 caught)
{
    return Random() % 100 >= sTearChances[min(caught, ARRAY_COUNT(sTearChances) - 1)];
}

// ALLOTMENT_SCOOP_*
u32 Allotment_GetScoopPrize(u32 caught)
{
    if (caught >= SCOOP_BEST)
        return ALLOTMENT_SCOOP_BEST;
    if (caught >= SCOOP_GOOD)
        return ALLOTMENT_SCOOP_GOOD;
    return caught != 0 ? ALLOTMENT_SCOOP_SMALL : ALLOTMENT_SCOOP_NOTHING;
}

// ---------------------------------------------------------------- Grand Table, the tycoon's stall
// docs/orchid/pinestamp_tycoon.md. His grip on the market only moves with what the player does and the markets they come to, so
// nothing gets worse while they're away. What it does is in the three functions that say so above, and nowhere else

static bool32 IsTycoonTrading(void)
{
    return gSaveBlock3Ptr->allotment.act >= ALLOTMENT_ACT_UNDERCUT && gSaveBlock3Ptr->allotment.act < ALLOTMENT_ACT_OVER;
}

// Up or down, while he's here
static void MoveGrip(s32 by)
{
    u8 *grip = &gSaveBlock3Ptr->allotment.grip;

    if (IsTycoonTrading())
        *grip = min(max(*grip + by, 0), ALLOTMENT_GRIP_MAX);
}

static void MoveGripBySale(u32 buyer, u32 count)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    if (!IsTycoonTrading())
        return;
    if (buyer == ALLOTMENT_BUYER_TYCOON)
    {
        count += farm->soldToTycoon;
        farm->soldToTycoon = count % GOODS_PER_GRIP;
        MoveGrip(count / GOODS_PER_GRIP);
    }
    else
    {
        count += farm->soldToStalls;
        farm->soldToStalls = count % GOODS_PER_GRIP;
        count = min(count / GOODS_PER_GRIP, GRIP_SOLD_OFF_A_DAY - farm->gripSoldOff);
        farm->gripSoldOff += count;
        MoveGrip(-(s32)count);
    }
}

// ALLOTMENT_GRIP_*
u32 Allotment_GetGripBand(void)
{
    u32 band = ALLOTMENT_GRIP_COUNT - 1;

    if (!IsTycoonTrading())
        return ALLOTMENT_GRIP_NONE;
    while (gSaveBlock3Ptr->allotment.grip < sGrips[band])
        band--;
    return band;
}

// Whether his contract still pays what he said it would
bool32 Allotment_IsPaidWell(void)
{
    return gSaveBlock3Ptr->allotment.signedMarkets <= SIGNED_MARKETS;
}

// People are sore with somebody who's signed. Half a point is every other day's
static u32 HalveIfHurt(u32 points)
{
    if (!IsTycoonTrading() || gSaveBlock3Ptr->allotment.contract != ALLOTMENT_CONTRACT_SIGNED)
        return points;
    return (points * HURT_PERCENT + GetToday() % 2 * 50) / 100;
}

static u32 CountPartnerships(void)
{
    u32 stall, count = 0;

    for (stall = 0; stall < ALLOTMENT_STALL_COUNT; stall++)
        count += (gSaveBlock3Ptr->allotment.stakes[stall] >= ALLOTMENT_STAKE_PARTNER);
    return count;
}

// The player has come to the market. It counts once a day, and moves the story on
void Allotment_ComeToMarket(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    if (farm->state != ALLOTMENT_STATE_STARTED || farm->lastMarket == GetToday())
        return;
    farm->lastMarket = GetToday();
    switch (farm->act)
    {
    case ALLOTMENT_ACT_NONE:
        // A save from before there was a tycoon hasn't counted any, but nobody gets this far without a few
        if (farm->markets == 0 && farm->earned != 0 && CountPartnerships() >= OFFER_STALLS)
            farm->markets = OFFER_MARKETS - 1;
        farm->markets = min(farm->markets + 1, OFFER_MARKETS);
        if (farm->markets == OFFER_MARKETS && CountPartnerships() >= OFFER_STALLS)
            farm->act = ALLOTMENT_ACT_OFFER;
        return;
    case ALLOTMENT_ACT_OFFER:
        if (farm->contract == ALLOTMENT_CONTRACT_NONE) // he'll wait until he's had a word with the player
            return;
        farm->act = ALLOTMENT_ACT_UNDERCUT;
        farm->markets = 0;
        break;
    case ALLOTMENT_ACT_OVER:
        return;
    }
    MoveGrip(GRIP_PER_MARKET);
    farm->markets = min(farm->markets + 1, 7);
    if (farm->contract == ALLOTMENT_CONTRACT_SIGNED)
        farm->signedMarkets = min(farm->signedMarkets + 1, SIGNED_MARKETS + 1);
    if (farm->act == ALLOTMENT_ACT_UNDERCUT
     && (farm->contract == ALLOTMENT_CONTRACT_SIGNED ? !Allotment_IsPaidWell() : farm->markets > UNDERCUT_MARKETS))
        farm->act = ALLOTMENT_ACT_SQUEEZE;
}

// ALLOTMENT_CONTRACT_*. Everybody has something new to say about it
void Allotment_SetContract(u32 contract)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    if (contract == ALLOTMENT_CONTRACT_SIGNED)
        farm->signedMarkets = 0;
    if (contract != ALLOTMENT_CONTRACT_REFUSED)
        farm->opinionsHeard = 0;
    farm->contract = contract;
}

// Whether there's something this person wants before they'll stand up with the player. ALLOTMENT_FAVOUR_COUNT if there isn't
static u32 GetFavourFor(u32 resident)
{
    u32 i;
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    for (i = 0; i < ALLOTMENT_FAVOUR_COUNT; i++)
    {
        if (sFavours[i].resident == resident && !((farm->favours >> i) & 1) && IsTycoonTrading() && farm->contract == ALLOTMENT_CONTRACT_ENDED)
            break;
    }
    return i;
}

// Whether it could be done. It's an order like any other, but for the full price and no more
bool32 Allotment_DoFavour(u32 resident)
{
    u32 i = GetFavourFor(resident);
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    if (i == ALLOTMENT_FAVOUR_COUNT || farm->goods[sFavours[i].good] < sFavours[i].count)
        return FALSE;
    farm->goods[sFavours[i].good] -= sFavours[i].count;
    AddMoney(&gSaveBlock1Ptr->money, sGoods[sFavours[i].good].price * sFavours[i].count);
    Allotment_AddFriendship(resident, ORDER_POINTS);
    farm->favours |= 1 << i;
    MoveGrip(-GRIP_PER_ORDER);
    RanchTown_FilledOrder();
    return TRUE;
}

// ALLOTMENT_STEP_*
u32 Allotment_GetNextStep(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    if (farm->act == ALLOTMENT_ACT_CO_OP)
        return ALLOTMENT_STEP_CO_OP;
    if (farm->act != ALLOTMENT_ACT_SQUEEZE)
        return ALLOTMENT_STEP_NONE;
    if (farm->evidence == ALLOTMENT_EVIDENCE_NONE)
        return ALLOTMENT_STEP_FIND_OUT;
    if (farm->evidence == ALLOTMENT_EVIDENCE_TOLD)
        return ALLOTMENT_STEP_AIRPORT;
    if (farm->contract == ALLOTMENT_CONTRACT_SIGNED)
        return ALLOTMENT_STEP_CONTRACT;
    if (farm->contract == ALLOTMENT_CONTRACT_ENDED && farm->favours != (1 << ALLOTMENT_FAVOUR_COUNT) - 1)
        return ALLOTMENT_STEP_FAVOURS;
    return ALLOTMENT_STEP_READY;
}

// At the next market the player comes to, the stalls are one
void Allotment_AgreeCoOp(void)
{
    if (Allotment_GetNextStep() != ALLOTMENT_STEP_READY)
        return;
    gSaveBlock3Ptr->allotment.act = ALLOTMENT_ACT_CO_OP;
    gSaveBlock3Ptr->allotment.markets = 0;
}

bool32 Allotment_IsCoOpDay(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    return farm->act == ALLOTMENT_ACT_CO_OP && farm->markets != 0 && farm->lastMarket == GetToday();
}

// What the stalls have bought from the player today, all together
static u32 CountSoldToStalls(void)
{
    u32 good, count = 0;

    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
        count += GetSoldToday(good, ALLOTMENT_BUYER_GREENGROCER);
    return count;
}

// Returns TRUE once, when the Co-op passes him. From then on he'll fight, that day or at any market after it
bool32 Allotment_TryOutsell(void)
{
    if (!Allotment_IsCoOpDay() || gSaveBlock3Ptr->allotment.outsold || CountSoldToStalls() < CO_OP_GOODS)
        return FALSE;
    gSaveBlock3Ptr->allotment.outsold = TRUE;
    return TRUE;
}

// Everything he did to the market goes with him
void Allotment_BeatTycoon(void)
{
    gSaveBlock3Ptr->allotment.act = ALLOTMENT_ACT_OVER;
    gSaveBlock3Ptr->allotment.grip = 0;
}

// What this person has to say about him that the player hasn't heard, and now has. ALLOTMENT_OPINION_*
u32 Allotment_TakeOpinion(u32 resident)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    u32 opinion = ALLOTMENT_OPINION_NONE;

    if (farm->act == ALLOTMENT_ACT_OVER)
        opinion = ALLOTMENT_OPINION_AFTER;
    else if (IsTycoonTrading())
        opinion = (Allotment_GetGripBand() == ALLOTMENT_GRIP_DIRE) ? ALLOTMENT_OPINION_DIRE : ALLOTMENT_OPINION_FIRST;
    if (opinion > farm->opinion)
    {
        farm->opinion = opinion;
        farm->opinionsHeard = 0;
    }
    // Once things have been worse, they don't go back to grumbling
    if (opinion != farm->opinion || (farm->opinionsHeard >> resident) & 1)
        return ALLOTMENT_OPINION_NONE;
    farm->opinionsHeard |= 1 << resident;
    return opinion;
}

static u32 CountBadges(void)
{
    u32 i, count = 0;

    for (i = 0; i < NUM_BADGES; i++)
        count += FlagGet(FLAG_BADGE01_GET + i);
    return count;
}

// His team for today, in place of the one in src/data/trainers.party. Returns how many there are
u32 Allotment_GetTycoonTeam(const struct Trainer *trainer, struct TrainerMon *team)
{
    u32 i, j, band = Allotment_GetGripBand();
    u32 count = min(sTycoonTeams[band].count, trainer->partySize);

    for (i = 0; i < count; i++)
    {
        team[i] = trainer->party[trainer->partySize - count + i];
        team[i].lvl += sTycoonLevels[CountBadges()] - sTycoonTeams[band].levelsDown;
        for (j = 0; ; j++)
        {
            const struct Evolution *evolutions = GetSpeciesEvolutions(team[i].species);

            if (evolutions == NULL || evolutions[j].method == EVOLUTIONS_END)
                break;
            if (evolutions[j].method == EVO_LEVEL && evolutions[j].param != 0 && evolutions[j].param <= team[i].lvl && evolutions[j].params == NULL)
            {
                team[i].species = evolutions[j].targetSpecies;
                break;
            }
        }
    }
    return count;
}

// ---------------------------------------------------------------- swaps

static u32 GetSwapCount(const struct AllotmentSwap *swap)
{
    bool32 better = Allotment_HasPerk(swap->resident == ALLOTMENT_RESIDENT_MILLER ? ALLOTMENT_PERK_MILLER_SWAPS : ALLOTMENT_PERK_SEEDS_ALL);

    return better ? swap->getCount * GOOD_SWAP_PERCENT / 100 : swap->getCount;
}

// Returns ALLOTMENT_SWAP_*. The Berry is for a swap that takes any kind
u32 Allotment_DoSwap(u32 i, u32 berry)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    const struct AllotmentSwap *swap = &sSwaps[i];
    u32 count = GetSwapCount(swap), have, limit;
    u8 *get;

    if (swap->kind == SWAP_COMPOST)
        get = &farm->compost, limit = COMPOST_LIMIT;
    else if (swap->kind == SWAP_SEEDS)
        get = &farm->seeds[swap->get], limit = SEED_LIMIT;
    else
        get = &farm->goods[swap->get], limit = Allotment_GetStoreLimit();

    have = (swap->give == ALLOTMENT_GOOD_NONE) ? CheckBagHasItem(berry, swap->giveCount) : (farm->goods[swap->give] >= swap->giveCount);
    if (!have)
        return ALLOTMENT_SWAP_NOT_ENOUGH;
    if (*get + count > limit)
        return ALLOTMENT_SWAP_NO_ROOM;
    if (swap->give == ALLOTMENT_GOOD_NONE)
        RemoveBagItem(berry, swap->giveCount);
    else
        farm->goods[swap->give] -= swap->giveCount;
    *get += count;
    return ALLOTMENT_SWAP_DONE;
}

// ---------------------------------------------------------------- sleeping

static void SkipTime(u32 minutes)
{
    DoTimeBasedEvents();
    OrchardAvenue_PauseTakings(TRUE);
    FakeRtc_AdvanceTimeBy(minutes / (24 * 60), minutes / 60 % 24, minutes % 60, 0); // the hours have to fit in a byte
    DoTimeBasedEvents();
    OrchardAvenue_PauseTakings(FALSE);
}

static u32 GetMinutesUntilMorning(void)
{
    u32 minutes;

    RtcCalcLocalTime();
    minutes = (24 * 60 + WAKE_HOUR * 60 - (gLocalTime.hours * 60 + gLocalTime.minutes)) % (24 * 60);
    return minutes != 0 ? minutes : 24 * 60;
}

// ---------------------------------------------------------------- the map

static bool32 IsHere(void)
{
    return gMapHeader.mapLayoutId == LAYOUT_PINESTAMP_ALLOTMENTS;
}

static bool32 IsOnTerraces(void)
{
    return gMapHeader.mapLayoutId == LAYOUT_PINESTAMP_TERRACES;
}

static void GetPlotPosition(u32 plot, s32 *x, s32 *y)
{
    *x = sBeds[plot / ALLOTMENT_PLOTS_PER_BED].x + plot % 6 + MAP_OFFSET;
    *y = sBeds[plot / ALLOTMENT_PLOTS_PER_BED].y + plot % ALLOTMENT_PLOTS_PER_BED / 6 * 2 + MAP_OFFSET;
}

// ALLOTMENT_PLOT_COUNT if there isn't one
u32 Allotment_GetPlotAt(s32 x, s32 y)
{
    u32 plot;
    s32 plotX, plotY;

    for (plot = 0; plot < ARRAY_COUNT(sBeds) * ALLOTMENT_PLOTS_PER_BED; plot++)
    {
        GetPlotPosition(plot, &plotX, &plotY);
        if (x == plotX && y == plotY)
            return Allotment_IsLandClear(sBedLand[plot / ALLOTMENT_PLOTS_PER_BED]) ? plot : NO_PLOT;
    }
    return NO_PLOT;
}

static bool32 IsInRect(const struct AllotmentRect *rect, s32 x, s32 y)
{
    return x >= rect->x0 && x <= rect->x1 && y >= rect->y0 && y <= rect->y1;
}

// ALLOTMENT_LAND_*, or 0 if it isn't overgrown or not any more
u32 Allotment_GetLandAt(s32 x, s32 y)
{
    u32 i;

    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    for (i = 0; i < ARRAY_COUNT(sLand); i++)
    {
        if (IsInRect(&sLand[i], x, y))
            return Allotment_IsLandClear(i + 1) ? ALLOTMENT_LAND_NONE : i + 1;
    }
    return ALLOTMENT_LAND_NONE;
}

// ALLOTMENT_PLACE_*, of what's there at the moment
u32 Allotment_GetPlaceAt(s32 x, s32 y)
{
    u32 i;

    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    for (i = 0; i < ARRAY_COUNT(sPlaces); i++)
    {
        const struct AllotmentPlace *place = &sPlaces[i];

        if (IsInRect(&place->rect, x, y) && Allotment_IsLandClear(place->land)
         && (place->built == ANYTIME || Allotment_HasUpgrade(place->upgrade) == place->built))
            return i;
    }
    return ALLOTMENT_PLACE_NONE;
}

// Every terrace is four rows: rice, the row you wade along, rice and the wall. They rise and fall together as the hillside winds.
// Returns the terrace, counting from the bottom, or NO_TERRACE. row = which of the four
static u32 GetTerraceAt(s32 x, s32 y, u32 *row)
{
    *row = 0;
    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    if (x < 0 || x >= (s32)ARRAY_COUNT(sTerraceRise))
        return NO_TERRACE;
    y += sTerraceRise[x] - TERRACES_TOP;
    if (y < 0 || y >= ALLOTMENT_TERRACE_COUNT * 4)
        return NO_TERRACE;
    *row = y % 4;
    return ALLOTMENT_TERRACE_COUNT - 1 - y / 4;
}

// Counting from the bottom left. ALLOTMENT_PADDY_COUNT if it isn't one, or hasn't been rebuilt
u32 Allotment_GetPaddyAt(s32 x, s32 y)
{
    u32 row, terrace = GetTerraceAt(x, y, &row);

    x -= MAP_OFFSET;
    if (terrace >= gSaveBlock3Ptr->allotment.terraces || terrace == NO_TERRACE || row == 3 || (x >= TERRACES_STAIR && x <= TERRACES_STAIR + 1))
        return ALLOTMENT_PADDY_COUNT;
    return terrace * 2 + (x > TERRACES_STAIR);
}

static const u8 *GetTerracesScript(s32 x, s32 y)
{
    u32 row, terrace = GetTerraceAt(x, y, &row);

    if (!MapGridGetCollisionAt(x, y))
        return NULL;
    if (Allotment_GetPaddyAt(x, y) != ALLOTMENT_PADDY_COUNT)
        return PinestampTerraces_EventScript_Paddy;
    if (terrace != NO_TERRACE && terrace >= gSaveBlock3Ptr->allotment.terraces)
        return PinestampTerraces_EventScript_Ruins;
    if (y - MAP_OFFSET < TERRACES_TOP - 1)
        return PinestampTerraces_EventScript_Aquifer;
    return NULL;
}

// From GetInteractedMetatileScript, for the cell in front of the player
const u8 *Allotment_GetInteractedScript(s32 x, s32 y)
{
    u32 land, metatile;

    if (IsOnTerraces())
        return GetTerracesScript(x, y);
    if (!IsHere())
        return NULL;
    if (Allotment_GetPlotAt(x, y) != NO_PLOT)
        return PinestampAllotments_EventScript_Plot;
    metatile = MapGridGetMetatileIdAt(x, y);
    if (metatile >= METATILE_PinestampAllotments_Plot_Dry && metatile <= METATILE_PinestampAllotments_EggantBerries_Wet)
        return PinestampAllotments_EventScript_NeighboursPlot;
    land = Allotment_GetLandAt(x, y);
    if (!MapGridGetCollisionAt(x, y))
        return NULL;
    if (land != ALLOTMENT_LAND_NONE)
        return PinestampAllotments_EventScript_Overgrown;
    if (Allotment_GetPlaceAt(x, y) != ALLOTMENT_PLACE_NONE)
        return PinestampAllotments_EventScript_Place;
    return NULL;
}

// Whether the Wailmer Pail works from the Bag: it does on any plot that would offer it
bool32 Allotment_CanUsePail(void)
{
    s16 x, y;
    u32 plot;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    plot = Allotment_GetPlotAt(x, y);
    return IsHere() && plot != NO_PLOT && GetPlotState(plot) == ALLOTMENT_PLOT_DRY;
}

u32 Allotment_GetPlotMetatile(u32 plot)
{
    static const u16 sGrowing[] = {METATILE_PinestampAllotments_Seedling_Dry, METATILE_PinestampAllotments_Young_Dry};
    u32 metatile;

    if (!IsGrowing(GetPlot(plot)))
        metatile = sCrops[GetPlot(plot)->crop].ripe;
    else if (GetPlot(plot)->stage != 0 && sCrops[GetPlot(plot)->crop].young != 0)
        metatile = sCrops[GetPlot(plot)->crop].young;
    else
        metatile = sGrowing[GetPlot(plot)->stage];
    return metatile + Allotment_IsWatered(plot); // each wet block follows its dry one
}

// Of the trodden cell above a plot: tall crops reach into it
u32 Allotment_GetCellBehindPlot(u32 plot)
{
    const struct AllotmentCrop *crop = &sCrops[GetPlot(plot)->crop];
    u32 metatile = crop->cellBehind;

    if (IsGrowing(GetPlot(plot)))
        metatile = (GetPlot(plot)->stage != 0) ? crop->youngBehind : 0;
    return (metatile != 0) ? metatile : METATILE_PinestampAllotments_Trodden;
}

static void DrawPlots(void)
{
    u32 plot;
    s32 x, y;

    for (plot = 0; plot < ARRAY_COUNT(sBeds) * ALLOTMENT_PLOTS_PER_BED; plot++)
    {
        if (!Allotment_IsLandClear(sBedLand[plot / ALLOTMENT_PLOTS_PER_BED]))
            continue;
        GetPlotPosition(plot, &x, &y);
        MapGridSetMetatileIdAt(x, y, Allotment_GetPlotMetatile(plot) | MAPGRID_IMPASSABLE);
        MapGridSetMetatileIdAt(x, y - 1, Allotment_GetCellBehindPlot(plot));
    }
    sChanged = FALSE;
}

static void RedrawPlots(void)
{
    DrawPlots();
    DrawWholeMapView();
}

// Some of the farm, from its top left corner, and where it goes on the map that's showing: the neighbours' maps have a strip of it
struct FarmView { u8 width, height, right, down; };

static struct FarmView GetWholeFarm(void)
{
    const struct MapLayout *farm = GetMapLayout(LAYOUT_PINESTAMP_ALLOTMENTS);

    return (struct FarmView){farm->width, farm->height, 0, 0};
}

static void CopyRectTo(const struct FarmView *view, u32 layout, s32 x0, s32 y0, s32 x1, s32 y1)
{
    const struct MapLayout *from = GetMapLayout(layout);
    s32 x, y;

    for (y = y0; y <= y1 && y < view->height; y++)
    {
        for (x = x0; x <= x1 && x < view->width; x++)
            MapGridSetMetatileEntryAt(x + view->right + MAP_OFFSET, y + view->down + MAP_OFFSET, from->map[x + y * from->width]);
    }
}

#define ROAD_CENTRE  METATILE_General_SandPit_Center // its edges and corners are laid out around it, 8 to a row
#define TREE_TOP     0x1D4  // left, and right next to it. So are the rest
#define TREE_TIP     METATILE_General_Grass_TreeLeft // the grass cell behind one
#define TREE_FOOT    0x1DC  // the bottom of one...
#define TREE_FOOT_TIP 0x1E4 // ...with another in front of it

static bool32 IsRoad(u32 metatile)
{
    s32 column = (s32)(metatile % 8) - ROAD_CENTRE % 8, row = (s32)(metatile / 8) - ROAD_CENTRE / 8;

    return column >= -1 && column <= 1 && row >= -1 && row <= 1;
}

static bool32 IsTreeTop(u32 metatile)
{
    return metatile == TREE_TOP || metatile == TREE_TOP + 1;
}

static s32 GetRoadSide(bool32 before, bool32 after, s32 step)
{
    if (before == after)
        return 0;
    return before ? step : -step;
}

// Where cleared land meets overgrown land, roads need new edges and trees new tips. Every other cell is left as it was
// drawn. tidy() in dev_scripts/pinestamp_allotments/stages.py does the same, to check the stages
static void TidyEdges(const struct FarmView *view)
{
    s32 left = view->right, top = view->down, width = view->width, height = view->height;
    s32 x, y;

    #define AT(x, y) MapGridGetMetatileIdAt((x) + left + MAP_OFFSET, (y) + top + MAP_OFFSET)
    #define ROAD_AT(x, y) ((x) < 0 || (x) >= width || (y) < 0 || (y) >= height || IsRoad(AT(x, y)))
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            u32 old = AT(x, y), metatile = old, below = y + 1 < height ? AT(x, y + 1) : 0;

            if (IsRoad(old))
            {
                metatile = ROAD_CENTRE + GetRoadSide(ROAD_AT(x, y - 1), ROAD_AT(x, y + 1), 8)
                                       + GetRoadSide(ROAD_AT(x - 1, y), ROAD_AT(x + 1, y), 1);
            }
            else if (old == METATILE_General_Grass || old == TREE_TIP || old == TREE_TIP + 1)
            {
                metatile = IsTreeTop(below) ? TREE_TIP + below - TREE_TOP : METATILE_General_Grass;
            }
            else if ((old & ~1) == TREE_FOOT || (old & ~1) == TREE_FOOT_TIP)
            {
                metatile = (IsTreeTop(below) ? TREE_FOOT_TIP : TREE_FOOT) | (old & 1);
            }
            if (metatile != old) // with the cell's own collision and elevation
            {
                u16 *block = &gBackupMapLayout.map[x + left + MAP_OFFSET + gBackupMapLayout.width * (y + top + MAP_OFFSET)];
                *block = (*block & ~MAPGRID_METATILE_ID_MASK) | metatile;
            }
        }
    }
    #undef AT
    #undef ROAD_AT
}

// The land, cleared or not
static void DrawLand(const struct FarmView *view)
{
    u32 i;
    s32 x, y;
    const struct AllotmentRect *path = &sLand[ALLOTMENT_LAND_ROCKFALL - 1];
    const struct MapLayout *cleared = GetMapLayout(LAYOUT_PINESTAMP_ALLOTMENTS_CLEARED);

    CopyRectTo(view, LAYOUT_PINESTAMP_ALLOTMENTS, 0, 0, view->width - 1, view->height - 1);
    for (i = 0; i < ARRAY_COUNT(sLand); i++)
    {
        if (Allotment_IsLandClear(i + 1))
            CopyRectTo(view, LAYOUT_PINESTAMP_ALLOTMENTS_CLEARED, sLand[i].x0, sLand[i].y0, sLand[i].x1, sLand[i].y1);
    }
    // The north path stops a little short of the road, where there was never anything to clear
    if (Allotment_IsLandClear(ALLOTMENT_LAND_ROCKFALL))
    {
        for (y = path->y1 + 1; y < min(FARM_ROAD, view->height); y++)
        {
            for (x = path->x0; x <= path->x1 && x < view->width; x++)
                MapGridSetMetatileIdAt(x + view->right + MAP_OFFSET, y + view->down + MAP_OFFSET, ROAD_CENTRE);
        }
    }
    // The last of the rocks, in the farm's first column, are in the way of the ranch until Uncle Seng has sent for Deng
    if (Ranch_IsRoadOpen())
    {
        for (y = FARM_ROAD; y < FARM_ROAD + 2 && y < view->height; y++)
            MapGridSetMetatileEntryAt(view->right + MAP_OFFSET, y + view->down + MAP_OFFSET, cleared->map[1 + y * cleared->width]);
    }
}

// What's been built on it, with the beds bare
static void DrawUpgrades(const struct FarmView *view)
{
    u32 i, land;

    for (i = 0; i < ARRAY_COUNT(sUpgradeRects); i++)
    {
        const struct AllotmentRect *rect = &sUpgradeRects[i].rect;

        land = sUpgrades[sUpgradeRects[i].upgrade].land;
        if (Allotment_HasUpgrade(sUpgradeRects[i].upgrade) && Allotment_IsLandClear(land))
            CopyRectTo(view, LAYOUT_PINESTAMP_ALLOTMENTS_BUILT, rect->x0, rect->y0, rect->x1, rect->y1);
    }
    for (i = 0; i < ALLOTMENT_BED_COUNT; i++)
    {
        if (Allotment_HasUpgrade(ALLOTMENT_UPGRADE_SPRINKLERS) && Allotment_IsLandClear(sBedLand[i])) // with the fence round it
            CopyRectTo(view, LAYOUT_PINESTAMP_ALLOTMENTS_BUILT, sBeds[i].x - 2, sBeds[i].y - 3, sBeds[i].x + 7, sBeds[i].y + 4);
    }
}

// ON_LOAD, and followed by DrawWholeMapView once the map is up. Only what's been cleared and built is saved, so the
// farm is put together from its three layouts every time
void Allotment_DrawFarm(void)
{
    struct FarmView view = GetWholeFarm();

    DrawLand(&view);
    DrawUpgrades(&view);
    TidyEdges(&view);
    Ranch_DrawEastEdge();
    RanchTown_DrawEdge();
    DrawPlots();
}

// The farm's first columns, as the ranch sees them. `right` is where they go. Its tileset has no crops, so the beds look bare
void Allotment_DrawWestEdge(s32 right)
{
    struct FarmView view = GetWholeFarm();

    view.width = MAP_OFFSET + 1;
    view.right = right;
    DrawLand(&view);
    DrawUpgrades(&view);
    TidyEdges(&view);
}

// The same for the rice terraces: there's a layout for each one that's been rebuilt, with the rice still to be added. The farm's
// top rows can be seen from the bottom of the map, so they're put together here as well
void Allotment_DrawTerraces(void)
{
    const struct MapLayout *layout = GetMapLayout(LAYOUT_PINESTAMP_TERRACES + min(gSaveBlock3Ptr->allotment.terraces, ALLOTMENT_TERRACE_COUNT));
    struct FarmView view;
    s32 x, y;

    for (y = 0; y < layout->height; y++)
    {
        for (x = 0; x < layout->width; x++)
        {
            u32 block = layout->map[x + y * layout->width], metatile = block & MAPGRID_METATILE_ID_MASK;

            if (metatile >= METATILE_PinestampTerraces_Paddies && metatile < METATILE_PinestampTerraces_PaddiesEnd)
                block += Allotment_GetPaddyStage(Allotment_GetPaddyAt(x + MAP_OFFSET, y + MAP_OFFSET));
            MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, block);
        }
    }
    view = GetWholeFarm();
    view.height = MAP_OFFSET;
    view.down = layout->height;
    DrawLand(&view);
    TidyEdges(&view);
    sChanged = FALSE;
}

void Allotment_RedrawFarm(void)
{
    if (IsHere())
        Allotment_DrawFarm();
    else if (IsOnTerraces())
        Allotment_DrawTerraces();
    else
        return;
    DrawWholeMapView();
}

// From the field's own clock check. Not from Allotment_TimeUpdate, which also runs while a map is loading
void Allotment_RedrawIfChanged(void)
{
    if (sChanged && IsHere())
        RedrawPlots();
    else if (sChanged && IsOnTerraces())
        Allotment_RedrawFarm();
}

// ---------------------------------------------------------------- scripts: a plot

// VAR_RESULT = ALLOTMENT_STATE_*
void Allotment_GetState(void)
{
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.state;
}

static void PushMenuItem(const u8 *name, u32 id);
static void PushCount(const u8 *name, u32 count, u32 id);

static bool32 HasSeeds(void)
{
    u32 crop;

    for (crop = 1; crop < ALLOTMENT_CROP_COUNT; crop++)
    {
        if (gSaveBlock3Ptr->allotment.seeds[crop] != 0)
            return TRUE;
    }
    return FALSE;
}

static u32 GetPlotState(u32 plot)
{
    u32 crop = GetPlot(plot)->crop;

    if (gSaveBlock3Ptr->allotment.state != ALLOTMENT_STATE_STARTED)
        return ALLOTMENT_PLOT_NOT_YOURS;
    if (crop == ALLOTMENT_GOOD_NONE)
        return HasSeeds() ? ALLOTMENT_PLOT_BARE : ALLOTMENT_PLOT_NO_SEEDS;
    if (IsGrowing(GetPlot(plot)))
        return Allotment_IsWatered(plot) ? ALLOTMENT_PLOT_WET : ALLOTMENT_PLOT_DRY;
    if (gSaveBlock3Ptr->allotment.goods[crop] + Allotment_GetYield(plot) > Allotment_GetStoreLimit())
        return ALLOTMENT_PLOT_STORE_FULL;
    return ALLOTMENT_PLOT_RIPE;
}

// VAR_RESULT = ALLOTMENT_PLOT_* of the plot in front of the player, after catching up with the clock.
// STR_VAR_1 = the crop in a menu, STR_VAR_2 = in a sentence, STR_VAR_3 = the hours until it's ripe, VAR_0x8005 = those hours
void Allotment_CheckPlot(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    sPlot = Allotment_GetPlotAt(x, y);
    if (sPlot == NO_PLOT)
        sPlot = 0;
    DoTimeBasedEvents();
    Allotment_RedrawIfChanged();

    StringCopy(gStringVar1, sGoods[GetPlot(sPlot)->crop].title);
    StringCopy(gStringVar2, sGoods[GetPlot(sPlot)->crop].name);
    gSpecialVar_0x8005 = (Allotment_GetMinutesToRipe(sPlot) + 59) / 60;
    ConvertIntToDecimalStringN(gStringVar3, gSpecialVar_0x8005, STR_CONV_MODE_LEFT_ALIGN, 2);
    gSpecialVar_Result = GetPlotState(sPlot);
}

static u32 GetFirstInBed(void)
{
    return sPlot - sPlot % ALLOTMENT_PLOTS_PER_BED;
}

// VAR_RESULT = whether there's a tractor, and at least one more plot it could sow or harvest
void Allotment_CanUseTractor(void)
{
    u32 plot, state, count = 0;

    for (plot = GetFirstInBed(); plot < GetFirstInBed() + ALLOTMENT_PLOTS_PER_BED; plot++)
    {
        state = GetPlotState(plot);
        if (plot != sPlot && state == GetPlotState(sPlot))
            count++;
    }
    gSpecialVar_Result = Allotment_HasUpgrade(ALLOTMENT_UPGRADE_TRACTOR) && count != 0;
}

// VAR_0x8006 = the crop, VAR_0x8007 = TRUE for the whole bed. STR_VAR_2 = its name, STR_VAR_1 = how many plots,
// VAR_RESULT = that number
void Allotment_PlantPlot(void)
{
    u32 plot, count = 0, crop = gSpecialVar_0x8006;

    sSown = 0;
    for (plot = GetFirstInBed(); crop < ALLOTMENT_CROP_COUNT && plot < GetFirstInBed() + ALLOTMENT_PLOTS_PER_BED; plot++)
    {
        if ((plot == sPlot || gSpecialVar_0x8007) && Allotment_Plant(plot, crop))
        {
            sSown |= 1 << (plot % ALLOTMENT_PLOTS_PER_BED);
            count++;
        }
    }
    StringCopy(gStringVar2, sGoods[crop].name);
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 2);
    gSpecialVar_Result = count;
    RedrawPlots();
}

// On what's just been sown, as far as it goes
void Allotment_CompostPlot(void)
{
    u32 i;

    for (i = 0; i < ALLOTMENT_PLOTS_PER_BED; i++)
    {
        if ((sSown >> i) & 1)
            Allotment_AddCompost(GetFirstInBed() + i);
    }
}

// The whole row, with the tool shed's watering gear
void Allotment_WaterPlot(void)
{
    u32 plot, first = sPlot - sPlot % PLOTS_PER_ROW;

    if (Allotment_HasUpgrade(ALLOTMENT_UPGRADE_SHED))
    {
        for (plot = first; plot < first + PLOTS_PER_ROW; plot++)
            Allotment_Water(plot);
    }
    Allotment_Water(sPlot);
    RedrawPlots();
}

// VAR_0x8007 = TRUE for the whole bed. STR_VAR_1 = how many, STR_VAR_2 = of what, VAR_RESULT = TRUE if there's straw
// too, VAR_0x8005 = TRUE if something's been nibbling
void Allotment_HarvestPlot(void)
{
    u32 plot, count = 0, straw = gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_STRAW];

    gSpecialVar_0x8005 = FALSE;
    memset(&sExtras, 0, sizeof(sExtras));
    StringCopy(gStringVar2, sGoods[GetPlot(sPlot)->crop].name);
    for (plot = GetFirstInBed(); plot < GetFirstInBed() + ALLOTMENT_PLOTS_PER_BED; plot++)
    {
        u32 nibbled = GetPlot(plot)->nibbled, picked;

        if (plot != sPlot && !gSpecialVar_0x8007)
            continue;
        picked = Allotment_Harvest(plot);
        count += picked;
        if (picked != 0 && nibbled)
            gSpecialVar_0x8005 = TRUE;
    }
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 3);
    gSpecialVar_Result = (gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_STRAW] != straw);
    RedrawPlots();
}

// The next thing the mulch did for what's just been picked. VAR_RESULT = ALLOTMENT_EXTRA_*, STR_VAR_1 = how many,
// STR_VAR_2 = of what
void Allotment_GetExtra(void)
{
    u32 count = 0;

    gSpecialVar_Result = ALLOTMENT_EXTRA_NONE;
    if (sExtras.seeds != 0)
    {
        gSpecialVar_Result = ALLOTMENT_EXTRA_SAVED_SEEDS;
        count = sExtras.seeds;
        sExtras.seeds = 0;
    }
    else if (sExtras.surpriseCount != 0)
    {
        gSpecialVar_Result = sExtras.areSeeds ? ALLOTMENT_EXTRA_SEEDS : ALLOTMENT_EXTRA_CROP;
        StringCopy(gStringVar2, sExtras.areSeeds ? sCrops[sExtras.surprise].seed : sGoods[sExtras.surprise].name);
        count = sExtras.surpriseCount;
        sExtras.surpriseCount = 0;
    }
    else if (sExtras.growingAgain)
    {
        gSpecialVar_Result = ALLOTMENT_EXTRA_GROWS_AGAIN;
        sExtras.growingAgain = FALSE;
    }
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// ---------------------------------------------------------------- scripts: mulch

static u32 GetFirstInRow(u32 plot)
{
    return plot - plot % PLOTS_PER_ROW;
}

// How many plots of this one's row a bag would do something for
static u32 CountPlotsToMulch(u32 plot)
{
    u32 i, count = 0;

    for (i = GetFirstInRow(plot); i < GetFirstInRow(plot) + PLOTS_PER_ROW; i++)
    {
        if (GetPlot(i)->mulch == 0 && (GetPlot(i)->crop == ALLOTMENT_GOOD_NONE || IsGrowing(GetPlot(i))))
            count++;
    }
    return count;
}

// For the Bag
bool32 Allotment_CanUseMulch(void)
{
    s16 x, y;
    u32 plot;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    plot = Allotment_GetPlotAt(x, y);
    return IsHere() && plot != NO_PLOT && GetPlotState(plot) != ALLOTMENT_PLOT_NOT_YOURS && CountPlotsToMulch(plot) != 0;
}

// VAR_RESULT = whether the Bag has some mulch, and this row has room for it
void Allotment_CheckMulch(void)
{
    u32 i;

    gSpecialVar_Result = FALSE;
    for (i = 1; i < ARRAY_COUNT(sMulches) && CountPlotsToMulch(sPlot) != 0; i++)
    {
        if (CheckBagHasItem(ITEM_GROWTH_MULCH + i - 1, 1))
            gSpecialVar_Result = TRUE;
    }
}

// VAR_RESULT = whether there's some on this plot. STR_VAR_1 = its name
void Allotment_GetPlotMulch(void)
{
    gSpecialVar_Result = GetPlot(sPlot)->mulch != 0;
    if (gSpecialVar_Result)
        CopyItemName(ITEM_GROWTH_MULCH + GetPlot(sPlot)->mulch - 1, gStringVar1);
}

void Allotment_PushMulches(void)
{
    u32 i, count;

    for (i = 1; i < ARRAY_COUNT(sMulches); i++)
    {
        count = CountTotalItemQuantityInBag(ITEM_GROWTH_MULCH + i - 1);
        if (count != 0)
            PushCount(GetItemName(ITEM_GROWTH_MULCH + i - 1), min(count, 99), ITEM_GROWTH_MULCH + i - 1);
    }
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// VAR_0x8006 = the item. STR_VAR_1 = its name, STR_VAR_2 = what it does. VAR_RESULT = whether there's a whole row for it to
// do, STR_VAR_3 = how much of one
void Allotment_DescribeMulch(void)
{
    CopyItemName(gSpecialVar_0x8006, gStringVar1);
    StringCopy(gStringVar2, sMulches[ITEM_TO_MULCH(gSpecialVar_0x8006)].effect);
    ConvertIntToDecimalStringN(gStringVar3, CountPlotsToMulch(sPlot), STR_CONV_MODE_LEFT_ALIGN, 1);
    gSpecialVar_Result = CountPlotsToMulch(sPlot) == PLOTS_PER_ROW;
}

// VAR_0x8006 = the item. One bag does a whole row
void Allotment_MulchRow(void)
{
    u32 plot, count = 0;

    for (plot = GetFirstInRow(sPlot); plot < GetFirstInRow(sPlot) + PLOTS_PER_ROW; plot++)
        count += Allotment_SpreadMulch(plot, ITEM_TO_MULCH(gSpecialVar_0x8006));
    if (count != 0)
        RemoveBagItem(gSpecialVar_0x8006, 1);
    RedrawPlots();
}

// VAR_RESULT = which piece of overgrown land the player is facing
void Allotment_GetLand(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    gSpecialVar_Result = Allotment_GetLandAt(x, y);
}

// VAR_0x8004 = the piece of land. VAR_RESULT = ALLOTMENT_HELPER_*, VAR_0x8006 = its slot in the party, STR_VAR_1 = its
// name and STR_VAR_2 = its level
void Allotment_FindHelper(void)
{
    u32 slot;

    gSpecialVar_Result = Allotment_FindHelperFor(gSpecialVar_0x8004, &slot);
    gSpecialVar_0x8006 = slot;
    if (slot == PARTY_SIZE)
        return;
    GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
}

// Where the helper should appear: VAR_0x8008 and VAR_0x8009, a free cell beside the player. VAR_RESULT = FALSE if there isn't
// one or the helper's already walking behind them. VAR_0x8006 = its slot. Its picture goes in VAR_OBJ_GFX_ID_0, its species in
// VAR_0x8007
void Allotment_PrepareHelper(void)
{
    static const struct Coords8 sAround[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8006];
    struct ObjectEvent *follower = GetFollowerObject();
    u32 i, species = GetMonData(mon, MON_DATA_SPECIES);
    u32 graphicsId = GetGraphicsIdForMon(species, IsMonShiny(mon), GetMonGender(mon) == MON_FEMALE);
    s16 x, y;

    gSpecialVar_0x8007 = species;
    gSpecialVar_Result = FALSE;
    if (follower != NULL && !follower->invisible && follower->graphicsId == graphicsId)
        return;
    VarSet(VAR_OBJ_GFX_ID_0, graphicsId);
    for (i = 0; i < ARRAY_COUNT(sAround); i++)
    {
        PlayerGetDestCoords(&x, &y);
        x += sAround[i].x;
        y += sAround[i].y;
        if (MapGridGetCollisionAt(x, y) || GetObjectEventIdByXY(x, y) != OBJECT_EVENTS_COUNT)
            continue;
        gSpecialVar_0x8008 = x - MAP_OFFSET;
        gSpecialVar_0x8009 = y - MAP_OFFSET;
        gSpecialVar_Result = TRUE;
        return;
    }
}

// VAR_0x8004 = the piece of land
void Allotment_ClearLandHere(void)
{
    Allotment_ClearLand(gSpecialVar_0x8004);
    Allotment_RedrawFarm();
}

// VAR_RESULT = the next piece to clear: ALLOTMENT_LAND_ROCKFALL after all the rest, and then ALLOTMENT_LAND_COUNT
void Allotment_GetNextLand(void)
{
    u32 land;

    for (land = 1; land < ALLOTMENT_LAND_COUNT && Allotment_IsLandClear(land); land++)
        ;
    gSpecialVar_Result = land;
}

// VAR_RESULT = ALLOTMENT_PLACE_* of what the player's facing
void Allotment_GetPlace(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    gSpecialVar_Result = Allotment_GetPlaceAt(x, y);
}

// VAR_0x8004 = ALLOTMENT_UPGRADE_*. VAR_RESULT = whether the farm has it
void Allotment_CheckUpgrade(void)
{
    gSpecialVar_Result = Allotment_HasUpgrade(gSpecialVar_0x8004);
}

// ON_TRANSITION. The tractor is an object, since it's too big and too red for the tileset. The other two are Pokémon: the
// player's, when it's clearing land, and the beekeeper's Combee
void Allotment_PlaceObjects(void)
{
    if (Allotment_HasUpgrade(ALLOTMENT_UPGRADE_TRACTOR))
        FlagClear(FLAG_TEMP_11);
    else
        FlagSet(FLAG_TEMP_11);
    FlagSet(FLAG_TEMP_12); // nobody's helping yet
    if (Allotment_HasPerk(ALLOTMENT_PERK_HONEY))
        FlagClear(FLAG_TEMP_13);
    else
        FlagSet(FLAG_TEMP_13);
    // Everybody in town, to clear the north path
    if (sGathered)
        FlagClear(FLAG_TEMP_14);
    else
        FlagSet(FLAG_TEMP_14);
    VarSet(VAR_TEMP_2, sGathered);
    sGathered = FALSE;
}

// VAR_RESULT = whether Uncle Seng has just thought of nasi lemak: there are eggs to put in it, and the player knows how to make the sambal
void Allotment_CheckNasiLemak(void)
{
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.terraces != 0 && Ranch_HasWorker(RANCH_WORK_EGGS) && Allotment_KnowsRecipe(ALLOTMENT_RECIPE_SAMBAL)
                      && Allotment_LearnRecipe(ALLOTMENT_RECIPE_NASI_LEMAK);
}

// VAR_RESULT = ALLOTMENT_PATH_*
void Allotment_CheckNorthPath(void)
{
    gSpecialVar_Result = Allotment_GetNorthPath();
}

// The next time the farm loads
void Allotment_GatherEverybody(void)
{
    sGathered = TRUE;
}

// ---------------------------------------------------------------- scripts: the rice terraces

// ON_TRANSITION. Uncle Seng's there until they've all been rebuilt
void Allotment_PlaceTerraceObjects(void)
{
    if (gSaveBlock3Ptr->allotment.terraces >= ALLOTMENT_TERRACE_COUNT)
        FlagSet(FLAG_TEMP_11);
    else
        FlagClear(FLAG_TEMP_11);

    // The two farmers come once there's somewhere to plant
    if (gSaveBlock3Ptr->allotment.terraces == 0)
        FlagSet(FLAG_TEMP_12);
    else
        FlagClear(FLAG_TEMP_12);
}

// VAR_0x8004 = the strip the player's facing. VAR_RESULT = ALLOTMENT_PADDY_*. While it's growing, VAR_0x8005 and STR_VAR_1 = the
// hours until it's ripe
void Allotment_CheckPaddy(void)
{
    s16 x, y;

    // The field only looks at the clock every couple of minutes. Catch up first, so that what's said and drawn is right, and
    // so that a new strip doesn't lose the minutes from before it was planted
    DoTimeBasedEvents();
    Allotment_RedrawIfChanged();

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    gSpecialVar_0x8004 = Allotment_GetPaddyAt(x, y);
    gSpecialVar_Result = Allotment_GetPaddyStage(gSpecialVar_0x8004);
    gSpecialVar_0x8005 = (gSaveBlock3Ptr->allotment.paddies[gSpecialVar_0x8004].minutesLeft + 59) / 60;
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_0x8005, STR_CONV_MODE_LEFT_ALIGN, 2);
    if (gSpecialVar_Result == ALLOTMENT_PADDY_RIPE && gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_RICE] + RICE_YIELD > Allotment_GetStoreLimit())
        gSpecialVar_Result = ALLOTMENT_PADDY_STORE_FULL;
}

// VAR_0x8004 = the strip
void Allotment_PlantPaddyHere(void)
{
    Allotment_PlantPaddy(gSpecialVar_0x8004);
    Allotment_RedrawFarm();
}

// VAR_0x8004 = the strip. STR_VAR_1 = how much there was
void Allotment_CutPaddyHere(void)
{
    ConvertIntToDecimalStringN(gStringVar1, Allotment_CutPaddy(gSpecialVar_0x8004), STR_CONV_MODE_LEFT_ALIGN, 2);
    Allotment_RedrawFarm();
}

// VAR_RESULT = how many have been rebuilt, STR_VAR_1 = the same, STR_VAR_2 = how many haven't, STR_VAR_3 = the next one's price
void Allotment_GetTerraces(void)
{
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.terraces;
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 1);
    ConvertIntToDecimalStringN(gStringVar2, ALLOTMENT_TERRACE_COUNT - gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 1);
    ConvertIntToDecimalStringN(gStringVar3, Allotment_GetTerracePrice(), STR_CONV_MODE_LEFT_ALIGN, 5);
}

// VAR_RESULT = ALLOTMENT_BUY_*. Allotment_RedrawFarm puts it up, once the screen's dark
void Allotment_BuyTerrace(void)
{
    gSpecialVar_Result = Allotment_RebuildTerrace();
}

// VAR_RESULT = ALLOTMENT_UPGRADES_*. Nothing's pushed unless something's for sale
void Allotment_PushUpgrades(void)
{
    u32 upgrade, count = 0, built = 0;

    for (upgrade = 0; upgrade < ALLOTMENT_UPGRADE_COUNT; upgrade++)
    {
        built += Allotment_HasUpgrade(upgrade);
        if (!Allotment_CanBuild(upgrade))
            continue;
        StringCopy(gStringVar1, sUpgrades[upgrade].title);
        ConvertIntToDecimalStringN(gStringVar2, sUpgrades[upgrade].price, STR_CONV_MODE_LEFT_ALIGN, 5);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} ¥{STR_VAR_2}"));
        PushMenuItem(gStringVar4, upgrade);
        count++;
    }
    if (count != 0)
    {
        PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
        gSpecialVar_Result = ALLOTMENT_UPGRADES_FOR_SALE;
    }
    else
    {
        gSpecialVar_Result = built == ALLOTMENT_UPGRADE_COUNT ? ALLOTMENT_UPGRADES_ALL_DONE : ALLOTMENT_UPGRADES_NO_LAND;
    }
}

// VAR_0x8004 = ALLOTMENT_UPGRADE_*. VAR_RESULT = ALLOTMENT_BUY_DONE or ALLOTMENT_BUY_NO_MONEY. It's put up by
// Allotment_BuildUpgrade, once the screen's dark
void Allotment_PayForUpgrade(void)
{
    u32 price = sUpgrades[gSpecialVar_0x8004].price;

    if (!IsEnoughMoney(&gSaveBlock1Ptr->money, price))
    {
        gSpecialVar_Result = ALLOTMENT_BUY_NO_MONEY;
        return;
    }
    RemoveMoney(&gSaveBlock1Ptr->money, price);
    gSpecialVar_Result = ALLOTMENT_BUY_DONE;
}

void Allotment_BuildUpgrade(void)
{
    Allotment_Build(gSpecialVar_0x8004);
    Allotment_RedrawFarm();
}

// VAR_RESULT = how much is ready, STR_VAR_3 = the same
void Allotment_GetCompost(void)
{
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.compost;
    ConvertIntToDecimalStringN(gStringVar3, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// VAR_RESULT = how many kinds of good there are enough of to rot down
void Allotment_PushGoodsToCompost(void)
{
    u32 good, kinds = 0;

    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        if ((!IsGrown(good) && good != ALLOTMENT_GOOD_STRAW) || gSaveBlock3Ptr->allotment.goods[good] < GOODS_PER_COMPOST) // nothing that took any making
            continue;
        PushCount(sGoods[good].title, gSaveBlock3Ptr->allotment.goods[good], good);
        kinds++;
    }
    if (kinds != 0)
        PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
    gSpecialVar_Result = kinds;
}

// VAR_0x8005 = the good
void Allotment_PushCompostAmounts(void)
{
    u32 count, most = gSaveBlock3Ptr->allotment.goods[gSpecialVar_0x8005] / GOODS_PER_COMPOST * GOODS_PER_COMPOST;

    for (count = GOODS_PER_COMPOST; count < most && count <= 10; count += 4 * GOODS_PER_COMPOST)
        PushCount(sGoods[gSpecialVar_0x8005].title, count, count);
    PushCount(sGoods[gSpecialVar_0x8005].title, most, most);
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// VAR_0x8005 = the good, VAR_RESULT = how many. VAR_RESULT = how much compost it made, STR_VAR_1 = the same
void Allotment_TurnToCompost(void)
{
    gSpecialVar_Result = Allotment_MakeCompost(gSpecialVar_0x8005, gSpecialVar_Result);
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// ---------------------------------------------------------------- scripts: Uncle Seng

// VAR_RESULT = ALLOTMENT_LESSON_NOT_SET, _TO_DO, _DONE or ALLOTMENT_LESSONS_OVER, VAR_0x8004 = which one he's set
void Allotment_GetLesson(void)
{
    u32 lesson = gSaveBlock3Ptr->allotment.lesson;

    gSpecialVar_0x8004 = lesson;
    if (lesson == 0)
        gSpecialVar_Result = ALLOTMENT_LESSON_NOT_SET;
    else if (lesson >= ALLOTMENT_LESSON_COUNT)
        gSpecialVar_Result = ALLOTMENT_LESSONS_OVER;
    else
        gSpecialVar_Result = (gSaveBlock3Ptr->allotment.lessonsDone >> lesson) & 1 ? ALLOTMENT_LESSON_DONE : ALLOTMENT_LESSON_TO_DO;
}

// VAR_0x8004 = the new one
void Allotment_NextLesson(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    if (farm->lesson != 0 && farm->lesson < ALLOTMENT_LESSON_COUNT)
        Allotment_AddFriendship(ALLOTMENT_RESIDENT_SENG, LESSON_POINTS); // for the one that's just been finished
    if (farm->lesson < ALLOTMENT_LESSON_COUNT)
        farm->lesson++;
    gSpecialVar_0x8004 = gSaveBlock3Ptr->allotment.lesson;
}

// Cabbages, for pickling
void Allotment_GiveCabbageSeeds(void)
{
    AddSeeds(ALLOTMENT_GOOD_CABBAGES, SEED_PACK);
    AddSeeds(ALLOTMENT_GOOD_CARROTS, SEED_PACK);
}

// VAR_RESULT = whether he's been in the old shed and the player hasn't had what he found
void Allotment_HasMetalCoat(void)
{
    gSpecialVar_Result = Allotment_IsLandClear(ALLOTMENT_LAND_YARD) && !gSaveBlock3Ptr->allotment.gotMetalCoat;
}

void Allotment_TookMetalCoat(void)
{
    gSaveBlock3Ptr->allotment.gotMetalCoat = TRUE;
}

static void AddSeeds(u32 crop, u32 count)
{
    u8 *seeds = &gSaveBlock3Ptr->allotment.seeds[crop];
    *seeds = min(*seeds + count, SEED_LIMIT);
}

void Allotment_Offer(void)
{
    if (gSaveBlock3Ptr->allotment.state == ALLOTMENT_STATE_NEW)
        gSaveBlock3Ptr->allotment.state = ALLOTMENT_STATE_OFFERED;
}

void Allotment_Start(void)
{
    u32 crop;

    gSaveBlock3Ptr->allotment.state = ALLOTMENT_STATE_STARTED;
    for (crop = 1; crop < ALLOTMENT_CROP_COUNT; crop++)
        AddSeeds(crop, sStarterSeeds[crop]);
}

// VAR_RESULT = ALLOTMENT_REPORT_*, STR_VAR_1 = how many plots, VAR_0x8005 = that number
void Allotment_GetReport(void)
{
    u32 plot, ripe = 0, dry = 0, growing = 0, count = 0, rice = CountPaddies(ALLOTMENT_PADDY_RIPE);

    DoTimeBasedEvents();
    Allotment_RedrawIfChanged();
    for (plot = 0; plot < ALLOTMENT_PLOT_COUNT; plot++)
    {
        if (GetPlot(plot)->crop == ALLOTMENT_GOOD_NONE)
            continue;
        if (!IsGrowing(GetPlot(plot)))
            ripe++;
        else if (!Allotment_IsWatered(plot))
            dry++;
        else
            growing++;
    }
    if (ripe != 0)
        gSpecialVar_Result = ALLOTMENT_REPORT_RIPE, count = ripe;
    else if (dry != 0)
        gSpecialVar_Result = ALLOTMENT_REPORT_DRY, count = dry;
    else if (growing != 0)
        gSpecialVar_Result = ALLOTMENT_REPORT_GROWING, count = growing;
    else
        gSpecialVar_Result = HasSeeds() ? ALLOTMENT_REPORT_EMPTY : ALLOTMENT_REPORT_NO_SEEDS;
    if (rice != 0 && gSpecialVar_Result != ALLOTMENT_REPORT_RIPE && gSpecialVar_Result != ALLOTMENT_REPORT_NO_SEEDS)
        gSpecialVar_Result = ALLOTMENT_REPORT_RICE, count = rice;
    gSpecialVar_0x8005 = count;
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 2);
}

void Allotment_GiveSpareSeeds(void)
{
    AddSeeds(ALLOTMENT_GOOD_PAK_CHOI, SPARE_SEEDS);
}

// VAR_0x8004 = who's selling
static u32 GetPacketPrice(u32 crop)
{
    u32 price = sCrops[crop].seedPrice * SEED_PACK;

    if (gSpecialVar_0x8004 == ALLOTMENT_BUYER_MERCHANT && Allotment_HasPerk(ALLOTMENT_PERK_SEEDS_CHEAP))
        return price * CHEAP_PERCENT / 100;
    if (IsPartnerOf(gSpecialVar_0x8004))
        return price * PARTNER_SEED_PERCENT / 100;
    return price;
}

// VAR_RESULT = the crop picked from Allotment_PushSeedShop. VAR_RESULT = ALLOTMENT_BUY_*
void Allotment_BuySeeds(void)
{
    u32 crop = gSpecialVar_Result;
    u32 price = GetPacketPrice(crop);

    if (gSaveBlock3Ptr->allotment.seeds[crop] + SEED_PACK > SEED_LIMIT)
    {
        gSpecialVar_Result = ALLOTMENT_BUY_NO_ROOM;
    }
    else if (!IsEnoughMoney(&gSaveBlock1Ptr->money, price))
    {
        gSpecialVar_Result = ALLOTMENT_BUY_NO_MONEY;
    }
    else
    {
        RemoveMoney(&gSaveBlock1Ptr->money, price);
        AddSeeds(crop, SEED_PACK);
        gSpecialVar_Result = ALLOTMENT_BUY_DONE;
    }
}

// ---------------------------------------------------------------- scripts: menus

static void PushMenuItem(const u8 *name, u32 id)
{
    struct ListMenuItem item;
    u8 *buffer = Alloc(40); // freed by the menu

    StringCopy(buffer, name);
    item.name = buffer;
    item.id = id;
    MultichoiceDynamic_PushElement(item);
}

// "Carrots ×6"
static void PushCount(const u8 *name, u32 count, u32 id)
{
    StringCopy(gStringVar1, name);
    ConvertIntToDecimalStringN(gStringVar2, count, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} ×{STR_VAR_2}"));
    PushMenuItem(gStringVar4, id);
}

// What the player can sow
void Allotment_PushSeeds(void)
{
    u32 crop;

    for (crop = 1; crop < ALLOTMENT_CROP_COUNT; crop++)
    {
        if (gSaveBlock3Ptr->allotment.seeds[crop] != 0)
            PushCount(sGoods[crop].title, gSaveBlock3Ptr->allotment.seeds[crop], crop);
    }
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// The price of a pack. VAR_0x8004 = who's selling, ALLOTMENT_BUYER_MERCHANT or ALLOTMENT_BUYER_GREENGROCER
void Allotment_PushSeedShop(void)
{
    u32 crop;

    for (crop = 1; crop < ALLOTMENT_CROP_COUNT; crop++)
    {
        if (gSpecialVar_0x8004 == ALLOTMENT_BUYER_MERCHANT && !Allotment_HasPerk(sMerchantSells[crop]))
            continue;
        StringCopy(gStringVar1, sGoods[crop].title);
        ConvertIntToDecimalStringN(gStringVar2, GetPacketPrice(crop), STR_CONV_MODE_LEFT_ALIGN, 4);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} ¥{STR_VAR_2}"));
        PushMenuItem(gStringVar4, crop);
    }
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// "1 h 30 min"
void Allotment_FormatMinutes(u8 *dest, u32 minutes)
{
    if (minutes >= 60)
    {
        dest = ConvertIntToDecimalStringN(dest, minutes / 60, STR_CONV_MODE_LEFT_ALIGN, 2);
        dest = StringCopy(dest, COMPOUND_STRING(" h"));
        if (minutes % 60 != 0)
            dest = StringCopy(dest, COMPOUND_STRING(" "));
    }
    if (minutes % 60 != 0)
    {
        dest = ConvertIntToDecimalStringN(dest, minutes % 60, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringCopy(dest, COMPOUND_STRING(" min"));
    }
}

// ---------------------------------------------------------------- scripts: selling
// VAR_0x8004 = ALLOTMENT_BUYER_* throughout, VAR_0x8005 = the good, or ALLOTMENT_SELL_EVERYTHING

static u32 GetPriceOfEverything(u32 buyer, u32 *kinds)
{
    u32 good, total = 0;

    *kinds = 0;
    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        if (CountSellable(good, buyer) != 0)
        {
            total += Allotment_GetSalePrice(good, buyer, CountSellable(good, buyer));
            (*kinds)++;
        }
    }
    return total;
}

// VAR_RESULT = how many kinds of thing the player has that this buyer wants
void Allotment_CountGoodsToSell(void)
{
    u32 kinds;

    DoTimeBasedEvents();
    GetPriceOfEverything(gSpecialVar_0x8004, &kinds);
    gSpecialVar_Result = kinds;
}

void Allotment_PushGoodsToSell(void)
{
    u32 good, kinds, total = GetPriceOfEverything(gSpecialVar_0x8004, &kinds);

    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        if (CountSellable(good, gSpecialVar_0x8004) == 0)
            continue;
        StringCopy(gStringVar1, sGoods[good].title);
        ConvertIntToDecimalStringN(gStringVar2, CountSellable(good, gSpecialVar_0x8004), STR_CONV_MODE_LEFT_ALIGN, 2);
        ConvertIntToDecimalStringN(gStringVar3, Allotment_GetSalePrice(good, gSpecialVar_0x8004, 1), STR_CONV_MODE_LEFT_ALIGN, 4);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} ×{STR_VAR_2} ¥{STR_VAR_3}"));
        PushMenuItem(gStringVar4, good);
    }
    if (kinds > 1 && gSpecialVar_0x8004 != ALLOTMENT_BUYER_KITCHEN && gSpecialVar_0x8004 != ALLOTMENT_BUYER_CARGO) // they haven't room for everything
    {
        ConvertIntToDecimalStringN(gStringVar1, total, STR_CONV_MODE_LEFT_ALIGN, 6);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Everything ¥{STR_VAR_1}"));
        PushMenuItem(gStringVar4, ALLOTMENT_SELL_EVERYTHING);
    }
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// VAR_RESULT = ALLOTMENT_MOOD_*, STR_VAR_2 = the good
void Allotment_GetMood(void)
{
    u32 good = gSpecialVar_0x8005, wanted, glut, day = GetToday();

    StringCopy(gStringVar2, sGoods[good].name);
    Allotment_GetDemand(day, &wanted, &glut);
    if (gSpecialVar_0x8004 == ALLOTMENT_BUYER_MERCHANT || gSpecialVar_0x8004 == ALLOTMENT_BUYER_TYCOON || gSpecialVar_0x8004 == ALLOTMENT_BUYER_KITCHEN || gSpecialVar_0x8004 == ALLOTMENT_BUYER_CARGO)
        gSpecialVar_Result = ALLOTMENT_MOOD_NORMAL;
    else if (GetSoldToday(good, gSpecialVar_0x8004) >= Allotment_GetFullPriceCount(gSpecialVar_0x8004))
        gSpecialVar_Result = ALLOTMENT_MOOD_ENOUGH;
    else if (good == wanted)
        gSpecialVar_Result = ALLOTMENT_MOOD_WANTED;
    else if (good == glut)
        gSpecialVar_Result = ALLOTMENT_MOOD_GLUT;
    else
        gSpecialVar_Result = ALLOTMENT_MOOD_NORMAL;
}

// ---------------------------------------------------------------- scripts: going into business
// VAR_0x8004 = ALLOTMENT_STALL_* throughout

// VAR_RESULT = ALLOTMENT_STAKE_*, STR_VAR_1 = what the next one costs
void Allotment_GetStake(void)
{
    u32 stake = gSaveBlock3Ptr->allotment.stakes[gSpecialVar_0x8004];

    if (stake + 1 < ALLOTMENT_STAKE_COUNT)
        ConvertIntToDecimalStringN(gStringVar1, sStakePrices[stake + 1], STR_CONV_MODE_LEFT_ALIGN, 5);
    gSpecialVar_Result = stake;
}

// VAR_RESULT = ALLOTMENT_BUY_DONE or ALLOTMENT_BUY_NO_MONEY
void Allotment_BuyStake(void)
{
    gSpecialVar_Result = Allotment_BuyInto(gSpecialVar_0x8004);
}

// VAR_RESULT = whether there's anything new, STR_VAR_1 = what it makes. Until there isn't
void Allotment_LearnFromStall(void)
{
    u32 recipe = Allotment_LearnFrom(gSpecialVar_0x8004);

    gSpecialVar_Result = (recipe != ALLOTMENT_RECIPE_NONE);
    if (gSpecialVar_Result)
        StringCopy(gStringVar1, Allotment_GetRecipeTitle(recipe));
}

// VAR_RESULT = whether there's any to collect, STR_VAR_1 = how much it was
void Allotment_CollectCut(void)
{
    u16 *takings = &gSaveBlock3Ptr->allotment.takings[gSpecialVar_0x8004];

    DoTimeBasedEvents();
    gSpecialVar_Result = (*takings != 0);
    ConvertIntToDecimalStringN(gStringVar1, *takings, STR_CONV_MODE_LEFT_ALIGN, 5);
    AddMoney(&gSaveBlock1Ptr->money, *takings);
    *takings = 0;
}

static void PushAmount(const u8 *format, u32 count)
{
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, Allotment_GetSalePrice(gSpecialVar_0x8005, gSpecialVar_0x8004, count), STR_CONV_MODE_LEFT_ALIGN, 6);
    StringExpandPlaceholders(gStringVar4, format);
    PushMenuItem(gStringVar4, count);
}

void Allotment_PushAmounts(void)
{
    u32 have = CountSellable(gSpecialVar_0x8005, gSpecialVar_0x8004);

    PushAmount(COMPOUND_STRING("One ¥{STR_VAR_2}"), 1);
    if (have > 5)
        PushAmount(COMPOUND_STRING("Five ¥{STR_VAR_2}"), 5);
    if (have > 1)
        PushAmount(COMPOUND_STRING("All {STR_VAR_1} ¥{STR_VAR_2}"), have);
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// VAR_RESULT = how many. STR_VAR_2 = what they came to (updatemoneybox uses STR_VAR_1)
void Allotment_SellGoods(void)
{
    u32 good, total = 0;

    if (gSpecialVar_0x8005 == ALLOTMENT_SELL_EVERYTHING)
    {
        for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
            total += Allotment_Sell(good, gSpecialVar_0x8004, gSaveBlock3Ptr->allotment.goods[good]);
    }
    else
    {
        total = Allotment_Sell(gSpecialVar_0x8005, gSpecialVar_0x8004, gSpecialVar_Result);
    }
    ConvertIntToDecimalStringN(gStringVar2, total, STR_CONV_MODE_LEFT_ALIGN, 6);
}

static const u8 *const sWeekdays[WEEKDAY_COUNT] =
{
    [WEEKDAY_SUN] = COMPOUND_STRING("Sunday"),
    [WEEKDAY_MON] = COMPOUND_STRING("Monday"),
    [WEEKDAY_TUE] = COMPOUND_STRING("Tuesday"),
    [WEEKDAY_WED] = COMPOUND_STRING("Wednesday"),
    [WEEKDAY_THU] = COMPOUND_STRING("Thursday"),
    [WEEKDAY_FRI] = COMPOUND_STRING("Friday"),
    [WEEKDAY_SAT] = COMPOUND_STRING("Saturday"),
};

// The day of the next market, which may be today
u32 Allotment_FindNextMarket(u32 *wanted, u32 *glut, const u8 **weekdayName)
{
    u32 today = GetToday(), weekday = GetDayOfWeek(), closed = (gLocalTime.hours >= RanchTown_GetClosingTime());
    u32 day = Allotment_GetNextMarketDay(today + closed, (weekday + closed) % WEEKDAY_COUNT);

    Allotment_GetDemand(day, wanted, glut);
    *weekdayName = sWeekdays[(weekday + day - today) % WEEKDAY_COUNT];
    return day;
}

// For the notice board. VAR_RESULT = ALLOTMENT_MARKET_*, STR_VAR_1 = the crop in demand, STR_VAR_2 = the one there's
// too much of, STR_VAR_3 = the day
void Allotment_GetMarketNews(void)
{
    u32 wanted, glut;
    const u8 *weekday;

    gSpecialVar_Result = min(Allotment_FindNextMarket(&wanted, &glut, &weekday) - GetToday(), ALLOTMENT_MARKET_LATER);
    StringCopy(gStringVar1, sGoods[wanted].title);
    StringCopy(gStringVar2, sGoods[glut].title);
    StringCopy(gStringVar3, weekday);
}

// ---------------------------------------------------------------- scripts: the neighbours
// Allotment_Chat says who, and the rest are about the same person until it's called again

// VAR_0x8004 = ALLOTMENT_RESIDENT_*. VAR_RESULT = which of their lines to say, the same all day
void Allotment_Chat(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    DoTimeBasedEvents();
    sResident = gSpecialVar_0x8004;
    if (!((farm->chattedToday >> sResident) & 1))
    {
        farm->chattedToday |= 1 << sResident;
        Allotment_AddFriendship(sResident, HalveIfHurt(CHAT_POINTS));
    }
    gSpecialVar_Result = (GetToday() + sResident) % ALLOTMENT_CHAT_COUNT;
}

// VAR_RESULT = ALLOTMENT_PERK_*
void Allotment_GetPerkNews(void)
{
    gSpecialVar_Result = Allotment_TakePerkNews(sResident);
}

// VAR_0x8004 = ALLOTMENT_PERK_*, one that comes once a day. VAR_RESULT = whether there's one to be had
void Allotment_CheckTreat(void)
{
    DoTimeBasedEvents();
    gSpecialVar_Result = Allotment_HasPerk(gSpecialVar_0x8004)
                      && !((gSaveBlock3Ptr->allotment.treatedToday >> sPerks[gSpecialVar_0x8004].resident) & 1);
}

void Allotment_TookTreat(void)
{
    gSaveBlock3Ptr->allotment.treatedToday |= 1 << sPerks[gSpecialVar_0x8004].resident;
}

static const u8 *GetTalkItem(u32 talk, u32 stall)
{
    static const u8 *const sItems[ALLOTMENT_TALK_COUNT] =
    {
        [ALLOTMENT_TALK_GIFT]    = COMPOUND_STRING("Give a gift"),
        [ALLOTMENT_TALK_ORDER]   = COMPOUND_STRING("Your order"),
        [ALLOTMENT_TALK_BUY]     = COMPOUND_STRING("Buy something"),
        [ALLOTMENT_TALK_SELL]    = COMPOUND_STRING("Sell produce"),
        [ALLOTMENT_TALK_SWAP]    = COMPOUND_STRING("Swap"),
        [ALLOTMENT_TALK_STAMPS]  = COMPOUND_STRING("Stamp book"),
        [ALLOTMENT_TALK_IMPROVE] = COMPOUND_STRING("Improve the farm"),
        [ALLOTMENT_TALK_LAND]    = COMPOUND_STRING("Clear more land"),
        [ALLOTMENT_TALK_HELP]    = COMPOUND_STRING("How it works"),
        [ALLOTMENT_TALK_GRIND]   = COMPOUND_STRING("Grind some wheat"),
        [ALLOTMENT_TALK_KITCHEN] = COMPOUND_STRING("Use the kitchen"),
        [ALLOTMENT_TALK_STAKE]   = COMPOUND_STRING("Become a partner"),
        [ALLOTMENT_TALK_FURNITURE] = COMPOUND_STRING("Buy furniture"),
        [ALLOTMENT_TALK_FAVOUR]  = COMPOUND_STRING("Make it up to them"),
    };

    if (talk == ALLOTMENT_TALK_STAKE && gSaveBlock3Ptr->allotment.stakes[stall] == ALLOTMENT_STAKE_PARTNER)
        return COMPOUND_STRING("Become a co-owner");
    return sItems[talk];
}

// Leaves out what this stall has nothing more to offer, or not yet
static u32 FilterStallMenu(u32 menu, u32 stall)
{
    u32 stake = gSaveBlock3Ptr->allotment.stakes[stall];

    if (stake < ALLOTMENT_STAKE_PARTNER)
        menu &= ~TALK(KITCHEN);
    if (stake + 1 >= ALLOTMENT_STAKE_COUNT)
        menu &= ~TALK(STAKE);
    return menu;
}

// For a stall whose owner isn't one of the neighbours. VAR_0x8004 = ALLOTMENT_STALL_*. VAR_RESULT will be ALLOTMENT_TALK_*
void Allotment_PushStallMenu(void)
{
    u32 i, menu = TALK(SELL) | TALK(KITCHEN) | TALK(STAKE);

    if (gSpecialVar_0x8004 == ALLOTMENT_STALL_GREENGROCER)
        menu |= TALK(BUY);
    menu = FilterStallMenu(menu, gSpecialVar_0x8004);
    for (i = 0; i < ALLOTMENT_TALK_COUNT; i++)
    {
        if ((menu >> i) & 1)
            PushMenuItem(i == ALLOTMENT_TALK_BUY ? COMPOUND_STRING("Buy seeds") : GetTalkItem(i, gSpecialVar_0x8004), i);
    }
    PushMenuItem(COMPOUND_STRING("Nothing"), MULTI_B_PRESSED);
}

void Allotment_PushNeighbourMenu(void)
{
    u32 i, menu = sResidents[sResident].menu;
    u32 stall = (sResident == ALLOTMENT_RESIDENT_BEEKEEPER) ? ALLOTMENT_STALL_HONEY : ALLOTMENT_STALL_BAKERY;

    if ((sResident == ALLOTMENT_RESIDENT_BAKER || sResident == ALLOTMENT_RESIDENT_BEEKEEPER) && !FlagGet(FLAG_TEMP_PINESTAMP_MARKET_OPEN))
        menu &= ~TALK(SELL);
    if (sResident == ALLOTMENT_RESIDENT_BEEKEEPER && !FlagGet(FLAG_TEMP_PINESTAMP_MARKET_OPEN)) // the bakery's open every day
        menu &= ~TALK(BUY);
    menu = FilterStallMenu(menu, stall);
    if (!Allotment_HasPerk(ALLOTMENT_PERK_STAMPS))
        menu &= ~TALK(STAMPS);
    if (Allotment_CanGive(sResident))
        menu |= TALK(GIFT);
    if (GetOrderFrom(sResident) != NULL)
        menu |= TALK(ORDER);
    if (GetFavourFor(sResident) != ALLOTMENT_FAVOUR_COUNT)
        menu |= TALK(FAVOUR);
    for (i = 0; i < ALLOTMENT_TALK_COUNT; i++)
    {
        if (!((menu >> i) & 1))
            continue;
        if (i == ALLOTMENT_TALK_BUY && sResident == ALLOTMENT_RESIDENT_MERCHANT)
            PushMenuItem(COMPOUND_STRING("Buy seeds"), i);
        else
            PushMenuItem(GetTalkItem(i, stall), i);
    }
    PushMenuItem(COMPOUND_STRING("Nothing"), MULTI_B_PRESSED);
}

void Allotment_PushGifts(void)
{
    u32 good;

    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        if (IsGiftable(good))
            PushCount(sGoods[good].title, gSaveBlock3Ptr->allotment.goods[good], good);
    }
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// VAR_RESULT = the good. VAR_RESULT = ALLOTMENT_GIFT_*, VAR_0x8004 = who it was for, STR_VAR_2 = the good
void Allotment_GiveGift(void)
{
    u32 good = gSpecialVar_Result;

    gSpecialVar_0x8004 = sResident;
    StringCopy(gStringVar2, sGoods[good].name);
    gSpecialVar_Result = Allotment_Give(sResident, good);
}

// "6 carrots"
static void FormatOrder(u8 *dest, const struct AllotmentOrder *order)
{
    dest = ConvertIntToDecimalStringN(dest, order->count, STR_CONV_MODE_LEFT_ALIGN, 2);
    *dest++ = CHAR_SPACE;
    StringCopy(dest, sGoods[order->good].name);
}

static const u8 *GetDeadline(const struct AllotmentOrder *order)
{
    if (order->daysLeft == 0)
        return COMPOUND_STRING("tonight");
    if (order->daysLeft == 1)
        return COMPOUND_STRING("tomorrow");
    RtcCalcLocalTime();
    return sWeekdays[(GetDayOfWeek() + order->daysLeft) % WEEKDAY_COUNT];
}

// What this person asked for. VAR_RESULT = whether the store has it, STR_VAR_1 = "6 carrots", STR_VAR_2 = by when,
// STR_VAR_3 = how many of them there are
void Allotment_CheckOrder(void)
{
    const struct AllotmentOrder *order = GetOrderFrom(sResident);

    FormatOrder(gStringVar1, order);
    StringCopy(gStringVar2, GetDeadline(order));
    ConvertIntToDecimalStringN(gStringVar3, gSaveBlock3Ptr->allotment.goods[order->good], STR_CONV_MODE_LEFT_ALIGN, 2);
    gSpecialVar_Result = (gSaveBlock3Ptr->allotment.goods[order->good] >= order->count);
}

// STR_VAR_1 = the money, VAR_RESULT = how many stamps, once the collector has explained them
void Allotment_BringOrder(void)
{
    u32 stamps = gSaveBlock3Ptr->allotment.stamps;

    ConvertIntToDecimalStringN(gStringVar1, Allotment_GetOrderPrice(GetOrderFrom(sResident)), STR_CONV_MODE_LEFT_ALIGN, 5);
    Allotment_FillOrder(sResident);
    gSpecialVar_Result = Allotment_HasPerk(ALLOTMENT_PERK_STAMPS) ? gSaveBlock3Ptr->allotment.stamps - stamps : 0;
}

// What this person would like, from somebody who signed with the tycoon. VAR_RESULT = whether the store has it, STR_VAR_1 = "24
// wheat", STR_VAR_2 = what they'd pay, STR_VAR_3 = how many of them there are
void Allotment_CheckFavour(void)
{
    u32 good, i = GetFavourFor(sResident);

    if (i == ALLOTMENT_FAVOUR_COUNT)
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    good = sFavours[i].good;
    FormatOrder(gStringVar1, &(struct AllotmentOrder){.good = good, .count = sFavours[i].count});
    ConvertIntToDecimalStringN(gStringVar2, sGoods[good].price * sFavours[i].count, STR_CONV_MODE_LEFT_ALIGN, 5);
    ConvertIntToDecimalStringN(gStringVar3, gSaveBlock3Ptr->allotment.goods[good], STR_CONV_MODE_LEFT_ALIGN, 2);
    gSpecialVar_Result = (gSaveBlock3Ptr->allotment.goods[good] >= sFavours[i].count);
}

// VAR_0x8004 = who it was for
void Allotment_BringFavour(void)
{
    gSpecialVar_0x8004 = sResident;
    gSpecialVar_Result = Allotment_DoFavour(sResident);
}

// The notice board. VAR_0x8005 = which one. VAR_RESULT = whether it's there, STR_VAR_1 = "6 carrots", STR_VAR_2 = who
// for, STR_VAR_3 = by when. The price comes after them, in VAR_0x8006
void Allotment_GetOrder(void)
{
    const struct AllotmentOrder *order = &gSaveBlock3Ptr->allotment.orders[gSpecialVar_0x8005];

    gSpecialVar_Result = (order->good != ALLOTMENT_GOOD_NONE);
    if (!gSpecialVar_Result)
        return;
    FormatOrder(gStringVar1, order);
    StringCopy(gStringVar2, sResidents[order->resident].name);
    StringCopy(gStringVar3, GetDeadline(order));
    gSpecialVar_0x8006 = Allotment_GetOrderPrice(order);
}

// STR_VAR_1 = how many stamps there are in the book, STR_VAR_2 = how many the next prize takes, VAR_RESULT = that prize
// if there are enough
void Allotment_CheckStamps(void)
{
    u32 needed = STAMPS_PER_PRIZE * (gSaveBlock3Ptr->allotment.stampPrizes + 1);

    ConvertIntToDecimalStringN(gStringVar1, gSaveBlock3Ptr->allotment.stamps, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, needed, STR_CONV_MODE_LEFT_ALIGN, 3);
    gSpecialVar_Result = (gSaveBlock3Ptr->allotment.stamps >= needed) ? sStampPrizes[gSaveBlock3Ptr->allotment.stampPrizes] : ITEM_NONE;
}

// VAR_RESULT = TRUE if that was the last one in the book
void Allotment_TookStampPrize(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    farm->stampPrizes++;
    gSpecialVar_Result = (farm->stampPrizes == ARRAY_COUNT(sStampPrizes));
    if (gSpecialVar_Result)
    {
        farm->stamps -= STAMPS_PER_PRIZE * ARRAY_COUNT(sStampPrizes);
        farm->stampPrizes = 0;
    }
}

// "10 wheat: 4 pumpkin seeds"
void Allotment_PushSwaps(void)
{
    u32 i;
    u8 *p;

    for (i = 0; i < ARRAY_COUNT(sSwaps); i++)
    {
        const struct AllotmentSwap *swap = &sSwaps[i];

        if (swap->resident != sResident)
            continue;
        p = ConvertIntToDecimalStringN(gStringVar4, swap->giveCount, STR_CONV_MODE_LEFT_ALIGN, 2);
        *p++ = CHAR_SPACE;
        p = StringCopy(p, swap->give == ALLOTMENT_GOOD_NONE ? COMPOUND_STRING("Berries") : sGoods[swap->give].name);
        p = StringCopy(p, COMPOUND_STRING(": "));
        p = ConvertIntToDecimalStringN(p, GetSwapCount(swap), STR_CONV_MODE_LEFT_ALIGN, 2);
        *p++ = CHAR_SPACE;
        if (swap->kind == SWAP_COMPOST)
        {
            StringCopy(p, COMPOUND_STRING("compost"));
        }
        else if (swap->kind == SWAP_SEEDS)
        {
            p = StringCopy(p, sCrops[swap->get].seed);
            StringCopy(p, COMPOUND_STRING(" seeds"));
        }
        else
        {
            StringCopy(p, sGoods[swap->get].name);
        }
        PushMenuItem(gStringVar4, i);
    }
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// VAR_0x8005 = the swap. VAR_RESULT = whether the player has to choose some Berries for it
void Allotment_SwapNeedsBerries(void)
{
    gSpecialVar_Result = (sSwaps[gSpecialVar_0x8005].give == ALLOTMENT_GOOD_NONE);
}

// VAR_0x8005 = the swap, VAR_ITEM_ID = the Berry. VAR_RESULT = ALLOTMENT_SWAP_*
void Allotment_Swap(void)
{
    gSpecialVar_Result = Allotment_DoSwap(gSpecialVar_0x8005, gSpecialVar_ItemId);
}

static void PushGrindAmount(u32 wheat)
{
    ConvertIntToDecimalStringN(gStringVar1, wheat, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, Allotment_GetFlourFor(wheat), STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} wheat: {STR_VAR_2} flour"));
    PushMenuItem(gStringVar4, wheat);
}

// VAR_RESULT = how many choices there are. With none, nothing is pushed
void Allotment_PushGrindAmounts(void)
{
    static const u8 sAmounts[] = {3, 6, 12, 30};
    u32 i, most = gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_WHEAT] / MILLER_BATCH * MILLER_BATCH;

    gSpecialVar_Result = 0;
    if (most == 0)
        return;
    for (i = 0; i < ARRAY_COUNT(sAmounts) && sAmounts[i] < most; i++)
        PushGrindAmount(sAmounts[i]);
    PushGrindAmount(most);
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
    gSpecialVar_Result = i + 1;
}

// VAR_RESULT = how much wheat. VAR_RESULT = ALLOTMENT_SWAP_*, STR_VAR_1 = how much flour it made
void Allotment_GrindWheat(void)
{
    u32 wheat = gSpecialVar_Result;

    ConvertIntToDecimalStringN(gStringVar1, Allotment_GetFlourFor(wheat), STR_CONV_MODE_LEFT_ALIGN, 2);
    gSpecialVar_Result = Allotment_Grind(wheat);
}

// ---------------------------------------------------------------- scripts: Grand Table

// For the maps, as they're set up. VAR_RESULT = ALLOTMENT_ACT_*, VAR_0x8005 = ALLOTMENT_CONTRACT_*, VAR_0x8006 = ALLOTMENT_GRIP_*
void Allotment_GetTycoon(void)
{
    gSpecialVar_0x8005 = gSaveBlock3Ptr->allotment.contract;
    gSpecialVar_0x8006 = Allotment_GetGripBand();
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.act;
}

// After Allotment_Chat. VAR_RESULT = ALLOTMENT_OPINION_*, VAR_0x8004 = whose, VAR_0x8005 = ALLOTMENT_CONTRACT_*
void Allotment_GetOpinion(void)
{
    gSpecialVar_0x8004 = sResident;
    gSpecialVar_0x8005 = gSaveBlock3Ptr->allotment.contract;
    gSpecialVar_Result = Allotment_TakeOpinion(sResident);
}

// VAR_0x8005 = ALLOTMENT_CONTRACT_*
void Allotment_ChangeContract(void)
{
    Allotment_SetContract(gSpecialVar_0x8005);
}

// VAR_RESULT = whether it pays what he said it would
void Allotment_CheckContract(void)
{
    gSpecialVar_Result = Allotment_IsPaidWell();
}

// VAR_RESULT = ALLOTMENT_STEP_*
void Allotment_CheckNextStep(void)
{
    gSpecialVar_Result = Allotment_GetNextStep();
}

// VAR_0x8005 = ALLOTMENT_EVIDENCE_*. It never goes back
void Allotment_FindEvidence(void)
{
    gSaveBlock3Ptr->allotment.evidence = max(gSaveBlock3Ptr->allotment.evidence, gSpecialVar_0x8005);
}

// VAR_RESULT = ALLOTMENT_EVIDENCE_*
void Allotment_GetEvidence(void)
{
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.evidence;
}

// VAR_RESULT = whether the stalls are the Co-op today, STR_VAR_1 = how many goods it's had from the player, STR_VAR_2 = how many
// it takes
void Allotment_CheckCoOp(void)
{
    ConvertIntToDecimalStringN(gStringVar1, CountSoldToStalls(), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, CO_OP_GOODS, STR_CONV_MODE_LEFT_ALIGN, 2);
    gSpecialVar_Result = Allotment_IsCoOpDay();
}

// VAR_RESULT = TRUE once, when it's passed him
void Allotment_CheckOutsold(void)
{
    gSpecialVar_Result = Allotment_TryOutsell();
}

// VAR_RESULT = whether it ever has
void Allotment_GetOutsold(void)
{
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.outsold;
}

// ---------------------------------------------------------------- hearts

#define HEART_WIDTH  7
#define HEART_HEIGHT 6
#define HEART_STEP   8

static const u8 sHeart[HEART_HEIGHT][HEART_WIDTH + 1] =
{
    " ## ## ",
    "#..#..#",
    "#.....#",
    " #...# ",
    "  #.#  ",
    "   #   ",
};

// The colours are the standard window's: white, ink, shadow and red
static void DrawHearts(u32 windowId, u32 x, u32 y, u32 hearts)
{
    u32 i, row, column;

    for (i = 0; i < ALLOTMENT_HEART_COUNT; i++)
    {
        for (row = 0; row < HEART_HEIGHT; row++)
        {
            for (column = 0; column < HEART_WIDTH; column++)
            {
                if (sHeart[row][column] == '#')
                    FillWindowPixelRect(windowId, PIXEL_FILL(2), x + i * HEART_STEP + column, y + row, 1, 1);
                else if (sHeart[row][column] == '.' && i < hearts)
                    FillWindowPixelRect(windowId, PIXEL_FILL(4), x + i * HEART_STEP + column, y + row, 1, 1);
            }
        }
    }
}

static void DrawResident(u32 resident, u32 x, u32 y, u32 width)
{
    static const u8 sColors[] = {1, 2, 3};
    const u8 *title = sResidents[resident].title;

    width -= ALLOTMENT_HEART_COUNT * HEART_STEP;
    AddTextPrinterParameterized3(sHeartsWindow, GetFontIdToFit(title, FONT_NARROW, 0, width - 2), x, y, sColors, TEXT_SKIP_DRAW, title);
    DrawHearts(sHeartsWindow, x + width, y + 5, Allotment_GetHearts(resident));
}

static void OpenHeartsWindow(u32 left, u32 top, u32 width, u32 height)
{
    struct WindowTemplate template;

    Allotment_HideHearts();
    SetWindowTemplateFields(&template, 0, left, top, width, height, 15, 8);
    sHeartsWindow = AddWindow(&template);
    SetStandardWindowBorderStyle(sHeartsWindow, FALSE);
    sHeartsShown = TRUE;
}

// This person's, in the corner
void Allotment_ShowHearts(void)
{
    OpenHeartsWindow(14, 1, 15, 2);
    DrawResident(sResident, 2, 0, 15 * 8 - 3);
    CopyWindowToVram(sHeartsWindow, COPYWIN_FULL);
}

// Everybody's, for the notice board
void Allotment_ShowAllHearts(void)
{
    u32 i;

    OpenHeartsWindow(1, 1, 28, 8);
    for (i = 0; i < ALLOTMENT_RESIDENT_COUNT; i++)
        DrawResident(i, 2 + (i % 2) * 14 * 8, (i / 2) * 16, 14 * 8 - 5);
    CopyWindowToVram(sHeartsWindow, COPYWIN_FULL);
}

void Allotment_HideHearts(void)
{
    if (!sHeartsShown)
        return;
    sHeartsShown = FALSE;
    ClearStdWindowAndFrameToTransparent(sHeartsWindow, TRUE);
    RemoveWindow(sHeartsWindow);
}

// VAR_RESULT = how many people have four hearts or more, STR_VAR_1 = the same
void Allotment_GetFriendCount(void)
{
    gSpecialVar_Result = Allotment_CountFriends(PATH_HEARTS);
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// ---------------------------------------------------------------- Uncle Seng on the phone

// The ripe crop there's most of, and how many plots are ripe in all. Without one, the hours until the first is ready
struct FieldReport { u32 ripe, dry, growing, hours, crop; };

static void LookAtFields(struct FieldReport *report)
{
    u32 plot, crop, minutes, first = UINT_MAX;
    u8 count[ALLOTMENT_CROP_COUNT] = {0};

    *report = (struct FieldReport){0};
    for (plot = 0; plot < ALLOTMENT_PLOT_COUNT; plot++)
    {
        crop = GetPlot(plot)->crop;
        if (crop == ALLOTMENT_GOOD_NONE)
            continue;
        if (!IsGrowing(GetPlot(plot)))
        {
            report->ripe++;
            count[crop]++;
            continue;
        }
        report->growing++;
        report->dry += !Allotment_IsWatered(plot);
        minutes = Allotment_GetMinutesToRipe(plot);
        if (minutes < first)
        {
            first = minutes;
            if (report->ripe == 0)
                report->crop = crop;
        }
    }
    report->hours = (first + 59) / 60;
    if (report->ripe == 0)
        return;
    for (report->crop = 1, crop = 2; crop < ALLOTMENT_CROP_COUNT; crop++)
    {
        if (count[crop] > count[report->crop])
            report->crop = crop;
    }
}

u32 Allotment_FindFullGood(void)
{
    u32 good;

    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        if (gSaveBlock3Ptr->allotment.goods[good] >= Allotment_GetStoreLimit())
            return good;
    }
    return ALLOTMENT_GOOD_NONE;
}

static const struct AllotmentOrder *GetNextOrder(void)
{
    u32 i;
    const struct AllotmentOrder *order, *next = NULL;

    for (i = 0; i < ALLOTMENT_ORDER_COUNT; i++)
    {
        order = &gSaveBlock3Ptr->allotment.orders[i];
        if (order->good != ALLOTMENT_GOOD_NONE && (next == NULL || order->daysLeft < next->daysLeft))
            next = order;
    }
    return next;
}

// What he says when the player calls: two to four pages, the most pressing first (src/rotom_phone_call.c)
void Allotment_GetPhoneReport(u8 *dest)
{
    struct FieldReport fields;
    const struct AllotmentOrder *order = GetNextOrder();
    const u8 *text, *weekday;
    u8 *p;
    u32 full = Allotment_FindFullGood(), market, wanted, glut, rice, minutes;

    p = StringExpandPlaceholders(dest, COMPOUND_STRING("SENG: Ah, {PLAYER}! "));
    if (full != ALLOTMENT_GOOD_NONE)
    {
        StringCopy(gStringVar1, sGoods[full].name);
        p = StringExpandPlaceholders(p, COMPOUND_STRING("The store's full of {STR_VAR_1}. Best sell some before you pick any more.\p"));
    }

    LookAtFields(&fields);
    StringCopy(gStringVar1, sGoods[fields.crop].name);
    ConvertIntToDecimalStringN(gStringVar2, fields.ripe != 0 ? fields.ripe : fields.hours, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, fields.dry, STR_CONV_MODE_LEFT_ALIGN, 2);
    if (fields.ripe > 1)
        text = COMPOUND_STRING("There's {STR_VAR_1} ready to pick! {STR_VAR_2} patches in all, by my count.");
    else if (fields.ripe == 1)
        text = COMPOUND_STRING("There's a patch of {STR_VAR_1} ready to pick!");
    else if (fields.growing == 0)
        text = COMPOUND_STRING("There's nothing in your beds at the moment. Come and sow something!");
    else if (fields.dry > 1)
        text = COMPOUND_STRING("Nothing's ripe yet, and {STR_VAR_3} patches could do with a drink.");
    else if (fields.dry == 1)
        text = COMPOUND_STRING("Nothing's ripe yet, and one patch could do with a drink.");
    else if (fields.hours > 1)
        text = COMPOUND_STRING("It's all coming along nicely. The {STR_VAR_1} should be ready in about {STR_VAR_2} hours.");
    else
        text = COMPOUND_STRING("It's all coming along nicely. The {STR_VAR_1} should be ready within the hour.");
    p = StringExpandPlaceholders(p, text);

    rice = CountPaddies(ALLOTMENT_PADDY_RIPE);
    minutes = GetMinutesToRice();
    ConvertIntToDecimalStringN(gStringVar1, rice != 0 ? rice : (minutes + 59) / 60, STR_CONV_MODE_LEFT_ALIGN, 2);
    if (rice > 1)
        p = StringExpandPlaceholders(p, COMPOUND_STRING("\pAnd the rice is ready to cut! {STR_VAR_1} strips of it, up on the terraces."));
    else if (rice == 1)
        p = StringExpandPlaceholders(p, COMPOUND_STRING("\pAnd there's a strip of rice ready to cut, up on the terraces!"));
    else if (minutes > 60)
        p = StringExpandPlaceholders(p, COMPOUND_STRING("\pThe rice should be ready in about {STR_VAR_1} hours."));
    else if (minutes != 0)
        p = StringExpandPlaceholders(p, COMPOUND_STRING("\pThe rice should be ready within the hour."));

    if (order != NULL)
    {
        FormatOrder(gStringVar1, order);
        StringCopy(gStringVar2, sResidents[order->resident].name);
        StringCopy(gStringVar3, GetDeadline(order));
        p = StringExpandPlaceholders(p, gSaveBlock3Ptr->allotment.goods[order->good] >= order->count
            ? COMPOUND_STRING("\pYou've got the {STR_VAR_1} for {STR_VAR_2}. Take them along by {STR_VAR_3}!")
            : COMPOUND_STRING("\pDon't forget {STR_VAR_2}. That's {STR_VAR_1} by {STR_VAR_3}."));
    }

    market = min(Allotment_FindNextMarket(&wanted, &glut, &weekday) - GetToday(), ALLOTMENT_MARKET_LATER);
    StringCopy(gStringVar1, sGoods[wanted].name);
    StringCopy(gStringVar2, sGoods[glut].name);
    StringCopy(gStringVar3, weekday);
    if (market <= ALLOTMENT_MARKET_TOMORROW && Allotment_GetFestival() >= ALLOTMENT_FESTIVAL_PLANNED && gSaveBlock3Ptr->allotment.festivalDay == GetToday() + market)
        text = market == ALLOTMENT_MARKET_TODAY
            ? COMPOUND_STRING("\pIt's the harvest festival! What are you doing on the phone? Everybody's on the green, and they all want {STR_VAR_1}.")
            : COMPOUND_STRING("\pThe harvest festival's tomorrow! Bring {STR_VAR_1}, if you've got any. Everybody wants them.");
    else if (market == ALLOTMENT_MARKET_TODAY)
        text = COMPOUND_STRING("\pIt's market day! Everybody wants {STR_VAR_1}. Nobody wants {STR_VAR_2}. Can't say I blame them.");
    else if (market == ALLOTMENT_MARKET_TOMORROW)
        text = COMPOUND_STRING("\pThe market's tomorrow. I hear they want {STR_VAR_1}. Nobody wants {STR_VAR_2}.");
    else
        text = COMPOUND_STRING("\p{STR_VAR_3}'s market wants {STR_VAR_1}. Nobody wants {STR_VAR_2}. Can't say I blame them.");
    StringExpandPlaceholders(p, text);
    BreakStringAutomatic(dest, PHONE_TEXT_WIDTH, 2, FONT_NORMAL, SHOW_SCROLL_PROMPT);
}

// ---------------------------------------------------------------- scripts: the cottage

// VAR_RESULT = whether the player has been up long enough
void Allotment_CanSleep(void)
{
    DoTimeBasedEvents();
    gSpecialVar_Result = (gSaveBlock3Ptr->allotment.awakeMinutes >= AWAKE_MINUTES);
}

// Until 6 in the morning. Everything in the world moves on except Orchard Avenue's takings.
// STR_VAR_1 = the day, VAR_RESULT = TRUE if it's market day
void Allotment_Sleep(void)
{
    u32 weekday;

    SkipTime(GetMinutesUntilMorning());
    gSaveBlock3Ptr->allotment.awakeMinutes = 0;
    weekday = GetDayOfWeek();
    StringCopy(gStringVar1, sWeekdays[weekday]);
    gSpecialVar_Result = (weekday == WEEKDAY_WED || weekday == WEEKDAY_SAT);
}

// What's left over of `count`
static u32 PutAway(const struct AllotmentRecipe *recipe, u32 count)
{
    if (recipe->good != ALLOTMENT_GOOD_NONE)
        return Allotment_AddGoods(recipe->good, count);
    return AddBagItem(recipe->item, count) ? 0 : count;
}

// A job that's done goes into the store, or the Bag. Returns how many of them fitted, and the rest wait
u32 Allotment_CollectJob(u32 slot)
{
    struct AllotmentJob *job = &gSaveBlock3Ptr->allotment.jobs[slot];
    u32 left, count = job->count;

    if (job->recipe == ALLOTMENT_RECIPE_NONE || job->minutesLeft != 0)
        return 0;
    left = PutAway(&sRecipes[job->recipe], count);
    if (left == count)
        return 0;
    LearnLesson(ALLOTMENT_LESSON_MAKE);
    if (sRecipes[job->recipe].good == ALLOTMENT_GOOD_FEED)
        Ranch_DidQuest(RANCH_QUEST_FEED);
    job->count = left;
    if (left == 0)
        *job = (struct AllotmentJob){0};
    return count - left;
}

void Allotment_CanUseKitchen(void)
{
    gSpecialVar_Result = HasMaker(ALLOTMENT_MAKER_KITCHEN);
}

// VAR_0x8006 = ALLOTMENT_MAKER_*. VAR_RESULT = how many recipes the player knows for it
void Allotment_CountRecipes(void)
{
    u32 recipe;

    gSpecialVar_Result = 0;
    for (recipe = 1; recipe < ALLOTMENT_RECIPE_COUNT; recipe++)
        gSpecialVar_Result += (sRecipes[recipe].maker == gSpecialVar_0x8006 && Allotment_KnowsRecipe(recipe));
}

// ---------------------------------------------------------------- for the screens (src/allotment_screens.c)

const struct AllotmentRecipe *Allotment_GetRecipe(u32 recipe)
{
    return &sRecipes[recipe];
}

const struct AllotmentCrop *Allotment_GetCrop(u32 crop)
{
    return &sCrops[crop];
}

const u8 *Allotment_GetGoodTitle(u32 good)
{
    return sGoods[good].title;
}

// In a sentence
const u8 *Allotment_GetGoodName(u32 good)
{
    return sGoods[good].name;
}

bool32 Allotment_HasFreeJob(void)
{
    return GetFreeJob() != NULL;
}

// The kind of Berry that's going in the jam, or ITEM_NONE until one's been chosen
void Allotment_SetBerry(u32 item)
{
    sBerry = item;
}

// ALLOTMENT_MIX_AT_*, or _NOWHERE
u32 Allotment_GetMixPlace(u32 recipe)
{
    if (sRecipes[recipe].maker == ALLOTMENT_MAKER_KITCHEN && Allotment_HasUpgrade(ALLOTMENT_UPGRADE_KITCHEN))
        return ALLOTMENT_MIX_AT_HOME;
    return HasMaker(sRecipes[recipe].maker) ? ALLOTMENT_MIX_AT_A_STALL : ALLOTMENT_MIX_NOWHERE;
}

// The stall that pays the most for a good on a day
u32 Allotment_GetBestStall(u32 good, u32 day)
{
    u32 stall, best = ALLOTMENT_BUYER_MERCHANT;

    for (stall = 0; stall < ALLOTMENT_BUYER_MERCHANT; stall++)
    {
        if (((sGoods[good].buyers >> stall) & 1)
         && (best == ALLOTMENT_BUYER_MERCHANT || Allotment_GetStallPrice(good, stall, day) > Allotment_GetStallPrice(good, best, day)))
            best = stall;
    }
    return best;
}

// What one of them is in the Bag, or ITEM_NONE if it can't go there
u32 Allotment_GetBagItem(u32 good)
{
    return sGoods[good].item;
}

// From the store to the Bag. They don't come back. Returns whether they fitted
bool32 Allotment_PackGoods(u32 good, u32 count)
{
    if (sGoods[good].item == ITEM_NONE || count > gSaveBlock3Ptr->allotment.goods[good] || !AddBagItem(sGoods[good].item, count))
        return FALSE;
    gSaveBlock3Ptr->allotment.goods[good] -= count;
    return TRUE;
}

// What's on the player's pitch, until the game's turned off
struct AllotmentPitch *Allotment_GetPitch(void)
{
    return &sPitch;
}

// ---------------------------------------------------------------- furniture for the cottage

bool32 Allotment_IsFurnitureSold(u32 i, u32 shop)
{
    return i < ARRAY_COUNT(sFurniture) && sFurniture[i].shop == shop
        && (shop != ALLOTMENT_SHOP_CARVER || Allotment_GetHearts(ALLOTMENT_RESIDENT_CARVER) >= sFurniture[i].hearts);
}

// Its number in sFurniture, or the number there are
u32 Allotment_FindFurniture(u32 decor)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sFurniture) && sFurniture[i].decor != decor; i++)
        ;
    return i;
}

// ALLOTMENT_BUY_*
u32 Allotment_BuyDecor(u32 i)
{
    if (!DecorationCheckSpace(sFurniture[i].decor))
        return ALLOTMENT_BUY_NO_ROOM;
    if (!IsEnoughMoney(&gSaveBlock1Ptr->money, sFurniture[i].price))
        return ALLOTMENT_BUY_NO_MONEY;
    RemoveMoney(&gSaveBlock1Ptr->money, sFurniture[i].price);
    DecorationAdd(sFurniture[i].decor);
    return ALLOTMENT_BUY_DONE;
}

// The decoration, which the player has from then on. DECOR_NONE if they've had it, if they don't know each other well enough,
// or if there's no room for it yet
u32 Allotment_TakeFurniture(u32 resident, bool32 forOrder)
{
    u32 bit = 1 << (forOrder ? resident : ALLOTMENT_RESIDENT_COUNT + resident);
    u32 decor = forOrder ? sFurnitureGifts[resident].forOrder : sFurnitureGifts[resident].forFriend;

    if ((gSaveBlock3Ptr->allotment.furnitureGiven & bit)
     || (!forOrder && Allotment_GetHearts(resident) < sFurnitureGifts[resident].hearts)
     || !DecorationAdd(decor))
        return DECOR_NONE;
    gSaveBlock3Ptr->allotment.furnitureGiven |= bit;
    return decor;
}

// VAR_0x8004 = ALLOTMENT_SHOP_*
void Allotment_PushFurniture(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sFurniture); i++)
    {
        if (!Allotment_IsFurnitureSold(i, gSpecialVar_0x8004))
            continue;
        StringCopy(gStringVar1, gDecorations[sFurniture[i].decor].name);
        ConvertIntToDecimalStringN(gStringVar2, sFurniture[i].price, STR_CONV_MODE_LEFT_ALIGN, 5);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} ¥{STR_VAR_2}"));
        PushMenuItem(gStringVar4, i);
    }
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// VAR_RESULT = which of them. VAR_RESULT = ALLOTMENT_BUY_*
void Allotment_BuyFurniture(void)
{
    gSpecialVar_Result = Allotment_BuyDecor(gSpecialVar_Result);
}

static void GetFurniture(bool32 forOrder)
{
    u32 decor = Allotment_TakeFurniture(sResident, forOrder);

    gSpecialVar_0x8004 = sResident;
    gSpecialVar_Result = (decor != DECOR_NONE);
    if (gSpecialVar_Result)
        StringCopy(gStringVar1, gDecorations[decor].name);
}

// VAR_RESULT = whether there's something for the player, who now has it. STR_VAR_1 = what, VAR_0x8004 = who it's from
void Allotment_GetFriendsFurniture(void)
{
    GetFurniture(FALSE);
}

void Allotment_GetOrdersFurniture(void)
{
    GetFurniture(TRUE);
}

// ---------------------------------------------------------------- debug menu

// Before Uncle Seng's offer
void Allotment_DebugReset(void)
{
    memset(&gSaveBlock3Ptr->allotment, 0, sizeof(gSaveBlock3Ptr->allotment));
    RemoveBagItem(ITEM_WAILMER_PAIL, 1);
    Allotment_RedrawFarm();
}

// The next piece. VAR_RESULT = the piece after it
void Allotment_DebugClearLand(void)
{
    Allotment_GetNextLand();
    if (gSpecialVar_Result < ALLOTMENT_LAND_ROCKFALL)
        Allotment_ClearLand(gSpecialVar_Result);
    Allotment_RedrawFarm();
}

// The road to the rockfall, and the rockfall, without waiting for eight people
void Allotment_DebugOpenPath(void)
{
    Allotment_ClearLand(ALLOTMENT_LAND_BRUSH);
    Allotment_ClearLand(ALLOTMENT_LAND_ROCKFALL);
    Allotment_RedrawFarm();
}

// One more for nothing, then none again and the rice with them. VAR_RESULT = how many there are now
void Allotment_DebugTerrace(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    if (farm->terraces < ALLOTMENT_TERRACE_COUNT)
    {
        farm->terraces++;
    }
    else
    {
        farm->terraces = 0;
        memset(farm->paddies, 0, sizeof(farm->paddies));
    }
    gSpecialVar_Result = farm->terraces;
    Allotment_RedrawFarm();
}

// Every strip that's been planted
void Allotment_DebugRice(void)
{
    u32 paddy;

    for (paddy = 0; paddy < ALLOTMENT_PADDY_COUNT; paddy++)
        gSaveBlock3Ptr->allotment.paddies[paddy].minutesLeft = 0;
    sChanged = TRUE;
    Allotment_RedrawIfChanged();
}

// The kitchen, then the extension, then neither. Leave the cottage first
void Allotment_DebugCottage(void)
{
    if (!Allotment_HasUpgrade(ALLOTMENT_UPGRADE_KITCHEN))
    {
        Allotment_Build(ALLOTMENT_UPGRADE_KITCHEN);
    }
    else if (!Allotment_HasUpgrade(ALLOTMENT_UPGRADE_EXTENSION))
    {
        Allotment_Build(ALLOTMENT_UPGRADE_EXTENSION);
    }
    else
    {
        gSaveBlock3Ptr->allotment.upgrades &= ~((1 << ALLOTMENT_UPGRADE_KITCHEN) | (1 << ALLOTMENT_UPGRADE_EXTENSION));
        Cottage_PackAway();
    }
}

// All of them, whether or not their land's clear. The tractor turns up the next time the map's loaded
void Allotment_DebugUpgrades(void)
{
    u32 upgrade;

    for (upgrade = 0; upgrade < ALLOTMENT_UPGRADE_COUNT; upgrade++)
        Allotment_Build(upgrade);
    gSaveBlock3Ptr->allotment.compost = 20;
    Allotment_RedrawFarm();
}

// As if the player had done everything Uncle Seng could ask
void Allotment_DebugLessons(void)
{
    gSaveBlock3Ptr->allotment.lessonsDone = 0xFF;
}

void Allotment_DebugSeeds(void)
{
    u32 crop;

    gSaveBlock3Ptr->allotment.state = ALLOTMENT_STATE_STARTED;
    if (!CheckBagHasItem(ITEM_WAILMER_PAIL, 1))
        AddBagItem(ITEM_WAILMER_PAIL, 1);
    for (crop = 1; crop < ALLOTMENT_CROP_COUNT; crop++)
        AddSeeds(crop, 12);
}

// One of every crop and three more, so all nine can be looked at together
void Allotment_DebugPlantAll(void)
{
    u32 plot;

    Allotment_DebugSeeds();
    for (plot = 0; plot < ALLOTMENT_PLOTS_PER_BED; plot++)
    {
        *GetPlot(plot) = (struct AllotmentPlot){0};
        Allotment_Plant(plot, 1 + plot % (ALLOTMENT_CROP_COUNT - 1));
    }
    sChanged = TRUE;
    Allotment_RedrawIfChanged();
}

// Everything moves on a stage
void Allotment_DebugGrow(void)
{
    u32 plot;

    for (plot = 0; plot < ALLOTMENT_PLOT_COUNT; plot++)
    {
        if (!IsGrowing(GetPlot(plot)))
            continue;
        GrowStage(GetPlot(plot));
    }
    sChanged = TRUE;
    Allotment_RedrawIfChanged();
}

// Until there's somewhere to sell it all
void Allotment_DebugEmptyStore(void)
{
    memset(gSaveBlock3Ptr->allotment.goods, 0, sizeof(gSaveBlock3Ptr->allotment.goods));
}

void Allotment_DebugFillStore(void)
{
    u32 good;

    Allotment_DebugSeeds();
    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
        Allotment_AddGoods(good, 12);
}

// 6 AM on the next one, as if the player had slept until then
void Allotment_DebugNextMarket(void)
{
    u32 today;

    SkipTime(GetMinutesUntilMorning());
    today = GetToday();
    SkipTime((Allotment_GetNextMarketDay(today, GetDayOfWeek()) - today) * 24 * 60);
}

// One more heart with everybody, then back to none
void Allotment_DebugHearts(void)
{
    u32 resident;
    bool32 full = (Allotment_CountFriends(ALLOTMENT_HEART_COUNT) == ALLOTMENT_RESIDENT_COUNT);

    for (resident = 0; resident < ALLOTMENT_RESIDENT_COUNT; resident++)
    {
        if (full)
            gSaveBlock3Ptr->allotment.friendship[resident] = 0;
        else
            Allotment_AddFriendship(resident, POINTS_PER_HEART);
    }
    if (full)
        gSaveBlock3Ptr->allotment.perksHeard = 0;
    gSaveBlock3Ptr->allotment.chattedToday = 0;
    gSaveBlock3Ptr->allotment.giftedToday = 0;
    gSaveBlock3Ptr->allotment.treatedToday = 0;
}

// Three new ones on the board
void Allotment_DebugMulch(void)
{
    u32 i;

    for (i = 1; i < ARRAY_COUNT(sMulches); i++)
        AddBagItem(ITEM_GROWTH_MULCH + i - 1, 5);
}

void Allotment_DebugOrders(void)
{
    u32 i;

    memset(gSaveBlock3Ptr->allotment.orders, 0, sizeof(gSaveBlock3Ptr->allotment.orders));
    for (i = 0; i < ALLOTMENT_ORDER_COUNT; i++)
        Allotment_PostOrder();
}

// The next stake in every stall, then back to none. VAR_RESULT = ALLOTMENT_STAKE_*
void Allotment_DebugStakes(void)
{
    u32 stall, stake = (gSaveBlock3Ptr->allotment.stakes[0] + 1) % ALLOTMENT_STAKE_COUNT;

    for (stall = 0; stall < ALLOTMENT_STALL_COUNT; stall++)
    {
        gSaveBlock3Ptr->allotment.stakes[stall] = stake;
        gSaveBlock3Ptr->allotment.takings[stall] = 0;
    }
    if (stake == ALLOTMENT_STAKE_NONE)
        gSaveBlock3Ptr->allotment.recipesKnown = 0;
    gSpecialVar_Result = stake;
}

void Allotment_DebugRecipes(void)
{
    u32 recipe;

    for (recipe = 1; recipe < ALLOTMENT_RECIPE_COUNT; recipe++)
        Allotment_LearnRecipe(recipe);
}

void Allotment_DebugFinishJobs(void)
{
    u32 i;

    for (i = 0; i < ALLOTMENT_JOB_COUNT; i++)
        gSaveBlock3Ptr->allotment.jobs[i].minutesLeft = 0;
}

// The tycoon's next act, with whatever has to have happened before it. After the last he's forgotten. Come into town afterwards.
// VAR_RESULT = ALLOTMENT_ACT_*
void Allotment_DebugAct(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    farm->act = (farm->act + 1) % (ALLOTMENT_ACT_OVER + 1);
    farm->markets = 0;
    switch (farm->act)
    {
    case ALLOTMENT_ACT_NONE:
        farm->grip = farm->opinionsHeard = farm->contract = farm->evidence = farm->opinion = 0;
        farm->casino = farm->kitchenSold = 0;
        farm->favours = farm->outsold = farm->signedMarkets = farm->soldToStalls = farm->soldToTycoon = farm->gripSoldOff = 0;
        break;
    case ALLOTMENT_ACT_UNDERCUT:
        if (farm->contract == ALLOTMENT_CONTRACT_NONE)
            farm->contract = ALLOTMENT_CONTRACT_REFUSED;
        break;
    case ALLOTMENT_ACT_SQUEEZE:
        if (farm->contract == ALLOTMENT_CONTRACT_SIGNED)
            farm->signedMarkets = SIGNED_MARKETS + 1;
        break;
    case ALLOTMENT_ACT_CO_OP:
        farm->evidence = ALLOTMENT_EVIDENCE_SEEN;
        farm->favours = (1 << ALLOTMENT_FAVOUR_COUNT) - 1;
        if (farm->contract == ALLOTMENT_CONTRACT_SIGNED)
            farm->contract = ALLOTMENT_CONTRACT_ENDED;
        break;
    case ALLOTMENT_ACT_OVER:
        Allotment_BeatTycoon();
        break;
    }
    farm->lastMarket = 0;
    gSpecialVar_Result = farm->act;
}

// Refused, signed, ended and back. VAR_RESULT = ALLOTMENT_CONTRACT_*
void Allotment_DebugContract(void)
{
    Allotment_SetContract((gSaveBlock3Ptr->allotment.contract + 1) % (ALLOTMENT_CONTRACT_ENDED + 1));
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.contract;
}

// The start of his grip's next band, or back to none. VAR_RESULT = the grip
void Allotment_DebugGrip(void)
{
    u32 band = (Allotment_GetGripBand() + 1) % ALLOTMENT_GRIP_COUNT;

    gSaveBlock3Ptr->allotment.grip = sGrips[band];
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.grip;
}

// The tycoon's gone for good, so his pitch is the player's, and nobody's been to it yet today
void Allotment_DebugPitch(void)
{
    gSaveBlock3Ptr->allotment.state = ALLOTMENT_STATE_STARTED;
    Allotment_BeatTycoon();
    gSaveBlock3Ptr->allotment.casino = max(gSaveBlock3Ptr->allotment.casino, JURAN_CASINO_GONE);
    gSaveBlock3Ptr->allotment.shoppersServed = 0;
}

// The morning of the next harvest festival, with everything it waits for. A share of every stall, and the pitch
void Allotment_DebugFestival(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;
    u32 stall, today;

    Allotment_DebugPitch();
    for (stall = 0; stall < ALLOTMENT_STALL_COUNT; stall++)
        farm->stakes[stall] = ALLOTMENT_STAKE_CO_OWNER;
    SkipTime(GetMinutesUntilMorning());
    today = GetToday();
    Allotment_PlanFestival();
    if (farm->festivalDay == today && farm->festivalHeld)
        farm->festivalDay += FESTIVAL_DAYS;
    SkipTime((farm->festivalDay - today) * 24 * 60);
    farm->shoppersServed = 0;
}

void Allotment_DebugTired(void)
{
    gSaveBlock3Ptr->allotment.awakeMinutes = AWAKE_MINUTES;
}
