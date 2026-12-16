#ifndef GUARD_CASINO_GAMES_H
#define GUARD_CASINO_GAMES_H

// What the Juran City casino's three games share: the slot machine's cabinet with a table where the reels were, a canvas of
// pixels over everything for words and boxes, the two counters, the sprites, the rules page and the way in and out.
// The rules of the games themselves are in casino_rules.h

enum CasinoSheet
{
    SHEET_DIGITS,
    SHEET_SPARKLE,
    SHEET_CHIP,
    SHEET_CHIP_SHADOW,
    SHEET_DIE,
    SHEET_CUP,
    SHEET_CUP_SHADOW,
    SHEET_PEOPLE,
    SHEET_POINTER,
    SHEET_CARD, // one card at a time, copied in as it's needed
    NUM_CASINO_SHEETS,
};

enum CasinoPal
{
    CASINO_PAL_DIGITS,
    CASINO_PAL_CHIPS, // the sparkles too
    CASINO_PAL_CUP,   // every shadow too
    CASINO_PAL_DIE,
    CASINO_PAL_DIE_DIM,
    CASINO_PAL_DIE_HOT,
    CASINO_PAL_MEI,
    CASINO_PAL_HOUSE,
    CASINO_PAL_REX,
    CASINO_PAL_POINTER,
    CASINO_PAL_CARD,
    CASINO_PAL_JACK,
    CASINO_PAL_QUEEN,
    CASINO_PAL_KING,
    NUM_CASINO_PALS,
};

#define CHIPS_IN_STACK 5 // 90 is the most: a blue and four reds

struct CasinoGame
{
    const u32 *tiles;
    const u16 *map;
    const u16 *palette;
    const u8 *const *rules; // a title and up to nine lines, then NULL. NULL if there's no page of rules
    void (*open)(void);     // lays the table, once everything's loaded and before it can be seen
    void (*state)(void);    // the first state
    void (*everyFrame)(void);
    u16 sheets; // bits
    u16 pals;
    u16 workSize;
    bool8 hasWheel; // background 2 turns
};

struct CasinoScreen
{
    void *work; // the game's own
    void (*state)(void);
    u16 timer; // frames in this state: 0 on its first
    u16 bet;
    u16 shownCoins;
    u16 right, shownRight; // the right-hand counter
};

extern struct CasinoScreen *gCasino;

void Casino_Open(const struct CasinoGame *game);
void Casino_Quit(void);
void Casino_Go(void (*state)(void));

// The canvas. Colours are UI_ from data/casino_games.h, and 0 is nothing
void Casino_Rect(s32 x0, s32 y0, s32 x1, s32 y1, u32 color);
void Casino_Box(s32 x0, s32 y0, s32 x1, s32 y1, u32 color, u32 edge, s32 corner);
u32 Casino_TextWidth(const u8 *str);
void Casino_Text(s32 x, s32 y, const u8 *str, u32 color, u32 edge);
void Casino_TextMiddle(s32 x, s32 y, const u8 *str, u32 color, u32 edge);
void Casino_TextRight(s32 x, s32 y, const u8 *str, u32 color, u32 edge);
void Casino_Number(s32 x, s32 y, s32 n, u32 color, u32 edge); // ends at x
void Casino_Picture(s32 x, s32 y, const u8 *pixels, u32 width, u32 height);
void Casino_ClearPanel(void);
void Casino_PanelBet(void); // YOUR BET, < 50 >, 10 TO 100
void Casino_Bar(const u8 *key1, const u8 *what1, const u8 *key2, const u8 *what2, const u8 *key3, const u8 *what3);

// Sprites, by the top left corner of the picture
struct Sprite *Casino_AddSprite(enum CasinoSheet sheet, enum CasinoPal pal, u32 frame, s32 x, s32 y, u32 subpriority);
void Casino_SetFrame(struct Sprite *sprite, enum CasinoSheet sheet, u32 frame);
void Casino_SetPal(struct Sprite *sprite, enum CasinoPal pal);
void Casino_RemoveSprite(struct Sprite **sprite);
void Casino_PlaceSprite(struct Sprite *sprite, enum CasinoSheet sheet, s32 x, s32 y);
void Casino_Glide(struct Sprite *sprite, enum CasinoSheet sheet, s32 x, s32 y, u32 frames, u32 delay); // eases there by itself
bool32 Casino_IsGliding(const struct Sprite *sprite);
void Casino_LetTurn(struct Sprite *sprite);
void Casino_StopTurning(struct Sprite *sprite);
void Casino_Turn(struct Sprite *sprite, s32 angle, s32 wide, s32 tall); // once Casino_LetTurn has been called. 0x10000 is all the way round, 0x100 is life size
void Casino_StackChips(struct Sprite **chips, u32 coins, s32 x, s32 foot, u32 subpriority); // CHIPS_IN_STACK + 1 of them: the last is the shadow
void Casino_ClearChips(struct Sprite **chips);
void Casino_LoadCard(struct Sprite *sprite, u32 card);
void Casino_GreyPal(enum CasinoPal pal); // of somebody who's out
void Casino_RestorePal(enum CasinoPal pal);
void Casino_Sparkle(const u8 (*places)[2], u32 count); // until Casino_StopSparkling
void Casino_StopSparkling(void);
s32 Casino_Sin(u32 angle); // 0x10000 all the way round, 0x100 the most
s32 Casino_Ease(s32 from, s32 to, s32 t, s32 length); // slow, quick, slow

// Coins
bool32 Casino_ChooseBet(void); // left and right. TRUE if it has changed
void Casino_TakeCoins(u32 coins);
bool32 Casino_PayCoins(u32 coins); // FALSE if the Coin Case couldn't hold them all
bool32 Casino_IsCounting(void); // the counters haven't caught up
void Casino_HurryCounters(void);
void Casino_State_NoCoins(void);
bool32 Casino_OpenRules(void);

// The games: each is a special that a script waits for
void PlayBlackjack(void);
void PlayLiarsDice(void);
void PlayLuckyWheel(void);

#endif // GUARD_CASINO_GAMES_H
