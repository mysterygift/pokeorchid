#ifndef GUARD_CONSTANTS_ORCHARD_AVENUE_H
#define GUARD_CONSTANTS_ORCHARD_AVENUE_H

// Orchard Avenue: the shopping strip in the Changu Airport terminal (docs/orchid/orchard_avenue.md).

#define ORCHARD_PLOT_COUNT          8
#define ORCHARD_MAX_LEVEL          60
#define ORCHARD_MAX_SHOP_RANK       8
#define ORCHARD_NAME_LENGTH        14
#define ORCHARD_NURSERY_LEVEL      25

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

#endif // GUARD_CONSTANTS_ORCHARD_AVENUE_H
