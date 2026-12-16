#ifndef CASINO_SIMULATION
#include "global.h"
#include "random.h"
#endif
#include "casino_rules.h"

#ifndef CASINO_SIMULATION
u32 Casino_Random(u32 n)
{
    return RandomUniform(RNG_NONE, 0, n - 1);
}
#endif

u32 Casino_MaxBet(u32 coins)
{
    u32 most = coins - coins % CASINO_BET_STEP;
    return most > CASINO_MAX_BET ? CASINO_MAX_BET : most;
}

// ---- Blackjack

u32 Blackjack_Draw(struct Blackjack *game, struct BlackjackHand *hand)
{
    u32 card, nth = Casino_Random(game->cardsLeft);

    for (card = 0; card < CARDS_IN_DECK - 1; card++)
    {
        u32 left = SHOE_DECKS - game->dealt[card];
        if (nth < left)
            break;
        nth -= left;
    }
    game->dealt[card]++;
    game->cardsLeft--;
    hand->cards[hand->numCards++] = card;
    return card;
}

void Blackjack_Deal(struct Blackjack *game, u32 bet)
{
    u32 i;

    for (i = 0; i < CARDS_IN_DECK; i++)
        game->dealt[i] = 0;
    game->cardsLeft = SHOE_DECKS * CARDS_IN_DECK;
    game->dealer.numCards = 0;
    game->hands[0].numCards = game->hands[1].numCards = 0;
    game->hands[0].bet = bet;
    game->hands[1].bet = 0;
    game->numHands = 1;
    for (i = 0; i < 2; i++)
    {
        Blackjack_Draw(game, &game->hands[0]);
        Blackjack_Draw(game, &game->dealer);
    }
}

u32 Blackjack_Total(const struct BlackjackHand *hand, bool32 *isSoft)
{
    u32 i, total = 0;
    bool32 ace = FALSE;

    for (i = 0; i < hand->numCards; i++)
    {
        u32 rank = CARD_RANK(hand->cards[i]);
        total += rank >= 9 ? 10 : rank + 1;
        if (rank == 0)
            ace = TRUE;
    }
    ace = ace && total <= 11;
    if (isSoft != NULL)
        *isSoft = ace;
    return ace ? total + 10 : total;
}

// Neither hand of a split pair can be one
bool32 Blackjack_IsNatural(const struct Blackjack *game, const struct BlackjackHand *hand)
{
    return hand->numCards == 2 && Blackjack_Total(hand, NULL) == 21 && (hand == &game->dealer || game->numHands == 1);
}

static bool32 AreSplitAces(const struct Blackjack *game)
{
    return game->numHands == 2 && CARD_RANK(game->hands[0].cards[0]) == 0;
}

bool32 Blackjack_IsHandOver(const struct Blackjack *game, u32 handId)
{
    const struct BlackjackHand *hand = &game->hands[handId];
    return hand->numCards == HAND_MAX_CARDS || Blackjack_Total(hand, NULL) >= 21 || AreSplitAces(game);
}

bool32 Blackjack_CanDouble(const struct Blackjack *game, u32 handId, u32 coins)
{
    return game->hands[handId].numCards == 2 && !Blackjack_IsHandOver(game, handId) && coins >= game->hands[handId].bet;
}

bool32 Blackjack_CanSplit(const struct Blackjack *game, u32 coins)
{
    const struct BlackjackHand *hand = &game->hands[0];
    return game->numHands == 1 && hand->numCards == 2 && CARD_RANK(hand->cards[0]) == CARD_RANK(hand->cards[1]) && coins >= hand->bet;
}

void Blackjack_Split(struct Blackjack *game)
{
    game->hands[1].cards[0] = game->hands[0].cards[1];
    game->hands[1].bet = game->hands[0].bet;
    game->hands[0].numCards = game->hands[1].numCards = 1;
    game->numHands = 2;
    Blackjack_Draw(game, &game->hands[0]);
    Blackjack_Draw(game, &game->hands[1]);
}

// Stands on every 17. Doesn't bother if the player has nothing left to beat
bool32 Blackjack_DealerDraws(const struct Blackjack *game)
{
    u32 i;

    if (Blackjack_Total(&game->dealer, NULL) >= 17 || game->dealer.numCards == HAND_MAX_CARDS)
        return FALSE;
    for (i = 0; i < game->numHands; i++)
    {
        if (Blackjack_Total(&game->hands[i], NULL) <= 21 && !Blackjack_IsNatural(game, &game->hands[i]))
            return TRUE;
    }
    return FALSE;
}

enum BlackjackResult Blackjack_GetResult(const struct Blackjack *game, u32 handId)
{
    const struct BlackjackHand *hand = &game->hands[handId];
    u32 player = Blackjack_Total(hand, NULL), dealer = Blackjack_Total(&game->dealer, NULL);
    bool32 dealerNatural = Blackjack_IsNatural(game, &game->dealer);

    if (player > 21)
        return BLACKJACK_BUST;
    if (Blackjack_IsNatural(game, hand))
        return dealerNatural ? BLACKJACK_PUSH : BLACKJACK_NATURAL;
    if (dealerNatural)
        return BLACKJACK_LOSE;
    if (dealer > 21 || player > dealer)
        return BLACKJACK_WIN;
    return player == dealer ? BLACKJACK_PUSH : BLACKJACK_LOSE;
}

u32 Blackjack_Payout(const struct Blackjack *game, u32 handId)
{
    u32 bet = game->hands[handId].bet;

    switch (Blackjack_GetResult(game, handId))
    {
    case BLACKJACK_NATURAL:
        return bet + bet * 3 / 2;
    case BLACKJACK_WIN:
        return bet * 2;
    case BLACKJACK_PUSH:
        return bet;
    default:
        return 0;
    }
}

// ---- Liar's dice

void LiarsDice_Start(struct LiarsDice *game)
{
    game->playersIn = (1 << LIAR_PLAYERS) - 1;
    game->turn = Casino_Random(LIAR_PLAYERS);
    LiarsDice_Roll(game);
}

void LiarsDice_Roll(struct LiarsDice *game)
{
    u32 i, j;

    for (i = 0; i < LIAR_PLAYERS; i++)
    {
        for (j = 0; j < LIAR_DICE; j++)
            game->dice[i][j] = game->playersIn & (1 << i) ? Casino_Random(6) + 1 : 0;
    }
    for (i = 0; i < ARRAY_COUNT(game->claims); i++)
        game->claims[i] = 0;
    game->bid.count = game->bid.face = 0;
    game->bidder = game->turn;
}

u32 LiarsDice_PlayersIn(const struct LiarsDice *game)
{
    u32 i, n = 0;

    for (i = 0; i < LIAR_PLAYERS; i++)
        n += game->playersIn >> i & 1;
    return n;
}

u32 LiarsDice_NextSeat(const struct LiarsDice *game, u32 seat)
{
    do
        seat = (seat + 1) % LIAR_PLAYERS;
    while (!(game->playersIn & (1 << seat)) && game->playersIn);
    return seat;
}

u32 LiarsDice_DiceInPlay(const struct LiarsDice *game)
{
    return LiarsDice_PlayersIn(game) * LIAR_DICE;
}

// More dice, or as many of a higher number
bool32 LiarsDice_IsBidAllowed(struct LiarBid last, struct LiarBid bid, u32 diceInPlay)
{
    if (bid.face < 2 || bid.face > 6 || bid.count == 0 || bid.count > diceInPlay)
        return FALSE;
    return bid.count > last.count || (bid.count == last.count && bid.face > last.face);
}

bool32 LiarsDice_LowestBid(struct LiarBid last, u32 face, u32 diceInPlay, struct LiarBid *bid)
{
    bid->face = face;
    bid->count = last.count == 0 ? 1 : last.count + (face <= last.face);
    return LiarsDice_IsBidAllowed(last, *bid, diceInPlay);
}

void LiarsDice_Bid(struct LiarsDice *game, struct LiarBid bid)
{
    game->bid = bid;
    game->bidder = game->turn;
    game->claims[bid.face]++;
    game->turn = LiarsDice_NextSeat(game, game->turn);
}

static u32 CountFace(const u8 *dice, u32 face)
{
    u32 i, n = 0;

    for (i = 0; i < LIAR_DICE; i++)
        n += dice[i] == face || dice[i] == 1;
    return n;
}

u32 LiarsDice_Count(const struct LiarsDice *game, u32 face)
{
    u32 i, n = 0;

    for (i = 0; i < LIAR_PLAYERS; i++)
    {
        if (game->playersIn & (1 << i))
            n += CountFace(game->dice[i], face);
    }
    return n;
}

u32 LiarsDice_Call(struct LiarsDice *game)
{
    u32 out = LiarsDice_Count(game, game->bid.face) >= game->bid.count ? game->turn : game->bidder;

    game->playersIn &= ~(1 << out);
    game->turn = LiarsDice_NextSeat(game, out);
    return out;
}

void LiarsDice_GetView(const struct LiarsDice *game, u32 seat, struct LiarView *view)
{
    u32 i;

    for (i = 0; i < LIAR_DICE; i++)
        view->own[i] = game->dice[seat][i];
    for (i = 0; i < ARRAY_COUNT(view->claims); i++)
        view->claims[i] = game->claims[i];
    view->numOtherDice = LiarsDice_DiceInPlay(game) - LIAR_DICE;
    view->bid = game->bid;
}

u32 LiarsDice_Pot(u32 bet)
{
    return bet * 7 / 2;
}

// The chance, out of 255, that at least [k] of [n] dice are a given number or a one
static const u8 sChance[16][16] =
{
    {255,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0},
    {255,  85,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0},
    {255, 142,  28,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0},
    {255, 179,  66,   9,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0},
    {255, 205, 104,  28,   3,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0},
    {255, 221, 137,  54,  12,   1,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0},
    {255, 233, 165,  82,  26,   5,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0},
    {255, 240, 188, 109,  44,  12,   2,   0,   0,   0,   0,   0,   0,   0,   0,   0},
    {255, 245, 205, 136,  66,  22,   5,   1,   0,   0,   0,   0,   0,   0,   0,   0},
    {255, 248, 219, 159,  89,  37,  11,   2,   0,   0,   0,   0,   0,   0,   0,   0},
    {255, 251, 228, 179, 112,  54,  20,   5,   1,   0,   0,   0,   0,   0,   0,   0},
    {255, 252, 236, 195, 134,  74,  31,  10,   2,   0,   0,   0,   0,   0,   0,   0},
    {255, 253, 241, 209, 155,  94,  45,  17,   5,   1,   0,   0,   0,   0,   0,   0},
    {255, 254, 245, 220, 173, 114,  62,  26,   9,   2,   0,   0,   0,   0,   0,   0},
    {255, 254, 248, 228, 188, 134,  79,  38,  15,   4,   1,   0,   0,   0,   0,   0},
    {255, 254, 250, 235, 202, 152,  97,  52,  22,   8,   2,   0,   0,   0,   0,   0},
};

struct LiarCharacter
{
    u8 nerve;   // calls a bid once it's less likely than this, out of 255
    u8 bluff;   // how often, out of 100, a bid is on any old number
    u8 push;    // how often, out of 100, the count goes one higher than it has to
    u8 trust;   // how often, out of 100, others' bids are taken as a sign of what they hold
    u8 open;    // an opening bid counts on one die in this many of the others'
};

static const struct LiarCharacter sLiarCharacters[] =
{
    [LIAR_SEAT_PLAYER] = { 95,  0,  0, 100,  7}, // nobody in the game plays this: it's the best way found to beat the other three
    [LIAR_SEAT_MEI]    = {125,  0,  0, 100,  5},
    [LIAR_SEAT_HOUSE]  = {110,  4,  0, 100, 10},
    [LIAR_SEAT_REX]    = { 95, 25, 10,  80,  5},
#ifdef CASINO_SIMULATION
    {100, 10, 10,  50,  5}, // an ordinary player
    { 85,  0,  0, 100,  3}, // the best found against a bid of MEI's, the house's and REX's
    { 60,  0,  0, 100,  7},
    { 60,  0,  0, 100, 30},
#endif
};

// How likely a bid is to be true for somebody holding view->own. [believed] dice of that number are taken as read from the others' bids
static u32 LiarChance(const struct LiarView *view, struct LiarBid bid, u32 believed)
{
    u32 own = CountFace(view->own, bid.face), others = view->numOtherDice;

    if (believed > others)
        believed = others;
    if (bid.count <= own + believed)
        return 255;
    if (bid.count > own + others)
        return 0;
    return sChance[others - believed][bid.count - own - believed];
}

struct LiarBid LiarsDice_Think(const struct LiarView *view, u32 character)
{
    const struct LiarCharacter *who = &sLiarCharacters[character];
    struct LiarBid bid, best = {0, 0};
    u32 face, chance, bestChance = 0, total = view->numOtherDice + LIAR_DICE;
    bool32 trusting = Casino_Random(100) < who->trust, bluffing = Casino_Random(100) < who->bluff;

    for (face = 2; face <= 6; face++)
    {
        if (view->bid.count == 0)
        {
            // To open: what's held, and some of what the others ought to
            bid.face = face;
            bid.count = CountFace(view->own, face) + view->numOtherDice / who->open;
            if (bid.count == 0)
                bid.count = 1;
            chance = CountFace(view->own, face) * 40 + Casino_Random(30);
        }
        else
        {
            if (!LiarsDice_LowestBid(view->bid, face, total, &bid))
                continue;
            chance = LiarChance(view, bid, trusting && view->claims[face] ? 1 : 0);
        }
        if (bluffing)
            chance = chance / 4 + Casino_Random(150);
        if (chance >= bestChance)
        {
            best = bid;
            bestChance = chance;
        }
    }

    if (view->bid.count != 0)
    {
        u32 truth = LiarChance(view, view->bid, trusting ? 1 : 0);

        // Call when the last bid looks like a lie, and more so than the best that could be said in answer
        if (best.count == 0 || (truth < who->nerve && 255 - truth > bestChance))
            return (struct LiarBid){0, 0};
    }
    if (best.count < total && best.count != 0 && Casino_Random(100) < who->push)
    {
        struct LiarBid higher = {best.count + 1, best.face};
        if (LiarChance(view, higher, trusting ? 1 : 0) >= who->nerve || (bluffing && view->bid.count == 0))
            best = higher;
    }
    return best;
}

// ---- Lucky wheel

// 1 x6, 1 x3, 4 x2, 2 x1 and 12 that pay nothing: 19 back for every 20
const u8 gLuckyWheelWedges[WHEEL_WEDGES] = {6, 0, 2, 0, 1, 0, 0, 2, 0, 0, 3, 0, 0, 2, 0, 1, 0, 0, 2, 0};

u32 LuckyWheel_Spin(void)
{
    return Casino_Random(WHEEL_WEDGES);
}
