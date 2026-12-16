/* Plays the casino's games millions of times with the game's own rules (src/casino_rules.c):
     cc -O2 -iquote include -o /tmp/simulate dev_scripts/juran_casino/games/simulate.c && /tmp/simulate */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint32_t bool32;
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))
#define CASINO_SIMULATION
#include "../../../include/casino_rules.h"
static uint64_t sSeed = 88172645463325252ull;
u32 Casino_Random(u32 n)
{
    sSeed ^= sSeed << 13; sSeed ^= sSeed >> 7; sSeed ^= sSeed << 17;
    return (u32)((sSeed >> 11) % n);
}
#include "../../../src/casino_rules.c"

/* ---- blackjack. H hit, S stand, D double or hit, d double or stand, P split */
static const char *HARD[] = { /* 8 and under to 17, against 2 3 4 5 6 7 8 9 T A */
    "HHHHHHHHHH", "HDDDDHHHHH", "DDDDDDDDHH", "DDDDDDDDDH", "HHSSSHHHHH", "SSSSSHHHHH", "SSSSSHHHHH", "SSSSSHHHHH", "SSSSSHHHHH", "SSSSSSSSSS"};
static const char *SOFT[] = { /* A2 to A9 */
    "HHHDDHHHHH", "HHHDDHHHHH", "HHDDDHHHHH", "HHDDDHHHHH", "HDDDDHHHHH", "SddddSSHHH", "SSSSSSSSSS", "SSSSSSSSSS"};
static const char *PAIR[] = { /* A, 2 to T */
    "PPPPPPPPPP", "PPPPPPHHHH", "PPPPPPHHHH", "HHHPPHHHHH", "DDDDDDDDHH", "PPPPPHHHHH", "PPPPPPHHHH", "PPPPPPPPPP", "PPPPPSPPSS", "SSSSSSSSSS"};

static char Choose(struct Blackjack *g, u32 h, int style)
{
    struct BlackjackHand *hand = &g->hands[h];
    bool32 soft;
    u32 total = Blackjack_Total(hand, &soft), up = CARD_RANK(g->dealer.cards[0]), r = CARD_RANK(hand->cards[0]);
    u32 c = up == 0 ? 9 : up >= 9 ? 8 : up - 1;
    if (style == 1) return total < 17 ? 'H' : 'S';              /* plays like the dealer */
    if (style == 2) return total < 12 ? 'H' : 'S';              /* never risks going over */
    if (Blackjack_CanSplit(g, 9999) && PAIR[r >= 9 ? 9 : r][c] == 'P') return 'P';
    char m = soft ? (total >= 20 ? 'S' : total < 13 ? 'H' : SOFT[total - 13][c]) : HARD[total <= 8 ? 0 : total >= 17 ? 9 : total - 8][c];
    if (m == 'D' || m == 'd') return Blackjack_CanDouble(g, h, 9999) ? 'D' : m == 'D' ? 'H' : 'S';
    return m;
}

static void Cards(int style, const char *name, long n)
{
    double put = 0, back = 0, first = 0; long wins = 0, pushes = 0, naturals = 0;
    for (long i = 0; i < n; i++)
    {
        struct Blackjack g;
        Blackjack_Deal(&g, 100);
        if (!Blackjack_IsNatural(&g, &g.dealer))
            for (u32 h = 0; h < g.numHands; h++)
                while (!Blackjack_IsHandOver(&g, h))
                {
                    char m = Choose(&g, h, style);
                    if (m == 'P') { Blackjack_Split(&g); continue; }
                    if (m == 'S') break;
                    if (m == 'D') { g.hands[h].bet *= 2; Blackjack_Draw(&g, &g.hands[h]); break; }
                    Blackjack_Draw(&g, &g.hands[h]);
                }
        while (Blackjack_DealerDraws(&g)) Blackjack_Draw(&g, &g.dealer);
        double b = 0, p = 0;
        for (u32 h = 0; h < g.numHands; h++) { b += g.hands[h].bet; p += Blackjack_Payout(&g, h); }
        put += b; back += p; first += 100; wins += p > b; pushes += p == b;
        naturals += Blackjack_GetResult(&g, 0) == BLACKJACK_NATURAL;
    }
    printf("blackjack  %-28s loses %5.2f%% of the first bet | returns %6.2f%% of all bet | wins %4.1f%% ties %4.1f%% blackjacks %4.2f%%\n",
           name, 100 * (put - back) / first, 100 * back / put, 100. * wins / n, 100. * pushes / n, 100. * naturals / n);
}

/* ---- liar's dice. The player's seat: a character, or one of these */
enum { ALWAYS_CALL = 10, SHARP, CAUTIOUS, RANDOM, READER };
static double P(int n, int k) { return k <= 0 ? 1 : k > n ? 0 : sChance[n][k] / 255.; }

static struct LiarBid Player(const struct LiarView *v, int style)
{
    struct LiarBid none = {0, 0}, b, best = none;
    double p, top = -1;
    u32 total = v->numOtherDice + LIAR_DICE;
    if (style < ALWAYS_CALL) return LiarsDice_Think(v, style);
    if (v->bid.count && (style == ALWAYS_CALL || (style == RANDOM && Casino_Random(3) == 0))) return none;
    for (u32 f = 2; f <= 6; f++)
        for (u32 up = 0; up < 3; up++)
        {
            int own = CountFace(v->own, f);
            if (!LiarsDice_LowestBid(v->bid, f, total, &b)) continue;
            b.count += up;
            if (v->bid.count == 0 && up == 0 && style == SHARP) b.count = own + v->numOtherDice / 5 > 0 ? own + v->numOtherDice / 5 : 1;
            if (b.count > total) continue;
            p = P(v->numOtherDice, b.count - own);
            if (style == RANDOM) p = Casino_Random(1000) / 1000.;
            if (style == SHARP) p += v->bid.count ? .02 * up * (p > .8) : (b.count > 3) * .1 * (p > .5);   /* squeezes whoever's next */
            if (p > top) top = p, best = b;
        }
    if (v->bid.count)
    {
        double t = P(v->numOtherDice - (style == SHARP), v->bid.count - CountFace(v->own, v->bid.face) - (style == SHARP));
        if (best.count == 0 || 1 - t > top - (style == CAUTIOUS ? .1 : 0)) return none;
    }
    return best;
}

static void Dice(int style, const char *name, long n)
{
    long won[LIAR_PLAYERS] = {0}, bids = 0, rounds = 0, lies = 0, calls = 0;
    for (long i = 0; i < n; i++)
    {
        struct LiarsDice g;
        LiarsDice_Start(&g);
        while (LiarsDice_PlayersIn(&g) > 1)
        {
            struct LiarView v;
            rounds++;
            for (;;)
            {
                LiarsDice_GetView(&g, g.turn, &v);
                struct LiarBid b = g.turn == LIAR_SEAT_PLAYER ? Player(&v, style != READER ? style : g.bid.count ? LIAR_PLAYERS + g.bidder : 0) : LiarsDice_Think(&v, g.turn);
                if (b.count == 0) break;
                if (!LiarsDice_IsBidAllowed(g.bid, b, LiarsDice_DiceInPlay(&g))) { printf("ILLEGAL %d %d after %d %d\n", b.count, b.face, g.bid.count, g.bid.face); return; }
                LiarsDice_Bid(&g, b); bids++;
            }
            u32 caller = g.turn;
            u32 out = LiarsDice_Call(&g);
            calls++; lies += out != caller;
            LiarsDice_Roll(&g);
        }
        for (u32 s = 0; s < LIAR_PLAYERS; s++) won[s] += g.playersIn >> s & 1;
    }
    printf("liar's dice %-27s wins %5.2f%% returns %6.2f%% | MEI %4.1f HOUSE %4.1f REX %4.1f | %.1f bids a round, %.0f%% of calls right\n", name,
           100. * won[0] / n, 100. * won[0] / n * LiarsDice_Pot(100) / 100, 100. * won[1] / n, 100. * won[2] / n, 100. * won[3] / n, (double)bids / rounds, 100. * lies / calls);
}

int main(void)
{
    Cards(0, "by the book", 20000000), Cards(1, "like the dealer", 5000000), Cards(2, "never goes over", 5000000);
    Dice(READER, "best found, reads the bidder", 4000000), Dice(0, "best found, plays the bids", 4000000), Dice(SHARP, "a sharp who knows the odds", 2000000), Dice(CAUTIOUS, "goes by the odds", 2000000), Dice(LIAR_PLAYERS, "an ordinary player", 2000000);
    Dice(1, "plays like MEI", 1000000), Dice(2, "plays like the HOUSE", 1000000), Dice(3, "plays like REX", 1000000);
    Dice(ALWAYS_CALL, "always calls", 1000000), Dice(RANDOM, "bids at random", 1000000);
    double back = 0; long n = 20000000;
    for (long i = 0; i < n; i++) back += gLuckyWheelWedges[LuckyWheel_Spin()];
    u32 sum = 0;
    for (u32 i = 0; i < WHEEL_WEDGES; i++) sum += gLuckyWheelWedges[i];
    printf("lucky wheel: returns %.2f%% (exactly %.2f%%)\n", 100 * back / n, 100. * sum / WHEEL_WEDGES);
}
