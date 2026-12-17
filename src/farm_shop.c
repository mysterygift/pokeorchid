// Buying and selling at Pinestamp, on the Mart's screen (src/shop.c): seeds, furniture for the cottage, feed for the ranch, and
// whatever the farm makes. None of them are items, so this is what the screen needs to know about each.
// The rules are in src/allotment.c and src/ranch.c, and every sum here comes from there. Only the words are here.
#include "global.h"
#include "allotment.h"
#include "allotment_screens.h"
#include "clock.h"
#include "decoration.h"
#include "decoration_inventory.h"
#include "event_data.h"
#include "farm_shop.h"
#include "money.h"
#include "ranch.h"
#include "shop.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "constants/allotment.h"
#include "constants/ranch.h"

static EWRAM_DATA u8 sPerson = 0; // ALLOTMENT_BUYER_* or ALLOTMENT_SHOP_*. VAR_0x8004 could be anything by the end

void FarmShop_SetPerson(u32 person)
{
    sPerson = person;
}

static void Open(const struct ShopGoods *goods)
{
    DoTimeBasedEvents(); // and not again until they've left, so that no price changes under them
    FarmShop_SetPerson(gSpecialVar_0x8004);
    OpenGoodsShop(goods);
}

// {STR_VAR_1} = count, {STR_VAR_2} = price, {STR_VAR_3} = name
static void Expand(u8 *dest, const u8 *format, u32 count, u32 price, const u8 *name)
{
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, price, STR_CONV_MODE_LEFT_ALIGN, 6);
    StringCopy(gStringVar3, name);
    StringExpandPlaceholders(dest, format);
}

static u32 CountAffordable(u32 price)
{
    return GetMoney(&gSaveBlock1Ptr->money) / price;
}

// ---------------------------------------------------------------- seeds, in packets of six

static const u8 *const sPackets[] =
{
    COMPOUND_STRING("No"), COMPOUND_STRING("One"), COMPOUND_STRING("Two"), COMPOUND_STRING("Three"), COMPOUND_STRING("Four"), COMPOUND_STRING("Five"),
    COMPOUND_STRING("Six"), COMPOUND_STRING("Seven"), COMPOUND_STRING("Eight"), COMPOUND_STRING("Nine"), COMPOUND_STRING("Ten"), COMPOUND_STRING("Eleven"),
    COMPOUND_STRING("Twelve"), COMPOUND_STRING("Thirteen"), COMPOUND_STRING("Fourteen"), COMPOUND_STRING("Fifteen"), COMPOUND_STRING("Sixteen"),
};

static u32 Seeds_GetList(u16 *ids)
{
    u32 crop, count = 0;

    for (crop = 1; crop < ALLOTMENT_CROP_COUNT; crop++)
    {
        if (Allotment_IsSeedSold(crop, sPerson))
            ids[count++] = crop;
    }
    return count;
}

static u32 Seeds_GetPrice(u32 crop, u32 packets)
{
    return Allotment_GetPacketPrice(crop, sPerson) * packets;
}

static bool32 Seeds_IsFull(u32 crop)
{
    return Allotment_GetPacketRoom(crop) == 0;
}

static u32 Seeds_GetMost(u32 crop)
{
    return min(Allotment_GetPacketRoom(crop), CountAffordable(Seeds_GetPrice(crop, 1)));
}

static u32 Seeds_GetHave(u32 crop)
{
    return gSaveBlock3Ptr->allotment.seeds[crop];
}

static void Seeds_Describe(u8 *dest, u32 crop)
{
    dest = StringCopy(dest, Allotment_GetGoodLine(crop));
    if (Seeds_IsFull(crop))
        StringCopy(dest, COMPOUND_STRING("\nYou've no room for another packet."));
    else
        Expand(dest, COMPOUND_STRING("\nSix seeds to a packet.\nReady to pick in about {STR_VAR_1} hours."), (Allotment_GetCrop(crop)->minutes + 59) / 60, 0, gText_EmptyString2);
}

static void Seeds_Say(u8 *dest, u32 line, u32 crop, u32 packets, u32 price)
{
    const u8 *name = Allotment_GetGoodName(crop);

    switch (line)
    {
    case SHOP_SAYS_HOW_MANY:
        Expand(dest, COMPOUND_STRING("{STR_VAR_3}? Certainly.\nHow many packets would you like?"), 0, 0, Allotment_GetGoodTitle(crop));
        break;
    case SHOP_SAYS_SURE:
        dest = StringCopy(dest, sPackets[min(packets, ARRAY_COUNT(sPackets) - 1)]);
        Expand(dest, packets == 1 ? COMPOUND_STRING(" packet of {STR_VAR_3}?\nThat will be ¥{STR_VAR_2}.") : COMPOUND_STRING(" packets of {STR_VAR_3}?\nThat will be ¥{STR_VAR_2}."), 0, price, name);
        break;
    case SHOP_SAYS_DONE:
        StringCopy(dest, COMPOUND_STRING("Here you are!\nThank you very much."));
        break;
    case SHOP_SAYS_SHORT:
        StringCopy(dest, COMPOUND_STRING("You're a bit short for those."));
        break;
    case SHOP_SAYS_FULL:
        StringCopy(dest, COMPOUND_STRING("You've got plenty of those already!"));
        break;
    }
}

static bool32 Seeds_Trade(u32 crop, u32 packets)
{
    return Allotment_BuySeeds(crop, sPerson, packets) == ALLOTMENT_BUY_DONE;
}

const struct ShopGoods gFarmShop_Seeds =
{
    .quit = COMPOUND_STRING("That's all for today."),
    .getList = Seeds_GetList,
    .getName = Allotment_GetGoodTitle,
    .getPrice = Seeds_GetPrice,
    .getMost = Seeds_GetMost,
    .isFull = Seeds_IsFull,
    .getHave = Seeds_GetHave,
    .createIcon = Allotment_CreateGoodIcon,
    .describe = Seeds_Describe,
    .say = Seeds_Say,
    .trade = Seeds_Trade,
};

void FarmShop_OpenSeeds(void)
{
    Open(&gFarmShop_Seeds);
}

// ---------------------------------------------------------------- furniture, one piece at a time. Its id is its place in sFurniture

static u32 Furniture_GetList(u16 *ids)
{
    u32 i, count = 0;

    for (i = 0; i < SHOP_GOODS_MAX; i++)
    {
        if (Allotment_IsFurnitureSold(i, sPerson))
            ids[count++] = i;
    }
    return count;
}

static const u8 *Furniture_GetName(u32 i)
{
    return gDecorations[Allotment_GetDecor(i)].name;
}

static u32 Furniture_GetPrice(u32 i, u32 count)
{
    return Allotment_GetFurniturePrice(i) * count;
}

static bool32 Furniture_IsFull(u32 i)
{
    return !DecorationCheckSpace(Allotment_GetDecor(i));
}

static u32 Furniture_GetMost(u32 i)
{
    return min(1, CountAffordable(Allotment_GetFurniturePrice(i)));
}

static u32 Furniture_CreateIcon(u32 i, u16 tag, s16 x, s16 y)
{
    return AddDecorationIconObject(Allotment_GetDecor(i), x, y, 2, tag, tag);
}

static void Furniture_Describe(u8 *dest, u32 i)
{
    StringCopy(dest, gDecorations[Allotment_GetDecor(i)].description);
}

static void Furniture_Say(u8 *dest, u32 line, u32 i, u32 count, u32 price)
{
    switch (line)
    {
    case SHOP_SAYS_SURE:
        Expand(dest, COMPOUND_STRING("The {STR_VAR_3}?\nThat will be ¥{STR_VAR_2}."), 0, price, Furniture_GetName(i));
        break;
    case SHOP_SAYS_DONE:
        StringCopy(dest, COMPOUND_STRING("Thank you! It'll be in your catalogue\nat the cottage."));
        break;
    case SHOP_SAYS_SHORT:
        StringCopy(dest, COMPOUND_STRING("You're a bit short for that one."));
        break;
    case SHOP_SAYS_FULL:
        StringCopy(dest, COMPOUND_STRING("Your catalogue hasn't got a page left\nfor one of those!"));
        break;
    }
}

static bool32 Furniture_Trade(u32 i, u32 count)
{
    return Allotment_BuyDecor(i) == ALLOTMENT_BUY_DONE;
}

const struct ShopGoods gFarmShop_Furniture =
{
    .oneOnly = TRUE,
    .furnitureShelf = TRUE,
    .quit = COMPOUND_STRING("That's all for today."),
    .getList = Furniture_GetList,
    .getName = Furniture_GetName,
    .getPrice = Furniture_GetPrice,
    .getMost = Furniture_GetMost,
    .isFull = Furniture_IsFull,
    .createIcon = Furniture_CreateIcon,
    .describe = Furniture_Describe,
    .say = Furniture_Say,
    .trade = Furniture_Trade,
};

void FarmShop_OpenFurniture(void)
{
    Open(&gFarmShop_Furniture);
}

// ---------------------------------------------------------------- Deng's feed, straight into the bin

static u32 Feed_GetList(u16 *ids)
{
    ids[0] = ALLOTMENT_GOOD_FEED;
    return 1;
}

static u32 Feed_GetPrice(u32 good, u32 count)
{
    return Ranch_GetFeedPrice() * count;
}

static bool32 Feed_IsFull(u32 good)
{
    return Ranch_GetFeedRoom() == 0;
}

static u32 Feed_GetMost(u32 good)
{
    return min(Ranch_GetFeedRoom(), CountAffordable(Ranch_GetFeedPrice()));
}

static u32 Feed_GetHave(u32 good)
{
    return gSaveBlock3Ptr->ranch.feed;
}

static void Feed_Describe(u8 *dest, u32 good)
{
    if (Feed_IsFull(good))
        StringCopy(dest, COMPOUND_STRING("A day's worth for one animal.\nThe bin's full to the top!"));
    else
        StringCopy(dest, COMPOUND_STRING("A day's worth for one animal.\nIt goes straight into the bin."));
}

static void Feed_Say(u8 *dest, u32 line, u32 good, u32 count, u32 price)
{
    switch (line)
    {
    case SHOP_SAYS_HOW_MANY:
        StringCopy(dest, COMPOUND_STRING("Straight into the bin, is it?\nHow much would you like?"));
        break;
    case SHOP_SAYS_SURE:
        Expand(dest, count == 1 ? COMPOUND_STRING("Just the one day's feed?\nThat'll be ¥{STR_VAR_2}.") : COMPOUND_STRING("{STR_VAR_1} days' feed?\nThat'll be ¥{STR_VAR_2}."), count, price, gText_EmptyString2);
        break;
    case SHOP_SAYS_DONE:
        StringCopy(dest, COMPOUND_STRING("Straight in the bin with it!\nThey'll be pleased."));
        break;
    case SHOP_SAYS_SHORT:
        StringCopy(dest, COMPOUND_STRING("You're a bit short, I'm afraid.\nIt's cheaper to grow it, anyway!"));
        break;
    case SHOP_SAYS_FULL:
        StringCopy(dest, COMPOUND_STRING("There's no room left in the bin!"));
        break;
    }
}

static bool32 Feed_Trade(u32 good, u32 count)
{
    return Ranch_BuyFeed(count) == RANCH_BUY_DONE;
}

const struct ShopGoods gFarmShop_Feed =
{
    .quit = COMPOUND_STRING("That's all for today."),
    .getList = Feed_GetList,
    .getName = Allotment_GetGoodTitle,
    .getPrice = Feed_GetPrice,
    .getMost = Feed_GetMost,
    .isFull = Feed_IsFull,
    .getHave = Feed_GetHave,
    .createIcon = Allotment_CreateGoodIcon,
    .describe = Feed_Describe,
    .say = Feed_Say,
    .trade = Feed_Trade,
};

void FarmShop_OpenFeed(void)
{
    Open(&gFarmShop_Feed);
}

// ---------------------------------------------------------------- selling what's in the store

static u32 Sell_GetList(u16 *ids)
{
    u32 good, count = 0;

    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        if (Allotment_CountSellable(good, sPerson) != 0)
            ids[count++] = good;
    }
    if (count > 1 && sPerson != ALLOTMENT_BUYER_KITCHEN && sPerson != ALLOTMENT_BUYER_CARGO) // they haven't room for everything
        ids[count++] = ALLOTMENT_SELL_EVERYTHING;
    return count;
}

static const u8 *Sell_GetName(u32 good)
{
    return good == ALLOTMENT_SELL_EVERYTHING ? COMPOUND_STRING("Everything") : Allotment_GetGoodTitle(good);
}

static u32 Sell_GetPrice(u32 good, u32 count)
{
    u32 kinds;

    if (good == ALLOTMENT_SELL_EVERYTHING)
        return Allotment_GetPriceOfEverything(sPerson, &kinds);
    return Allotment_GetSalePrice(good, sPerson, count);
}

static u32 Sell_GetMost(u32 good)
{
    return good == ALLOTMENT_SELL_EVERYTHING ? 1 : Allotment_CountSellable(good, sPerson);
}

static u32 Sell_GetHave(u32 good)
{
    return gSaveBlock3Ptr->allotment.goods[good];
}

static u32 Sell_GetArrow(u32 good)
{
    switch (Allotment_GetMood(good, sPerson))
    {
    case ALLOTMENT_MOOD_WANTED:
        return SHOP_ARROW_UP;
    case ALLOTMENT_MOOD_GLUT:
    case ALLOTMENT_MOOD_ENOUGH:
        return SHOP_ARROW_DOWN;
    }
    return SHOP_ARROW_NONE;
}

// The price drops part-way through what the player has
static bool32 WillPriceDrop(u32 good, u32 *left)
{
    *left = Allotment_CountAtFullPrice(good, sPerson);
    return *left != 0 && Allotment_CountSellable(good, sPerson) > *left;
}

static void Sell_Describe(u8 *dest, u32 good)
{
    u32 left;

    if (good == ALLOTMENT_SELL_EVERYTHING)
    {
        StringCopy(dest, COMPOUND_STRING("All of it, in one go."));
        return;
    }
    dest = StringCopy(dest, Allotment_GetGoodLine(good));
    switch (sPerson)
    {
    case ALLOTMENT_BUYER_MERCHANT:
        StringCopy(dest, COMPOUND_STRING("\nThat's half what the market pays."));
        return;
    case ALLOTMENT_BUYER_KITCHEN:
        left = Allotment_GetRoomFor(good, sPerson);
        Expand(dest, left == 1 ? COMPOUND_STRING("\nThe kitchen can take one more thing.") : COMPOUND_STRING("\nThe kitchen can take {STR_VAR_1} more things."), left, 0, gText_EmptyString2);
        return;
    case ALLOTMENT_BUYER_CARGO:
        left = Allotment_GetRoomFor(good, sPerson);
        Expand(dest, left == 1 ? COMPOUND_STRING("\nThere's room for one more crate.") : COMPOUND_STRING("\nThere's room for {STR_VAR_1} more crates."), left, 0, gText_EmptyString2);
        return;
    case ALLOTMENT_BUYER_TYCOON:
        Expand(dest, COMPOUND_STRING("\nGrand Table will take {STR_VAR_1} more."), Allotment_GetRoomFor(good, sPerson), 0, gText_EmptyString2);
        return;
    }
    switch (Allotment_GetMood(good, sPerson))
    {
    case ALLOTMENT_MOOD_WANTED:
        dest = StringCopy(dest, COMPOUND_STRING("\nWanted today, at half as much again."));
        break;
    case ALLOTMENT_MOOD_GLUT:
        StringCopy(dest, COMPOUND_STRING("\nEvery stall's full of these today.\nThey can't pay much."));
        return;
    case ALLOTMENT_MOOD_ENOUGH:
        StringCopy(dest, COMPOUND_STRING("\nThey've had a lot of these today,\nso the price is down."));
        return;
    }
    if (WillPriceDrop(good, &left))
        Expand(dest, COMPOUND_STRING("\nThe price will drop after {STR_VAR_1} of them."), left, 0, gText_EmptyString2);
}

static void Sell_Say(u8 *dest, u32 line, u32 good, u32 count, u32 price)
{
    u32 left;

    switch (line)
    {
    case SHOP_SAYS_HOW_MANY:
        Expand(dest, COMPOUND_STRING("{STR_VAR_3}! How many?"), 0, 0, Allotment_GetGoodTitle(good));
        if (WillPriceDrop(good, &left))
            Expand(dest + StringLength(dest), left == 1 ? COMPOUND_STRING("\nI'll pay less after the first one.") : COMPOUND_STRING("\nI'll pay less after the first {STR_VAR_1}."), left, 0, gText_EmptyString2);
        break;
    case SHOP_SAYS_SURE:
        if (good == ALLOTMENT_SELL_EVERYTHING)
            Expand(dest, COMPOUND_STRING("The whole lot?\nI can pay you ¥{STR_VAR_2}."), 0, price, gText_EmptyString2);
        else
            Expand(dest, count == 1 ? COMPOUND_STRING("Just the one?\nI can pay you ¥{STR_VAR_2}.") : COMPOUND_STRING("{STR_VAR_1} {STR_VAR_3}?\nI can pay you ¥{STR_VAR_2}."), count, price, Allotment_GetGoodName(good));
        break;
    case SHOP_SAYS_DONE:
        Expand(dest, COMPOUND_STRING("That's ¥{STR_VAR_2}.\nThank you!"), 0, price, gText_EmptyString2);
        break;
    default: // neither can happen: only what they'll take is on the list
        StringCopy(dest, COMPOUND_STRING("I can't take any more of those."));
        break;
    }
}

static bool32 Sell_Trade(u32 good, u32 count)
{
    if (good != ALLOTMENT_SELL_EVERYTHING)
        return Allotment_Sell(good, sPerson, count) != 0;
    Allotment_SellEverything(sPerson);
    return TRUE;
}

const struct ShopGoods gFarmShop_Sell =
{
    .selling = TRUE,
    .wholeLot = ALLOTMENT_SELL_EVERYTHING,
    .quit = COMPOUND_STRING("That's all for today."),
    .getList = Sell_GetList,
    .getName = Sell_GetName,
    .getPrice = Sell_GetPrice,
    .getMost = Sell_GetMost,
    .getHave = Sell_GetHave,
    .getArrow = Sell_GetArrow,
    .createIcon = Allotment_CreateGoodIcon,
    .describe = Sell_Describe,
    .say = Sell_Say,
    .trade = Sell_Trade,
};

void FarmShop_OpenSell(void)
{
    Open(&gFarmShop_Sell);
}
