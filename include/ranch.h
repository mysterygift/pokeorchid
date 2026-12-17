#ifndef GUARD_RANCH_H
#define GUARD_RANCH_H

#include "constants/ranch.h"

// Rules
struct BoxPokemon *Ranch_GetMon(u32 animal);
bool32 Ranch_IsHere(u32 animal);
bool32 Ranch_IsEgg(u32 animal);
u32 Ranch_GetWork(u32 species);
u32 Ranch_GetAnimalsWork(u32 animal);
u32 Ranch_CountHerd(void);
u32 Ranch_CountAnimals(void);
u32 Ranch_GetCapacity(void);
bool32 Ranch_HasWorker(u32 work);
bool32 Ranch_HasBuilding(u32 building);
bool32 Ranch_AreLessonsOver(void);
bool32 Ranch_IsSailorHere(void);
u32 Ranch_GetStars(u32 animal);
u32 Ranch_CheckMon(u32 slot);
u32 Ranch_LeaveMon(u32 slot);
u32 Ranch_CheckTake(u32 animal);
bool32 Ranch_TakeMon(u32 animal);
u32 Ranch_CareFor(u32 animal, u32 care);
u32 Ranch_Collect(u32 animal);
u32 Ranch_CollectAll(void);
bool32 Ranch_HasHerder(void);
u32 Ranch_AddFeed(u32 count);
u32 Ranch_FillBin(void);
u32 Ranch_BuyFeed(u32 count);
u32 Ranch_CheckRoad(void);
bool32 Ranch_IsRoadOpen(void);
u32 Ranch_BuyPaddock(bool32 loan);
u32 Ranch_PayOffLoan(void);
void Ranch_PayLoan(void);
bool32 Ranch_HandFeeds(u32 animal);
bool32 Ranch_HandBrushes(u32 animal, u32 friendship);
bool32 Ranch_BringPair(void);
void Ranch_DidQuest(u32 quest);
u32 Ranch_GetQuestState(void);
void Ranch_StartNextQuest(void);
u32 Ranch_GetNews(void);
u32 Ranch_GetRemark(u32 animal);
void Ranch_NewDay(u32 days);

// Breeding
bool32 Ranch_CanBreed(void);
u32 Ranch_CountNests(void);
u32 Ranch_GetNest(u32 nest);
u32 Ranch_GetParent(u32 nest, u32 which);
u32 Ranch_GetEgg(u32 nest);
u32 Ranch_GetPairOf(u32 animal);
bool32 Ranch_IsYoung(u32 animal);
u32 Ranch_CheckMate(u32 animal);
u32 Ranch_GetEggChance(u32 animal, u32 mate);
bool32 Ranch_SetPair(u32 nest, u32 animal, u32 mate);
void Ranch_SplitPair(u32 nest);
bool32 Ranch_LayEgg(u32 nest);
bool32 Ranch_IsEggReady(u32 animal);
bool32 Ranch_HatchEgg(u32 animal);
void Ranch_HatchedOnWalk(u32 laidAt);
u32 Ranch_GetBuildingPrice(u32 building);
bool32 Ranch_CanBuild(u32 building);
u32 Ranch_Build(u32 building);
u32 Ranch_CheckOrder(u32 animal);
u32 Ranch_GetOrderPays(void);
bool32 Ranch_SellToOrder(u32 animal);
void Ranch_NewOrder(void);

void Ranch_ChooseOutside(void);
void Ranch_GetPhoneReport(u8 *dest);
bool32 Ranch_TryRing(void);

// Saving: the PC's sectors aren't written by every kind of save (src/save.c)
void Ranch_Changed(void);
bool32 Ranch_IsUnsaved(void);
void Ranch_WasSaved(void);
void Ranch_ClearHerd(void);

// For the screens
void Ranch_GetName(u32 animal, u8 *dest);
const u8 *Ranch_GetProduceName(u32 work, u32 count);
u32 Ranch_GetWorkGood(u32 work);
u32 Ranch_GetWorkItem(u32 work);
bool32 Ranch_IsOutside(u32 animal);
void Ranch_ShowAnimals(void);
void Ranch_HerdChanged(void);
void Ranch_LineUp(const u16 *graphics);
void Ranch_PutOutAgain(void);
u32 Ranch_CountReady(u32 work);

// The map. Positions are the map grid's, MAP_OFFSET included
const u8 *Ranch_GetInteractedScript(s32 x, s32 y);
u32 Ranch_GetPlaceAt(s32 x, s32 y);
void Ranch_DrawRanch(void);
void Ranch_DrawEastEdge(void);
bool32 Ranch_IsAtSeam(void);

// callnative, from data/maps/PinestampRanch/scripts.pory and PinestampAllotments'
void Ranch_GetRoad(void);
void Ranch_OpenRoad(void);
void Ranch_PlaceObjects(void);
void Ranch_GetState(void);
void Ranch_GetQuest(void);
void Ranch_NextQuest(void);
void Ranch_CheckPair(void);
void Ranch_BringPairHere(void);
void Ranch_BuyPaddockHere(void);
void Ranch_GetLoan(void);
void Ranch_PayLoanHere(void);
void Ranch_GiveWeeksFeed(void);
void Ranch_GetAnimal(void);
void Ranch_PushCareMenu(void);
void Ranch_CareForHere(void);
void Ranch_GetTake(void);
void Ranch_TakeHere(void);
void Ranch_GetPlace(void);
void Ranch_GetFeed(void);
void Ranch_FillBinHere(void);
void Ranch_PushFeedAmounts(void);
void Ranch_BuyFeedHere(void);
void Ranch_CheckSpareFeed(void);
void Ranch_GetTip(void);
void Ranch_CheckCheese(void);
void Ranch_LearnHay(void);
void Ranch_GiveRug(void);
void Ranch_LearnCushions(void);
void Ranch_OpenHerdScreen(void);
void Ranch_OpenPairsScreen(void);
void Ranch_OpenOrderScreen(void);
void Ranch_OpenShowScreen(void);
void Ranch_CheckLesson(void);
void Ranch_HandsLeaveTown(void);
void Ranch_NoteLastLesson(void);
void Ranch_HireHere(void);
void Ranch_LetGoHere(void);
void Ranch_GetPersonHere(void);
void Ranch_GetHandHere(void);
void Ranch_CountHandsHere(void);
void Ranch_GetShedHere(void);
void Ranch_CollectAllHere(void);
void Ranch_CheckBuilding(void);
void Ranch_BuildHere(void);
void Ranch_GetEggHere(void);
void Ranch_TakeEggHere(void);
void Ranch_GetNameHere(void);
void Ranch_GetOrderHere(void);
void Ranch_SellToOrderHere(void);
void Ranch_DebugReset(void);
void Ranch_DebugOpen(void);
void Ranch_DebugFill(void);
void Ranch_DebugNextDay(void);
void Ranch_DebugHands(void);
void Ranch_DebugSailor(void);
void Ranch_DebugMarket(void);
void Ranch_DebugBreed(void);
void Ranch_DebugOrder(void);
void Ranch_DebugNextQuest(void);
void Ranch_DebugRing(void);

#endif // GUARD_RANCH_H
