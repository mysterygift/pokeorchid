#ifndef GUARD_CONSTANTS_RANCH_H
#define GUARD_CONSTANTS_RANCH_H

// The Pinestamp ranch (Part 2 of docs/orchid/pinestamp_allotments.md). The numbers to tune are in src/data/ranch.h.

#define RANCH_HERD_COUNT            18   // gPokemonStoragePtr->herd. The PC's sectors have no room for more
#define RANCH_NONE                  0xFF // no animal
#define RANCH_PADDOCK_SIZE          6
#define RANCH_OUTSIDE_COUNT         6    // animals on the map at once
#define RANCH_OUTSIDE_SPECIES       4    // and how many kinds: each needs a palette and 3 KiB of sprite memory
#define RANCH_STARS_MAX             5

// gSaveBlock3Ptr->ranch.state. These are saved
#define RANCH_STATE_CLOSED          0 // rocks across the west road
#define RANCH_STATE_OPEN            1

// Ranch_CheckRoad
#define RANCH_ROAD_LAND             0 // the third piece of land is still overgrown
#define RANCH_ROAD_HEARTS           1 // Uncle Seng doesn't know the player well enough
#define RANCH_ROAD_READY            2 // he only has to be asked. Then his cousin Deng comes to run the ranch
#define RANCH_ROAD_OPEN             3

// What's been built, a bit each in gSaveBlock3Ptr->ranch.buildings. These are saved. Deng builds them all
#define RANCH_BUILDING_PADDOCK      0
#define RANCH_BUILDING_MILKING_SHED 1
#define RANCH_BUILDING_BUNKHOUSE    2
#define RANCH_BUILDING_PADDOCK2     3
#define RANCH_BUILDING_HATCHERY     4
#define RANCH_BUILDING_BIG_BARN     5
#define RANCH_BUILDING_SHOW_RING    6
#define RANCH_BUILDING_COUNT        7
// The town's projects are in the same field, after them
#define RANCH_PROJECT_LAMPS         8
#define RANCH_PROJECT_GARDEN        9
#define RANCH_PROJECT_DAY_CARE      10
#define RANCH_PROJECT_FIRST         RANCH_PROJECT_LAMPS
#define RANCH_PROJECT_COUNT         3

#define RANCH_TOWN_LEVELS           5
// What the levels do, besides how the town looks (src/data/ranch_town_map.h)
#define RANCH_TOWN_BUYS_MORE        3 // the stalls pay in full for 20 of each good
#define RANCH_TOWN_DAY_TRIPPERS     4
#define RANCH_TOWN_HARVEST          5 // and for 30

// What an animal does for its keep
#define RANCH_WORK_NONE             0 // not a ranch Pokémon
#define RANCH_WORK_WOOL             1
#define RANCH_WORK_MILK             2
#define RANCH_WORK_EGGS             3
#define RANCH_WORK_HONEY            4
#define RANCH_WORK_MUSHROOMS        5
#define RANCH_WORK_HAULAGE          6 // a driver's cart, from phase 10
#define RANCH_WORK_HERDING          7 // collects from the whole paddock
#define RANCH_WORK_SHOWS            8 // it does nothing else, and has an edge at them
#define RANCH_WORK_COMPANY          9 // Ditto: it makes nothing, and it's only here to breed
#define RANCH_WORK_COUNT            10

// Ranch_CheckMon: whether one of the party can be left
#define RANCH_CAN_COME              0
#define RANCH_NOT_AN_EGG            1
#define RANCH_NOT_FOR_RANCH         2
#define RANCH_HAS_MAIL              3
#define RANCH_LAST_TO_BATTLE        4
#define RANCH_NO_ROOM               5 // in the herd
#define RANCH_NO_PADDOCK            6

// Ranch_CheckTake: whether one of the herd can go back to the party
#define RANCH_CAN_GO                0
#define RANCH_PARTY_FULL            1
#define RANCH_STILL_DENGS           2 // Deng's pair of Wooloo, until they've been fed and brushed
#define RANCH_NOBODY_THERE          3

// Ranch_BuyPaddock
#define RANCH_BUY_DONE              0
#define RANCH_BUY_NO_MONEY          1
#define RANCH_BUY_NO_ROOM           2 // Ranch_BuyFeed: the bin's full

// Places with something to say, from Ranch_GetPlace
#define RANCH_PLACE_BARN            0
#define RANCH_PLACE_BIN             1
#define RANCH_PLACE_TROUGH          2
#define RANCH_PLACE_HAY             3
#define RANCH_PLACE_RAIN_BUTT       4
#define RANCH_PLACE_MARKER          5 // before there's a paddock
#define RANCH_PLACE_SHUT_BARN       6
#define RANCH_PLACE_BALE            7
#define RANCH_PLACE_SIGN            8 // by the gate
#define RANCH_PLACE_HATCHERY        9
#define RANCH_PLACE_NEST            10 // beside the hatchery. What's in it shows
#define RANCH_PLACE_HATCHERY_SIGN   11
#define RANCH_PLACE_BUNKHOUSE       12
#define RANCH_PLACE_BUNKHOUSE_SIGN  13
#define RANCH_PLACE_TROUGH2         14 // the second paddock's
#define RANCH_PLACE_HAY2            15
#define RANCH_PLACE_SIGN2           16
#define RANCH_PLACE_POND            17
#define RANCH_PLACE_BIG_BARN        18
#define RANCH_PLACE_BALES           19 // beside it
#define RANCH_PLACE_MILKING_SHED    20
#define RANCH_PLACE_CHURN           21 // either side of the milking shed
#define RANCH_PLACE_CHURN2          22
#define RANCH_PLACE_RING_SIGN       23
#define RANCH_PLACE_NONE            24

// Looking after one animal: Ranch_PushCareMenu
#define RANCH_CARE_FEED             0
#define RANCH_CARE_BRUSH            1
#define RANCH_CARE_COLLECT          2
#define RANCH_CARE_TAKE             3

// Ranch_CareFor
#define RANCH_CARE_DONE             0
#define RANCH_CARE_ALREADY          1
#define RANCH_CARE_NO_FEED          2
#define RANCH_CARE_NOTHING          3 // to collect
#define RANCH_CARE_STORE_FULL       4
#define RANCH_CARE_BAG_FULL         5

// Deng's lessons, the eight ranch quests. gSaveBlock3Ptr->ranch.quest is the one that's set: 0 before the first, and
// RANCH_QUEST_COUNT once they're all behind the player. questsDone has a bit for each thing that's ever been done
#define RANCH_QUEST_PADDOCK         1
#define RANCH_QUEST_CARE            2
#define RANCH_QUEST_PHONE           3
#define RANCH_QUEST_WOOL            4
#define RANCH_QUEST_FEED            5
#define RANCH_QUEST_BREED           6
#define RANCH_QUEST_HANDS           7
#define RANCH_QUEST_BOOKS           8
#define RANCH_QUEST_COUNT           9
#define RANCH_QUESTS_READY          RANCH_QUEST_COUNT // the first one that isn't in the game yet

// Ranch_GetQuest
#define RANCH_QUEST_NOT_SET         0
#define RANCH_QUEST_TO_DO           1
#define RANCH_QUEST_DONE            2
#define RANCH_QUESTS_OVER           3

// Ranch_GetNews: what Deng rings about, a bit each in gSaveBlock3Ptr->ranch.told. These are saved
#define RANCH_NEWS_NONE             0
#define RANCH_NEWS_FIRST_EGG        1
#define RANCH_NEWS_NO_FEED          2
#define RANCH_NEWS_STORE_FULL       3
#define RANCH_NEWS_PAIR_EGG         4 // laid by a pair, with somebody in it. The first egg above is one of Chansey's
#define RANCH_NEWS_SHORT            5 // the account can't pay a hand, or the loan
#define RANCH_NEWS_TOWN             6 // Pinestamp's gone up a level. Once for each
#define RANCH_NEWS_COUNT            7
#define RANCH_TOLD_SPARE_FEED       7 // in the same byte: Deng's had to lend the player some feed today

// Ranch_GetRemark: how an animal's doing, for whoever's looking at it
#define RANCH_REMARK_HUNGRY         0
#define RANCH_REMARK_READY          1
#define RANCH_REMARK_FULL           2 // it can't carry any more
#define RANCH_REMARK_HAPPY          3
#define RANCH_REMARK_WANTS_BRUSH    4
#define RANCH_REMARK_WANTS_FEED     5
#define RANCH_REMARK_FINE           6

// Ranch_GetTip: the most useful thing Deng can say
#define RANCH_TIP_NOBODY            0
#define RANCH_TIP_NO_FEED           1
#define RANCH_TIP_HUNGRY            2
#define RANCH_TIP_FULL              3
#define RANCH_TIP_LOW_FEED          4
#define RANCH_TIP_READY             5
#define RANCH_TIP_BRUSH             6
#define RANCH_TIP_ALL_WELL          7
#define RANCH_TIP_EGG_READY         8
#define RANCH_TIP_EGG               9
#define RANCH_TIP_AWAY              10 // a hand, until they can be paid
#define RANCH_TIP_SHOW              11 // there's one today
#define RANCH_TIP_SHOW_SOON         12 // or tomorrow
#define RANCH_TIP_SAILOR            13 // there's an old one at the gate

// The account's headings: gSaveBlock3Ptr->ranch.books. Only what the hands, the orders and the ranch itself do goes through the
// account. What the player sells or buys in person is their purse's
#define RANCH_BOOK_GOODS            0
#define RANCH_BOOK_PRODUCE          1
#define RANCH_BOOK_ORDERS           2
#define RANCH_BOOK_WAGES            3
#define RANCH_BOOK_UPKEEP           4
#define RANCH_BOOK_LOAN             5
#define RANCH_BOOK_COUNT            6
#define RANCH_ACCOUNT_LIMIT         9999999

#define RANCH_PAIR_COUNT            2

// What the herd's screens were closed for, in VAR_RESULT
#define RANCH_SCREEN_CLOSED         0
#define RANCH_SCREEN_HATCH          1 // VAR_0x8004 = the egg
#define RANCH_SCREEN_CHOSE          2 // VAR_0x8004 = who's going to the breeding order
#define RANCH_SCREEN_HIRE           3 // VAR_0x8004 = RANCH_PERSON_*, as it is for the next
#define RANCH_SCREEN_LET_GO         4
#define RANCH_SCREEN_CONTRACT       5 // VAR_0x8004 = which of the two
#define RANCH_SCREEN_PROJECT        6 // VAR_0x8004 = RANCH_PROJECT_*

// Ranch_CheckMate: whether one of the herd can be in a pair at all
#define RANCH_MATE_READY            0
#define RANCH_MATE_NOBODY           1 // nobody there, or an egg
#define RANCH_MATE_DENGS            2
#define RANCH_MATE_YOUNG            3 // it hasn't started work yet
#define RANCH_MATE_TAKEN            4 // it's in a pair

// Ranch_GetNest: how a pair's nest is
#define RANCH_NEST_NONE             0 // there isn't one: breeding hasn't begun, or it's the second and there's no hatchery
#define RANCH_NEST_EMPTY            1 // no pair and no egg
#define RANCH_NEST_PAIR             2
#define RANCH_NEST_EGG              3 // it'll hatch tomorrow
#define RANCH_NEST_READY            4 // it'll hatch as soon as anybody looks

// Ranch_CheckOrder: whether one of the herd will do for the breeding order
#define RANCH_ORDER_FITS            0
#define RANCH_ORDER_NONE            1 // nobody's asking, or nobody's there
#define RANCH_ORDER_EGG             2
#define RANCH_ORDER_OTHER_KIND      3
#define RANCH_ORDER_NOT_BRED        4 // it didn't hatch from an egg
#define RANCH_ORDER_STARS           5 // too few
#define RANCH_ORDER_PAIRED          6
#define RANCH_ORDER_ITEM            7 // it's holding something
#define RANCH_ORDER_PRODUCE         8 // there's something to collect first

// A day at the show ring
#define RANCH_SHOW_ENTRIES          4
#define RANCH_SHOW_PLAYER           1 // second from the left

// RanchShow_Check: whether one of the herd can be entered. The first two can
#define RANCH_SHOW_READY            0
#define RANCH_SHOW_NOT_BRUSHED      1 // it'll lose marks
#define RANCH_SHOW_HUNGRY           2
#define RANCH_SHOW_YOUNG            3
#define RANCH_SHOW_DENGS            4
#define RANCH_SHOW_NOBODY           5

// RanchShow_GetHere
#define RANCH_SHOW_STATE_OPEN       0
#define RANCH_SHOW_STATE_ENTERED    1 // one entry each
#define RANCH_SHOW_STATE_OVER       2

#define RANCH_HAND_COUNT            3 // at once, with the bunkhouse

// Who's for hire. These are saved
#define RANCH_PERSON_NONE           0
#define RANCH_PERSON_HANA           1
#define RANCH_PERSON_IKHWAN         2
#define RANCH_PERSON_BOON           3
#define RANCH_PERSON_WEI_JIE        4
#define RANCH_PERSON_SU_LING        5
#define RANCH_PERSON_TAN            6
#define RANCH_PERSON_COUNT          6 // without RANCH_PERSON_NONE

// What a hand does. These are saved. There's room for three more
#define RANCH_JOB_NONE              0
#define RANCH_JOB_FIELD             1 // a tick per bed
#define RANCH_JOB_STOCK             2
#define RANCH_JOB_STALL             3
#define RANCH_JOB_DRIVER            4 // to Changu Airport's cargo hall, with a Ponyta or a Mudbray. The ticks are the stall keeper's
#define RANCH_JOB_COUNT             5

#define RANCH_TICK_COUNT            4

// What a stock hand sees to
#define RANCH_STOCK_FEED            0
#define RANCH_STOCK_BRUSH           1
#define RANCH_STOCK_COLLECT         2

// What a stall keeper sells
#define RANCH_STALL_CROPS           0
#define RANCH_STALL_MADE            1
#define RANCH_STALL_PRODUCE         2
#define RANCH_STALL_KEEP_TEN        3 // or rather doesn't

// These are saved
#define RANCH_WAGE_LOW              0
#define RANCH_WAGE_FAIR             1
#define RANCH_WAGE_GENEROUS         2
#define RANCH_WAGE_COUNT            3

// Ranch_Hire
#define RANCH_HIRE_DONE             0
#define RANCH_HIRE_NO_MONEY         1 // in the account, for the first wage
#define RANCH_HIRE_NO_ROOM          2 // there are as many as there can be
#define RANCH_HIRE_ALREADY          3
#define RANCH_CONTRACT_COUNT        2

// struct RanchContract's buyer: 0 = there isn't one, then the five stalls (ALLOTMENT_BUYER_* plus one). These are saved
#define RANCH_CONTRACT_SCHOOL       6

// RanchTown_TakeCrops
#define RANCH_GARDEN_NONE           0 // there's no garden, or they've had today's
#define RANCH_GARDEN_CROPS          1
#define RANCH_GARDEN_STORE_FULL     2

// RanchTown_GetCargoHere
#define RANCH_CARGO_CLOSED          0 // the ranch isn't open yet, so nobody here has heard of the player
#define RANCH_CARGO_FULL            1
#define RANCH_CARGO_ROOM            2

#endif // GUARD_CONSTANTS_RANCH_H
