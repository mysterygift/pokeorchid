// What the Mart's screen is told about Pinestamp's shops (src/farm_shop.c). The rules behind them have their own tests
#include "global.h"
#include "allotment.h"
#include "decoration.h"
#include "decoration_inventory.h"
#include "event_data.h"
#include "farm_shop.h"
#include "juran_casino.h"
#include "money.h"
#include "ranch.h"
#include "shop.h"
#include "string_util.h"
#include "text.h"
#include "test/test.h"
#include "constants/allotment.h"
#include "constants/ranch.h"

#define CARD_WIDTH    220
#define MESSAGE_WIDTH 216

static struct Allotment *StartShop(u32 person, u32 money)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    Allotment_DebugReset();
    Allotment_DebugSeeds();
    Ranch_DebugReset();
    memset(farm->goods, 0, sizeof(farm->goods));
    if (person == ALLOTMENT_BUYER_TYCOON)
        Allotment_SetContract(ALLOTMENT_CONTRACT_SIGNED);
    if (person == ALLOTMENT_BUYER_KITCHEN)
        farm->casino = JURAN_CASINO_REOPENED;
    if (person == ALLOTMENT_BUYER_CARGO)
        Ranch_DebugOpen();
    FarmShop_SetPerson(person);
    SetMoney(&gSaveBlock1Ptr->money, money);
    return farm;
}

static u32 GetMoneyNow(void)
{
    return GetMoney(&gSaveBlock1Ptr->money);
}

static bool32 IsListed(const struct ShopGoods *shop, u32 id)
{
    u16 ids[SHOP_GOODS_MAX];
    u32 i, count = shop->getList(ids);

    for (i = 0; i < count; i++)
    {
        if (ids[i] == id)
            return TRUE;
    }
    return FALSE;
}

// No line's too wide and there aren't too many
static bool32 DoesItFit(const u8 *text, u32 width, u32 lines)
{
    u8 line[SHOP_CARD_LENGTH];
    u32 length = 0, count = 1;

    if (StringLength(text) >= SHOP_CARD_LENGTH)
        return FALSE;
    for (;; text++)
    {
        if (*text != EOS && *text != CHAR_NEWLINE)
        {
            line[length++] = *text;
            continue;
        }
        line[length] = EOS;
        if (GetStringWidth(FONT_NORMAL, line, 0) > width)
            return FALSE;
        if (*text == EOS)
            return count <= lines;
        length = 0;
        count++;
    }
}

TEST("Farm shop: a seed merchant's packets can't come to more than the money or the pouch will take")
{
    struct Allotment *farm = StartShop(ALLOTMENT_BUYER_GREENGROCER, 1000);
    u32 crop = ALLOTMENT_GOOD_CABBAGES; // 240 a packet

    farm->seeds[crop] = 0;
    EXPECT_EQ(gFarmShop_Seeds.getPrice(crop, 3), 720);
    EXPECT_EQ(gFarmShop_Seeds.getMost(crop), 4);
    SetMoney(&gSaveBlock1Ptr->money, 239);
    EXPECT_EQ(gFarmShop_Seeds.getMost(crop), 0);
    EXPECT(!gFarmShop_Seeds.isFull(crop));
    EXPECT(!gFarmShop_Seeds.trade(crop, 1));
    SetMoney(&gSaveBlock1Ptr->money, 100000);
    EXPECT_EQ(gFarmShop_Seeds.getMost(crop), 16);
    EXPECT(!gFarmShop_Seeds.trade(crop, 17));
    EXPECT_EQ(GetMoneyNow(), 100000);
    EXPECT(gFarmShop_Seeds.trade(crop, 16));
    EXPECT_EQ(farm->seeds[crop], 96);
    EXPECT_EQ(GetMoneyNow(), 100000 - 16 * 240);
    EXPECT(gFarmShop_Seeds.isFull(crop));
    EXPECT_EQ(gFarmShop_Seeds.getMost(crop), 0);
}

TEST("Farm shop: several packets at once cost what they would one at a time, whoever's selling")
{
    u32 seller, hearts, stake, crop, i, before;
    struct Allotment *farm;

    PARAMETRIZE { seller = ALLOTMENT_BUYER_MERCHANT; hearts = 0; stake = 0; }
    PARAMETRIZE { seller = ALLOTMENT_BUYER_MERCHANT; hearts = 5; stake = 0; }
    PARAMETRIZE { seller = ALLOTMENT_BUYER_GREENGROCER; hearts = 0; stake = 0; }
    PARAMETRIZE { seller = ALLOTMENT_BUYER_GREENGROCER; hearts = 0; stake = ALLOTMENT_STAKE_PARTNER; }
    farm = StartShop(seller, 50000);
    Allotment_AddFriendship(ALLOTMENT_RESIDENT_MERCHANT, hearts * ALLOTMENT_FRIENDSHIP_MAX / ALLOTMENT_HEART_COUNT);
    farm->stakes[ALLOTMENT_STALL_GREENGROCER] = stake;
    for (crop = 1; crop < ALLOTMENT_CROP_COUNT; crop++)
    {
        EXPECT_EQ(IsListed(&gFarmShop_Seeds, crop), Allotment_IsSeedSold(crop, seller));
        farm->seeds[crop] = 0;
        SetMoney(&gSaveBlock1Ptr->money, 50000);
        for (i = 0; i < 5; i++)
            EXPECT(gFarmShop_Seeds.trade(crop, 1));
        before = GetMoneyNow();
        EXPECT_EQ(50000 - before, gFarmShop_Seeds.getPrice(crop, 5));
        EXPECT(gFarmShop_Seeds.trade(crop, 5));
        EXPECT_EQ(before - GetMoneyNow(), 50000 - before);
        EXPECT_EQ(farm->seeds[crop], 60);
    }
}

TEST("Farm shop: feed comes one at a time, up to what the bin and the purse hold")
{
    StartShop(0, 1000);
    EXPECT_EQ(gFarmShop_Feed.getPrice(ALLOTMENT_GOOD_FEED, 12), 300);
    EXPECT_EQ(gFarmShop_Feed.getMost(ALLOTMENT_GOOD_FEED), 40);
    gSaveBlock3Ptr->ranch.feed = 95;
    EXPECT_EQ(gFarmShop_Feed.getMost(ALLOTMENT_GOOD_FEED), 4);
    EXPECT(!gFarmShop_Feed.trade(ALLOTMENT_GOOD_FEED, 5));
    EXPECT(gFarmShop_Feed.trade(ALLOTMENT_GOOD_FEED, 4));
    EXPECT_EQ(gSaveBlock3Ptr->ranch.feed, 99);
    EXPECT_EQ(GetMoneyNow(), 900);
    EXPECT(gFarmShop_Feed.isFull(ALLOTMENT_GOOD_FEED));
    gSaveBlock3Ptr->ranch.feed = 0;
    SetMoney(&gSaveBlock1Ptr->money, 24);
    EXPECT_EQ(gFarmShop_Feed.getMost(ALLOTMENT_GOOD_FEED), 0);
    EXPECT(!gFarmShop_Feed.trade(ALLOTMENT_GOOD_FEED, 1));
}

TEST("Farm shop: furniture's bought one piece at a time, for what it says")
{
    u16 ids[SHOP_GOODS_MAX];
    u32 shop = 0, i, count, price;

    PARAMETRIZE { shop = ALLOTMENT_SHOP_CARVER; }
    PARAMETRIZE { shop = ALLOTMENT_SHOP_FLORIST; }
    StartShop(shop, 0);
    Allotment_AddFriendship(ALLOTMENT_RESIDENT_CARVER, ALLOTMENT_FRIENDSHIP_MAX);
    ClearDecorationInventories();
    count = gFarmShop_Furniture.getList(ids);
    EXPECT_EQ(count, shop == ALLOTMENT_SHOP_CARVER ? 10 : 6);
    EXPECT(gFarmShop_Furniture.oneOnly);
    for (i = 0; i < count; i++)
    {
        price = gFarmShop_Furniture.getPrice(ids[i], 1);
        SetMoney(&gSaveBlock1Ptr->money, price - 1);
        EXPECT_EQ(gFarmShop_Furniture.getMost(ids[i]), 0);
        EXPECT(!gFarmShop_Furniture.trade(ids[i], 1));
        SetMoney(&gSaveBlock1Ptr->money, price * 3);
        EXPECT_EQ(gFarmShop_Furniture.getMost(ids[i]), 1);
        EXPECT(gFarmShop_Furniture.trade(ids[i], 1));
        EXPECT_EQ(GetMoneyNow(), price * 2);
    }
    ClearDecorationInventories();
}

TEST("Farm shop: each buyer's list is what they'll take, and the total on the tag is what they pay")
{
    u32 buyer = 0, i, good, most, said, sold, kinds = 0;
    struct Allotment *farm;

    for (i = 0; i <= ALLOTMENT_BUYER_KITCHEN; i++)
        PARAMETRIZE { buyer = i; }
    PARAMETRIZE { buyer = ALLOTMENT_BUYER_CARGO; }
    farm = StartShop(buyer, 0);
    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
        farm->goods[good] = 40;
    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        most = gFarmShop_Sell.getMost(good);
        EXPECT_EQ(most != 0, IsListed(&gFarmShop_Sell, good));
        if (most == 0)
            continue;
        kinds++;
        EXPECT_LE(most, 40);
        said = gFarmShop_Sell.getPrice(good, most);
        SetMoney(&gSaveBlock1Ptr->money, 0);
        EXPECT(gFarmShop_Sell.trade(good, most));
        EXPECT_EQ(GetMoneyNow(), said);
        sold = 40 - farm->goods[good];
        EXPECT_EQ(sold, most);
        EXPECT(!IsListed(&gFarmShop_Sell, good)); // the last of them, or the last they'll take
        EXPECT(!gFarmShop_Sell.trade(good, 1));
    }
    EXPECT(kinds != 0);
}

TEST("Farm shop: selling in two goes comes to the same as in one, even when the price drops part-way")
{
    u32 one, two, good = ALLOTMENT_GOOD_PAK_CHOI;
    struct Allotment *farm = StartShop(ALLOTMENT_BUYER_GREENGROCER, 0);

    farm->goods[good] = 22;
    one = gFarmShop_Sell.getPrice(good, 20);
    two = gFarmShop_Sell.getPrice(good, 9);
    EXPECT(gFarmShop_Sell.trade(good, 9));
    two += gFarmShop_Sell.getPrice(good, 11);
    EXPECT(gFarmShop_Sell.trade(good, 11));
    EXPECT_EQ(one, two);
    EXPECT_EQ(GetMoneyNow(), one);
    EXPECT_EQ(farm->goods[good], 2);
    EXPECT_EQ(gFarmShop_Sell.getArrow(good), SHOP_ARROW_DOWN);
}

TEST("Farm shop: everything can go at once if there's more than one kind, but not to the hotel's kitchen")
{
    u32 buyer, offered, said;
    struct Allotment *farm;

    PARAMETRIZE { buyer = ALLOTMENT_BUYER_GREENGROCER; offered = TRUE; }
    PARAMETRIZE { buyer = ALLOTMENT_BUYER_MERCHANT; offered = TRUE; }
    PARAMETRIZE { buyer = ALLOTMENT_BUYER_TYCOON; offered = TRUE; }
    PARAMETRIZE { buyer = ALLOTMENT_BUYER_KITCHEN; offered = FALSE; }
    PARAMETRIZE { buyer = ALLOTMENT_BUYER_CARGO; offered = FALSE; }
    farm = StartShop(buyer, 0);
    farm->goods[ALLOTMENT_GOOD_CARROTS] = 20;
    EXPECT(!IsListed(&gFarmShop_Sell, ALLOTMENT_SELL_EVERYTHING));
    farm->goods[ALLOTMENT_GOOD_TOMATOES] = 4;
    EXPECT_EQ(IsListed(&gFarmShop_Sell, ALLOTMENT_SELL_EVERYTHING), offered);
    if (!offered)
        return;
    said = gFarmShop_Sell.getPrice(ALLOTMENT_SELL_EVERYTHING, 1);
    EXPECT_EQ(said, gFarmShop_Sell.getPrice(ALLOTMENT_GOOD_CARROTS, 20) + gFarmShop_Sell.getPrice(ALLOTMENT_GOOD_TOMATOES, 4));
    EXPECT(gFarmShop_Sell.trade(ALLOTMENT_SELL_EVERYTHING, 1));
    EXPECT_EQ(GetMoneyNow(), said);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS] + farm->goods[ALLOTMENT_GOOD_TOMATOES], 0);
    EXPECT(!IsListed(&gFarmShop_Sell, ALLOTMENT_SELL_EVERYTHING));
}

TEST("Farm shop: everything that's said fits the card and the message box")
{
    u8 text[256];
    u16 ids[SHOP_GOODS_MAX];
    u32 i, j, line, count, shop = 0, person = 0, stock = 0;
    const struct ShopGoods *goods;
    const u32 counts[] = {1, 9, 99};
    struct Allotment *farm;

    for (i = 0; i <= ALLOTMENT_BUYER_KITCHEN; i++)
        PARAMETRIZE { shop = 0; person = i; stock = 12; } // some of them under the glut or in demand
    for (i = 0; i <= ALLOTMENT_BUYER_KITCHEN; i++)
        PARAMETRIZE { shop = 0; person = i; stock = 99; }
    PARAMETRIZE { shop = 0; person = ALLOTMENT_BUYER_CARGO; stock = 12; }
    PARAMETRIZE { shop = 1; person = ALLOTMENT_BUYER_GREENGROCER; stock = 0; }
    PARAMETRIZE { shop = 1; person = ALLOTMENT_BUYER_GREENGROCER; stock = 99; }
    PARAMETRIZE { shop = 2; person = ALLOTMENT_SHOP_CARVER; }
    PARAMETRIZE { shop = 2; person = ALLOTMENT_SHOP_FLORIST; }
    PARAMETRIZE { shop = 3; stock = 0; }
    PARAMETRIZE { shop = 3; stock = 99; }

    goods = shop == 0 ? &gFarmShop_Sell : shop == 1 ? &gFarmShop_Seeds : shop == 2 ? &gFarmShop_Furniture : &gFarmShop_Feed;
    farm = StartShop(person, 999999);
    Allotment_AddFriendship(ALLOTMENT_RESIDENT_CARVER, ALLOTMENT_FRIENDSHIP_MAX);
    for (i = 1; i < ALLOTMENT_GOOD_COUNT; i++)
    {
        farm->goods[i] = stock;
        if (i < ALLOTMENT_CROP_COUNT)
            farm->seeds[i] = stock;
    }
    gSaveBlock3Ptr->ranch.feed = stock;
    count = goods->getList(ids);
    EXPECT(count != 0 && count <= SHOP_GOODS_MAX);
    EXPECT(DoesItFit(goods->quit, CARD_WIDTH, 3));
    for (i = 0; i < count; i++)
    {
        goods->describe(text, ids[i]);
        EXPECT(DoesItFit(text, CARD_WIDTH, 3));
        for (line = SHOP_SAYS_HOW_MANY; line <= SHOP_SAYS_FULL; line++)
        {
            if (line == SHOP_SAYS_HOW_MANY && goods->wholeLot != 0 && ids[i] == goods->wholeLot) // it's never asked about
                continue;
            for (j = 0; j < ARRAY_COUNT(counts); j++)
            {
                text[0] = EOS;
                goods->say(text, line, ids[i], counts[j], 999999);
                EXPECT(DoesItFit(text, MESSAGE_WIDTH, 2));
                EXPECT(text[0] != EOS || (goods->oneOnly && line == SHOP_SAYS_HOW_MANY));
            }
        }
    }
}
