#include "global.h"
#include "casino_rules.h"
#include "constants/coins.h"
#include "test/test.h"

static void SetHand(struct BlackjackHand *hand, u32 bet, u32 numCards, const u8 *cards)
{
    u32 i;

    hand->bet = bet;
    hand->numCards = numCards;
    for (i = 0; i < numCards; i++)
        hand->cards[i] = cards[i];
}

#define HAND(hand, bet, ...) SetHand(hand, bet, ARRAY_COUNT(((const u8[]){__VA_ARGS__})), (const u8[]){__VA_ARGS__})
#define ACE   0
#define CARD(n) ((n) - 1)
#define JACK  10
#define QUEEN 11
#define KING  12

TEST("Casino: bets go up in tens, to 100 or what the Coin Case holds")
{
    EXPECT_EQ(Casino_MaxBet(0), 0);
    EXPECT_EQ(Casino_MaxBet(9), 0);
    EXPECT_EQ(Casino_MaxBet(10), 10);
    EXPECT_EQ(Casino_MaxBet(57), 50);
    EXPECT_EQ(Casino_MaxBet(100), 100);
    EXPECT_EQ(Casino_MaxBet(MAX_COINS), 100);
}

TEST("Casino: blackjack counts aces as 11 while it can")
{
    struct BlackjackHand hand;
    bool32 soft;

    HAND(&hand, 10, ACE, CARD(6));
    EXPECT_EQ(Blackjack_Total(&hand, &soft), 17);
    EXPECT(soft);
    HAND(&hand, 10, ACE, CARD(6), KING);
    EXPECT_EQ(Blackjack_Total(&hand, &soft), 17);
    EXPECT(!soft);
    HAND(&hand, 10, ACE, ACE + CARD_RANKS, CARD(9));
    EXPECT_EQ(Blackjack_Total(&hand, &soft), 21);
    EXPECT(soft);
    HAND(&hand, 10, JACK, QUEEN, KING);
    EXPECT_EQ(Blackjack_Total(&hand, &soft), 30);
}

TEST("Casino: blackjack pays 3 to 2, a win doubles the bet and a tie hands it back")
{
    struct Blackjack game = {0};
    u32 bet;

    PARAMETRIZE { bet = 10; }
    PARAMETRIZE { bet = 70; }
    PARAMETRIZE { bet = 100; }
    game.numHands = 1;
    HAND(&game.dealer, 0, KING, CARD(8));

    HAND(&game.hands[0], bet, ACE, QUEEN);
    EXPECT_EQ(Blackjack_GetResult(&game, 0), BLACKJACK_NATURAL);
    EXPECT_EQ(Blackjack_Payout(&game, 0), bet * 5 / 2);
    HAND(&game.hands[0], bet, CARD(10), CARD(9));
    EXPECT_EQ(Blackjack_GetResult(&game, 0), BLACKJACK_WIN);
    EXPECT_EQ(Blackjack_Payout(&game, 0), bet * 2);
    HAND(&game.hands[0], bet, CARD(10), CARD(8));
    EXPECT_EQ(Blackjack_GetResult(&game, 0), BLACKJACK_PUSH);
    EXPECT_EQ(Blackjack_Payout(&game, 0), bet);
    HAND(&game.hands[0], bet, CARD(10), CARD(7));
    EXPECT_EQ(Blackjack_GetResult(&game, 0), BLACKJACK_LOSE);
    EXPECT_EQ(Blackjack_Payout(&game, 0), 0);
    HAND(&game.hands[0], bet, CARD(10), CARD(7), CARD(5));
    EXPECT_EQ(Blackjack_GetResult(&game, 0), BLACKJACK_BUST);
    EXPECT_EQ(Blackjack_Payout(&game, 0), 0);
}

TEST("Casino: going over loses even if the dealer goes over too")
{
    struct Blackjack game = {0};

    game.numHands = 1;
    HAND(&game.dealer, 0, KING, CARD(6), CARD(9));
    HAND(&game.hands[0], 50, KING, CARD(6), CARD(8));
    EXPECT_EQ(Blackjack_Payout(&game, 0), 0);
    HAND(&game.hands[0], 50, KING, CARD(2));
    EXPECT_EQ(Blackjack_Payout(&game, 0), 100);
}

TEST("Casino: a blackjack beats 21 made of more cards, and only ties with another")
{
    struct Blackjack game = {0};

    game.numHands = 1;
    HAND(&game.dealer, 0, ACE, KING);
    HAND(&game.hands[0], 50, CARD(7), CARD(7), CARD(7));
    EXPECT_EQ(Blackjack_GetResult(&game, 0), BLACKJACK_LOSE);
    HAND(&game.hands[0], 50, ACE, CARD(10));
    EXPECT_EQ(Blackjack_GetResult(&game, 0), BLACKJACK_PUSH);
    HAND(&game.dealer, 0, CARD(7), CARD(7), CARD(7));
    EXPECT_EQ(Blackjack_GetResult(&game, 0), BLACKJACK_NATURAL);
}

TEST("Casino: the dealer draws to 16, stands on every 17, and not at all if the player is over")
{
    struct Blackjack game = {0};

    game.numHands = 1;
    HAND(&game.hands[0], 50, KING, CARD(9));
    HAND(&game.dealer, 0, KING, CARD(6));
    EXPECT(Blackjack_DealerDraws(&game));
    HAND(&game.dealer, 0, KING, CARD(7));
    EXPECT(!Blackjack_DealerDraws(&game));
    HAND(&game.dealer, 0, ACE, CARD(6));
    EXPECT(!Blackjack_DealerDraws(&game));
    HAND(&game.dealer, 0, KING, CARD(2));
    HAND(&game.hands[0], 50, KING, CARD(9), CARD(9));
    EXPECT(!Blackjack_DealerDraws(&game));
}

TEST("Casino: a pair splits once, into two bets that can't be blackjacks")
{
    struct Blackjack game;

    Blackjack_Deal(&game, 50);
    HAND(&game.hands[0], 50, CARD(8), CARD(8) + CARD_RANKS);
    EXPECT(Blackjack_CanSplit(&game, 50));
    EXPECT(!Blackjack_CanSplit(&game, 49));
    Blackjack_Split(&game);
    EXPECT_EQ(game.numHands, 2);
    EXPECT_EQ(game.hands[0].bet, 50);
    EXPECT_EQ(game.hands[1].bet, 50);
    EXPECT_EQ(game.hands[0].numCards, 2);
    EXPECT_EQ(game.hands[1].numCards, 2);
    EXPECT_EQ(CARD_RANK(game.hands[0].cards[0]), CARD(8));
    EXPECT_EQ(CARD_RANK(game.hands[1].cards[0]), CARD(8));
    EXPECT(!Blackjack_CanSplit(&game, MAX_COINS));

    HAND(&game.hands[0], 50, JACK, QUEEN);
    game.numHands = 1;
    EXPECT(!Blackjack_CanSplit(&game, MAX_COINS));

    HAND(&game.hands[0], 50, ACE, ACE);
    Blackjack_Split(&game);
    EXPECT(Blackjack_IsHandOver(&game, 0)); // aces get one card each
    EXPECT(Blackjack_IsHandOver(&game, 1));
    HAND(&game.hands[0], 50, ACE, KING);
    HAND(&game.dealer, 0, KING, CARD(9));
    EXPECT_EQ(Blackjack_Payout(&game, 0), 100);
}

TEST("Casino: doubling needs two cards and the coins for it")
{
    struct Blackjack game = {0};

    game.numHands = 1;
    HAND(&game.hands[0], 60, CARD(5), CARD(6));
    EXPECT(Blackjack_CanDouble(&game, 0, 60));
    EXPECT(!Blackjack_CanDouble(&game, 0, 59));
    HAND(&game.hands[0], 60, CARD(5), CARD(2), CARD(3));
    EXPECT(!Blackjack_CanDouble(&game, 0, 60));
}

TEST("Casino: the shoe is six decks and never deals a seventh of anything")
{
    struct Blackjack game;
    struct BlackjackHand hand;
    u32 i;

    Blackjack_Deal(&game, 10);
    EXPECT_EQ(game.cardsLeft, SHOE_DECKS * CARDS_IN_DECK - 4);
    while (game.cardsLeft != 0)
    {
        hand.numCards = 0;
        Blackjack_Draw(&game, &hand);
    }
    for (i = 0; i < CARDS_IN_DECK; i++)
        EXPECT_EQ(game.dealt[i], SHOE_DECKS);
}

TEST("Casino: a liar's dice bid must say more dice, or as many of a higher number")
{
    struct LiarBid none = {0, 0}, last = {4, 5}, bid;

    EXPECT(LiarsDice_IsBidAllowed(none, (struct LiarBid){1, 2}, 20));
    EXPECT(!LiarsDice_IsBidAllowed(none, (struct LiarBid){1, 1}, 20)); // ones are wild, not bid on
    EXPECT(LiarsDice_IsBidAllowed(last, (struct LiarBid){4, 6}, 20));
    EXPECT(LiarsDice_IsBidAllowed(last, (struct LiarBid){5, 2}, 20));
    EXPECT(!LiarsDice_IsBidAllowed(last, last, 20));
    EXPECT(!LiarsDice_IsBidAllowed(last, (struct LiarBid){4, 4}, 20));
    EXPECT(!LiarsDice_IsBidAllowed(last, (struct LiarBid){3, 6}, 20));
    EXPECT(!LiarsDice_IsBidAllowed(last, (struct LiarBid){21, 6}, 20));
    EXPECT(LiarsDice_LowestBid(last, 6, 20, &bid));
    EXPECT_EQ(bid.count, 4);
    EXPECT(LiarsDice_LowestBid(last, 5, 20, &bid));
    EXPECT_EQ(bid.count, 5);
    EXPECT(!LiarsDice_LowestBid((struct LiarBid){10, 6}, 6, 10, &bid));
}

static const u8 sDice[LIAR_PLAYERS][LIAR_DICE] =
{
    {1, 3, 3, 5, 6},
    {2, 5, 1, 4, 4},
    {5, 5, 6, 2, 3},
    {1, 2, 6, 6, 4},
};

static void SetDice(struct LiarsDice *game)
{
    LiarsDice_Start(game);
    memcpy(game->dice, sDice, sizeof(sDice));
    game->turn = LIAR_SEAT_HOUSE;
}

TEST("Casino: ones count as whatever was bid, and only dice still in play count")
{
    struct LiarsDice game;

    SetDice(&game);
    EXPECT_EQ(LiarsDice_Count(&game, 5), 7);
    EXPECT_EQ(LiarsDice_Count(&game, 4), 6);
    game.playersIn &= ~(1 << LIAR_SEAT_MEI);
    EXPECT_EQ(LiarsDice_Count(&game, 5), 5);
    EXPECT_EQ(LiarsDice_DiceInPlay(&game), 15);
}

TEST("Casino: whoever is wrong when a bid is called is out")
{
    struct LiarsDice game;

    SetDice(&game);
    LiarsDice_Bid(&game, (struct LiarBid){8, 5});
    EXPECT_EQ(game.turn, LIAR_SEAT_REX);
    EXPECT_EQ(LiarsDice_Call(&game), LIAR_SEAT_HOUSE); // there are seven
    EXPECT_EQ(LiarsDice_PlayersIn(&game), 3);
    EXPECT_EQ(game.turn, LIAR_SEAT_REX);

    SetDice(&game);
    LiarsDice_Bid(&game, (struct LiarBid){7, 5});
    EXPECT_EQ(LiarsDice_Call(&game), LIAR_SEAT_REX);
    EXPECT_EQ(game.turn, LIAR_SEAT_PLAYER);
}

TEST("Casino: the AI is told its own dice and the bids, and nothing about anybody else's dice")
{
    struct LiarsDice game;
    struct LiarView view, again;
    u32 i, j, seat;

    PARAMETRIZE { seat = LIAR_SEAT_MEI; }
    PARAMETRIZE { seat = LIAR_SEAT_HOUSE; }
    PARAMETRIZE { seat = LIAR_SEAT_REX; }
    SetDice(&game);
    LiarsDice_Bid(&game, (struct LiarBid){4, 5});
    memset(&view, 0, sizeof(view));
    memset(&again, 0, sizeof(again));
    LiarsDice_GetView(&game, seat, &view);
    for (i = 0; i < LIAR_PLAYERS; i++)
    {
        for (j = 0; j < LIAR_DICE; j++)
        {
            if (i != seat)
                game.dice[i][j] = 6;
        }
    }
    LiarsDice_GetView(&game, seat, &again);
    EXPECT_EQ(memcmp(&view, &again, sizeof(view)), 0);
}

TEST("Casino: whole games of liar's dice end with one player in and no bid out of turn")
{
    struct LiarsDice game;
    struct LiarView view;
    u32 n, bids;

    for (n = 0; n < 40; n++)
    {
        LiarsDice_Start(&game);
        while (LiarsDice_PlayersIn(&game) > 1)
        {
            for (bids = 0; bids < 101; bids++)
            {
                struct LiarBid bid;
                LiarsDice_GetView(&game, game.turn, &view);
                bid = LiarsDice_Think(&view, game.turn);
                if (bid.count == 0)
                    break;
                EXPECT(LiarsDice_IsBidAllowed(game.bid, bid, LiarsDice_DiceInPlay(&game)));
                LiarsDice_Bid(&game, bid);
            }
            EXPECT_GT(bids, 0);
            EXPECT_LT(bids, 101);
            LiarsDice_Call(&game);
            LiarsDice_Roll(&game);
        }
        EXPECT_EQ(LiarsDice_PlayersIn(&game), 1);
    }
}

TEST("Casino: the last one in at liar's dice takes three and a half bets")
{
    EXPECT_EQ(LiarsDice_Pot(50), 175);
    EXPECT_EQ(LiarsDice_Pot(10), 35);
    EXPECT_EQ(LiarsDice_Pot(100), 350);
}

TEST("Casino: the lucky wheel gives back 19 for every 20")
{
    u32 i, total = 0;

    for (i = 0; i < WHEEL_WEDGES; i++)
        total += gLuckyWheelWedges[i];
    EXPECT_EQ(total, 19);
    for (i = 0; i < 200; i++)
        EXPECT_LT(LuckyWheel_Spin(), WHEEL_WEDGES);
}
