#ifndef GUARD_SHOP_H
#define GUARD_SHOP_H

extern struct ItemSlot gMartPurchaseHistory[3];

// Goods that aren't items, for the Mart's screen: what it has to ask about them. An `id` is whatever the shop likes that fits in a u16
#define SHOP_GOODS_MAX 64 // on one list
#define SHOP_CARD_LENGTH 128

enum ShopArrow
{
    SHOP_ARROW_NONE,
    SHOP_ARROW_UP,
    SHOP_ARROW_DOWN,
};

enum ShopLine
{
    SHOP_SAYS_HOW_MANY,
    SHOP_SAYS_SURE,
    SHOP_SAYS_DONE,
    SHOP_SAYS_SHORT,    // of money
    SHOP_SAYS_FULL,     // no room for any more
};

struct ShopGoods
{
    bool8 selling;                                  // the player is
    bool8 oneOnly;                                  // never asks how many
    bool8 furnitureShelf;                           // behind the counter, instead of farm goods
    u16 wholeLot;                                   // the id that stands for everything on the list, if there is one. It has no icon, and one price
    const u8 *quit;                                 // CANCEL's description
    u32 (*getList)(u16 *ids);                       // returns how many. None, after something's been bought or sold, closes the shop
    const u8 *(*getName)(u32 id);
    u32 (*getPrice)(u32 id, u32 count);             // of all of them together
    u32 (*getMost)(u32 id);                         // that can be bought or sold now. 0 if there isn't the money
    bool32 (*isFull)(u32 id);                       // or NULL
    u32 (*getHave)(u32 id);                         // how many the player has, or NULL if it isn't worth saying
    u32 (*getArrow)(u32 id);                        // SHOP_ARROW_*, or NULL
    u32 (*createIcon)(u32 id, u16 tag, s16 x, s16 y); // its middle. Returns the sprite
    void (*describe)(u8 *dest, u32 id);             // up to three lines, 220 wide and SHOP_CARD_LENGTH altogether
    void (*say)(u8 *dest, u32 line, u32 id, u32 count, u32 price); // two lines, 216 wide
    bool32 (*trade)(u32 id, u32 count);             // moves the money and the goods. FALSE if it can't
};

void OpenGoodsShop(const struct ShopGoods *goods);
void CreatePokemartMenu(const u16 *itemsForSale);
void CreateDecorationShop1Menu(const u16 *itemsForSale);
void CreateDecorationShop2Menu(const u16 *itemsForSale);
void CB2_ExitSellMenu(void);

#endif // GUARD_SHOP_H
