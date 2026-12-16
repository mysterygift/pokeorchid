#include "global.h"
#include "casino_games.h"
#include "casino_rules.h"
#include "coins.h"
#include "main.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/coins.h"
#include "constants/songs.h"
#include "data/casino_games.h"

// Blackjack, against the dealer. What's allowed and what it pays is in casino_rules.c: this is the table

#define CARD_BACK   CARDS_IN_DECK
#define SHOE_X      144
#define SHOE_Y      12
#define DEALER_Y    17
#define PLAYER_Y    106
#define SLIDE_TIME  14
#define TURN_TIME   12
#define MAX_SEEN    10 // sprites for a hand. The rare card after that lands on the last

enum
{
    HAND_LEFT, // or the only one
    HAND_RIGHT,
    HAND_DEALER,
    NUM_HANDS,
};

enum
{
    MENU_HIT,
    MENU_STAND,
    MENU_DOUBLE,
    MENU_SPLIT,
    NUM_MENU,
};

struct TableCard
{
    struct Sprite *sprite;
    u8 card;
    u8 turning; // frames into being turned over
    u8 wait;    // frames before it starts to
    bool8 faceUp;
};

struct BlackjackTable
{
    struct Blackjack game;
    struct TableCard cards[NUM_HANDS][MAX_SEEN];
    u8 shown[NUM_HANDS]; // how many cards of each hand have been dealt
    struct Sprite *chips[2][CHIPS_IN_STACK + 1];
    u8 hand;   // being played
    u8 cursor;
    u8 step;
    bool8 full;
};

#define sTable ((struct BlackjackTable *)gCasino->work)

static const u32 sTable_Gfx[] = INCGFX_U32("graphics/casino/blackjack.png", ".4bpp.smol");
static const u16 sTable_Map[] = INCBIN_U16("graphics/casino/blackjack.bin");
static const u16 sTable_Pal[] = INCGFX_U16("graphics/casino/blackjack.pal", ".gbapal");

static const u8 sSparkles[][2] = {{20, 60}, {34, 100}, {150, 62}, {138, 116}, {24, 30}, {128, 24}, {156, 96}};

static const u8 *const sRules[] =
{
    COMPOUND_STRING("BLACKJACK"),
    COMPOUND_STRING("GET NEARER 21 THAN THE"),
    COMPOUND_STRING("DEALER, BUT NOT OVER"),
    COMPOUND_STRING("ACES ARE 1 OR 11"),
    COMPOUND_STRING("J, Q AND K ARE 10"),
    COMPOUND_STRING("DOUBLE: TWICE THE BET,"),
    COMPOUND_STRING("AND ONE LAST CARD"),
    COMPOUND_STRING("SPLIT: A PAIR BECOMES"),
    COMPOUND_STRING("TWO HANDS, TWO BETS"),
    COMPOUND_STRING("DEALER STANDS ON 17"),
    NULL,
};

static void State_Bet(void);
static void State_Deal(void);
static void State_CheckBlackjack(void);
static void State_Play(void);
static void State_HandDone(void);
static void State_TurnHole(void);
static void State_Dealer(void);
static void State_Result(void);
static void State_Again(void);

static struct BlackjackHand *GetHand(u32 hand)
{
    return hand == HAND_DEALER ? &sTable->game.dealer : &sTable->game.hands[hand];
}

// ---- The cards

static void GetCardPos(u32 hand, u32 i, u32 count, s32 *x, s32 *y)
{
    bool32 split = sTable->game.numHands == 2 && hand != HAND_DEALER;
    s32 middle = !split ? 88 : hand == HAND_LEFT ? 48 : 128, step = split ? 14 : 16, room = split ? 74 : 150;

    count = min(count, MAX_SEEN);
    if (count > 1 && (s32)(count - 1) * step + 24 > room)
        step = (room - 24) / (count - 1);
    // the first two are dealt where they'd sit anyway, so nothing moves until a third comes
    *x = middle - 12 - (s32)(max(count, 2) - 1) * step / 2 + i * step - 3;
    *y = hand == HAND_DEALER ? DEALER_Y : PLAYER_Y;
}

static void LayOut(u32 hand)
{
    u32 i, count = sTable->shown[hand];
    s32 x, y;

    for (i = 0; i < min(count, MAX_SEEN); i++)
    {
        GetCardPos(hand, i, count, &x, &y);
        Casino_Glide(sTable->cards[hand][i].sprite, SHEET_CARD, x, y, SLIDE_TIME, 0);
    }
}

static void TurnCard(struct TableCard *card, u32 wait)
{
    card->wait = wait;
    card->turning = 1;
}

// The next of a hand's cards comes out of the shoe
static void DealCard(u32 hand, bool32 faceUp)
{
    u32 i = sTable->shown[hand]++;
    struct TableCard *card = &sTable->cards[hand][min(i, MAX_SEEN - 1)];

    card->card = GetHand(hand)->cards[i];
    card->faceUp = FALSE;
    if (card->sprite == NULL)
        card->sprite = Casino_AddSprite(SHEET_CARD, CASINO_PAL_CARD, 0, SHOE_X, SHOE_Y, 40 - min(i, MAX_SEEN - 1));
    if (card->sprite == NULL)
        return;
    Casino_PlaceSprite(card->sprite, SHEET_CARD, SHOE_X, SHOE_Y);
    Casino_LoadCard(card->sprite, CARD_BACK);
    LayOut(hand);
    if (faceUp)
        TurnCard(card, SLIDE_TIME - 4);
    PlaySE(SE_RG_CARD_FLIP);
}

static void UpdateCards(void)
{
    u32 hand, i;

    for (hand = 0; hand < NUM_HANDS; hand++)
    {
        for (i = 0; i < MAX_SEEN; i++)
        {
            struct TableCard *card = &sTable->cards[hand][i];
            if (card->sprite == NULL || card->turning == 0)
                continue;
            if (card->wait != 0)
            {
                card->wait--;
                continue;
            }
            if (card->turning == 1)
                Casino_LetTurn(card->sprite);
            if (card->turning == TURN_TIME / 2)
            {
                Casino_LoadCard(card->sprite, card->card);
                card->faceUp = TRUE;
            }
            if (card->turning >= TURN_TIME)
            {
                Casino_StopTurning(card->sprite);
                card->turning = 0;
                continue;
            }
            // narrower to the middle of the turn, then wider
            Casino_Turn(card->sprite, 0, max(24, abs(0x100 - (s32)card->turning * 0x200 / TURN_TIME)), 0x100);
            card->turning++;
        }
    }
}

static bool32 AreCardsMoving(void)
{
    u32 hand, i;

    for (hand = 0; hand < NUM_HANDS; hand++)
    {
        for (i = 0; i < MAX_SEEN; i++)
        {
            if (sTable->cards[hand][i].turning != 0 || Casino_IsGliding(sTable->cards[hand][i].sprite))
                return TRUE;
        }
    }
    return FALSE;
}

static void ClearTable(void)
{
    u32 hand, i;

    for (hand = 0; hand < NUM_HANDS; hand++)
    {
        for (i = 0; i < MAX_SEEN; i++)
            Casino_RemoveSprite(&sTable->cards[hand][i].sprite);
        sTable->shown[hand] = 0;
    }
    Casino_ClearChips(sTable->chips[0]);
    Casino_ClearChips(sTable->chips[1]);
    Casino_StopSparkling();
    Casino_Rect(0, 78, 175, 104, 0); // the split hands' totals
    sTable->game.numHands = 1;
    sTable->game.hands[0].numCards = sTable->game.hands[1].numCards = sTable->game.dealer.numCards = 0;
}

// ---- The panel

// What the cards that are face up come to
static u32 ShownTotal(u32 hand)
{
    struct BlackjackHand seen = *GetHand(hand);
    u32 i;

    if (hand == HAND_DEALER && seen.numCards >= 2 && sTable->shown[hand] >= 2 && !sTable->cards[HAND_DEALER][1].faceUp)
        seen.numCards = 1;
    else
        seen.numCards = min(seen.numCards, sTable->shown[hand]);
    for (i = 0; i < min(seen.numCards, MAX_SEEN); i++)
    {
        if (!sTable->cards[hand][i].faceUp)
            seen.numCards = i;
    }
    return Blackjack_Total(&seen, NULL);
}

static u32 TotalBet(void)
{
    return sTable->game.hands[0].bet + (sTable->game.numHands == 2 ? sTable->game.hands[1].bet : 0);
}

static void DrawTotals(void)
{
    u32 total, i;

    Casino_Rect(179, 34, 237, 70, 0);
    Casino_Text(181, 37, COMPOUND_STRING("DEALER"), UI_AMBER, UI_BLACK);
    total = ShownTotal(HAND_DEALER);
    if (total != 0)
        Casino_Number(235, 37, total, UI_WHITE, UI_BLACK);
    Casino_Text(181, 48, COMPOUND_STRING("YOU"), UI_AMBER, UI_BLACK);
    total = ShownTotal(sTable->hand);
    if (total != 0)
        Casino_Number(235, 48, total, UI_WHITE, UI_BLACK);
    Casino_Text(181, 59, COMPOUND_STRING("BET"), UI_AMBER, UI_BLACK);
    Casino_Number(235, 59, TotalBet(), UI_WHITE, UI_BLACK);
    Casino_Rect(180, 70, 235, 70, UI_BLACK);

    if (sTable->game.numHands != 2)
        return;
    for (i = 0; i < 2; i++)
    {
        u32 x = i == 0 ? 64 : 144;
        Casino_Rect(x, 91, x + 18, 102, 0);
        total = ShownTotal(i);
        if (total == 0)
            continue;
        Casino_Box(x, 91, x + (total < 10 ? 10 : 15), 101, i == sTable->hand ? UI_RUST : UI_INK, UI_BLACK, 1);
        Casino_Number(x + (total < 10 ? 7 : 12), 93, total, UI_WHITE, 0);
    }
}

static bool32 CanChoose(u32 choice)
{
    switch (choice)
    {
    case MENU_DOUBLE:
        return Blackjack_CanDouble(&sTable->game, sTable->hand, GetCoins());
    case MENU_SPLIT:
        return Blackjack_CanSplit(&sTable->game, GetCoins());
    default:
        return TRUE;
    }
}

static void DrawMenu(void)
{
    static const u8 *const sNames[NUM_MENU] = {COMPOUND_STRING("HIT"), COMPOUND_STRING("STAND"), COMPOUND_STRING("DOUBLE"), COMPOUND_STRING("SPLIT")};
    u32 i;

    Casino_Rect(179, 72, 237, 133, 0);
    for (i = 0; i < NUM_MENU; i++)
    {
        s32 y = 77 + i * 14;
        if (i == sTable->cursor)
        {
            Casino_Box(179, y - 3, 236, y + 9, UI_RUST, UI_BLACK, 2);
            Casino_Text(183, y, COMPOUND_STRING("{RIGHT_ARROW}"), UI_WHITE, UI_BLACK);
        }
        Casino_Text(192, y, sNames[i], CanChoose(i) ? UI_WHITE : UI_OFF, UI_BLACK);
    }
}

static void ClearMenu(void)
{
    Casino_Rect(179, 72, 237, 133, 0);
}

static void Say(const u8 *line1, const u8 *line2, u32 color)
{
    Casino_Rect(179, 72, 237, 133, 0);
    Casino_TextMiddle(208, line2 == NULL ? 88 : 80, line1, color, UI_BLACK);
    if (line2 != NULL)
        Casino_TextMiddle(208, 91, line2, color, UI_BLACK);
}

// ---- The game

static void DrawBets(void)
{
    if (sTable->game.numHands == 2)
    {
        Casino_StackChips(sTable->chips[0], sTable->game.hands[0].bet, 46, 100, 20);
        Casino_StackChips(sTable->chips[1], sTable->game.hands[1].bet, 126, 100, 30);
    }
    else
    {
        Casino_StackChips(sTable->chips[0], sTable->game.hands[0].bet, 88, 94, 20);
    }
}

static void State_Bet(void)
{
    if (gCasino->timer == 0)
    {
        if (Casino_MaxBet(GetCoins()) == 0)
        {
            Casino_Go(Casino_State_NoCoins);
            return;
        }
        gCasino->bet = min(gCasino->bet, Casino_MaxBet(GetCoins()));
        gCasino->right = 0;
        ClearTable();
        Casino_ClearPanel();
        Casino_PanelBet();
        Casino_StackChips(sTable->chips[0], gCasino->bet, 88, 94, 20);
        Casino_Bar(COMPOUND_STRING("SELECT"), COMPOUND_STRING("RULES"), COMPOUND_STRING("A"), COMPOUND_STRING("DEAL"), COMPOUND_STRING("B"), COMPOUND_STRING("QUIT"));
    }
    else if (Casino_OpenRules())
    {
        return;
    }
    else if (JOY_NEW(A_BUTTON))
    {
        Casino_HurryCounters();
        Casino_TakeCoins(gCasino->bet);
        Blackjack_Deal(&sTable->game, gCasino->bet);
        sTable->hand = HAND_LEFT;
        sTable->step = 0;
        Casino_ClearPanel();
        Casino_Bar(NULL, NULL, NULL, NULL, NULL, NULL);
        DrawTotals();
        Casino_Go(State_Deal);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Casino_Quit();
    }
    else if (Casino_ChooseBet())
    {
        Casino_PanelBet();
        Casino_StackChips(sTable->chips[0], gCasino->bet, 88, 94, 20);
    }
}

// Yours, the dealer's, yours, and the dealer's again face down
static void State_Deal(void)
{
    if (gCasino->timer % 18 != 10)
        return;
    if (sTable->step < 4)
    {
        DealCard(sTable->step % 2 == 0 ? HAND_LEFT : HAND_DEALER, sTable->step != 3);
        sTable->step++;
        DrawTotals();
    }
    else if (!AreCardsMoving())
    {
        DrawTotals();
        Casino_Go(State_CheckBlackjack);
    }
}

static void State_CheckBlackjack(void)
{
    if (Blackjack_IsNatural(&sTable->game, &sTable->game.hands[0]) || Blackjack_IsNatural(&sTable->game, &sTable->game.dealer))
        Casino_Go(State_TurnHole);
    else
        Casino_Go(State_Play);
}

static void State_Play(void)
{
    s32 move;

    if (gCasino->timer == 0)
    {
        sTable->cursor = MENU_HIT;
        DrawTotals();
        if (Blackjack_IsHandOver(&sTable->game, sTable->hand))
        {
            Casino_Go(State_HandDone);
            return;
        }
        DrawMenu();
        Casino_Bar(NULL, NULL, COMPOUND_STRING("SELECT"), COMPOUND_STRING("RULES"), COMPOUND_STRING("A"), COMPOUND_STRING("OK"));
        return;
    }
    if (Casino_OpenRules())
        return;
    move = JOY_REPEAT(DPAD_DOWN) ? 1 : JOY_REPEAT(DPAD_UP) ? NUM_MENU - 1 : 0;
    if (move != 0)
    {
        sTable->cursor = (sTable->cursor + move) % NUM_MENU;
        PlaySE(SE_SELECT);
        DrawMenu();
    }
    if (!JOY_NEW(A_BUTTON))
        return;
    if (!CanChoose(sTable->cursor))
    {
        PlaySE(SE_FAILURE);
        return;
    }
    ClearMenu();
    Casino_Bar(NULL, NULL, NULL, NULL, NULL, NULL);
    switch (sTable->cursor)
    {
    case MENU_HIT:
        Blackjack_Draw(&sTable->game, &sTable->game.hands[sTable->hand]);
        DealCard(sTable->hand, TRUE);
        sTable->step = FALSE;
        Casino_Go(State_HandDone);
        break;
    case MENU_STAND:
        PlaySE(SE_SELECT);
        sTable->step = TRUE;
        Casino_Go(State_HandDone);
        break;
    case MENU_DOUBLE:
        Casino_TakeCoins(sTable->game.hands[sTable->hand].bet);
        sTable->game.hands[sTable->hand].bet *= 2;
        DrawBets();
        Blackjack_Draw(&sTable->game, &sTable->game.hands[sTable->hand]);
        DealCard(sTable->hand, TRUE);
        sTable->step = TRUE;
        Casino_Go(State_HandDone);
        break;
    case MENU_SPLIT:
        Casino_TakeCoins(sTable->game.hands[0].bet);
        Blackjack_Split(&sTable->game);
        // the second card goes across, and each gets another
        sTable->cards[HAND_RIGHT][0] = sTable->cards[HAND_LEFT][1];
        sTable->cards[HAND_LEFT][1] = (struct TableCard){0};
        if (sTable->cards[HAND_RIGHT][0].sprite != NULL)
            sTable->cards[HAND_RIGHT][0].sprite->subpriority = 40;
        sTable->shown[HAND_LEFT] = sTable->shown[HAND_RIGHT] = 1;
        LayOut(HAND_LEFT);
        LayOut(HAND_RIGHT);
        DrawBets();
        DealCard(HAND_LEFT, TRUE);
        DealCard(HAND_RIGHT, TRUE);
        sTable->step = FALSE;
        Casino_Go(State_HandDone);
        break;
    }
}

// After a card or a stand: the same hand again, the other one, or the dealer. step is whether the player has finished with it
static void State_HandDone(void)
{
    const struct BlackjackHand *hand = &sTable->game.hands[sTable->hand];

    if (AreCardsMoving() || gCasino->timer < 8)
        return;
    if (gCasino->timer == 8 || sTable->step == 2)
        DrawTotals();
    if (Blackjack_Total(hand, NULL) > 21 && sTable->step != 2)
    {
        PlaySE(SE_BOO);
        Say(COMPOUND_STRING("BUST"), NULL, UI_RED);
        sTable->step = 2; // a moment to take it in
        gCasino->timer = 9;
        return;
    }
    if (sTable->step == 2 && gCasino->timer < 40)
        return;
    DrawTotals();
    if (!sTable->step && !Blackjack_IsHandOver(&sTable->game, sTable->hand))
    {
        Casino_Go(State_Play);
    }
    else if (sTable->hand + 1 < sTable->game.numHands)
    {
        sTable->hand++;
        sTable->step = FALSE;
        Casino_Go(State_Play);
    }
    else
    {
        Casino_Go(State_TurnHole);
    }
}

static void State_TurnHole(void)
{
    if (gCasino->timer == 12)
    {
        ClearMenu();
        TurnCard(&sTable->cards[HAND_DEALER][1], 0);
        PlaySE(SE_RG_CARD_FLIP);
    }
    else if (gCasino->timer > 12 && !AreCardsMoving())
    {
        DrawTotals();
        Casino_Go(State_Dealer);
    }
}

static void State_Dealer(void)
{
    if (gCasino->timer < 24 || AreCardsMoving())
        return;
    DrawTotals();
    if (Blackjack_DealerDraws(&sTable->game))
    {
        Blackjack_Draw(&sTable->game, &sTable->game.dealer);
        DealCard(HAND_DEALER, TRUE);
        gCasino->timer = 1;
    }
    else
    {
        Casino_Go(State_Result);
    }
}

static void State_Result(void)
{
    u32 i, paid = 0, bet = TotalBet();
    s32 won;
    enum BlackjackResult result = Blackjack_GetResult(&sTable->game, 0);
    u8 text[10];

    for (i = 0; i < sTable->game.numHands; i++)
        paid += Blackjack_Payout(&sTable->game, i);
    won = paid - bet;
    sTable->full = paid != 0 && !Casino_PayCoins(paid);
    gCasino->right = paid;

    if (sTable->game.numHands == 1 && result == BLACKJACK_NATURAL)
        Say(COMPOUND_STRING("BLACK"), COMPOUND_STRING("JACK!"), UI_GOLD);
    else if (won > 0)
        Say(COMPOUND_STRING("YOU WIN!"), NULL, UI_GOLD);
    else if (won == 0)
        Say(COMPOUND_STRING("A TIE"), NULL, UI_WHITE);
    else if (sTable->game.numHands == 1 && result == BLACKJACK_BUST)
        Say(COMPOUND_STRING("BUST"), NULL, UI_RED);
    else
        Say(COMPOUND_STRING("DEALER"), COMPOUND_STRING("WINS"), UI_RED);

    if (won > 0)
    {
        text[0] = CHAR_PLUS;
        ConvertIntToDecimalStringN(text + 1, won, STR_CONV_MODE_LEFT_ALIGN, 4);
        Casino_TextMiddle(208, 106, text, UI_WHITE, UI_BLACK);
        Casino_Sparkle(sSparkles, result == BLACKJACK_NATURAL && sTable->game.numHands == 1 ? ARRAY_COUNT(sSparkles) : 4);
        PlayFanfare(result == BLACKJACK_NATURAL && sTable->game.numHands == 1 ? MUS_SLOTS_JACKPOT : MUS_SLOTS_WIN);
    }
    else if (won == 0)
    {
        Casino_TextMiddle(208, 106, COMPOUND_STRING("BET BACK"), UI_SILVER, UI_BLACK);
        PlaySE(SE_PIN);
    }
    else
    {
        PlaySE(SE_FAILURE);
    }
    if (sTable->full)
        Casino_TextMiddle(208, 121, COMPOUND_STRING("CASE FULL"), UI_AMBER, UI_BLACK);
    Casino_Bar(NULL, NULL, COMPOUND_STRING("A"), COMPOUND_STRING("AGAIN"), COMPOUND_STRING("B"), COMPOUND_STRING("QUIT"));
    Casino_Go(State_Again);
}

static void State_Again(void)
{
    if (gCasino->timer < 16)
        return;
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        Casino_HurryCounters();
        Casino_Go(State_Bet);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Casino_HurryCounters();
        Casino_Quit();
    }
}

static void OpenTable(void)
{
    sTable->game.numHands = 1;
}

static const struct CasinoGame sBlackjack =
{
    .tiles = sTable_Gfx,
    .map = sTable_Map,
    .palette = sTable_Pal,
    .rules = sRules,
    .open = OpenTable,
    .state = State_Bet,
    .everyFrame = UpdateCards,
    .sheets = 1 << SHEET_DIGITS | 1 << SHEET_SPARKLE | 1 << SHEET_CHIP | 1 << SHEET_CHIP_SHADOW,
    .pals = 1 << CASINO_PAL_DIGITS | 1 << CASINO_PAL_CHIPS | 1 << CASINO_PAL_CUP | 1 << CASINO_PAL_CARD | 1 << CASINO_PAL_JACK | 1 << CASINO_PAL_QUEEN | 1 << CASINO_PAL_KING,
    .workSize = sizeof(struct BlackjackTable),
};

void PlayBlackjack(void)
{
    Casino_Open(&sBlackjack);
}
