#ifndef GUARD_ALLOTMENT_H
#define GUARD_ALLOTMENT_H

#include "constants/allotment.h"

struct Trainer;
struct TrainerMon;

struct AllotmentCrop
{
    const u8 *seed;         // in front of "seeds"
    u16 minutes;            // in-game, from sowing to ripe
    u16 seedPrice;
    u8 yieldDry;            // never watered
    u8 yieldWatered;        // watered at every stage
    u16 ripe;               // its dry block. The wet one is next
    u16 cellBehind;         // the trodden cell above it, if it's that tall
    u16 young, youngBehind; // the same two while it's nearly grown, if it has its own look then
};

#define RECIPE_NEEDS 3

struct AllotmentRecipe
{
    u8 good;                // ALLOTMENT_GOOD_NONE for something that goes in the Bag
    u8 minutes;             // each
    struct { u8 good, count; } needs[RECIPE_NEEDS];
    u8 maker;               // ALLOTMENT_MAKER_*
    bool8 known;            // from the start
    u8 berries;             // how many of one kind it takes from the Bag
    u16 item;
    u8 makes;               // from one lot, if it's more than one
    const u8 *title;        // if it isn't just the good's
};

// Rules
bool32 Allotment_Plant(u32 plot, u32 crop);
bool32 Allotment_IsWatered(u32 plot);
bool32 Allotment_Water(u32 plot);
u32 Allotment_GetYield(u32 plot);
u32 Allotment_Harvest(u32 plot);
u32 Allotment_GetMinutesToRipe(u32 plot);
u32 Allotment_GetPlotMetatile(u32 plot);
u32 Allotment_GetCellBehindPlot(u32 plot);
void Allotment_TimeUpdate(u32 minutes);
void Allotment_GrowBedsUntil(u32 nights);
void Allotment_HandTends(u32 beds, u32 most, u32 percent);
u32 Allotment_HandSells(u32 good, u32 day, u32 most, u32 keep);
u32 Allotment_AddGoods(u32 good, u32 count);
u32 Allotment_GetNextMarketDay(u32 day, u32 weekday);
void Allotment_GetDemand(u32 day, u32 *wanted, u32 *glut);
u32 Allotment_GetStallPrice(u32 good, u32 buyer, u32 day);
u32 Allotment_GetFullPriceCount(u32 buyer);
u32 Allotment_GetCut(u32 stall, u32 day);
u32 Allotment_GetSalePrice(u32 good, u32 buyer, u32 count);
u32 Allotment_Sell(u32 good, u32 buyer, u32 count);
void Allotment_SellEverything(u32 buyer);
u32 Allotment_GetPriceOfEverything(u32 buyer, u32 *kinds);
u32 Allotment_CountSellable(u32 good, u32 buyer);
u32 Allotment_GetRoomFor(u32 good, u32 buyer);
u32 Allotment_CountAtFullPrice(u32 good, u32 buyer);
u32 Allotment_GetMood(u32 good, u32 buyer);
bool32 Allotment_IsSeedSold(u32 crop, u32 seller);
u32 Allotment_GetPacketPrice(u32 crop, u32 seller);
u32 Allotment_GetPacketRoom(u32 crop);
u32 Allotment_BuySeeds(u32 crop, u32 seller, u32 packets);
u32 Allotment_BuyInto(u32 stall);
bool32 Allotment_KnowsRecipe(u32 recipe);
bool32 Allotment_IsFurnitureSold(u32 i, u32 shop);
u32 Allotment_FindFurniture(u32 decor);
u32 Allotment_GetFurniturePrice(u32 i);
u32 Allotment_GetDecor(u32 i);
u32 Allotment_BuyDecor(u32 i);
u32 Allotment_TakeFurniture(u32 resident, bool32 forOrder);
bool32 Allotment_LearnRecipe(u32 recipe);
u32 Allotment_LearnFrom(u32 stall);
u32 Allotment_MixGoods(const u8 *goods, u32 count, u32 *found);
u32 Allotment_GetFlourFor(u32 wheat);
u32 Allotment_Grind(u32 wheat);
u32 Allotment_CountCanMake(u32 recipe);
u32 Allotment_GetJobMinutes(u32 recipe, u32 count);
bool32 Allotment_StartJob(u32 recipe, u32 count);
bool32 Allotment_AddCompost(u32 plot);
bool32 Allotment_SpreadMulch(u32 plot, u32 mulch);
u32 Allotment_CountMade(u32 recipe);
u32 Allotment_FindFullGood(void);
bool32 Allotment_TakeGoods(u32 good, u32 count);
void Allotment_DrawWestEdge(s32 right);
void Allotment_CheckNasiLemak(void);
u32 Allotment_MakeCompost(u32 good, u32 count);
bool32 Allotment_HasUpgrade(u32 upgrade);
bool32 Allotment_CanBuild(u32 upgrade);
void Allotment_Build(u32 upgrade);
bool32 Allotment_IsLandClear(u32 land);
bool32 Allotment_IsBedClear(u32 bed);
void Allotment_ClearLand(u32 land);
bool32 Allotment_HasPaddy(u32 paddy);
u32 Allotment_GetPaddyStage(u32 paddy);
bool32 Allotment_PlantPaddy(u32 paddy);
u32 Allotment_CutPaddy(u32 paddy);
u32 Allotment_GetTerracePrice(void);
u32 Allotment_RebuildTerrace(void);
u32 Allotment_GetNorthPath(void);
u32 Allotment_GetPaddyAt(s32 x, s32 y);
void Allotment_DrawTerraces(void);
void Allotment_CheckNorthPath(void);
void Allotment_GatherEverybody(void);
void Allotment_PlaceTerraceObjects(void);
void Allotment_CheckPaddy(void);
void Allotment_PlantPaddyHere(void);
void Allotment_CutPaddyHere(void);
void Allotment_GetTerraces(void);
void Allotment_BuyTerrace(void);
u32 Allotment_FindHelperFor(u32 land, u32 *slot);
u32 Allotment_GetHearts(u32 resident);
void Allotment_AddFriendship(u32 resident, u32 points);
bool32 Allotment_HasPerk(u32 perk);
u32 Allotment_CountFriends(u32 hearts);
u32 Allotment_TakePerkNews(u32 resident);
bool32 Allotment_CanGive(u32 resident);
u32 Allotment_Give(u32 resident, u32 good);
u32 Allotment_GetOrderPrice(const struct AllotmentOrder *order);
void Allotment_PostOrder(void);
bool32 Allotment_FillOrder(u32 resident);
u32 Allotment_DoSwap(u32 i, u32 berry);
void Allotment_NewDay(u32 days);
void Allotment_GetPhoneReport(u8 *dest);

// For the screens
const struct AllotmentRecipe *Allotment_GetRecipe(u32 recipe);
const struct AllotmentCrop *Allotment_GetCrop(u32 crop);
const u8 *Allotment_GetGoodTitle(u32 good);
const u8 *Allotment_GetGoodName(u32 good);
bool32 Allotment_CanBeOrdered(u32 good);
u32 Allotment_GetOrderSize(u32 good);
u32 Allotment_GetPlainPrice(u32 good, u32 buyer);
u32 Allotment_GetStakePaid(u32 stall);
u32 Allotment_HandLoads(u32 good, u32 most, u32 keep);
const u8 *Allotment_GetRecipeTitle(u32 recipe);
void Allotment_FormatMinutes(u8 *dest, u32 minutes);
u32 Allotment_FindNextMarket(u32 *wanted, u32 *glut, const u8 **weekdayName);
u32 Allotment_GetStoreLimit(void);
bool32 Allotment_HasFreeJob(void);
u32 Allotment_CollectJob(u32 slot);
void Allotment_SetBerry(u32 item);
u32 Allotment_GetMixPlace(u32 recipe);
u32 Allotment_GetBestStall(u32 good, u32 day);
u32 Allotment_GetBagItem(u32 good);
bool32 Allotment_PackGoods(u32 good, u32 count);

// The player's pitch
struct AllotmentPitch
{
    u8 goods[ALLOTMENT_PITCH_GOODS];
    u8 prices[ALLOTMENT_PITCH_GOODS]; // ALLOTMENT_PRICE_*
};

struct AllotmentShopper
{
    u8 good;
    u8 count;
    u16 price;              // for one: the player's, or what they'd give for it
};

bool32 Allotment_HasPitch(void);
struct AllotmentPitch *Allotment_GetPitch(void);
u32 Allotment_CountShoppers(void);
u32 Allotment_GetPitchPrice(u32 good, u32 price);
u32 Allotment_GetPitchChance(u32 good, u32 price);
u32 Allotment_NextShopper(const struct AllotmentPitch *pitch, struct AllotmentShopper *shopper);
u32 Allotment_ServeShopper(const struct AllotmentShopper *shopper, bool32 sold);

// The harvest festival
void Allotment_PlanFestival(void);
u32 Allotment_GetFestival(void);
u32 Allotment_GetShowClass(void);
bool32 Allotment_IsForShow(u32 good, u32 class);
u32 Allotment_EnterShow(u32 good);
bool32 Allotment_ScoopGoldeen(u32 caught);
u32 Allotment_GetScoopPrize(u32 caught);

// Grand Table
u32 Allotment_GetGripBand(void);
bool32 Allotment_IsPaidWell(void);
void Allotment_SetContract(u32 contract);
bool32 Allotment_DoFavour(u32 resident);
u32 Allotment_GetNextStep(void);
bool32 Allotment_IsCoOpDay(void);
bool32 Allotment_TryOutsell(void);
u32 Allotment_TakeOpinion(u32 resident);
u32 Allotment_GetTycoonTeam(const struct Trainer *trainer, struct TrainerMon *team);

// The map. Positions are the map grid's, MAP_OFFSET included
u32 Allotment_GetPlotAt(s32 x, s32 y);
u32 Allotment_GetLandAt(s32 x, s32 y);
u32 Allotment_GetPlaceAt(s32 x, s32 y);
const u8 *Allotment_GetInteractedScript(s32 x, s32 y);
bool32 Allotment_CanUsePail(void);
bool32 Allotment_CanUseMulch(void);
void Allotment_RedrawIfChanged(void);
void Allotment_RedrawFarm(void);

// callnative, from data/maps/PinestampAllotments/scripts.pory, its cottage's and PinestampTown's
void Allotment_DrawFarm(void);
void Allotment_CanUseTractor(void);
void Allotment_CompostPlot(void);
void Allotment_FindHelper(void);
void Allotment_PrepareHelper(void);
void Allotment_ClearLandHere(void);
void Allotment_GetNextLand(void);
void Allotment_GetPlace(void);
void Allotment_CheckUpgrade(void);
void Allotment_PlaceObjects(void);
void Allotment_PushUpgrades(void);
void Allotment_GetUpgradePrice(void);
void Allotment_PayForUpgrade(void);
void Allotment_BuildUpgrade(void);
void Allotment_GetCompost(void);
void Allotment_PushGoodsToCompost(void);
void Allotment_PushCompostAmounts(void);
void Allotment_TurnToCompost(void);
void Allotment_GetLesson(void);
void Allotment_NextLesson(void);
void Allotment_GiveCabbageSeeds(void);
void Allotment_HasMetalCoat(void);
void Allotment_TookMetalCoat(void);
void Allotment_DebugClearLand(void);
void Allotment_DebugOpenPath(void);
void Allotment_DebugTerrace(void);
void Allotment_DebugRice(void);
void Allotment_DebugUpgrades(void);
void Allotment_DebugCottage(void);
void Allotment_DebugLessons(void);
void Allotment_GetState(void);
void Allotment_Offer(void);
void Allotment_Start(void);
void Allotment_CheckPlot(void);
void Allotment_PushSeeds(void);
void Allotment_PlantPlot(void);
void Allotment_WaterPlot(void);
void Allotment_HarvestPlot(void);
void Allotment_GetExtra(void);
void Allotment_CheckMulch(void);
void Allotment_GetPlotMulch(void);
void Allotment_PushMulches(void);
void Allotment_DescribeMulch(void);
void Allotment_MulchRow(void);
void Allotment_GetLand(void);
void Allotment_GetReport(void);
void Allotment_GiveSpareSeeds(void);
void Allotment_CountGoodsToSell(void);
void Allotment_GetMarketNews(void);
void Allotment_Chat(void);
void Allotment_GetPerkNews(void);
void Allotment_CheckTreat(void);
void Allotment_TookTreat(void);
void Allotment_PushNeighbourMenu(void);
void Allotment_PushGifts(void);
void Allotment_GiveGift(void);
void Allotment_CheckOrder(void);
void Allotment_BringOrder(void);
void Allotment_GetOrder(void);
void Allotment_CheckStamps(void);
void Allotment_TookStampPrize(void);
void Allotment_PushSwaps(void);
void Allotment_SwapNeedsBerries(void);
void Allotment_Swap(void);
void Allotment_ShowHearts(void);
void Allotment_ShowAllHearts(void);
void Allotment_HideHearts(void);
void Allotment_GetFriendCount(void);
void Allotment_CanSleep(void);
void Allotment_Sleep(void);
void Allotment_CanUseKitchen(void);
void Allotment_CountRecipes(void);
void Allotment_GetFriendsFurniture(void);
void Allotment_GetOrdersFurniture(void);
void Allotment_PushGrindAmounts(void);
void Allotment_GrindWheat(void);
void Allotment_PushStallMenu(void);
void Allotment_GetStake(void);
void Allotment_BuyStake(void);
void Allotment_LearnFromStall(void);
void Allotment_CollectCut(void);
void Allotment_ComeToMarket(void);
void Allotment_AgreeCoOp(void);
void Allotment_BeatTycoon(void);
void Allotment_GetTycoon(void);
void Allotment_GetOpinion(void);
void Allotment_ChangeContract(void);
void Allotment_CheckContract(void);
void Allotment_CheckNextStep(void);
void Allotment_FindEvidence(void);
void Allotment_GetEvidence(void);
void Allotment_CheckCoOp(void);
void Allotment_CheckOutsold(void);
void Allotment_GetOutsold(void);
void Allotment_CheckFavour(void);
void Allotment_BringFavour(void);
void Allotment_DebugReset(void);
void Allotment_DebugSeeds(void);
void Allotment_DebugPlantAll(void);
void Allotment_DebugGrow(void);
void Allotment_DebugEmptyStore(void);
void Allotment_DebugFillStore(void);
void Allotment_DebugNextMarket(void);
void Allotment_DebugTired(void);
void Allotment_DebugPitch(void);
void Allotment_DebugFestival(void);
void Allotment_DebugHearts(void);
void Allotment_DebugOrders(void);
void Allotment_DebugMulch(void);
void Allotment_DebugStakes(void);
void Allotment_DebugRecipes(void);
void Allotment_DebugFinishJobs(void);
void Allotment_DebugAct(void);
void Allotment_DebugContract(void);
void Allotment_DebugGrip(void);

#endif // GUARD_ALLOTMENT_H
