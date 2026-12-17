#ifndef GUARD_CONSTANTS_ALLOTMENT_H
#define GUARD_CONSTANTS_ALLOTMENT_H

// The Pinestamp allotments (docs/orchid/pinestamp_allotments.md). The numbers to tune are in src/data/allotment.h.

#define ALLOTMENT_BED_COUNT          4 // the first is the player's from the start, and the others are under the brush
#define ALLOTMENT_PLOTS_PER_BED     12 // two rows of six
#define ALLOTMENT_PLOT_COUNT        (ALLOTMENT_BED_COUNT * ALLOTMENT_PLOTS_PER_BED)
#define ALLOTMENT_GOOD_CAPACITY     48 // kinds of goods and seeds the save has room for
#define ALLOTMENT_SEED_CAPACITY     16

// What the farm store holds. Crops come first, and a crop's number is also its seeds'.
// These are saved: add new ones at the end.
#define ALLOTMENT_GOOD_NONE          0
#define ALLOTMENT_GOOD_CARROTS       1
#define ALLOTMENT_GOOD_PAK_CHOI      2
#define ALLOTMENT_GOOD_CABBAGES      3
#define ALLOTMENT_GOOD_PUMPKINS      4
#define ALLOTMENT_GOOD_STRAWBERRIES  5
#define ALLOTMENT_GOOD_WHEAT         6
#define ALLOTMENT_GOOD_SWEETCORN     7
#define ALLOTMENT_GOOD_TOMATOES      8
#define ALLOTMENT_GOOD_EGGANT_BERRIES 9
#define ALLOTMENT_CROP_COUNT        10 // ALLOTMENT_GOOD_NONE included
#define ALLOTMENT_GOOD_STRAW        10
#define ALLOTMENT_GOOD_VEG_BOX      11
#define ALLOTMENT_GOOD_PICKLES      12
#define ALLOTMENT_GOOD_BASKET       13
#define ALLOTMENT_GOOD_FLOUR          14
#define ALLOTMENT_GOOD_BREAD          15
#define ALLOTMENT_GOOD_PUMPKIN_TART   16
#define ALLOTMENT_GOOD_STRAWBERRY_JAM 17
#define ALLOTMENT_GOOD_BERRY_JAM      18
#define ALLOTMENT_GOOD_CORN_KUEH      19
#define ALLOTMENT_GOOD_SAMBAL         20
#define ALLOTMENT_GOOD_RICE           21 // from the terraces. A crop, but not one that's sown in the beds: it has no seeds and the market's whims leave it alone
#define ALLOTMENT_GOOD_RICE_FLOUR     22
#define ALLOTMENT_GOOD_RICE_DUMPLINGS 23
#define ALLOTMENT_GOOD_PUMPKIN_KUEH   24
#define ALLOTMENT_GOOD_WOOL           25 // from the ranch (src/ranch.c), and so are the next two
#define ALLOTMENT_GOOD_MILK           26
#define ALLOTMENT_GOOD_EGGS           27
#define ALLOTMENT_GOOD_FEED           28 // for the ranch
#define ALLOTMENT_GOOD_CHEESE         29
#define ALLOTMENT_GOOD_CUSHION        30
#define ALLOTMENT_GOOD_NASI_LEMAK     31
#define ALLOTMENT_GOOD_COUNT          32

// What mulch adds to a harvest
#define ALLOTMENT_EXTRA_NONE         0
#define ALLOTMENT_EXTRA_SAVED_SEEDS  1
#define ALLOTMENT_EXTRA_SEEDS        2
#define ALLOTMENT_EXTRA_CROP         3
#define ALLOTMENT_EXTRA_GROWS_AGAIN  4

#define ALLOTMENT_STAGE_SEEDLING     0
#define ALLOTMENT_STAGE_YOUNG        1
#define ALLOTMENT_STAGE_RIPE         2

// Who's buying. Each takes different goods (src/data/allotment.h)
#define ALLOTMENT_BUYER_GREENGROCER  0
#define ALLOTMENT_BUYER_BAKER        1
#define ALLOTMENT_BUYER_HONEY        2
#define ALLOTMENT_BUYER_FLORIST      3
#define ALLOTMENT_BUYER_KUEH         4
#define ALLOTMENT_BUYER_MERCHANT      5 // the seed merchant: any day, anything, half price
#define ALLOTMENT_BUYER_TYCOON        6 // Grand Table, from a player who's signed its contract: crops only, and so many of each
#define ALLOTMENT_BUYER_KITCHEN       7 // the Grand Juran Hotel's, once the tycoon's gone: anything you can eat, and a few goods in all each market
#define ALLOTMENT_BUYER_PITCH         8 // the shoppers at the player's own stall, once the tycoon's gone: anything, for the best price any of the stalls pays
#define ALLOTMENT_BUYER_CARGO         9 // Changu Airport's cargo hall, once the ranch is open: a quarter more than that, and so many goods in all each market
#define ALLOTMENT_BUYER_COUNT        10

#define ALLOTMENT_SELL_EVERYTHING   64 // in the list of goods to sell

// The stalls the player can buy into. These are saved: gSaveBlock3Ptr->allotment.stakes has an ALLOTMENT_STAKE_* for each
#define ALLOTMENT_STALL_BAKERY       0
#define ALLOTMENT_STALL_HONEY        1
#define ALLOTMENT_STALL_KUEH         2
#define ALLOTMENT_STALL_GREENGROCER  3
#define ALLOTMENT_STALL_COUNT        4

#define ALLOTMENT_STAKE_NONE         0
#define ALLOTMENT_STAKE_PARTNER      1 // the use of the kitchen, better prices and a recipe
#define ALLOTMENT_STAKE_CO_OWNER     2 // a cut of every market's takings, and the stall's best recipe
#define ALLOTMENT_STAKE_COUNT        3

// Allotment_PushAmounts: how the buyer feels about what's on offer
#define ALLOTMENT_MOOD_NORMAL        0
#define ALLOTMENT_MOOD_WANTED        1
#define ALLOTMENT_MOOD_GLUT          2
#define ALLOTMENT_MOOD_ENOUGH        3 // they've had plenty of these today, and pay less

// What can be made. These are saved too
#define ALLOTMENT_RECIPE_NONE        0
#define ALLOTMENT_RECIPE_VEG_BOX     1
#define ALLOTMENT_RECIPE_PICKLES     2
#define ALLOTMENT_RECIPE_BASKET      3
#define ALLOTMENT_RECIPE_FLOUR       4
#define ALLOTMENT_RECIPE_BREAD       5
#define ALLOTMENT_RECIPE_PUMPKIN_TART 6
#define ALLOTMENT_RECIPE_STRAWBERRY_JAM 7
#define ALLOTMENT_RECIPE_CORN_KUEH   8
#define ALLOTMENT_RECIPE_SAMBAL      9
#define ALLOTMENT_RECIPE_BERRY_JAM  10
#define ALLOTMENT_RECIPE_KAYA_TOAST 11
#define ALLOTMENT_RECIPE_RICE_FLOUR 12
#define ALLOTMENT_RECIPE_RICE_DUMPLINGS 13
#define ALLOTMENT_RECIPE_PUMPKIN_KUEH 14
#define ALLOTMENT_RECIPE_FEED       15
#define ALLOTMENT_RECIPE_HAY        16 // more feed from the same wheat. Deng teaches it
#define ALLOTMENT_RECIPE_CHEESE     17
#define ALLOTMENT_RECIPE_CUSHION    18
#define ALLOTMENT_RECIPE_NASI_LEMAK 19 // Uncle Seng teaches this one
#define ALLOTMENT_RECIPE_COUNT      20

// Where it's made
#define ALLOTMENT_MAKER_TABLE        0 // in the cottage
#define ALLOTMENT_MAKER_MILL         1 // in the barn
#define ALLOTMENT_MAKER_KITCHEN      2 // at any stall the player has bought into, or in the cottage

#define ALLOTMENT_JOB_COUNT          4 // at once
#define ALLOTMENT_JOB_MAX            5 // of one thing

// Mixing
#define ALLOTMENT_MIX_MAX            3 // things at once, the same or different

// and where it could be made, if it's something new
#define ALLOTMENT_MIX_NOWHERE        0
#define ALLOTMENT_MIX_AT_A_STALL     1
#define ALLOTMENT_MIX_AT_HOME        2

// Allotment_MixGoods
#define ALLOTMENT_MIX_MISS           0
#define ALLOTMENT_MIX_CLOSE          1 // the right things, but not the right number of each
#define ALLOTMENT_MIX_KNOWN          2
#define ALLOTMENT_MIX_LEARNT         3

// Allotment_GetMarketNews
#define ALLOTMENT_MARKET_TODAY       0
#define ALLOTMENT_MARKET_TOMORROW    1
#define ALLOTMENT_MARKET_LATER       2

// The overgrown land, a bit each in gSaveBlock3Ptr->allotment.land. These are saved
#define ALLOTMENT_LAND_NONE          0
#define ALLOTMENT_LAND_BRUSH         1 // bed 2. A Pokémon that knows Cut
#define ALLOTMENT_LAND_YARD          2 // the upper yard. A Scyther
#define ALLOTMENT_LAND_ROCKS         3 // bed 3. A Scizor
#define ALLOTMENT_LAND_TREES         4 // bed 4. A Scizor at level 50
#define ALLOTMENT_LAND_ROCKFALL      5 // the north path, and the terraces at the end of it. All eight neighbours
#define ALLOTMENT_LAND_COUNT         6

// Allotment_FindHelper
#define ALLOTMENT_HELPER_NONE        0
#define ALLOTMENT_HELPER_READY       1
#define ALLOTMENT_HELPER_TOO_LOW     2

// The rice terraces (PinestampTerraces). Counted from the bottom up, the way they're rebuilt
#define ALLOTMENT_TERRACE_COUNT      4
#define ALLOTMENT_PADDY_COUNT        (ALLOTMENT_TERRACE_COUNT * 2) // one each side of the stair, the left one first

// Allotment_GetPaddyStage. Each rice block in the tileset is a row of these
#define ALLOTMENT_PADDY_BARE         0
#define ALLOTMENT_PADDY_SEEDLINGS    1
#define ALLOTMENT_PADDY_YOUNG        2
#define ALLOTMENT_PADDY_RIPE         3
#define ALLOTMENT_PADDY_STORE_FULL   4 // Allotment_CheckPaddy: ripe, but there's no room for it

// Allotment_CheckNorthPath
#define ALLOTMENT_PATH_SHUT          0
#define ALLOTMENT_PATH_READY         1 // everybody's ready to help
#define ALLOTMENT_PATH_OPEN          2

// What money improves, a bit each in gSaveBlock3Ptr->allotment.upgrades. These are saved
#define ALLOTMENT_UPGRADE_SCARECROW  0 // nothing nibbles the crops
#define ALLOTMENT_UPGRADE_SHED       1 // waters a row at a time
#define ALLOTMENT_UPGRADE_COMPOST    2 // crops grow faster
#define ALLOTMENT_UPGRADE_BARN       3 // the store holds more
#define ALLOTMENT_UPGRADE_SPRINKLERS 4 // the beds water themselves
#define ALLOTMENT_UPGRADE_GREENHOUSE 5 // seeds start as young plants
#define ALLOTMENT_UPGRADE_TRACTOR    6 // sows and harvests a bed at a time
#define ALLOTMENT_UPGRADE_KITCHEN    7 // in the cottage (src/cottage.c), and so is the next
#define ALLOTMENT_UPGRADE_EXTENSION  8
#define ALLOTMENT_UPGRADE_COUNT      9

// Allotment_PushUpgrades
#define ALLOTMENT_UPGRADES_FOR_SALE  0
#define ALLOTMENT_UPGRADES_NO_LAND   1 // more land would make room for something
#define ALLOTMENT_UPGRADES_ALL_DONE  2

// Who sells furniture for the cottage
#define ALLOTMENT_SHOP_CARVER        0
#define ALLOTMENT_SHOP_FLORIST       1

// Uncle Seng's lessons, the five farm quests. gSaveBlock3Ptr->allotment.lesson is the one he's set: 0 before the first,
// ALLOTMENT_LESSON_COUNT after the last. lessonsDone has a bit for each thing the player has ever done
#define ALLOTMENT_LESSON_SOW         1
#define ALLOTMENT_LESSON_WATER       2
#define ALLOTMENT_LESSON_HARVEST     3
#define ALLOTMENT_LESSON_MAKE        4
#define ALLOTMENT_LESSON_SELL        5
#define ALLOTMENT_LESSON_COUNT       6

// Allotment_GetLesson
#define ALLOTMENT_LESSON_NOT_SET     0 // a farm from before there were lessons
#define ALLOTMENT_LESSON_TO_DO       1
#define ALLOTMENT_LESSON_DONE        2
#define ALLOTMENT_LESSONS_OVER       3

// Places with something to say, from Allotment_GetPlace
#define ALLOTMENT_PLACE_BED2_MARKER  0
#define ALLOTMENT_PLACE_BED3_MARKER  1
#define ALLOTMENT_PLACE_BARN_SPOT    2
#define ALLOTMENT_PLACE_GREENHOUSE_SPOT 3
#define ALLOTMENT_PLACE_SHED         4
#define ALLOTMENT_PLACE_COMPOST      5
#define ALLOTMENT_PLACE_BARN         6
#define ALLOTMENT_PLACE_GREENHOUSE   7
#define ALLOTMENT_PLACE_PUMP         8
#define ALLOTMENT_PLACE_SCARECROW    9
#define ALLOTMENT_PLACE_WEST_ROAD   10
#define ALLOTMENT_PLACE_TRACTOR     11
#define ALLOTMENT_PLACE_NONE        12

// gSaveBlock3Ptr->allotment.state
#define ALLOTMENT_STATE_NEW          0
#define ALLOTMENT_STATE_OFFERED      1 // Uncle Seng has offered the player the bed
#define ALLOTMENT_STATE_STARTED      2 // and they've said yes

// Allotment_CheckPlot
#define ALLOTMENT_PLOT_NOT_YOURS     0
#define ALLOTMENT_PLOT_NO_SEEDS      1
#define ALLOTMENT_PLOT_BARE          2
#define ALLOTMENT_PLOT_DRY           3
#define ALLOTMENT_PLOT_WET           4
#define ALLOTMENT_PLOT_RIPE          5
#define ALLOTMENT_PLOT_STORE_FULL    6 // ripe, but there's no room for it

// Allotment_GetReport: the most useful thing Uncle Seng can say
#define ALLOTMENT_REPORT_RIPE        0
#define ALLOTMENT_REPORT_DRY         1
#define ALLOTMENT_REPORT_NO_SEEDS    2 // nothing growing and nothing to sow
#define ALLOTMENT_REPORT_EMPTY       3 // nothing growing
#define ALLOTMENT_REPORT_GROWING     4
#define ALLOTMENT_REPORT_RICE        5 // the rice is ready, and nothing in the beds is

// Allotment_BuySeeds
#define ALLOTMENT_BUY_DONE           0
#define ALLOTMENT_BUY_NO_MONEY       1
#define ALLOTMENT_BUY_NO_ROOM        2

// The people who get to know the player. These are saved: add new ones at the end
#define ALLOTMENT_RESIDENT_SENG      0
#define ALLOTMENT_RESIDENT_COLLECTOR 1 // PinestampTown_House1
#define ALLOTMENT_RESIDENT_FAMILY    2 // PinestampTown_House2
#define ALLOTMENT_RESIDENT_CARVER    3 // PinestampTown_House3
#define ALLOTMENT_RESIDENT_BAKER     4
#define ALLOTMENT_RESIDENT_BEEKEEPER 5
#define ALLOTMENT_RESIDENT_MILLER    6 // at the farm gate, with the next
#define ALLOTMENT_RESIDENT_MERCHANT  7
#define ALLOTMENT_RESIDENT_COUNT     8

#define ALLOTMENT_FRIENDSHIP_MAX   100
#define ALLOTMENT_HEART_COUNT        5
#define ALLOTMENT_CHAT_COUNT         3 // things each of them has to say, a day each

// What friends do for the player, from a certain number of hearts (sPerks in src/data/allotment.h).
// A bit each in gSaveBlock3Ptr->allotment.perksHeard, so they're saved
#define ALLOTMENT_PERK_NONE          0
#define ALLOTMENT_PERK_PHONE         1 // Uncle Seng can be called on the Rotom Phone
#define ALLOTMENT_PERK_STAMPS        2 // orders earn stamps, and stamps earn prizes
#define ALLOTMENT_PERK_STAMPS_DOUBLE 3
#define ALLOTMENT_PERK_HEIRLOOM      4 // one more from each plot of the easy crops
#define ALLOTMENT_PERK_HEIRLOOM_ALL  5 // and of the others
#define ALLOTMENT_PERK_TABLE         6 // a better work table. The mill and the kitchens are no faster
#define ALLOTMENT_PERK_TOAST         7 // Kaya Toast, once a day
#define ALLOTMENT_PERK_HONEY         8 // a Combee in the berry patch, with Honey once a day
#define ALLOTMENT_PERK_MILLER_SWAPS  9 // better swaps
#define ALLOTMENT_PERK_SEEDS        10 // the seed merchant sells three more kinds
#define ALLOTMENT_PERK_SEEDS_ALL    11 // and the last three, and gives better swaps
#define ALLOTMENT_PERK_SEEDS_CHEAP  12 // for less
#define ALLOTMENT_PERK_MILLER_FLOUR 13 // the miller keeps less of it
#define ALLOTMENT_PERK_COUNT        14

// Allotment_PushNeighbourMenu
#define ALLOTMENT_TALK_GIFT          0
#define ALLOTMENT_TALK_ORDER         1
#define ALLOTMENT_TALK_BUY           2
#define ALLOTMENT_TALK_SELL          3
#define ALLOTMENT_TALK_SWAP          4
#define ALLOTMENT_TALK_STAMPS        5
#define ALLOTMENT_TALK_IMPROVE       6
#define ALLOTMENT_TALK_LAND          7
#define ALLOTMENT_TALK_HELP          8
#define ALLOTMENT_TALK_GRIND         9
#define ALLOTMENT_TALK_KITCHEN      10
#define ALLOTMENT_TALK_STAKE        11
#define ALLOTMENT_TALK_FURNITURE    12
#define ALLOTMENT_TALK_FAVOUR       13 // something to make up for, from a player who signed with Grand Table
#define ALLOTMENT_TALK_COUNT        14

// Allotment_GiveGift
#define ALLOTMENT_GIFT_CROP          0
#define ALLOTMENT_GIFT_MADE          1
#define ALLOTMENT_GIFT_FAVOURITE     2

#define ALLOTMENT_ORDER_COUNT        3 // on the notice board at once

// Allotment_Swap
#define ALLOTMENT_SWAP_DONE          0
#define ALLOTMENT_SWAP_NOT_ENOUGH    1
#define ALLOTMENT_SWAP_NO_ROOM       2

// ---- Grand Table, the tycoon's stall (docs/orchid/pinestamp_tycoon.md) ----
// His name is in one place, TRAINER_GRAND_TABLE in src/data/trainers.party. Scripts buffer it from there

// gSaveBlock3Ptr->allotment.act. These are saved, and only go up. Each one starts as the player comes to a market, but the
// last two
#define ALLOTMENT_ACT_NONE           0
#define ALLOTMENT_ACT_OFFER          1 // he's at the market, with a contract for the player
#define ALLOTMENT_ACT_UNDERCUT       2 // Grand Table trades at every market from here on, until he's beaten
#define ALLOTMENT_ACT_SQUEEZE        3 // he's after the bakery and the allotments. There's evidence to be found
#define ALLOTMENT_ACT_CO_OP          4 // the stalls have agreed to join up at the next market
#define ALLOTMENT_ACT_OVER           5 // he's been beaten, and gone back to Juran City

// gSaveBlock3Ptr->allotment.contract. Saved too
#define ALLOTMENT_CONTRACT_NONE      0 // he hasn't asked yet
#define ALLOTMENT_CONTRACT_REFUSED   1
#define ALLOTMENT_CONTRACT_SIGNED    2
#define ALLOTMENT_CONTRACT_ENDED     3 // by the player. He doesn't ask again, and three people want a favour

// gSaveBlock3Ptr->allotment.evidence. And saved
#define ALLOTMENT_EVIDENCE_NONE      0
#define ALLOTMENT_EVIDENCE_TOLD      1 // of the crates by the trucks at Changu Airport
#define ALLOTMENT_EVIDENCE_SEEN      2

#define ALLOTMENT_GRIP_MAX         100
// What his grip does, and everything from the ones before it
#define ALLOTMENT_GRIP_NONE          0
#define ALLOTMENT_GRIP_FEWER         1 // stalls take fewer of each good at full price
#define ALLOTMENT_GRIP_SHUT          2 // the kueh cart doesn't open, and stakes pay half
#define ALLOTMENT_GRIP_DIRE          3 // the baker's ready to sell up
#define ALLOTMENT_GRIP_COUNT         4

// Allotment_GetOpinion: what one of the neighbours has to say about him, once each
#define ALLOTMENT_OPINION_NONE       0
#define ALLOTMENT_OPINION_FIRST      1
#define ALLOTMENT_OPINION_DIRE       2
#define ALLOTMENT_OPINION_AFTER      3

#define ALLOTMENT_FAVOUR_COUNT       3

// Allotment_GetNextStep: what's left to do before the showdown
#define ALLOTMENT_STEP_NONE          0 // he isn't here, or there's nothing to be done about him yet
#define ALLOTMENT_STEP_FIND_OUT      1 // somebody knows something
#define ALLOTMENT_STEP_AIRPORT       2
#define ALLOTMENT_STEP_CONTRACT      3 // the player's still signed up with him
#define ALLOTMENT_STEP_FAVOURS       4
#define ALLOTMENT_STEP_READY         5
#define ALLOTMENT_STEP_CO_OP         6 // it's all agreed

// ---- The screens ----
// Allotment_OpenScreen
#define ALLOTMENT_SCREEN_STORE       0
#define ALLOTMENT_SCREEN_MAKE        1 // anywhere: VAR_0x8006 = ALLOTMENT_MAKER_*
#define ALLOTMENT_SCREEN_PITCH       2
#define ALLOTMENT_SCREEN_SHOW        3

// ---- The player's pitch, where the tycoon's stall was ----
#define ALLOTMENT_PITCH_GOODS        3 // different ones on it at once

#define ALLOTMENT_PRICE_LOW          0
#define ALLOTMENT_PRICE_FAIR         1
#define ALLOTMENT_PRICE_HIGH         2
#define ALLOTMENT_PRICE_COUNT        3

// Allotment_NextShopper: what they make of it
#define ALLOTMENT_SHOPPER_NONE       0 // there's nobody left today, or nothing left to sell them
#define ALLOTMENT_SHOPPER_BUYS       1
#define ALLOTMENT_SHOPPER_HAGGLES    2
#define ALLOTMENT_SHOPPER_LEAVES     3

// Allotment_CheckPitch
#define ALLOTMENT_PITCH_NONE         0 // it isn't the player's
#define ALLOTMENT_PITCH_EMPTY        1 // nothing in the store to put on it
#define ALLOTMENT_PITCH_DONE         2 // everybody's been, for today
#define ALLOTMENT_PITCH_READY        3

#define ALLOTMENT_SHOPPER_LINES      4 // ways of putting each thing they say

// ---- The harvest festival ----
// Allotment_GetFestival
#define ALLOTMENT_FESTIVAL_NONE      0
#define ALLOTMENT_FESTIVAL_STAKES    1 // the tycoon's gone, and all it needs is for the player to own a share of every stall
#define ALLOTMENT_FESTIVAL_PLANNED   2
#define ALLOTMENT_FESTIVAL_TODAY     3

// The Harvest Show has one class each time
#define ALLOTMENT_SHOW_GROWN         0
#define ALLOTMENT_SHOW_COOKED        1
#define ALLOTMENT_SHOW_JARS          2
#define ALLOTMENT_SHOW_COUNT         3

#define ALLOTMENT_ROSETTE_FIRST      0
#define ALLOTMENT_ROSETTE_SECOND     1
#define ALLOTMENT_ROSETTE_THIRD      2
#define ALLOTMENT_ROSETTE_COUNT      3

// Goldeen scooping: what a bowl's worth
#define ALLOTMENT_SCOOP_PRICE        300
#define ALLOTMENT_SCOOP_NOTHING      0
#define ALLOTMENT_SCOOP_SMALL        1
#define ALLOTMENT_SCOOP_GOOD         2
#define ALLOTMENT_SCOOP_BEST         3 // one of the Goldeen

#endif // GUARD_CONSTANTS_ALLOTMENT_H
