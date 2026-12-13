#ifndef GUARD_CONSTANTS_ORCHARD_AVENUE_H
#define GUARD_CONSTANTS_ORCHARD_AVENUE_H

// Orchard Avenue: the shopping strip at Changu Airport (docs/orchid/orchard_avenue.md).
// The numbers to tune are in src/data/orchard_avenue.h.

#define ORCHARD_PLOT_COUNT          8
#define ORCHARD_MAX_LEVEL          60
#define ORCHARD_MAX_SHOP_RANK       8
#define ORCHARD_NAME_LENGTH        14
#define ORCHARD_SHOPPER_COUNT       4
#define ORCHARD_GREETING_COUNT      4

// Avenue levels that unlock something besides plots
#define ORCHARD_PERKS_LEVEL        10 // four shoppers, Lee heals the party, a new name and greeting
#define ORCHARD_FACES_LEVEL        15 // Gym Leaders visit
#define ORCHARD_NURSERY_LEVEL      25 // also needs FLAG_SYS_GAME_CLEAR
#define ORCHARD_DISCOUNT_LEVEL     30

// Shop types. The order is also the stalls' order in gTileset_OrchardAvenue (dev_scripts/orchard_avenue/build.py).
#define ORCHARD_SHOP_NONE           0 // an empty plot: the shutter
#define ORCHARD_SHOP_RAFFLE         1
#define ORCHARD_SHOP_SALON          2
#define ORCHARD_SHOP_DOJO           3
#define ORCHARD_SHOP_MARKET         4
#define ORCHARD_SHOP_FLORIST        5
#define ORCHARD_SHOP_ANTIQUES       6
#define ORCHARD_SHOP_CAFE           7
#define ORCHARD_SHOP_NURSERY        8
#define ORCHARD_SHOP_TYPE_COUNT     9

#define ORCHARD_PRICES_NORMAL       0
#define ORCHARD_PRICES_LOW          1
#define ORCHARD_PRICES_HIGH         2

// OrchardAvenue_GetState
#define ORCHARD_STATE_NEW           0 // Lee Commerce hasn't introduced himself
#define ORCHARD_STATE_OFFERED       1 // ... has, and the player turned him down
#define ORCHARD_STATE_OPEN          2

// What a shopper has to say (OrchardAvenue_GetShopperChat). All but the first three are about one of the shops.
#define ORCHARD_CHAT_DONE           0 // already spoken to
#define ORCHARD_CHAT_WANTS          1 // looking for a kind of shop
#define ORCHARD_CHAT_FACE           2 // a Gym Leader
#define ORCHARD_CHAT_LOVED          3 // in demand, and not dear
#define ORCHARD_CHAT_WORTH_IT       4 // in demand, and dear
#define ORCHARD_CHAT_BARGAIN        5 // cheap
#define ORCHARD_CHAT_NICE           6 // nothing special, so they mention what is in demand
#define ORCHARD_CHAT_TOO_DEAR       7 // dear, and not in demand
#define ORCHARD_CHAT_QUIET          8 // the kind of shop nobody wants at the moment, and not cheap
#define ORCHARD_CHAT_EMPTY          9 // low rank for the avenue's level
#define ORCHARD_CHAT_DUPLICATE     10 // another shop of the same kind, neither in demand
#define ORCHARD_CHAT_COUNT         11

// OrchardAvenue_Recommend
#define ORCHARD_ADVICE_RIGHT        0
#define ORCHARD_ADVICE_WRONG        1
#define ORCHARD_ADVICE_NONE_TRUE    2 // "we haven't got one", and there isn't
#define ORCHARD_ADVICE_NONE_FALSE   3 // ... but there is
#define ORCHARD_RECOMMEND_NONE      0 // the menu's "We haven't got one"

// What the player has heard about the trend
#define ORCHARD_HEARD_DEMAND_1      (1 << 0)
#define ORCHARD_HEARD_DEMAND_2      (1 << 1)
#define ORCHARD_HEARD_QUIET         (1 << 2)

// OrchardAvenue_UseService
#define ORCHARD_SERVICE_DONE        0
#define ORCHARD_SERVICE_NO_EFFECT   1
#define ORCHARD_SERVICE_IS_EGG      2
#define ORCHARD_SERVICE_NOT_EGG     3

// Extra rows in menus built by OrchardAvenue_Push*, after the plots or services
#define ORCHARD_MENU_OPEN_SHOP     50

#endif // GUARD_CONSTANTS_ORCHARD_AVENUE_H
