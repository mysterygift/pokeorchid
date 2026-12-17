#ifndef GUARD_FARM_SHOP_H
#define GUARD_FARM_SHOP_H

struct ShopGoods;

// What the Mart's screen asks about each of them (src/shop.c)
extern const struct ShopGoods gFarmShop_Seeds;
extern const struct ShopGoods gFarmShop_Furniture;
extern const struct ShopGoods gFarmShop_Feed;
extern const struct ShopGoods gFarmShop_Sell;

void FarmShop_SetPerson(u32 person);

// callnative, after fading to black, then waitstate. VAR_0x8004 = who's buying or selling (ALLOTMENT_BUYER_* or ALLOTMENT_SHOP_*)
void FarmShop_OpenSeeds(void);
void FarmShop_OpenFurniture(void);
void FarmShop_OpenFeed(void);
void FarmShop_OpenSell(void);

#endif // GUARD_FARM_SHOP_H
