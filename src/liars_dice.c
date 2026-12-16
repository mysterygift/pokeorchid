#include "global.h"
#include "casino_games.h"
#include "casino_rules.h"
#include "coins.h"
#include "main.h"
#include "random.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/coins.h"
#include "constants/songs.h"
#include "data/casino_games.h"

// Liar's dice, against two regulars and the house. What's allowed, and what the others do, is in casino_rules.c: this is the table.
// The others' dice are only ever shown here, never passed to whatever decides their bids: that gets a LiarView

#define DEGREES(n) ((n) * 0x10000 / 360)

#define SHAKE_TIME 110 // unless A stops yours
#define LAND_TIME  14  // from stopping to lying still
#define PEEK_TIME  30
#define LIFT_TIME  24
#define LIFTED     34

struct Cup
{
    struct Sprite *sprite, *shadow;
    s16 x, y; // of the cup standing still
    u8 lift;
    s16 timer;  // frames into the shake, or -1
    s16 stopAt; // the frame it's slammed down on
};

struct DiceTable
{
    struct LiarsDice game;
    struct Cup cups[LIAR_PLAYERS];
    struct Sprite *people[LIAR_PLAYERS];
    struct Sprite *dice[LIAR_PLAYERS][LIAR_DICE];
    struct Sprite *chips[LIAR_PLAYERS][CHIPS_IN_STACK + 1];
    struct Sprite *bubbleDie, *panelDie;
    s16 bubbleX, bubbleY; // 0: nobody's speaking
    struct LiarBid choice;
    bool8 onLiar; // the player's cursor
    u8 caller;
    u8 out;
    u8 count;
    u8 step;
    u8 think;
};

#define sTable ((struct DiceTable *)gCasino->work)

static const u32 sTable_Gfx[] = INCGFX_U32("graphics/casino/liars_dice.png", ".4bpp.smol");
static const u16 sTable_Map[] = INCBIN_U16("graphics/casino/liars_dice.bin");
static const u16 sTable_Pal[] = INCGFX_U16("graphics/casino/liars_dice.pal", ".gbapal");

static const u8 *const sNames[LIAR_PLAYERS] = {COMPOUND_STRING("YOU"), COMPOUND_STRING("MEI"), COMPOUND_STRING("HOUSE"), COMPOUND_STRING("REX")};
static const u8 sSeatX[LIAR_PLAYERS] = {88, 29, 88, 147};
static const u8 sPeoplePals[LIAR_PLAYERS] = {0, CASINO_PAL_MEI, CASINO_PAL_HOUSE, CASINO_PAL_REX};
static const u8 sSparkles[][2] = {{20, 68}, {40, 92}, {150, 72}, {128, 96}, {66, 62}, {112, 64}};

static const u8 *const sRules[] =
{
    COMPOUND_STRING("LIAR'S DICE"),
    COMPOUND_STRING("EVERYONE HIDES 5 DICE"),
    COMPOUND_STRING("BID HOW MANY OF A NUMBER"),
    COMPOUND_STRING("ARE UNDER ALL THE CUPS"),
    COMPOUND_STRING("1 COUNTS AS ANYTHING"),
    COMPOUND_STRING("THE NEXT BID MUST BE MORE"),
    COMPOUND_STRING("OR THE SAME AND HIGHER"),
    COMPOUND_STRING("TOO MANY? CALL LIAR!"),
    COMPOUND_STRING("WHOEVER IS WRONG IS OUT"),
    COMPOUND_STRING("LAST ONE IN TAKES THE POT"),
    NULL,
};

static const u8 sArrowUp[3][5] =
{
    {0, 0, UI_WHITE, 0, 0},
    {0, UI_WHITE, UI_WHITE, UI_WHITE, 0},
    {UI_WHITE, UI_WHITE, UI_WHITE, UI_WHITE, UI_WHITE},
};

static const u8 sArrowDown[3][5] =
{
    {UI_WHITE, UI_WHITE, UI_WHITE, UI_WHITE, UI_WHITE},
    {0, UI_WHITE, UI_WHITE, UI_WHITE, 0},
    {0, 0, UI_WHITE, 0, 0},
};

static void State_Bet(void);
static void State_Ante(void);
static void State_Shake(void);
static void State_Peek(void);
static void State_Turn(void);
static void State_Think(void);
static void State_Choose(void);
static void State_AfterBid(void);
static void State_Call(void);
static void State_Lift(void);
static void State_Count(void);
static void State_Verdict(void);
static void State_Win(void);
static void State_Again(void);

static bool32 IsIn(u32 seat)
{
    return sTable->game.playersIn >> seat & 1;
}

// ---- Cups

static void PoseCup(struct Cup *cup, s32 dx, s32 lift, s32 angle, s32 wide, s32 tall)
{
    if (cup->sprite == NULL)
        return;
    cup->lift = lift;
    cup->sprite->x = cup->x + 13 + dx;
    cup->sprite->y = cup->y + 15 - lift + 13 * (0x100 - tall) / 0x100; // squashed, its mouth stays on the table
    Casino_Turn(cup->sprite, angle, wide, tall);
    if (cup->shadow != NULL)
    {
        Casino_PlaceSprite(cup->shadow, SHEET_CUP_SHADOW, cup->x - 1 + dx, cup->y + 19);
        Casino_SetFrame(cup->shadow, SHEET_CUP_SHADOW, lift < 8 ? 0 : lift < 20 ? 1 : 2);
    }
}

static void StandCup(u32 seat)
{
    struct Cup *cup = &sTable->cups[seat];

    cup->x = seat == LIAR_SEAT_PLAYER ? 75 : sSeatX[seat] - 13;
    cup->y = seat == LIAR_SEAT_PLAYER ? 104 : 54;
    cup->timer = -1;
    if (cup->sprite == NULL)
    {
        cup->sprite = Casino_AddSprite(SHEET_CUP, CASINO_PAL_CUP, 0, 0, 0, 10);
        cup->shadow = Casino_AddSprite(SHEET_CUP_SHADOW, CASINO_PAL_CUP, 0, 0, 0, 40);
        if (cup->sprite != NULL)
            Casino_LetTurn(cup->sprite);
    }
    PoseCup(cup, 0, 0, 0, 0x100, 0x100);
}

static void RemoveCup(u32 seat)
{
    Casino_RemoveSprite(&sTable->cups[seat].sprite);
    Casino_RemoveSprite(&sTable->cups[seat].shadow);
    sTable->cups[seat].timer = -1;
}

// Up off the table, rattled from side to side, and slammed down again
static void UpdateCups(void)
{
    static const s8 sFall[][2] = {{9, -10}, {5, -4}, {0, 0}};
    static const u16 sSquash[][2] = {{0x11F, 0xDC}, {0x10F, 0xEE}, {0xF8, 0x10A}, {0x100, 0x100}};
    u32 seat;
    bool32 rattling = FALSE;

    for (seat = 0; seat < LIAR_PLAYERS; seat++)
    {
        struct Cup *cup = &sTable->cups[seat];
        s32 t = cup->timer - cup->stopAt;

        if (cup->timer < 0 || cup->sprite == NULL)
            continue;
        if (cup->timer < 8)
        {
            PoseCup(cup, 0, cup->timer * 3 / 2, DEGREES(2) * cup->timer, 0x100, 0x100);
        }
        else if (t < 0)
        {
            u32 phase = (cup->timer - 8) * DEGREES(44);
            PoseCup(cup, 3 * Casino_Sin(phase) / 0x100, 11 + 2 * Casino_Sin(phase * 2 + 0x4000) / 0x100, DEGREES(24) * Casino_Sin(phase + DEGREES(52)) / 0x100, 0x100, 0x100);
            rattling = TRUE;
        }
        else if (t < 6)
        {
            PoseCup(cup, 0, sFall[t / 2][0], DEGREES(sFall[t / 2][1]), 0x100, 0x100);
        }
        else if (t < LAND_TIME)
        {
            if (t == 6)
                PlaySE(SE_BALL_BOUNCE_1);
            PoseCup(cup, 0, 0, 0, sSquash[(t - 6) / 2][0], sSquash[(t - 6) / 2][1]);
        }
        else
        {
            cup->timer = -1;
            continue;
        }
        cup->timer++;
    }
    if (rattling && gMain.vblankCounter2 % 6 == 0)
        PlaySE(SE_CLICK);
}

// ---- Dice

static void AddDie(u32 seat, u32 i, s32 x, s32 y)
{
    struct Sprite **die = &sTable->dice[seat][i];

    Casino_RemoveSprite(die);
    *die = Casino_AddSprite(SHEET_DIE, CASINO_PAL_DIE, sTable->game.dice[seat][i] - 1, x, y, 20 + (LIAR_DICE - i));
}

static void RemoveDice(void)
{
    u32 seat, i;

    for (seat = 0; seat < LIAR_PLAYERS; seat++)
    {
        for (i = 0; i < LIAR_DICE; i++)
            Casino_RemoveSprite(&sTable->dice[seat][i]);
    }
}

// So they're easier to read
static void SortDice(u8 *dice)
{
    u32 i, j;

    for (i = 1; i < LIAR_DICE; i++)
    {
        for (j = i; j > 0 && dice[j - 1] > dice[j]; j--)
        {
            u32 temp;
            SWAP(dice[j], dice[j - 1], temp);
        }
    }
}

// ---- Words

static void DrawNames(bool32 showTurn)
{
    u32 seat;

    Casino_Rect(0, 13, 175, 21, 0);
    for (seat = LIAR_SEAT_MEI; seat < LIAR_PLAYERS; seat++)
        Casino_TextMiddle(sSeatX[seat], 14, sNames[seat], !IsIn(seat) ? UI_OFF : showTurn && seat == sTable->game.turn ? UI_GOLD : UI_WHITE, UI_BLACK);
}

static void ClearBubble(void)
{
    if (sTable->bubbleX != 0)
        Casino_Rect(sTable->bubbleX, sTable->bubbleY, sTable->bubbleX + 46, sTable->bubbleY + 20, 0);
    sTable->bubbleX = 0;
    Casino_RemoveSprite(&sTable->bubbleDie);
}

static void SayBid(u32 seat)
{
    u8 text[8];
    s32 x, y = seat == LIAR_SEAT_PLAYER ? 97 : 85, width, textWidth;

    ClearBubble();
    StringCopy(ConvertIntToDecimalStringN(text, sTable->game.bid.count, STR_CONV_MODE_LEFT_ALIGN, 2), COMPOUND_STRING("×"));
    textWidth = Casino_TextWidth(text);
    width = textWidth + 24;
    x = min(max(2, sSeatX[seat] - width / 2), 173 - width);
    Casino_Box(x, y, x + width, y + 20, UI_WHITE, UI_INK, 2);
    Casino_Text(x + 4, y + 7, text, UI_INK, 0);
    sTable->bubbleX = x;
    sTable->bubbleY = y;
    sTable->bubbleDie = Casino_AddSprite(SHEET_DIE, CASINO_PAL_DIE, sTable->game.bid.face - 1, x + textWidth + 7, y + 2, 0);
    if (sTable->bubbleDie != NULL)
        sTable->bubbleDie->oam.priority = 0; // over the bubble
}

static void SayLiar(u32 seat)
{
    s32 x = seat == LIAR_SEAT_PLAYER ? 73 : seat == LIAR_SEAT_MEI ? 46 : sSeatX[seat] - 47, y = seat == LIAR_SEAT_PLAYER ? 100 : 25, i;

    if (seat == LIAR_SEAT_PLAYER)
        ClearBubble();
    Casino_Box(x, y, x + 30, y + 15, UI_RED, UI_BLACK, 2);
    Casino_Text(x + 5, y + 4, COMPOUND_STRING("LIAR!"), UI_WHITE, 0);
    if (seat == LIAR_SEAT_PLAYER)
        return;
    for (i = 0; i < 7; i++) // its tail, towards whoever said it
    {
        s32 length = 6 - abs(i - 3) * 2;
        bool32 inside = i > 0 && i < 6;
        if (seat == LIAR_SEAT_MEI)
        {
            Casino_Rect(x - length, y + 4 + i, x, y + 4 + i, UI_BLACK);
            if (inside)
                Casino_Rect(x - length + 2, y + 4 + i, x + 1, y + 4 + i, UI_RED);
        }
        else
        {
            Casino_Rect(x + 30, y + 4 + i, x + 30 + length, y + 4 + i, UI_BLACK);
            if (inside)
                Casino_Rect(x + 29, y + 4 + i, x + 28 + length, y + 4 + i, UI_RED);
        }
    }
}

static void ClearLiar(void)
{
    Casino_Rect(0, 22, 175, 50, 0);
    Casino_Rect(73, 100, 103, 115, 0);
}

static void DrawBid(struct LiarBid bid, const u8 *title)
{
    u8 text[8];

    Casino_Rect(179, 34, 237, 75, 0);
    Casino_TextMiddle(208, 36, title, UI_AMBER, UI_BLACK);
    if (bid.count == 0)
    {
        Casino_RemoveSprite(&sTable->panelDie);
        Casino_TextMiddle(208, 52, COMPOUND_STRING("NONE YET"), UI_SILVER, UI_BLACK);
    }
    else
    {
        StringCopy(ConvertIntToDecimalStringN(text, bid.count, STR_CONV_MODE_LEFT_ALIGN, 2), COMPOUND_STRING("×"));
        Casino_TextRight(200, 52, text, UI_WHITE, UI_BLACK);
        if (sTable->panelDie == NULL)
            sTable->panelDie = Casino_AddSprite(SHEET_DIE, CASINO_PAL_DIE, 0, 210, 47, 0);
        Casino_SetFrame(sTable->panelDie, SHEET_DIE, bid.face - 1);
    }
    Casino_Rect(180, 77, 235, 77, UI_BLACK);
    Casino_Rect(179, 80, 237, 91, 0);
    Casino_Text(181, 82, COMPOUND_STRING("DICE"), UI_AMBER, UI_BLACK);
    Casino_Number(235, 82, LiarsDice_DiceInPlay(&sTable->game), UI_WHITE, UI_BLACK);
}

static void DrawLastBid(void)
{
    DrawBid(sTable->game.bid, COMPOUND_STRING("LAST BID"));
    if (sTable->game.bid.count != 0)
    {
        u8 text[10];
        StringCopy(StringCopy(text, COMPOUND_STRING("BY ")), sNames[sTable->game.bidder]);
        Casino_TextMiddle(208, 67, text, UI_SILVER, UI_BLACK);
    }
}

static void ClearLowerPanel(void)
{
    Casino_Rect(179, 93, 237, 133, 0);
}

// ---- The game

static void ClearTable(void)
{
    u32 seat;

    RemoveDice();
    ClearBubble();
    ClearLiar();
    Casino_RemoveSprite(&sTable->panelDie);
    for (seat = 0; seat < LIAR_PLAYERS; seat++)
        Casino_ClearChips(sTable->chips[seat]);
    Casino_StopSparkling();
    Casino_ClearPanel();
}

static void DrawAntes(void)
{
    static const u8 sChipX[LIAR_PLAYERS][2] = {{57, 99}, {78, 98}, {99, 98}, {120, 99}};
    u32 seat;

    for (seat = 0; seat < LIAR_PLAYERS; seat++)
        Casino_StackChips(sTable->chips[seat], gCasino->bet, sChipX[seat][0], sChipX[seat][1], 35);
}

static void DrawPot(void)
{
    u8 text[8];

    ConvertIntToDecimalStringN(text, LiarsDice_Pot(gCasino->bet), STR_CONV_MODE_LEFT_ALIGN, 4);
    Casino_Rect(179, 108, 237, 118, 0);
    Casino_TextMiddle(208, 110, text, UI_GOLD, UI_BLACK);
}

static void State_Bet(void)
{
    u32 seat;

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
        sTable->game.playersIn = (1 << LIAR_PLAYERS) - 1;
        for (seat = 0; seat < LIAR_PLAYERS; seat++)
        {
            StandCup(seat);
            if (seat != LIAR_SEAT_PLAYER)
                Casino_RestorePal(sPeoplePals[seat]);
        }
        DrawNames(FALSE);
        Casino_PanelBet();
        Casino_Rect(180, 77, 235, 77, UI_BLACK);
        Casino_TextMiddle(208, 84, COMPOUND_STRING("LAST ONE IN"), UI_WHITE, UI_BLACK);
        Casino_TextMiddle(208, 95, COMPOUND_STRING("TAKES"), UI_WHITE, UI_BLACK);
        DrawPot();
        DrawAntes();
        Casino_Bar(COMPOUND_STRING("SELECT"), COMPOUND_STRING("RULES"), COMPOUND_STRING("A"), COMPOUND_STRING("BET"), COMPOUND_STRING("B"), COMPOUND_STRING("QUIT"));
    }
    else if (Casino_OpenRules())
    {
        return;
    }
    else if (JOY_NEW(A_BUTTON))
    {
        Casino_HurryCounters();
        Casino_TakeCoins(gCasino->bet);
        gCasino->right = LiarsDice_Pot(gCasino->bet);
        LiarsDice_Start(&sTable->game);
        Casino_ClearPanel();
        Casino_Bar(NULL, NULL, NULL, NULL, NULL, NULL);
        Casino_Go(State_Ante);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Casino_Quit();
    }
    else if (Casino_ChooseBet())
    {
        Casino_PanelBet();
        DrawPot();
        DrawAntes();
    }
}

// Everybody's chips are swept in
static void State_Ante(void)
{
    u32 seat, i;

    if (gCasino->timer == 8)
    {
        for (seat = 0; seat < LIAR_PLAYERS; seat++)
        {
            for (i = 0; i <= CHIPS_IN_STACK; i++)
            {
                struct Sprite *chip = sTable->chips[seat][i];
                if (chip != NULL)
                    Casino_Glide(chip, SHEET_CHIP, 72, chip->y - 14, 14, 0);
            }
        }
    }
    else if (gCasino->timer == 28)
    {
        for (seat = 0; seat < LIAR_PLAYERS; seat++)
            Casino_ClearChips(sTable->chips[seat]);
        PlaySE(SE_CONTEST_PLACE);
        Casino_Go(State_Shake);
    }
}

// A round: whoever's in shakes. The dice were rolled before the cups went up
static void State_Shake(void)
{
    static const u8 sLate[LIAR_PLAYERS] = {0, 3, 8, 5};
    struct Cup *own = &sTable->cups[LIAR_SEAT_PLAYER];
    u32 seat;

    if (gCasino->timer == 0)
    {
        ClearTable();
        for (seat = 0; seat < LIAR_PLAYERS; seat++)
        {
            SortDice(sTable->game.dice[seat]);
            if (!IsIn(seat))
                continue;
            StandCup(seat);
            sTable->cups[seat].timer = 0;
            sTable->cups[seat].stopAt = SHAKE_TIME + sLate[seat] * 2;
        }
        DrawNames(FALSE);
        Casino_TextMiddle(208, 78, COMPOUND_STRING("SHAKE!"), UI_GOLD, UI_BLACK);
        Casino_Bar(NULL, NULL, NULL, NULL, COMPOUND_STRING("A"), COMPOUND_STRING("STOP"));
        return;
    }
    if (JOY_NEW(A_BUTTON) && own->timer > 20 && own->timer < own->stopAt)
    {
        for (seat = 0; seat < LIAR_PLAYERS; seat++)
            sTable->cups[seat].stopAt = own->timer + sLate[seat];
    }
    for (seat = 0; seat < LIAR_PLAYERS; seat++)
    {
        if (sTable->cups[seat].timer >= 0)
            return;
    }
    Casino_Go(State_Peek);
}

// Yours goes up, leans back and slides away, and only you see what's under it
static void State_Peek(void)
{
    struct Cup *cup = &sTable->cups[LIAR_SEAT_PLAYER];
    u32 t = gCasino->timer, i;

    if (t == 0)
    {
        for (i = 0; i < LIAR_DICE; i++)
        {
            AddDie(LIAR_SEAT_PLAYER, i, 81, 120);
            Casino_Glide(sTable->dice[LIAR_SEAT_PLAYER][i], SHEET_DIE, 46 + i * 19, 120, 20, 9);
        }
        Casino_ClearPanel();
        Casino_TextMiddle(208, 78, COMPOUND_STRING("YOUR DICE"), UI_GOLD, UI_BLACK);
        Casino_Bar(NULL, NULL, NULL, NULL, NULL, NULL);
        PlaySE(SE_BALL);
    }
    if (t <= PEEK_TIME)
    {
        s32 arc = Casino_Sin(t * 0x8000 / PEEK_TIME);
        cup->x = Casino_Ease(75, 8, t, PEEK_TIME);
        cup->y = Casino_Ease(104, 108, t, PEEK_TIME);
        PoseCup(cup, 0, 26 * arc / 0x100, -DEGREES(22) * arc / 0x100, 0x100, 0x100);
    }
    else if (t > PEEK_TIME + 30)
    {
        Casino_ClearPanel();
        Casino_Go(State_Turn);
    }
}

static void State_Turn(void)
{
    DrawNames(TRUE);
    DrawLastBid();
    ClearLowerPanel();
    if (sTable->game.turn == LIAR_SEAT_PLAYER)
    {
        Casino_Go(State_Choose);
    }
    else
    {
        Casino_Bar(NULL, NULL, NULL, NULL, NULL, NULL);
        sTable->think = 40 + Random() % 40;
        Casino_Go(State_Think);
    }
}

static void State_Think(void)
{
    struct LiarView view;
    struct LiarBid bid;

    if (gCasino->timer < sTable->think)
        return;
    LiarsDice_GetView(&sTable->game, sTable->game.turn, &view);
    bid = LiarsDice_Think(&view, sTable->game.turn);
    if (bid.count == 0)
    {
        Casino_Go(State_Call);
        return;
    }
    LiarsDice_Bid(&sTable->game, bid);
    Casino_Go(State_AfterBid);
}

static void State_AfterBid(void)
{
    if (gCasino->timer == 0)
    {
        SayBid(sTable->game.bidder);
        DrawLastBid();
        ClearLowerPanel();
        Casino_Bar(NULL, NULL, NULL, NULL, NULL, NULL);
        PlaySE(SE_BALL);
    }
    else if (gCasino->timer > 30)
    {
        Casino_Go(State_Turn);
    }
}

// ---- Your bid. Up and down are how many and left and right of what. Below the least you can bid is calling the last one a lie

static void DrawChoice(void)
{
    static const u8 *const sMenu[] = {COMPOUND_STRING("BID"), COMPOUND_STRING("LIAR!")};
    bool32 canCall = sTable->game.bid.count != 0, canBid = sTable->choice.count != 0;
    u32 i;

    DrawBid(sTable->onLiar ? sTable->game.bid : sTable->choice, sTable->onLiar ? COMPOUND_STRING("LAST BID") : COMPOUND_STRING("YOUR BID"));
    if (!sTable->onLiar)
    {
        Casino_Picture(188, 46, sArrowUp[0], 5, 3);
        Casino_Picture(188, 63, sArrowDown[0], 5, 3);
        Casino_Text(205, 52, COMPOUND_STRING("{LEFT_ARROW}"), UI_WHITE, UI_BLACK);
        Casino_Text(228, 52, COMPOUND_STRING("{RIGHT_ARROW}"), UI_WHITE, UI_BLACK);
    }
    ClearLowerPanel();
    for (i = 0; i < 2; i++)
    {
        s32 y = 99 + i * 14;
        if (i == sTable->onLiar)
        {
            Casino_Box(179, y - 3, 236, y + 9, UI_RUST, UI_BLACK, 2);
            Casino_Text(183, y, COMPOUND_STRING("{RIGHT_ARROW}"), UI_WHITE, UI_BLACK);
        }
        Casino_Text(192, y, sMenu[i], (i == 0 ? canBid : canCall) ? UI_WHITE : UI_OFF, UI_BLACK);
    }
}

// To begin with: the least that can be said of the number you have most of. FALSE if nothing's left to say
static bool32 SuggestBid(void)
{
    u32 face, i, held, most = 0, total = LiarsDice_DiceInPlay(&sTable->game);
    struct LiarBid bid;

    sTable->choice.count = 0;
    for (face = 2; face <= 6; face++)
    {
        if (!LiarsDice_LowestBid(sTable->game.bid, face, total, &bid))
            continue;
        for (i = 0, held = 1; i < LIAR_DICE; i++)
            held += sTable->game.dice[LIAR_SEAT_PLAYER][i] == face;
        if (held >= most)
        {
            most = held;
            sTable->choice = bid;
        }
    }
    return sTable->choice.count != 0;
}

static void ChangeFace(s32 by)
{
    struct LiarBid lowest, bid;
    u32 total = LiarsDice_DiceInPlay(&sTable->game), i;
    bool32 wasLowest;

    LiarsDice_LowestBid(sTable->game.bid, sTable->choice.face, total, &lowest);
    wasLowest = sTable->choice.count == lowest.count;
    bid = sTable->choice;
    for (i = 0; i < 5; i++)
    {
        bid.face = (bid.face - 2 + by + 5) % 5 + 2;
        if (LiarsDice_LowestBid(sTable->game.bid, bid.face, total, &lowest))
        {
            sTable->choice.face = bid.face;
            sTable->choice.count = wasLowest ? lowest.count : max(sTable->choice.count, lowest.count);
            return;
        }
    }
}

static void State_Choose(void)
{
    struct LiarBid lowest, was = sTable->choice;
    bool32 wasOnLiar = sTable->onLiar;
    u32 total = LiarsDice_DiceInPlay(&sTable->game);

    if (gCasino->timer == 0)
    {
        sTable->onLiar = !SuggestBid();
        DrawChoice();
        Casino_Bar(NULL, NULL, COMPOUND_STRING("SELECT"), COMPOUND_STRING("RULES"), COMPOUND_STRING("A"), COMPOUND_STRING("OK"));
        return;
    }
    if (Casino_OpenRules())
        return;
    if (JOY_NEW(A_BUTTON))
    {
        if (sTable->onLiar)
        {
            Casino_Go(State_Call);
        }
        else
        {
            LiarsDice_Bid(&sTable->game, sTable->choice);
            Casino_Go(State_AfterBid);
        }
        return;
    }
    if (sTable->onLiar)
    {
        if (JOY_REPEAT(DPAD_UP) && sTable->choice.count != 0)
            sTable->onLiar = FALSE;
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        if (sTable->choice.count < total)
            sTable->choice.count++;
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        LiarsDice_LowestBid(sTable->game.bid, sTable->choice.face, total, &lowest);
        if (sTable->choice.count > lowest.count)
            sTable->choice.count--;
        else if (JOY_NEW(DPAD_DOWN) && sTable->game.bid.count != 0) // not by holding it down
            sTable->onLiar = TRUE;
    }
    else if (JOY_REPEAT(DPAD_LEFT))
    {
        ChangeFace(-1);
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        ChangeFace(1);
    }
    if (was.count != sTable->choice.count || was.face != sTable->choice.face || wasOnLiar != sTable->onLiar)
    {
        PlaySE(SE_SELECT);
        DrawChoice();
    }
}

// ---- Somebody calls

static void State_Call(void)
{
    if (gCasino->timer == 0)
    {
        sTable->caller = sTable->game.turn;
        DrawLastBid();
        ClearLowerPanel();
        Casino_Bar(NULL, NULL, NULL, NULL, NULL, NULL);
        SayLiar(sTable->caller);
        PlaySE(SE_PIN);
    }
    else if (gCasino->timer > 60)
    {
        Casino_Go(State_Lift);
    }
}

static void State_Lift(void)
{
    static const s8 sLean[LIAR_PLAYERS] = {0, -14, -10, 14};
    u32 seat, i;

    if (gCasino->timer == 0)
    {
        ClearBubble();
        ClearLiar();
        for (seat = LIAR_SEAT_MEI; seat < LIAR_PLAYERS; seat++)
        {
            if (!IsIn(seat))
                continue;
            for (i = 0; i < LIAR_DICE; i++)
                AddDie(seat, i, sSeatX[seat] - 22 + i % 3 * 15 + i / 3 * 8, 62 + i / 3 * 14);
            Casino_RemoveSprite(&sTable->cups[seat].shadow);
        }
        PlaySE(SE_BALL_TRAY_ENTER);
    }
    for (seat = LIAR_SEAT_MEI; seat < LIAR_PLAYERS; seat++)
    {
        PoseCup(&sTable->cups[seat], 0, Casino_Ease(0, LIFTED, gCasino->timer, LIFT_TIME), DEGREES(Casino_Ease(0, sLean[seat], gCasino->timer, LIFT_TIME)), 0x100, 0x100);
    }
    if (gCasino->timer >= LIFT_TIME + 20)
        Casino_Go(State_Count);
}

// One die at a time: what was bid on, and the ones
static void State_Count(void)
{
    u32 seat, i, face = sTable->game.bid.face;

    if (gCasino->timer == 0)
    {
        sTable->count = 0;
        sTable->step = 0;
        for (seat = 0; seat < LIAR_PLAYERS; seat++)
        {
            for (i = 0; i < LIAR_DICE; i++)
                Casino_SetPal(sTable->dice[seat][i], CASINO_PAL_DIE_DIM);
        }
        Casino_Text(181, 96, COMPOUND_STRING("COUNT"), UI_AMBER, UI_BLACK);
        Casino_Number(235, 96, 0, UI_WHITE, UI_BLACK);
        return;
    }
    if (gCasino->timer % 10 != 0)
        return;
    while (sTable->step < LIAR_PLAYERS * LIAR_DICE)
    {
        seat = sTable->step / LIAR_DICE;
        i = sTable->step % LIAR_DICE;
        sTable->step++;
        if (IsIn(seat) && (sTable->game.dice[seat][i] == face || sTable->game.dice[seat][i] == 1))
        {
            Casino_SetPal(sTable->dice[seat][i], CASINO_PAL_DIE_HOT);
            sTable->count++;
            Casino_Rect(220, 95, 237, 104, 0);
            Casino_Number(235, 96, sTable->count, sTable->count >= sTable->game.bid.count ? UI_GOLD : UI_WHITE, UI_BLACK);
            PlaySE(SE_SELECT);
            return;
        }
    }
    Casino_Go(State_Verdict);
}

static void State_Verdict(void)
{
    u8 text[16];
    s32 missing;

    if (gCasino->timer == 0)
    {
        missing = sTable->game.bid.count - sTable->count;
        sTable->out = LiarsDice_Call(&sTable->game);
        if (missing <= 0)
            StringCopy(text, COMPOUND_STRING("IT'S TRUE"));
        else if (missing == 1)
            StringCopy(text, COMPOUND_STRING("ONE SHORT"));
        else
            StringCopy(ConvertIntToDecimalStringN(text, missing, STR_CONV_MODE_LEFT_ALIGN, 2), COMPOUND_STRING(" SHORT"));
        Casino_TextMiddle(208, 109, text, missing <= 0 ? UI_GOLD : UI_RED, UI_BLACK);
        return;
    }
    if (gCasino->timer == 30)
    {
        if (sTable->out == LIAR_SEAT_PLAYER)
        {
            Casino_TextMiddle(208, 122, COMPOUND_STRING("YOU'RE OUT"), UI_RED, UI_BLACK);
            gCasino->right = 0;
            PlaySE(SE_FAILURE);
            Casino_Bar(NULL, NULL, COMPOUND_STRING("A"), COMPOUND_STRING("AGAIN"), COMPOUND_STRING("B"), COMPOUND_STRING("QUIT"));
            Casino_Go(State_Again);
            return;
        }
        StringCopy(StringCopy(text, sNames[sTable->out]), COMPOUND_STRING(" IS OUT"));
        Casino_TextMiddle(208, 122, text, UI_WHITE, UI_BLACK);
        Casino_GreyPal(sPeoplePals[sTable->out]);
        DrawNames(FALSE);
        PlaySE(SE_SUCCESS);
        Casino_Bar(NULL, NULL, NULL, NULL, COMPOUND_STRING("A"), COMPOUND_STRING("NEXT"));
    }
    else if (gCasino->timer > 30 && JOY_NEW(A_BUTTON | B_BUTTON))
    {
        RemoveDice();
        RemoveCup(sTable->out);
        if (LiarsDice_PlayersIn(&sTable->game) == 1)
        {
            Casino_Go(State_Win);
        }
        else
        {
            PlaySE(SE_SELECT);
            LiarsDice_Roll(&sTable->game);
            Casino_Go(State_Shake);
        }
    }
}

static void State_Win(void)
{
    u8 text[8];
    u32 pot = LiarsDice_Pot(gCasino->bet);
    bool32 fits;

    ClearTable();
    Casino_StackChips(sTable->chips[0], pot, 88, 100, 35);
    fits = Casino_PayCoins(pot);
    Casino_TextMiddle(208, 48, COMPOUND_STRING("LAST ONE"), UI_GOLD, UI_BLACK);
    Casino_TextMiddle(208, 59, COMPOUND_STRING("IN!"), UI_GOLD, UI_BLACK);
    text[0] = CHAR_PLUS;
    ConvertIntToDecimalStringN(text + 1, pot - gCasino->bet, STR_CONV_MODE_LEFT_ALIGN, 4);
    Casino_TextMiddle(208, 80, text, UI_WHITE, UI_BLACK);
    if (!fits)
        Casino_TextMiddle(208, 100, COMPOUND_STRING("CASE FULL"), UI_AMBER, UI_BLACK);
    Casino_Sparkle(sSparkles, ARRAY_COUNT(sSparkles));
    PlayFanfare(MUS_SLOTS_JACKPOT);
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
    u32 seat;

    for (seat = LIAR_SEAT_MEI; seat < LIAR_PLAYERS; seat++)
        sTable->people[seat] = Casino_AddSprite(SHEET_PEOPLE, sPeoplePals[seat], seat - 1, sSeatX[seat] - 8, 21, 50);
    for (seat = 0; seat < LIAR_PLAYERS; seat++)
        StandCup(seat);
}

static const struct CasinoGame sLiarsDice =
{
    .tiles = sTable_Gfx,
    .map = sTable_Map,
    .palette = sTable_Pal,
    .rules = sRules,
    .open = OpenTable,
    .state = State_Bet,
    .everyFrame = UpdateCups,
    .sheets = 1 << SHEET_DIGITS | 1 << SHEET_SPARKLE | 1 << SHEET_CHIP | 1 << SHEET_CHIP_SHADOW | 1 << SHEET_DIE | 1 << SHEET_CUP | 1 << SHEET_CUP_SHADOW | 1 << SHEET_PEOPLE,
    .pals = 1 << CASINO_PAL_DIGITS | 1 << CASINO_PAL_CHIPS | 1 << CASINO_PAL_CUP | 1 << CASINO_PAL_DIE | 1 << CASINO_PAL_DIE_DIM | 1 << CASINO_PAL_DIE_HOT
          | 1 << CASINO_PAL_MEI | 1 << CASINO_PAL_HOUSE | 1 << CASINO_PAL_REX,
    .workSize = sizeof(struct DiceTable),
};

void PlayLiarsDice(void)
{
    Casino_Open(&sLiarsDice);
}
