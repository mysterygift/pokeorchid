#ifndef GUARD_CASINO_RULES_H
#define GUARD_CASINO_RULES_H

// The rules of the Juran City casino's games: no screens, no save data, only what is and isn't allowed and what it pays.
// test/casino_rules.c tests them; dev_scripts/juran_casino/games/simulate.c plays them millions of times for docs/orchid/juran_casino_games.md

#define CASINO_MIN_BET  10
#define CASINO_MAX_BET  100
#define CASINO_BET_STEP 10

u32 Casino_Random(u32 n); // 0 to n - 1
u32 Casino_MaxBet(u32 coins); // the most that can be put down, 0 if it isn't enough to play

// ---- Blackjack: one player against the dealer, six decks shuffled for every hand

#define CARD_SUITS      4
#define CARD_RANKS      13
#define CARDS_IN_DECK   (CARD_SUITS * CARD_RANKS)
#define SHOE_DECKS      6
#define HAND_MAX_CARDS  11 // a hand that gets this far without going over stands

#define CARD_RANK(card) ((card) % CARD_RANKS) // 0 is the ace, 10 to 12 the jack, queen and king
#define CARD_SUIT(card) ((card) / CARD_RANKS)

enum BlackjackResult
{
    BLACKJACK_LOSE,
    BLACKJACK_BUST,
    BLACKJACK_PUSH,
    BLACKJACK_WIN,
    BLACKJACK_NATURAL, // 21 with the first two cards: pays 3 to 2
};

struct BlackjackHand
{
    u16 bet;
    u8 numCards;
    u8 cards[HAND_MAX_CARDS];
};

struct Blackjack
{
    u16 cardsLeft;
    u8 dealt[CARDS_IN_DECK]; // how many of each have left the shoe
    struct BlackjackHand dealer;
    struct BlackjackHand hands[2];
    u8 numHands;
};

void Blackjack_Deal(struct Blackjack *game, u32 bet); // two cards each; the dealer's second is face down
u32 Blackjack_Draw(struct Blackjack *game, struct BlackjackHand *hand);
u32 Blackjack_Total(const struct BlackjackHand *hand, bool32 *isSoft);
bool32 Blackjack_IsNatural(const struct Blackjack *game, const struct BlackjackHand *hand);
bool32 Blackjack_IsHandOver(const struct Blackjack *game, u32 handId); // nothing more to decide
bool32 Blackjack_CanDouble(const struct Blackjack *game, u32 handId, u32 coins);
bool32 Blackjack_CanSplit(const struct Blackjack *game, u32 coins);
void Blackjack_Split(struct Blackjack *game); // the second bet, and a card on each
bool32 Blackjack_DealerDraws(const struct Blackjack *game);
enum BlackjackResult Blackjack_GetResult(const struct Blackjack *game, u32 handId);
u32 Blackjack_Payout(const struct Blackjack *game, u32 handId); // what comes back, the bet included

// ---- Liar's dice: five dice each, ones count as anything, and whoever is wrong when a bid is called is out. The last one in takes the pot:
// three and a half of the four bets. The house keeps the rest, or the best player there could be would make coins for ever

#define LIAR_PLAYERS   4
#define LIAR_DICE      5

enum LiarSeat
{
    LIAR_SEAT_PLAYER,
    LIAR_SEAT_MEI,   // careful
    LIAR_SEAT_HOUSE, // plays the odds
    LIAR_SEAT_REX,   // bluffs
};

struct LiarBid
{
    u8 count; // 0: no bid yet. As a move, 0 calls the last bid a lie
    u8 face;  // 2 to 6
};

struct LiarsDice
{
    u8 dice[LIAR_PLAYERS][LIAR_DICE];
    u8 playersIn; // a bit for each seat
    u8 turn;
    u8 bidder;
    struct LiarBid bid;
    u8 claims[7]; // how many different seats have bid on each number this round
};

// All that somebody at the table can see. The AI is handed this and never the game, so it can't peek under a cup
struct LiarView
{
    u8 own[LIAR_DICE];
    u8 numOtherDice;
    struct LiarBid bid;
    u8 claims[7];
};

void LiarsDice_Start(struct LiarsDice *game); // everybody in, anybody first
void LiarsDice_Roll(struct LiarsDice *game);  // a round: new dice, no bid
u32 LiarsDice_PlayersIn(const struct LiarsDice *game);
u32 LiarsDice_NextSeat(const struct LiarsDice *game, u32 seat);
u32 LiarsDice_DiceInPlay(const struct LiarsDice *game);
bool32 LiarsDice_IsBidAllowed(struct LiarBid last, struct LiarBid bid, u32 diceInPlay);
bool32 LiarsDice_LowestBid(struct LiarBid last, u32 face, u32 diceInPlay, struct LiarBid *bid); // FALSE if there's none left on that number
void LiarsDice_Bid(struct LiarsDice *game, struct LiarBid bid); // by whoever's turn it is
u32 LiarsDice_Count(const struct LiarsDice *game, u32 face); // under all the cups, ones included
u32 LiarsDice_Call(struct LiarsDice *game); // by whoever's turn it is. Returns the seat that's out
void LiarsDice_GetView(const struct LiarsDice *game, u32 seat, struct LiarView *view);
struct LiarBid LiarsDice_Think(const struct LiarView *view, u32 character);
u32 LiarsDice_Pot(u32 bet);

// ---- Lucky wheel: twenty wedges, each as likely as the next

#define WHEEL_WEDGES 20

extern const u8 gLuckyWheelWedges[WHEEL_WEDGES]; // what each multiplies the bet by

u32 LuckyWheel_Spin(void); // the wedge it stops on, settled before it moves

#endif // GUARD_CASINO_RULES_H
