#include "global.h"
#include "scanline_effect.h"
#include "palette.h"
#include "task.h"
#include "main.h"
#include "window.h"
#include "malloc.h"
#include "link.h"
#include "bg.h"
#include "sound.h"
#include "frontier_pass.h"
#include "overworld.h"
#include "menu.h"
#include "text.h"
#include "event_data.h"
#include "easy_chat.h"
#include "money.h"
#include "strings.h"
#include "string_util.h"
#include "trainer_card.h"
#include "poketopia_pass.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "pokedex.h"
#include "pokemon_icon.h"
#include "graphics.h"
#include "pokemon_icon.h"
#include "trainer_pokemon_sprites.h"
#include "contest_util.h"
#include "decompress.h"
#include "constants/songs.h"
#include "constants/game_stat.h"
#include "constants/battle_frontier.h"
#include "constants/orchid_facilities.h"
#include "constants/rgb.h"
#include "constants/trainers.h"
#include "constants/union_room.h"
#include "data/trainer_card_orchid.h"

enum {
    WIN_MSG,
    WIN_CARD_TEXT,
    WIN_TRAINER_PIC,
};

struct TrainerCardData
{
    u8 mainState;
    u8 printState;
    u8 gfxLoadState;
    u8 bgPalLoadState;
    u8 flipDrawState;
    bool8 isLink;
    u8 timeColonBlinkTimer;
    bool8 timeColonInvisible;
    bool8 onBack;
    bool8 allowDMACopy;
    bool8 hasPokedex;
    bool8 hasHofResult;
    bool8 hasLinkResults;
    bool8 hasBattleTowerWins;
    bool8 unused_E;
    bool8 unused_F;
    bool8 hasTrades;
    u8 badgeCount[NUM_BADGES];
    u8 seviiBadges;         // Orchid: a bit for each. 0 = the front has Tosa's row and nothing else
    u8 badgeRow;            // BADGE_ROW_*
    s8 slideDir;            // 1 = the new row comes in from the right
    u8 slideFrame;
    u8 captionTimer;
    u8 slideIds[2][NUM_BADGES];
    u8 easyChatProfile[TRAINER_CARD_PROFILE_LENGTH][13];
    u8 textPlayersCard[70];
    u8 textHofTime[70];
    u8 textLinkBattleType[140];
    u8 textLinkBattleWins[70];
    u8 textLinkBattleLosses[140];
    u8 textNumTrades[140];
    u8 textBerryCrushPts[140];
    u8 textUnionRoomStats[70];
    u8 textNumLinkPokeblocks[70];
    u8 textNumLinkContests[70];
    u8 textBattleFacilityStat[70];
    u16 monIconPal[16 * PARTY_SIZE];
    s8 flipBlendY;
    bool8 timeColonNeedDraw;
    u8 cardType;
    bool8 isHoenn;
    u16 blendColor;
    MainCallback callback2;
    struct TrainerCard trainerCard;
    u16 frontTilemap[600];
    u16 backTilemap[600];
    u16 bgTilemap[600];
    u8 badgeTiles[0x80 * NUM_BADGES];
    u8 stickerTiles[0x200];
    u8 cardTiles[0x2300];
    u16 cardTilemapBuffer[0x1000];
    u16 bgTilemapBuffer[0x1000];
    u16 cardTop;
    u8 language;
    // Orchid card (export_card.py): every card except FRLG-format link cards
    bool8 orchid;
    bool8 ownCard; // ShowPlayerTrainerCard (local stats available), not a received link card
    u8 gridTimer;
    u8 orchidNumRows;
    u8 orchidRows[OCARD_BACK_MAX_ROWS];
    u8 orchidRowValue[OCARD_BACK_MAX_ROWS][24];
    // the stamp page (G2): a third face after the back, and the stamp a Leader presses on when they certify you
    u8 face;                // FACE_*
    u8 flipTo;              // the face the card is turning to
    u8 certify;             // 1 + the stamp being certified (ShowPermitCertification), 0 when the player opened the Permit
    u8 certifyFrame;
    u8 stamperSpriteId;
    u8 inkSpriteId;
    u16 stampsTilemap[600];
};

enum {
    FACE_FRONT,
    FACE_BACK,
    FACE_STAMPS,
};

// EWRAM
EWRAM_DATA struct TrainerCard gTrainerCards[4] = {0};
EWRAM_DATA static struct TrainerCardData *sData = NULL;

//this file's functions
static void VblankCb_TrainerCard(void);
static void HblankCb_TrainerCard(void);
static void BlinkTimeColon(void);
static void CB2_TrainerCard(void);
static void CloseTrainerCard(u8 task);
static bool8 PrintAllOnCardFront(void);
static void DrawTrainerCardWindow(u8);
static void CreateTrainerCardTrainerPic(void);
static void DrawCardScreenBackground(u16 *);
static void DrawCardFrontOrBack(u16 *);
static void DrawStarsAndBadgesOnCard(void);
static void PrintTimeOnCard(void);
static void FlipTrainerCard(void);
static bool8 IsCardFlipTaskActive(void);
static bool8 LoadCardGfx(void);
static void CB2_InitTrainerCard(void);
static u32 GetCappedGameStat(u8 statId, u32 maxValue);
static bool8 HasAllFrontierSymbols(void);
static u16 GetCaughtMonsCount(void);
static void SetPlayerCardData(struct TrainerCard *, u8);
static void TrainerCard_GenerateCardForPlayer(struct TrainerCard *);
static u8 VersionToCardType(enum GameVersion);
static void SetDataFromTrainerCard(void);
static void InitGpuRegs(void);
static void ResetGpuRegs(void);
static void InitBgsAndWindows(void);
static void SetTrainerCardCb2(void);
static void SetUpTrainerCardTask(void);
static void InitTrainerCardData(void);
static u8 GetSetCardType(void);
static void PrintNameOnCardFront(void);
static void PrintIdOnCard(void);
static void PrintMoneyOnCard(void);
static void PrintPokedexOnCard(void);
static void PrintProfilePhraseOnCard(void);
static bool8 PrintAllOnCardBack(void);
static void PrintNameOnCardBack(void);
static void PrintHofDebutTimeOnCard(void);
static void PrintLinkBattleResultsOnCard(void);
static void PrintTradesStringOnCard(void);
static void PrintBerryCrushStringOnCard(void);
static void PrintPokeblockStringOnCard(void);
static void PrintUnionStringOnCard(void);
static void PrintContestStringOnCard(void);
static void PrintPokemonIconsOnCard(void);
static void PrintBattleFacilityStringOnCard(void);
static void PrintStickersOnCard(void);
static void BufferTextsVarsForCardPage2(void);
static void BufferNameForCardBack(void);
static void BufferHofDebutTime(void);
static void BufferLinkBattleResults(void);
static void BufferNumTrades(void);
static void BufferBerryCrushPoints(void);
static void BufferUnionRoomStats(void);
static void BufferLinkPokeblocksNum(void);
static void BufferLinkContestNum(void);
static void BufferBattleFacilityStats(void);
static void PrintStatOnBackOfCard(u8 top, const u8 *str1, u8 *str2, const u8 *color);
static void LoadStickerGfx(void);
static u8 SetCardBgsAndPals(void);
static void DrawCardBackStats(void);
static void Task_DoCardFlipTask(u8);
static bool8 Task_BeginCardFlip(struct Task *task);
static bool8 Task_AnimateCardFlipDown(struct Task *task);
static bool8 Task_DrawFlippedCardSide(struct Task *task);
static bool8 Task_SetCardFlipped(struct Task *task);
static bool8 Task_AnimateCardFlipUp(struct Task *task);
static bool8 Task_EndCardFlip(struct Task *task);
static void UpdateCardFlipRegs(u16);
static void LoadMonIconGfx(void);
static void OrchidCard_InitRows(void);
static void OrchidCard_BuildTilemaps(void);
static void OrchidCard_BufferBackRows(void);
static bool8 OrchidCard_PrintFront(void);
static bool8 OrchidCard_PrintBack(void);
static void OrchidCard_PrintTime(void);
static void OrchidCard_PrintLinkProfile(void);
static void OrchidCard_DrawGrid(void);
static void OrchidCard_DrawBadges(void);
static void OrchidCard_InitBadgeRows(void);
static u32 OrchidCard_EarnedBadges(void);
static void OrchidCard_SetSockets(u32 earned);
static void OrchidCard_PrintCaption(bool32 clear);
static void OrchidCard_UpdateCaption(void);
static void OrchidCard_StartSlide(s32 dir);
static bool32 OrchidCard_HasStamps(void);
static bool8 OrchidCard_PrintStamps(void);
static void OrchidCard_DrawStamps(void);
static void OrchidCard_FlipTo(u32 face);
static bool32 OrchidCard_StepCertify(void);
static bool32 OrchidCard_StepSlide(void);
static void FillCardTilemapBuffer(u16 *ptr);

static const u32 sTrainerCardStickers_Gfx[]      = INCGFX_U32("graphics/trainer_card/frlg/stickers.png", ".4bpp.smol");
static const u16 sUnused_Pal[]                   = INCGFX_U16("graphics/trainer_card/unused.pal", ".gbapal");
static const u16 sHoennTrainerCardBronze_Pal[]   = INCGFX_U16("graphics/trainer_card/bronze.pal", ".gbapal");
static const u16 sKantoTrainerCardGreen_Pal[]    = INCGFX_U16("graphics/trainer_card/frlg/green.pal", ".gbapal");
static const u16 sHoennTrainerCardCopper_Pal[]   = INCGFX_U16("graphics/trainer_card/copper.pal", ".gbapal");
static const u16 sKantoTrainerCardBronze_Pal[]   = INCGFX_U16("graphics/trainer_card/frlg/bronze.pal", ".gbapal");
static const u16 sHoennTrainerCardSilver_Pal[]   = INCGFX_U16("graphics/trainer_card/silver.pal", ".gbapal");
static const u16 sKantoTrainerCardSilver_Pal[]   = INCGFX_U16("graphics/trainer_card/frlg/silver.pal", ".gbapal");
static const u16 sHoennTrainerCardGold_Pal[]     = INCGFX_U16("graphics/trainer_card/gold.pal", ".gbapal");
static const u16 sKantoTrainerCardGold_Pal[]     = INCGFX_U16("graphics/trainer_card/frlg/gold.pal", ".gbapal");
static const u16 sHoennTrainerCardFemaleBg_Pal[] = INCGFX_U16("graphics/trainer_card/female_bg.pal", ".gbapal");
static const u16 sKantoTrainerCardFemaleBg_Pal[] = INCGFX_U16("graphics/trainer_card/frlg/female_bg.pal", ".gbapal");
static const u16 sHoennTrainerCardBadges_Pal[]   = INCGFX_U16("graphics/trainer_card/badges.png", ".gbapal");
static const u16 sKantoTrainerCardBadges_Pal[]   = INCGFX_U16("graphics/trainer_card/frlg/badges.png", ".gbapal");
static const u16 sTrainerCardStar_Pal[]          = INCGFX_U16("graphics/trainer_card/star.pal", ".gbapal");
static const u16 sTrainerCardSticker1_Pal[]      = INCGFX_U16("graphics/trainer_card/frlg/stickers1.pal", ".gbapal");
static const u16 sTrainerCardSticker2_Pal[]      = INCGFX_U16("graphics/trainer_card/frlg/stickers2.pal", ".gbapal");
static const u16 sTrainerCardSticker3_Pal[]      = INCGFX_U16("graphics/trainer_card/frlg/stickers3.pal", ".gbapal");
static const u16 sTrainerCardSticker4_Pal[]      = INCGFX_U16("graphics/trainer_card/frlg/stickers4.pal", ".gbapal");
static const u32 sHoennTrainerCardBadges_Gfx[]   = INCGFX_U32("graphics/trainer_card/badges.png", ".4bpp.smol");
static const u32 sKantoTrainerCardBadges_Gfx[]   = INCGFX_U32("graphics/trainer_card/frlg/badges.png", ".4bpp.smol");

static const struct BgTemplate sTrainerCardBgTemplates[4] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 27,
        .screenSize = 2,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 192
    },
};

static const struct WindowTemplate sTrainerCardWindowTemplates[] =
{
    [WIN_MSG] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 27,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0x253,
    },
    [WIN_CARD_TEXT] = {
        .bg = 1,
        .tilemapLeft = 1,
        .tilemapTop = 1,
        .width = 28,
        .height = 18,
        .paletteNum = 15,
        .baseBlock = 0x1,
    },
    [WIN_TRAINER_PIC] = {
        .bg = 3,
        .tilemapLeft = 19,
        .tilemapTop = 5,
        .width = 9,
        .height = 10,
        .paletteNum = 8,
        .baseBlock = 0x150,
    },
    DUMMY_WIN_TEMPLATE
};

static const u16 *const sHoennTrainerCardPals[] =
{
    gHoennTrainerCardGreen_Pal,  // Default (0 stars)
    sHoennTrainerCardBronze_Pal, // 1 star
    sHoennTrainerCardCopper_Pal, // 2 stars
    sHoennTrainerCardSilver_Pal, // 3 stars
    sHoennTrainerCardGold_Pal,   // 4 stars
};

static const u16 *const sKantoTrainerCardPals[] =
{
    gKantoTrainerCardBlue_Pal,   // Default (0 stars)
    sKantoTrainerCardGreen_Pal,  // 1 star
    sKantoTrainerCardBronze_Pal, // 2 stars
    sKantoTrainerCardSilver_Pal, // 3 stars
    sKantoTrainerCardGold_Pal,   // 4 stars
};

static const u8 sTrainerCardTextColors[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};
static const u8 sTrainerCardStatColors[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_RED, TEXT_COLOR_LIGHT_RED};
static const u8 sTimeColonInvisibleTextColors[6] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_TRANSPARENT, TEXT_COLOR_TRANSPARENT};

static const u8 sTrainerPicOffset[2][GENDER_COUNT][2] =
{
    // Kanto
    {
        [MALE]   = {13, 4},
        [FEMALE] = {13, 4}
    },
    // Hoenn
    {
        [MALE]   = {1, 0},
        [FEMALE] = {1, 0}
    },
};

static const u8 sTrainerPicFacilityClass[][GENDER_COUNT] =
{
    [CARD_TYPE_FRLG] =
    {
        [MALE]   = FACILITY_CLASS_RED,
        [FEMALE] = FACILITY_CLASS_LEAF
    },
    [CARD_TYPE_RS] =
    {
        [MALE]   = FACILITY_CLASS_RS_BRENDAN,
        [FEMALE] = FACILITY_CLASS_RS_MAY
    },
    [CARD_TYPE_EMERALD] =
    {
        [MALE]   = FACILITY_CLASS_BRENDAN,
        [FEMALE] = FACILITY_CLASS_MAY
    }
};

// ---------------------------------------------------------------- Orchid card
// Trainer's Permit (dev_scripts/orchid_ui/mock_permit.py); art and layout from export_permit.py.
// BG0 card art (charblock 0), BG1 card text (charblock 2), BG2 scrolling grid (charblock 0),
// BG3 earned badges + trainer pic (charblock 1). Link cards and the FRLG card keep the vanilla path.
static const struct BgTemplate sOrchidCardBgTemplates[4] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 27, .screenSize = 2, .paletteMode = 0, .priority = 2, .baseTile = 0},
    {.bg = 1, .charBaseIndex = 2, .mapBaseIndex = 29, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0},
    {.bg = 2, .charBaseIndex = 0, .mapBaseIndex = 30, .screenSize = 0, .paletteMode = 0, .priority = 3, .baseTile = 0},
    {.bg = 3, .charBaseIndex = 1, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 1, .baseTile = 0},
};

static const struct WindowTemplate sOrchidCardWindowTemplates[] =
{
    [WIN_MSG] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 27,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0x253,
    },
    [WIN_CARD_TEXT] = {
        .bg = 1,
        .tilemapLeft = OCARD_TEXT_WIN_X,
        .tilemapTop = OCARD_TEXT_WIN_Y,
        .width = 28,
        .height = 18,
        .paletteNum = OCARD_PAL_CARD,
        .baseBlock = 0x1,
    },
    [WIN_TRAINER_PIC] = {
        .bg = 3,
        .tilemapLeft = OCARD_PIC_WIN_X,
        .tilemapTop = OCARD_PIC_WIN_Y,
        .width = OCARD_PIC_WIN_W,
        .height = OCARD_PIC_WIN_H,
        .paletteNum = OCARD_PAL_PIC,
        .baseBlock = OCARD_PIC_BASE_BLOCK,
    },
    DUMMY_WIN_TEMPLATE
};

// Card palette roles (kit.py): 1 INK, 3 WHITE, 5 PANEL_SHADE, 6 PANEL_DARK, 7 ACCENT_DARK, 10 ACCENT_PALE,
// 14/15 gender name colour
static const u8 sOrchidCardInkColors[] = {TEXT_COLOR_TRANSPARENT, 1, 5};
static const u8 sOrchidCardTitleColors[] = {TEXT_COLOR_TRANSPARENT, 3, 7};
static const u8 sOrchidCardNameColors[] = {TEXT_COLOR_TRANSPARENT, 14, 15};
static const u8 sOrchidCardLabelColors[] = {TEXT_COLOR_TRANSPARENT, 7, 10};    // FONT_SMALL labels
static const u8 sOrchidCardSerialColors[] = {TEXT_COLOR_TRANSPARENT, 6, TEXT_COLOR_TRANSPARENT};

static const u8 sText_OrchidTrainerCard[] = _("TRAINER'S PERMIT");
static const u8 sText_OrchidLabelName[] = _("NAME");
static const u8 sText_OrchidLabelIdNo[] = _("ID No.");
static const u8 sText_OrchidLabelMoney[] = _("MONEY");
static const u8 sText_OrchidLabelPokedex[] = _("POKéDEX");
static const u8 sText_OrchidLabelTime[] = _("TIME");
static const u8 sText_OrchidLabelBadges[] = _("BADGES");
static const u8 sText_OrchidSignature[] = _("SIGNATURE");
static const u8 sText_OrchidSerialPrefix[] = _("TP<TOSA<");
static const u8 sText_OrchidUnionRoom[] = _("UNION ROOM");
static const u8 sText_OrchidContestsWFriends[] = _("CONTESTS W/FRIENDS");
static const u8 sText_OrchidPokeblocksWFriends[] = _("POKéBLOCKS W/FRIENDS"); // plain letters, not the {POKEBLOCK} glyphs
static const u8 sText_OrchidWinsLosses[] = _("W:{STR_VAR_1}  L:{STR_VAR_2}");
static const u8 sText_OrchidNumBP[] = _("{STR_VAR_1}BP");

// The two rows of badges on the front. Before the first Sevii Badge there's only Tosa's, with no caption
enum {
    BADGE_ROW_TOSA,
    BADGE_ROW_SEVII,
    BADGE_ROW_COUNT,
};

static const u8 *const sOrchidCardCaptions[BADGE_ROW_COUNT] = {
    [BADGE_ROW_TOSA]  = COMPOUND_STRING("TOSA"),
    [BADGE_ROW_SEVII] = COMPOUND_STRING("SEVII ISLANDS"),
};

#define SLIDE_STEP      216     // px from one row to the other
#define SLIDE_FRAMES    12
#define SLIDE_CLIP_L    10      // the card's face, inside its edge
#define SLIDE_CLIP_R    230
#define CAPTION_BOB     24      // frames between one bob of the arrows and the next

#define TAG_BADGES_TOSA     0x7C00
#define TAG_BADGES_SEVII    0x7C01
#define TAG_BADGE_SOCKET    0x7C02

static const struct OamData sOam_Badge = { .shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 1 };
static const struct SpriteTemplate sSpriteTemplate_Badge =
{
    .tileTag = TAG_BADGES_TOSA,
    .paletteTag = TAG_BADGES_TOSA,
    .oam = &sOam_Badge,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

// Back rows, in the order they are listed (only non-zero rows are shown, up to OCARD_BACK_MAX_ROWS)
enum {
    OCARD_ROW_HOF,
    OCARD_ROW_LINK,
    OCARD_ROW_TRADES,
    OCARD_ROW_UNION,
    OCARD_ROW_BERRY_CRUSH,
    OCARD_ROW_CONTESTS,
    OCARD_ROW_POKEBLOCKS,
    OCARD_ROW_BATTLE_POINTS,
    OCARD_ROW_COUNT,
};

static const u8 *const sOrchidCardRowLabels[OCARD_ROW_COUNT] =
{
    [OCARD_ROW_HOF]           = gText_HallOfFameDebut,
    [OCARD_ROW_LINK]          = gText_LinkBattles,
    [OCARD_ROW_TRADES]        = gText_PokemonTrades,
    [OCARD_ROW_UNION]         = sText_OrchidUnionRoom,
    [OCARD_ROW_BERRY_CRUSH]   = gText_BerryCrush,
    [OCARD_ROW_CONTESTS]      = sText_OrchidContestsWFriends,
    [OCARD_ROW_POKEBLOCKS]    = sText_OrchidPokeblocksWFriends,
    [OCARD_ROW_BATTLE_POINTS] = gText_BattlePtsWon,
};

static bool8 (*const sTrainerCardFlipTasks[])(struct Task *) =
{
    Task_BeginCardFlip,
    Task_AnimateCardFlipDown,
    Task_DrawFlippedCardSide,
    Task_SetCardFlipped,
    Task_AnimateCardFlipUp,
    Task_EndCardFlip,
};

static void VblankCb_TrainerCard(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    BlinkTimeColon();
    if (sData->allowDMACopy)
        DmaCopy16(3, &gScanlineEffectRegBuffers[0], &gScanlineEffectRegBuffers[1], 0x140);
}

static void HblankCb_TrainerCard(void)
{
    u16 backup;
    u16 bgVOffset;

    backup = REG_IME;
    REG_IME = 0;
    bgVOffset = gScanlineEffectRegBuffers[1][REG_VCOUNT & 0xFF];
    REG_BG0VOFS = bgVOffset;
    if (sData->orchid)
    {
        // Orchid: the text and the badges / trainer pic fold with the card art
        REG_BG1VOFS = bgVOffset;
        REG_BG3VOFS = bgVOffset;
    }
    REG_IME = backup;
}

static void CB2_TrainerCard(void)
{
    // Orchid grid backdrop (BG2) scrolls diagonally down-right, 1px every 4 frames.
    // Before RunTasks: closing the card frees sData.
    if (sData->orchid && (++sData->gridTimer & 3) == 0)
    {
        ChangeBgX(2, 1 << 8, BG_COORD_SUB);
        ChangeBgY(2, 1 << 8, BG_COORD_SUB);
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CloseTrainerCard(u8 taskId)
{
    SetMainCallback2(sData->callback2);
    FreeAllWindowBuffers();
    FREE_AND_SET_NULL(sData);
    DestroyTask(taskId);
}

// States for Task_TrainerCard. Skips the initial states, which are done once in order
#define STATE_HANDLE_INPUT_FRONT  10
#define STATE_HANDLE_INPUT_BACK   11
#define STATE_WAIT_FLIP_TO_BACK   12
#define STATE_WAIT_FLIP_TO_FRONT  13
#define STATE_CLOSE_CARD          14
#define STATE_WAIT_LINK_PARTNER   15
#define STATE_CLOSE_CARD_LINK     16
#define STATE_SLIDE_BADGES        17
#define STATE_WAIT_FLIP_TO_STAMPS 18
#define STATE_HANDLE_INPUT_STAMPS 19
#define STATE_CERTIFY             20

static void Task_TrainerCard(u8 taskId)
{
    switch (sData->mainState)
    {
    // Draw card initially
    case 0:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            FillWindowPixelBuffer(WIN_CARD_TEXT, PIXEL_FILL(0));
            sData->mainState++;
        }
        break;
    case 1:
        if (sData->certify ? OrchidCard_PrintStamps() : PrintAllOnCardFront())
            sData->mainState++;
        break;
    case 2:
        DrawTrainerCardWindow(WIN_CARD_TEXT);
        sData->mainState++;
        break;
    case 3:
        FillWindowPixelBuffer(WIN_TRAINER_PIC, PIXEL_FILL(0));
        if (!sData->certify)
            CreateTrainerCardTrainerPic();
        DrawTrainerCardWindow(WIN_TRAINER_PIC);
        sData->mainState++;
        break;
    case 4:
        DrawCardScreenBackground(sData->bgTilemap);
        sData->mainState++;
        break;
    case 5:
        DrawCardFrontOrBack(sData->certify ? sData->stampsTilemap : sData->frontTilemap);
        sData->mainState++;
        break;
    case 6:
        if (sData->certify)
        {
            OrchidCard_DrawStamps();
            CopyBgTilemapBufferToVram(3);
        }
        else
        {
            DrawStarsAndBadgesOnCard();
            if (sData->seviiBadges)
                OrchidCard_InitBadgeRows();
        }
        sData->mainState++;
        break;
    // Fade in
    case 7:
        if (gWirelessCommType == 1 && gReceivedRemoteLinkPlayers == TRUE)
        {
            LoadWirelessStatusIndicatorSpriteGfx();
            CreateWirelessStatusIndicatorSprite(DISPLAY_WIDTH - 10, DISPLAY_HEIGHT - 10);
        }
        BlendPalettes(PALETTES_ALL, 16, sData->blendColor);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, sData->blendColor);
        SetVBlankCallback(VblankCb_TrainerCard);
        sData->mainState++;
        break;
    case 8:
        if (!UpdatePaletteFade() && !IsDma3ManagerBusyWithBgCopy())
        {
            PlaySE(SE_RG_CARD_OPEN);
            sData->mainState = sData->certify ? STATE_CERTIFY : STATE_HANDLE_INPUT_FRONT;
        }
        break;
    case 9:
        if (!IsSEPlaying())
            sData->mainState++;
        break;
    case STATE_HANDLE_INPUT_FRONT:
        // Blink the : in play time
        if (!gReceivedRemoteLinkPlayers && sData->timeColonNeedDraw)
        {
            PrintTimeOnCard();
            DrawTrainerCardWindow(WIN_CARD_TEXT);
            sData->timeColonNeedDraw = FALSE;
        }
        OrchidCard_UpdateCaption();
        if (sData->seviiBadges && JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
        {
            OrchidCard_StartSlide(JOY_NEW(DPAD_RIGHT) ? 1 : -1);
            PlaySE(SE_SELECT);
            sData->mainState = STATE_SLIDE_BADGES;
        }
        else if (JOY_NEW(A_BUTTON))
        {
            OrchidCard_FlipTo(FACE_BACK);
            PlaySE(SE_RG_CARD_FLIP);
            sData->mainState = STATE_WAIT_FLIP_TO_BACK;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            if (gReceivedRemoteLinkPlayers && sData->isLink && InUnionRoom() == TRUE)
            {
                sData->mainState = STATE_WAIT_LINK_PARTNER;
            }
            else
            {
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
                sData->mainState = STATE_CLOSE_CARD;
            }
        }
        break;
    case STATE_WAIT_FLIP_TO_BACK:
        if (IsCardFlipTaskActive() && Overworld_IsRecvQueueAtMax() != TRUE)
        {
            PlaySE(SE_RG_CARD_OPEN);
            sData->mainState = STATE_HANDLE_INPUT_BACK;
        }
        break;
    case STATE_HANDLE_INPUT_BACK:
        if (JOY_NEW(B_BUTTON))
        {
            if (gReceivedRemoteLinkPlayers && sData->isLink && InUnionRoom() == TRUE)
            {
                sData->mainState = STATE_WAIT_LINK_PARTNER;
            }
            else if (gReceivedRemoteLinkPlayers)
            {
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
                sData->mainState = STATE_CLOSE_CARD;
            }
            else
            {
                OrchidCard_FlipTo(FACE_FRONT);
                sData->mainState = STATE_WAIT_FLIP_TO_FRONT;
                PlaySE(SE_RG_CARD_FLIP);
            }
        }
        else if (JOY_NEW(A_BUTTON))
        {
           if (gReceivedRemoteLinkPlayers && sData->isLink && InUnionRoom() == TRUE)
           {
               sData->mainState = STATE_WAIT_LINK_PARTNER;
           }
           else if (OrchidCard_HasStamps())
           {
               // Orchid: the stamp page comes after the back
               OrchidCard_FlipTo(FACE_STAMPS);
               PlaySE(SE_RG_CARD_FLIP);
               sData->mainState = STATE_WAIT_FLIP_TO_STAMPS;
           }
           else
           {
               BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
               sData->mainState = STATE_CLOSE_CARD;
           }
        }
        break;
    case STATE_WAIT_LINK_PARTNER:
        SetCloseLinkCallback();
        DrawDialogueFrame(WIN_MSG, TRUE);
        AddTextPrinterParameterized(WIN_MSG, FONT_NORMAL, gText_WaitingTrainerFinishReading, 0, 1, 255, 0);
        CopyWindowToVram(WIN_MSG, COPYWIN_FULL);
        sData->mainState = STATE_CLOSE_CARD_LINK;
        break;
    case STATE_CLOSE_CARD_LINK:
        if (!gReceivedRemoteLinkPlayers)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
            sData->mainState = STATE_CLOSE_CARD;
        }
        break;
    case STATE_CLOSE_CARD:
        if (!UpdatePaletteFade())
            CloseTrainerCard(taskId);
        break;
    case STATE_WAIT_FLIP_TO_FRONT:
        if (IsCardFlipTaskActive() && Overworld_IsRecvQueueAtMax() != TRUE)
        {
            sData->mainState = STATE_HANDLE_INPUT_FRONT;
            PlaySE(SE_RG_CARD_OPEN);
        }
        break;
    case STATE_SLIDE_BADGES:
        if (!OrchidCard_StepSlide())
            sData->mainState = STATE_HANDLE_INPUT_FRONT;
        break;
    case STATE_WAIT_FLIP_TO_STAMPS:
        if (IsCardFlipTaskActive())
        {
            PlaySE(SE_RG_CARD_OPEN);
            sData->mainState = STATE_HANDLE_INPUT_STAMPS;
        }
        break;
    case STATE_HANDLE_INPUT_STAMPS:
        if (JOY_NEW(B_BUTTON))
        {
            OrchidCard_FlipTo(FACE_BACK);
            PlaySE(SE_RG_CARD_FLIP);
            sData->mainState = STATE_WAIT_FLIP_TO_BACK;
        }
        else if (JOY_NEW(A_BUTTON))
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
            sData->mainState = STATE_CLOSE_CARD;
        }
        break;
    case STATE_CERTIFY:
        if (!OrchidCard_StepCertify())
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, sData->blendColor);
            sData->mainState = STATE_CLOSE_CARD;
        }
        break;
   }
}

static bool8 LoadCardGfx(void)
{
    if (sData->orchid)
    {
        // Orchid tiles are loaded straight from ROM in SetCardBgsAndPals
        OrchidCard_BuildTilemaps();
        return TRUE;
    }
    switch (sData->gfxLoadState)
    {
    case 0:
        if (sData->cardType != CARD_TYPE_FRLG)
            DecompressDataWithHeaderWram(gHoennTrainerCardBg_Tilemap, sData->bgTilemap);
        else
            DecompressDataWithHeaderWram(gKantoTrainerCardBg_Tilemap, sData->bgTilemap);
        break;
    case 1:
        if (sData->cardType != CARD_TYPE_FRLG)
            DecompressDataWithHeaderWram(gHoennTrainerCardBack_Tilemap, sData->backTilemap);
        else
            DecompressDataWithHeaderWram(gKantoTrainerCardBack_Tilemap, sData->backTilemap);
        break;
    case 2:
        if (!sData->isLink)
        {
            if (sData->cardType != CARD_TYPE_FRLG)
                DecompressDataWithHeaderWram(gHoennTrainerCardFront_Tilemap, sData->frontTilemap);
            else
                DecompressDataWithHeaderWram(gKantoTrainerCardFront_Tilemap, sData->frontTilemap);
        }
        else
        {
            if (sData->cardType != CARD_TYPE_FRLG)
                DecompressDataWithHeaderWram(gHoennTrainerCardFrontLink_Tilemap, sData->frontTilemap);
            else
                DecompressDataWithHeaderWram(gKantoTrainerCardFrontLink_Tilemap, sData->frontTilemap);
        }
        break;
    case 3:
        if (sData->cardType != CARD_TYPE_FRLG)
            DecompressDataWithHeaderWram(sHoennTrainerCardBadges_Gfx, sData->badgeTiles);
        else
            DecompressDataWithHeaderWram(sKantoTrainerCardBadges_Gfx, sData->badgeTiles);
        break;
    case 4:
        if (sData->cardType != CARD_TYPE_FRLG)
            DecompressDataWithHeaderWram(gHoennTrainerCard_Gfx, sData->cardTiles);
        else
            DecompressDataWithHeaderWram(gKantoTrainerCard_Gfx, sData->cardTiles);
        break;
    case 5:
        if (sData->cardType == CARD_TYPE_FRLG)
            DecompressDataWithHeaderWram(sTrainerCardStickers_Gfx, sData->stickerTiles);
        break;
    default:
        sData->gfxLoadState = 0;
        return TRUE;
    }
    sData->gfxLoadState++;
    return FALSE;
}

static void CB2_InitTrainerCard(void)
{
    switch (gMain.state)
    {
    case 0:
        ResetGpuRegs();
        SetUpTrainerCardTask();
        gMain.state++;
        break;
    case 1:
        DmaClear32(3, (void *)OAM, OAM_SIZE);
        gMain.state++;
        break;
    case 2:
        if (!sData->blendColor)
            DmaClear16(3, (void *)PLTT, PLTT_SIZE);
        gMain.state++;
        break;
    case 3:
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        gMain.state++;
    case 4:
        InitBgsAndWindows();
        gMain.state++;
        break;
    case 5:
        if (!sData->orchid)
            LoadMonIconGfx();
        gMain.state++;
        break;
    case 6:
        if (LoadCardGfx() == TRUE)
            gMain.state++;
        break;
    case 7:
        if (!sData->orchid)
            LoadStickerGfx();
        gMain.state++;
        break;
    case 8:
        InitGpuRegs();
        gMain.state++;
        break;
    case 9:
        BufferTextsVarsForCardPage2();
        gMain.state++;
        break;
    case 10:
        if (SetCardBgsAndPals() == TRUE)
            gMain.state++;
        break;
    default:
        SetTrainerCardCb2();
        break;
    }
}

static u32 GetCappedGameStat(u8 statId, u32 maxValue)
{
    u32 statValue = GetGameStat(statId);

    return min(maxValue, statValue);
}

// Orchid: every Battle Park facility's gold stamp (silver comes first, so gold implies it).
// The Dome slot is unassigned (ORCHID_FACILITY_SPARE) and never awards a stamp.
static bool8 HasAllFrontierSymbols(void)
{
    u8 i;
    for (i = 0; i < NUM_FRONTIER_FACILITIES; i++)
    {
        if (i == ORCHID_FACILITY_SPARE)
            continue;
        if (!FlagGet(FLAG_SYS_TOWER_GOLD + 2 * i))
            return FALSE;
    }
    return TRUE;
}

u32 CountPlayerTrainerStars(void)
{
    u8 stars = 0;

    if (GetGameStat(GAME_STAT_ENTERED_HOF))
        stars++;
    if (HasAllRegionalMons())
        stars++;

    if (IS_FRLG)
    {
        if (HasAllMons())
            stars++;
#if FREE_POKEMON_JUMP == FALSE
        if (gSaveBlock2Ptr->berryPick.berriesPicked >= 200 && gSaveBlock2Ptr->pokeJump.jumpsInRow >= 200)
            stars++;
#endif // FREE_POKEMON_JUMP
    }
    else
    {
        // Orchid stars: Hall of Fame, Tosa Pokédex (above), the Tiksi subplot, all Battle Park gold stamps
        if (FlagGet(FLAG_SYS_TIKSI_STORY_CLEAR))
            stars++;
        if (HasAllFrontierSymbols())
            stars++;
    }

    return stars;
}

static void SetPlayerCardData(struct TrainerCard *trainerCard, u8 cardType)
{
    u32 playTime;
    u8 i;

    trainerCard->gender = gSaveBlock2Ptr->playerGender;
    trainerCard->playTimeHours = gSaveBlock2Ptr->playTimeHours;
    trainerCard->playTimeMinutes = gSaveBlock2Ptr->playTimeMinutes;

    playTime = GetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME);
    if (!GetGameStat(GAME_STAT_ENTERED_HOF))
        playTime = 0;

    trainerCard->hofDebutHours = playTime >> 16;
    trainerCard->hofDebutMinutes = (playTime >> 8) & 0xFF;
    trainerCard->hofDebutSeconds = playTime & 0xFF;
    if ((playTime >> 16) > 999)
    {
        trainerCard->hofDebutHours = 999;
        trainerCard->hofDebutMinutes = 59;
        trainerCard->hofDebutSeconds = 59;
    }

    trainerCard->hasPokedex = FlagGet(FLAG_SYS_POKEDEX_GET);
    trainerCard->caughtAllHoenn = HasAllRegionalMons();
    trainerCard->caughtMonsCount = GetCaughtMonsCount();

    trainerCard->trainerId = (gSaveBlock2Ptr->playerTrainerId[1] << 8) | gSaveBlock2Ptr->playerTrainerId[0];

    trainerCard->linkBattleWins = GetCappedGameStat(GAME_STAT_LINK_BATTLE_WINS, 9999);
    trainerCard->linkBattleLosses = GetCappedGameStat(GAME_STAT_LINK_BATTLE_LOSSES, 9999);

    trainerCard->pokemonTrades = GetCappedGameStat(GAME_STAT_POKEMON_TRADES, 0xFFFF);

    trainerCard->money = GetMoney(&gSaveBlock1Ptr->money);
    trainerCard->stars = CountPlayerTrainerStars();
    trainerCard->badgeCount = 0;
    for (i = 0; i < NUM_BADGES; i++)
    {
        if (FlagGet(FLAG_BADGE01_GET + i))
            trainerCard->badgeCount++;
    }

    for (i = 0; i < TRAINER_CARD_PROFILE_LENGTH; i++)
        trainerCard->easyChatProfile[i] = gSaveBlock1Ptr->easyChatProfile[i];

    StringCopy(trainerCard->playerName, gSaveBlock2Ptr->playerName);

    switch (cardType)
    {
    case CARD_TYPE_EMERALD:
        trainerCard->battleTowerWins = 0;
        trainerCard->battleTowerStraightWins = 0;
        trainerCard->contestsWithFriends = GetCappedGameStat(GAME_STAT_WON_LINK_CONTEST, 999);
        trainerCard->pokeblocksWithFriends = GetCappedGameStat(GAME_STAT_POKEBLOCKS_WITH_FRIENDS, 0xFFFF);
        if (CountPlayerMuseumPaintings() >= CONTEST_CATEGORIES_COUNT)
            trainerCard->hasAllPaintings = TRUE;
        break;
    case CARD_TYPE_FRLG:
        trainerCard->battleTowerWins = 0;
        trainerCard->battleTowerStraightWins = 0;
        trainerCard->contestsWithFriends = 0;
        trainerCard->pokeblocksWithFriends = 0;
        trainerCard->hasAllPaintings = 0;
        trainerCard->linkPoints.berryCrush = GetCappedGameStat(GAME_STAT_PLAYED_BERRY_CRUSH, 0xFFFF);
        trainerCard->unionRoomNum = GetCappedGameStat(GAME_STAT_NUM_UNION_ROOM_BATTLES, 0xFFFF);
        trainerCard->shouldDrawStickers = TRUE;
        trainerCard->stickers[0] = VarGet(VAR_HOF_BRAG_STATE);
        trainerCard->stickers[1] = VarGet(VAR_EGG_BRAG_STATE);
        trainerCard->stickers[2] = VarGet(VAR_LINK_WIN_BRAG_STATE);

        trainerCard->monIconTint = VarGet(VAR_TRAINER_CARD_MON_ICON_TINT_IDX);

        trainerCard->monSpecies[0] = VarGet(VAR_TRAINER_CARD_MON_ICON_1);
        trainerCard->monSpecies[1] = VarGet(VAR_TRAINER_CARD_MON_ICON_2);
        trainerCard->monSpecies[2] = VarGet(VAR_TRAINER_CARD_MON_ICON_3);
        trainerCard->monSpecies[3] = VarGet(VAR_TRAINER_CARD_MON_ICON_4);
        trainerCard->monSpecies[4] = VarGet(VAR_TRAINER_CARD_MON_ICON_5);
        trainerCard->monSpecies[5] = VarGet(VAR_TRAINER_CARD_MON_ICON_6);
        break;
    }
}

static void TrainerCard_GenerateCardForPlayer(struct TrainerCard *trainerCard)
{
    memset(trainerCard, 0, sizeof(struct TrainerCard));
    trainerCard->version = GAME_VERSION;
    SetPlayerCardData(trainerCard, VersionToCardType(GAME_VERSION));

    if (!IS_FRLG)
    {
        trainerCard->hasAllFrontierSymbols = HasAllFrontierSymbols();
        trainerCard->frontierBP = gSaveBlock2Ptr->frontier.cardBattlePoints;
    }

    if (trainerCard->gender == FEMALE)
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[(trainerCard->trainerId % NUM_UNION_ROOM_CLASSES) + NUM_UNION_ROOM_CLASSES];
    else
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[trainerCard->trainerId % NUM_UNION_ROOM_CLASSES];
}

void TrainerCard_GenerateCardForLinkPlayer(struct TrainerCard *trainerCard)
{
    memset(trainerCard, 0, 0x60);
    trainerCard->version = GAME_VERSION;
    SetPlayerCardData(trainerCard, VersionToCardType(GAME_VERSION));

    if (!IS_FRLG)
    {
        trainerCard->linkHasAllFrontierSymbols = HasAllFrontierSymbols();
        *((u16 *)&trainerCard->linkPoints.frontier) = gSaveBlock2Ptr->frontier.cardBattlePoints;
    }

    if (trainerCard->gender == FEMALE)
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[(trainerCard->trainerId % NUM_UNION_ROOM_CLASSES) + NUM_UNION_ROOM_CLASSES];
    else
        trainerCard->unionRoomClass = gUnionRoomFacilityClasses[trainerCard->trainerId % NUM_UNION_ROOM_CLASSES];
}

void CopyTrainerCardData(struct TrainerCard *dst, struct TrainerCard *src, u8 gameVersion)
{
    memset(dst, 0, sizeof(struct TrainerCard));
    dst->version = gameVersion;

    switch (VersionToCardType(gameVersion))
    {
    case CARD_TYPE_FRLG:
        memcpy(dst, src, 0x60);
        break;
    case CARD_TYPE_RS:
        memcpy(dst, src, 0x38);
        break;
    case CARD_TYPE_EMERALD:
        memcpy(dst, src, 0x60);
        dst->linkPoints.frontier = 0;
        dst->hasAllFrontierSymbols = src->linkHasAllFrontierSymbols;
        dst->frontierBP = *((u16 *)&src->linkPoints.frontier);
        break;
    }
}

static void SetDataFromTrainerCard(void)
{
    u8 i;
    u32 badgeFlag;

    sData->hasPokedex = FALSE;
    sData->hasHofResult = FALSE;
    sData->hasLinkResults = FALSE;
    sData->hasBattleTowerWins = FALSE;
    sData->unused_E = FALSE;
    sData->unused_F = FALSE;
    sData->hasTrades = FALSE;
    memset(sData->badgeCount, 0, sizeof(sData->badgeCount));
    if (sData->trainerCard.hasPokedex)
        sData->hasPokedex++;

    if (sData->trainerCard.hofDebutHours
     || sData->trainerCard.hofDebutMinutes
     || sData->trainerCard.hofDebutSeconds)
        sData->hasHofResult++;

    if (sData->trainerCard.linkBattleWins || sData->trainerCard.linkBattleLosses)
        sData->hasLinkResults++;
    if (sData->trainerCard.pokemonTrades)
        sData->hasTrades++;
    if (sData->trainerCard.battleTowerWins || sData->trainerCard.battleTowerStraightWins)
        sData->hasBattleTowerWins++;

    for (i = 0, badgeFlag = FLAG_BADGE01_GET; badgeFlag < FLAG_BADGE01_GET + NUM_BADGES; badgeFlag++, i++)
    {
        if (FlagGet(badgeFlag))
            sData->badgeCount[i]++;
    }
    sData->seviiBadges = 0;
    if (sData->orchid && !sData->isLink)
    {
        for (i = 0; i < NUM_SEVII_BADGES; i++)
        {
            if (FlagGet(FLAG_SEVII_BADGE01_GET + i))
                sData->seviiBadges |= 1 << i;
        }
    }
}

static void InitGpuRegs(void)
{
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);
    if (sData->orchid)
    {
        // The whole card (art, text, badges + pic) darkens and is clipped by WIN0 while it flips;
        // only the grid shows outside
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG3 | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG2 | WINOUT_WIN01_OBJ);
    }
    else
    {
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2 | WINOUT_WIN01_BG3 | WINOUT_WIN01_OBJ);
    }
    SetGpuReg(REG_OFFSET_BLDY, 0);
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN0_CLR);
    SetGpuReg(REG_OFFSET_WIN0V, DISPLAY_HEIGHT);
    SetGpuReg(REG_OFFSET_WIN0H, DISPLAY_WIDTH);
    if (gReceivedRemoteLinkPlayers)
        EnableInterrupts(INTR_FLAG_VBLANK | INTR_FLAG_HBLANK | INTR_FLAG_VCOUNT | INTR_FLAG_TIMER3 | INTR_FLAG_SERIAL);
    else
        EnableInterrupts(INTR_FLAG_VBLANK | INTR_FLAG_HBLANK);
}

static void UpdateCardFlipRegs(u16 cardTop)
{
    s8 blendY = (cardTop + 40) / 10;

    if (blendY <= 4)
        blendY = 0;
    sData->flipBlendY = blendY;
    SetGpuReg(REG_OFFSET_BLDY, sData->flipBlendY);
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(sData->cardTop, DISPLAY_HEIGHT - sData->cardTop));
}

static void ResetGpuRegs(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BG0CNT, 0);
    SetGpuReg(REG_OFFSET_BG1CNT, 0);
    SetGpuReg(REG_OFFSET_BG2CNT, 0);
    SetGpuReg(REG_OFFSET_BG3CNT, 0);
}

static void InitBgsAndWindows(void)
{
    ResetBgsAndClearDma3BusyFlags(0);
    if (sData->orchid)
        InitBgsFromTemplates(0, sOrchidCardBgTemplates, ARRAY_COUNT(sOrchidCardBgTemplates));
    else
        InitBgsFromTemplates(0, sTrainerCardBgTemplates, ARRAY_COUNT(sTrainerCardBgTemplates));
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    ChangeBgX(1, 0, BG_COORD_SET);
    ChangeBgY(1, 0, BG_COORD_SET);
    ChangeBgX(2, 0, BG_COORD_SET);
    ChangeBgY(2, 0, BG_COORD_SET);
    ChangeBgX(3, 0, BG_COORD_SET);
    ChangeBgY(3, 0, BG_COORD_SET);
    if (sData->orchid)
        InitWindows(sOrchidCardWindowTemplates);
    else
        InitWindows(sTrainerCardWindowTemplates);
    DeactivateAllTextPrinters();
    LoadMessageBoxAndBorderGfx();
}

static void SetTrainerCardCb2(void)
{
    SetMainCallback2(CB2_TrainerCard);
}

static void SetUpTrainerCardTask(void)
{
    ResetTasks();
    ScanlineEffect_Stop();
    CreateTask(Task_TrainerCard, 0);
    InitTrainerCardData();
    SetDataFromTrainerCard();
    if (sData->orchid)
        OrchidCard_InitRows();
}

static bool8 PrintAllOnCardFront(void)
{
    if (sData->orchid)
        return OrchidCard_PrintFront();
    switch (sData->printState)
    {
    case 0:
        PrintNameOnCardFront();
        break;
    case 1:
        PrintIdOnCard();
        break;
    case 2:
        PrintMoneyOnCard();
        break;
    case 3:
        PrintPokedexOnCard();
        break;
    case 4:
        PrintTimeOnCard();
        break;
    case 5:
        PrintProfilePhraseOnCard();
        break;
    default:
        sData->printState = 0;
        return TRUE;
    }
    sData->printState++;
    return FALSE;
}

static bool8 PrintAllOnCardBack(void)
{
    if (sData->orchid)
        return OrchidCard_PrintBack();
    switch (sData->printState)
    {
    case 0:
        PrintNameOnCardBack();
        break;
    case 1:
        PrintHofDebutTimeOnCard();
        break;
    case 2:
        PrintLinkBattleResultsOnCard();
        break;
    case 3:
        PrintTradesStringOnCard();
        break;
    case 4:
        PrintBerryCrushStringOnCard();
        PrintPokeblockStringOnCard();
        break;
    case 5:
        PrintUnionStringOnCard();
        PrintContestStringOnCard();
        break;
    case 6:
        PrintPokemonIconsOnCard();
        PrintBattleFacilityStringOnCard();
        break;
    case 7:
        PrintStickersOnCard();
        break;
    default:
        sData->printState = 0;
        return TRUE;
    }
    sData->printState++;
    return FALSE;
}

static void BufferTextsVarsForCardPage2(void)
{
    BufferNameForCardBack();
    BufferHofDebutTime();
    BufferLinkBattleResults();
    BufferNumTrades();
    BufferBerryCrushPoints();
    BufferUnionRoomStats();
    BufferLinkPokeblocksNum();
    BufferLinkContestNum();
    BufferBattleFacilityStats();
    if (sData->orchid)
        OrchidCard_BufferBackRows();
}

static void PrintNameOnCardFront(void)
{
    u8 buffer[32];
    u8 *txtPtr;
    txtPtr = StringCopy(buffer, gText_TrainerCardName);
    StringCopy(txtPtr, sData->trainerCard.playerName);
    ConvertInternationalString(txtPtr, sData->language);
    if (sData->cardType == CARD_TYPE_FRLG)
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, 20, 28, sTrainerCardTextColors, TEXT_SKIP_DRAW, buffer);
    else
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, 16, 33, sTrainerCardTextColors, TEXT_SKIP_DRAW, buffer);
}

static void PrintIdOnCard(void)
{
    u8 buffer[32];
    u8 *txtPtr;
    s32 xPos;
    u32 top;
    txtPtr = StringCopy(buffer, gText_TrainerCardIDNo);
    ConvertIntToDecimalStringN(txtPtr, sData->trainerCard.trainerId, STR_CONV_MODE_LEADING_ZEROS, 5);
    if (sData->cardType == CARD_TYPE_FRLG)
    {
        xPos = GetStringCenterAlignXOffset(FONT_NORMAL, buffer, 80) + 132;
        top = 9;
    }
    else
    {
        xPos = GetStringCenterAlignXOffset(FONT_NORMAL, buffer, 96) + 120;
        top = 9;
    }

    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, xPos, top, sTrainerCardTextColors, TEXT_SKIP_DRAW, buffer);
}

static void PrintMoneyOnCard(void)
{
    s32 xOffset;
    u8 top;

    if (!sData->isHoenn)
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, 20, 56, sTrainerCardTextColors, TEXT_SKIP_DRAW, gText_TrainerCardMoney);
    else
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, 16, 57, sTrainerCardTextColors, TEXT_SKIP_DRAW, gText_TrainerCardMoney);

    ConvertIntToDecimalStringN(gStringVar1, sData->trainerCard.money, STR_CONV_MODE_LEFT_ALIGN, MAX_MONEY_DIGITS);
    StringExpandPlaceholders(gStringVar4, gText_PokedollarVar1);
    if (!sData->isHoenn)
    {
        xOffset = GetStringRightAlignXOffset(FONT_NORMAL, gStringVar4, 144);
        top = 56;
    }
    else
    {
        xOffset = GetStringRightAlignXOffset(FONT_NORMAL, gStringVar4, 128);
        top = 57;
    }
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, xOffset, top, sTrainerCardTextColors, TEXT_SKIP_DRAW, gStringVar4);
}

static u16 GetCaughtMonsCount(void)
{
    if (IsNationalPokedexEnabled())
        return GetNationalPokedexCount(FLAG_GET_CAUGHT);
    else
        return GetRegionalPokedexCount(FLAG_GET_CAUGHT);
}

static void PrintPokedexOnCard(void)
{
    s32 xOffset;
    u8 top;
    if (FlagGet(FLAG_SYS_POKEDEX_GET))
    {
        if (!sData->isHoenn)
            AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, 20, 72, sTrainerCardTextColors, TEXT_SKIP_DRAW, gText_TrainerCardPokedex);
        else
            AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, 16, 73, sTrainerCardTextColors, TEXT_SKIP_DRAW, gText_TrainerCardPokedex);
        StringCopy(ConvertIntToDecimalStringN(gStringVar4, sData->trainerCard.caughtMonsCount, STR_CONV_MODE_LEFT_ALIGN, 4), gText_EmptyString6);
        if (!sData->isHoenn)
        {
            xOffset = GetStringRightAlignXOffset(FONT_NORMAL, gStringVar4, 144);
            top = 72;
        }
        else
        {
            xOffset = GetStringRightAlignXOffset(FONT_NORMAL, gStringVar4, 128);
            top = 73;
        }
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, xOffset, top, sTrainerCardTextColors, TEXT_SKIP_DRAW, gStringVar4);
    }
}

static const u8 *const sTimeColonTextColors[] = {sTrainerCardTextColors, sTimeColonInvisibleTextColors};

static void PrintTimeOnCard(void)
{
    u16 hours;
    u16 minutes;
    s32 width;
    u32 x, y, totalWidth;

    if (sData->orchid)
    {
        OrchidCard_PrintTime();
        return;
    }
    if (!sData->isHoenn)
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, 20, 88, sTrainerCardTextColors, TEXT_SKIP_DRAW, gText_TrainerCardTime);
    else
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, 16, 89, sTrainerCardTextColors, TEXT_SKIP_DRAW, gText_TrainerCardTime);

    if (sData->isLink)
    {
        hours = sData->trainerCard.playTimeHours;
        minutes = sData->trainerCard.playTimeMinutes;
    }
    else
    {
        hours = gSaveBlock2Ptr->playTimeHours;
        minutes = gSaveBlock2Ptr->playTimeMinutes;
    }

    if (hours > 999)
        hours = 999;
    if (minutes > 59)
        minutes = 59;
    width = GetStringWidth(FONT_NORMAL, gText_Colon2, 0);

    if (!sData->isHoenn)
    {
        x = 144;
        y = 88;
    }
    else
    {
        x = 128;
        y = 89;
    }
    totalWidth = width + 30;
    x -= totalWidth;

    FillWindowPixelRect(WIN_CARD_TEXT, PIXEL_FILL(0), x, y, totalWidth, 15);
    ConvertIntToDecimalStringN(gStringVar4, hours, STR_CONV_MODE_RIGHT_ALIGN, 3);
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, x, y, sTrainerCardTextColors, TEXT_SKIP_DRAW, gStringVar4);
    x += 18;
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, x, y, sTimeColonTextColors[sData->timeColonInvisible], TEXT_SKIP_DRAW, gText_Colon2);
    x += width;
    ConvertIntToDecimalStringN(gStringVar4, minutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, x, y, sTrainerCardTextColors, TEXT_SKIP_DRAW, gStringVar4);
}

static void PrintProfilePhraseOnCard(void)
{
    static const u8 yOffsetsLine1[] = {113, 104};
    static const u8 yOffsetsLine2[] = {129, 120};

    if (sData->isLink)
    {
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, 8, yOffsetsLine1[sData->isHoenn], sTrainerCardTextColors, TEXT_SKIP_DRAW, sData->easyChatProfile[0]);
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, GetStringWidth(FONT_NORMAL, sData->easyChatProfile[0], 0) + 14, yOffsetsLine1[sData->isHoenn], sTrainerCardTextColors, TEXT_SKIP_DRAW, sData->easyChatProfile[1]);
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, 8, yOffsetsLine2[sData->isHoenn], sTrainerCardTextColors, TEXT_SKIP_DRAW, sData->easyChatProfile[2]);
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, GetStringWidth(FONT_NORMAL, sData->easyChatProfile[2], 0) + 14, yOffsetsLine2[sData->isHoenn], sTrainerCardTextColors, TEXT_SKIP_DRAW, sData->easyChatProfile[3]);
    }
}

static void BufferNameForCardBack(void)
{
    StringCopy(sData->textPlayersCard, sData->trainerCard.playerName);
    ConvertInternationalString(sData->textPlayersCard, sData->language);
    if (sData->cardType != CARD_TYPE_FRLG)
    {
        StringCopy(gStringVar1, sData->textPlayersCard);
        StringExpandPlaceholders(sData->textPlayersCard, gText_Var1sTrainerCard);
    }
}

static void PrintNameOnCardBack(void)
{
    if (!sData->isHoenn)
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, 136, 9, sTrainerCardTextColors, TEXT_SKIP_DRAW, sData->textPlayersCard);
    else
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, GetStringRightAlignXOffset(FONT_NORMAL, sData->textPlayersCard, 216), 9, sTrainerCardTextColors, TEXT_SKIP_DRAW, sData->textPlayersCard);
}

static const u8 sText_HofTime[] = _("{STR_VAR_1}:{STR_VAR_2}:{STR_VAR_3}");

static void BufferHofDebutTime(void)
{
    if (sData->hasHofResult)
    {
        ConvertIntToDecimalStringN(gStringVar1, sData->trainerCard.hofDebutHours, STR_CONV_MODE_RIGHT_ALIGN, 3);
        ConvertIntToDecimalStringN(gStringVar2, sData->trainerCard.hofDebutMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
        ConvertIntToDecimalStringN(gStringVar3, sData->trainerCard.hofDebutSeconds, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringExpandPlaceholders(sData->textHofTime, sText_HofTime);
    }
}

static void PrintStatOnBackOfCard(u8 top, const u8 *statName, u8 *stat, const u8 *color)
{
    static const u8 xOffsets[] = {8, 16};
    static const u8 widths[] = {216, 216};

    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, xOffsets[sData->isHoenn], top * 16 + 33, sTrainerCardTextColors, TEXT_SKIP_DRAW, statName);
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, GetStringRightAlignXOffset(FONT_NORMAL, stat, widths[sData->isHoenn]), top * 16 + 33, color, TEXT_SKIP_DRAW, stat);
}

static void PrintHofDebutTimeOnCard(void)
{
    if (sData->hasHofResult)
        PrintStatOnBackOfCard(0, gText_HallOfFameDebut, sData->textHofTime, sTrainerCardStatColors);
}

static const u8 *const sLinkBattleTexts[] =
{
    [CARD_TYPE_FRLG]    = gText_LinkBattles,
    [CARD_TYPE_RS]      = gText_LinkCableBattles,
    [CARD_TYPE_EMERALD] = gText_LinkBattles
};

static void BufferLinkBattleResults(void)
{
    if (sData->hasLinkResults)
    {
        StringCopy(sData->textLinkBattleType, sLinkBattleTexts[sData->cardType]);
        ConvertIntToDecimalStringN(sData->textLinkBattleWins, sData->trainerCard.linkBattleWins, STR_CONV_MODE_LEFT_ALIGN, 4);
        ConvertIntToDecimalStringN(sData->textLinkBattleLosses, sData->trainerCard.linkBattleLosses, STR_CONV_MODE_LEFT_ALIGN, 4);
    }
}

static void PrintLinkBattleResultsOnCard(void)
{
    if (sData->hasLinkResults)
    {
        StringCopy(gStringVar1, sData->textLinkBattleWins);
        StringCopy(gStringVar2, sData->textLinkBattleLosses);
        StringExpandPlaceholders(gStringVar4, gText_WinsLosses);
        PrintStatOnBackOfCard(1, sData->textLinkBattleType, gStringVar4, sTrainerCardTextColors);
    }
}

static void BufferNumTrades(void)
{
    if (sData->hasTrades)
        ConvertIntToDecimalStringN(sData->textNumTrades, sData->trainerCard.pokemonTrades, STR_CONV_MODE_RIGHT_ALIGN, 5);
}

static void PrintTradesStringOnCard(void)
{
    if (sData->hasTrades)
        PrintStatOnBackOfCard(2, gText_PokemonTrades, sData->textNumTrades, sTrainerCardStatColors);
}

static void BufferBerryCrushPoints(void)
{
    if (sData->cardType == CARD_TYPE_FRLG && sData->trainerCard.linkPoints.berryCrush)
        ConvertIntToDecimalStringN(sData->textBerryCrushPts, sData->trainerCard.linkPoints.berryCrush, STR_CONV_MODE_RIGHT_ALIGN, 5);
}

static void PrintBerryCrushStringOnCard(void)
{
    if (sData->cardType == CARD_TYPE_FRLG && sData->trainerCard.linkPoints.berryCrush)
        PrintStatOnBackOfCard(4, gText_BerryCrush, sData->textBerryCrushPts, sTrainerCardStatColors);
}

static void BufferUnionRoomStats(void)
{
    if (sData->cardType == CARD_TYPE_FRLG && sData->trainerCard.unionRoomNum)
        ConvertIntToDecimalStringN(sData->textUnionRoomStats, sData->trainerCard.unionRoomNum, STR_CONV_MODE_RIGHT_ALIGN, 5);
}

static void PrintUnionStringOnCard(void)
{
    if (sData->cardType == CARD_TYPE_FRLG && sData->trainerCard.unionRoomNum)
        PrintStatOnBackOfCard(3, gText_UnionTradesAndBattles, sData->textUnionRoomStats, sTrainerCardStatColors);
}

static void BufferLinkPokeblocksNum(void)
{
    if (sData->cardType != CARD_TYPE_FRLG && sData->trainerCard.pokeblocksWithFriends)
    {
        ConvertIntToDecimalStringN(gStringVar1, sData->trainerCard.pokeblocksWithFriends, STR_CONV_MODE_RIGHT_ALIGN, 5);
        StringExpandPlaceholders(sData->textNumLinkPokeblocks, gText_NumPokeblocks);
    }
}

static void PrintPokeblockStringOnCard(void)
{
    if (sData->cardType != CARD_TYPE_FRLG && sData->trainerCard.pokeblocksWithFriends)
        PrintStatOnBackOfCard(3, gText_PokeblocksWithFriends, sData->textNumLinkPokeblocks, sTrainerCardStatColors);
}

static void BufferLinkContestNum(void)
{
    if (sData->cardType != CARD_TYPE_FRLG && sData->trainerCard.contestsWithFriends)
        ConvertIntToDecimalStringN(sData->textNumLinkContests, sData->trainerCard.contestsWithFriends, STR_CONV_MODE_RIGHT_ALIGN, 5);
}

static void PrintContestStringOnCard(void)
{
    if (sData->cardType != CARD_TYPE_FRLG && sData->trainerCard.contestsWithFriends)
        PrintStatOnBackOfCard(4, gText_WonContestsWFriends, sData->textNumLinkContests, sTrainerCardStatColors);
}

static void BufferBattleFacilityStats(void)
{
    switch (sData->cardType)
    {
    case CARD_TYPE_RS:
        if (sData->hasBattleTowerWins)
        {
            ConvertIntToDecimalStringN(gStringVar1, sData->trainerCard.battleTowerWins, STR_CONV_MODE_RIGHT_ALIGN, 4);
            ConvertIntToDecimalStringN(gStringVar2, sData->trainerCard.battleTowerStraightWins, STR_CONV_MODE_RIGHT_ALIGN, 4);
            StringExpandPlaceholders(sData->textBattleFacilityStat, gText_WinsStraight);
        }
        break;
    case CARD_TYPE_EMERALD:
        if (sData->trainerCard.frontierBP)
        {
            ConvertIntToDecimalStringN(gStringVar1, sData->trainerCard.frontierBP, STR_CONV_MODE_RIGHT_ALIGN, 5);
            StringExpandPlaceholders(sData->textBattleFacilityStat, gText_NumBP);
        }
        break;
    case CARD_TYPE_FRLG:
        break;
    }
}

static void PrintBattleFacilityStringOnCard(void)
{
    switch (sData->cardType)
    {
    case CARD_TYPE_RS:
        if (sData->hasBattleTowerWins)
            PrintStatOnBackOfCard(5, gText_BattleTower, sData->textBattleFacilityStat, sTrainerCardTextColors);
        break;
    case CARD_TYPE_EMERALD:
        if (sData->trainerCard.frontierBP)
            PrintStatOnBackOfCard(5, gText_BattlePtsWon, sData->textBattleFacilityStat, sTrainerCardStatColors);
        break;
    case CARD_TYPE_FRLG:
        break;
    }
}

static void PrintPokemonIconsOnCard(void)
{
    u8 i;
    u8 paletteSlots[PARTY_SIZE] = {5, 6, 7, 8, 9, 10};
    u8 xOffsets[PARTY_SIZE] = {0, 4, 8, 12, 16, 20};

    if (sData->cardType == CARD_TYPE_FRLG)
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (sData->trainerCard.monSpecies[i])
            {
                u8 monSpecies = GetMonIconPaletteIndexFromSpecies(sData->trainerCard.monSpecies[i]);
                WriteSequenceToBgTilemapBuffer(3, 16 * i + 224, xOffsets[i] + 3, 15, 4, 4, paletteSlots[monSpecies], 1);
            }
        }
    }
}

static void LoadMonIconGfx(void)
{
    u8 i;

    CpuSet(gMonIconPalettes, sData->monIconPal, 0x60);
    switch (sData->trainerCard.monIconTint)
    {
    case MON_ICON_TINT_NORMAL:
        break;
    case MON_ICON_TINT_BLACK:
        TintPalette_CustomTone(sData->monIconPal, 96, 0, 0, 0);
        break;
    case MON_ICON_TINT_PINK:
        TintPalette_CustomTone(sData->monIconPal, 96, 500, 330, 310);
        break;
    case MON_ICON_TINT_SEPIA:
        TintPalette_SepiaTone(sData->monIconPal, 96);
        break;
    }
    LoadPalette(sData->monIconPal, BG_PLTT_ID(5), 6 * PLTT_SIZE_4BPP);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sData->trainerCard.monSpecies[i])
            LoadBgTiles(3, GetMonIconTiles(sData->trainerCard.monSpecies[i], 0), 512, 16 * i + 32);
    }
}

static void PrintStickersOnCard(void)
{
    u8 i;
    u8 paletteSlots[4] = {11, 12, 13, 14};

    if (sData->cardType == CARD_TYPE_FRLG && sData->trainerCard.shouldDrawStickers == TRUE)
    {
        for (i = 0; i < TRAINER_CARD_STICKER_TYPES; i++)
        {
            u8 sticker = sData->trainerCard.stickers[i];
            if (sData->trainerCard.stickers[i])
                WriteSequenceToBgTilemapBuffer(3, i * 4 + 320, i * 3 + 2, 2, 2, 2, paletteSlots[sticker - 1], 1);
        }
    }
}

static void LoadStickerGfx(void)
{
    LoadPalette(sTrainerCardSticker1_Pal, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
    LoadPalette(sTrainerCardSticker2_Pal, BG_PLTT_ID(12), PLTT_SIZE_4BPP);
    LoadPalette(sTrainerCardSticker3_Pal, BG_PLTT_ID(13), PLTT_SIZE_4BPP);
    LoadPalette(sTrainerCardSticker4_Pal, BG_PLTT_ID(14), PLTT_SIZE_4BPP);
    LoadBgTiles(3, sData->stickerTiles, 1024, 128);
}

static void DrawTrainerCardWindow(u8 windowId)
{
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static u8 SetCardBgsAndPals(void)
{
    switch (sData->bgPalLoadState)
    {
    case 0:
        if (sData->orchid)
        {
            LoadBgTiles(3, gOrchidCardBadges_Gfx, OCARD_NUM_BADGE_TILES * TILE_SIZE_4BPP, 0);
            if (OrchidCard_HasStamps())
                LoadBgTiles(3, gOrchidCardStamps_Gfx, OCARD_NUM_STAMP_TILES * TILE_SIZE_4BPP, OCARD_STAMP_BASE);
            if (sData->seviiBadges)
                LoadBgTiles(3, gOrchidCardSeviiBadges_Gfx + TILE_SIZE_4BPP, (OCARD_NUM_SEVII_TILES - 1) * TILE_SIZE_4BPP, OCARD_NUM_BADGE_TILES);
            break;
        }
        LoadBgTiles(3, sData->badgeTiles, ARRAY_COUNT(sData->badgeTiles), 0);
        break;
    case 1:
        if (sData->orchid)
            LoadBgTiles(0, gOrchidCardTiles_Gfx, OCARD_NUM_TILES * TILE_SIZE_4BPP, 0);
        else
            LoadBgTiles(0, sData->cardTiles, 0x1800, 0);
        break;
    case 2:
        if (sData->orchid)
        {
            // card.pal: 5 tiers (0-4 stars) per gender theme, then the grid
            u32 tier = min(sData->trainerCard.stars, OCARD_NUM_TIERS - 1);
            if (sData->trainerCard.gender != MALE)
                tier += OCARD_NUM_TIERS;
            LoadPalette(&gOrchidCard_Pal[tier * 16], BG_PLTT_ID(OCARD_PAL_CARD), PLTT_SIZE_4BPP);
            LoadPalette(gOrchidCardBadges_Pal, BG_PLTT_ID(OCARD_PAL_BADGES), PLTT_SIZE_4BPP);
            if (sData->seviiBadges)
                LoadPalette(gSeviiBadgeIcons_Pal, BG_PLTT_ID(OCARD_PAL_SEVII), PLTT_SIZE_4BPP);
            LoadPalette(&gOrchidCard_Pal[OCARD_GRID_PAL_INDEX * 16], BG_PLTT_ID(OCARD_PAL_GRID), PLTT_SIZE_4BPP);
            break;
        }
        if (sData->cardType != CARD_TYPE_FRLG)
        {
            LoadPalette(sHoennTrainerCardPals[sData->trainerCard.stars], BG_PLTT_ID(0), 3 * PLTT_SIZE_4BPP);
            LoadPalette(sHoennTrainerCardBadges_Pal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
            if (sData->trainerCard.gender != MALE)
                LoadPalette(sHoennTrainerCardFemaleBg_Pal, BG_PLTT_ID(1), PLTT_SIZE_4BPP);
        }
        else
        {
            LoadPalette(sKantoTrainerCardPals[sData->trainerCard.stars], BG_PLTT_ID(0), 3 * PLTT_SIZE_4BPP);
            LoadPalette(sKantoTrainerCardBadges_Pal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
            if (sData->trainerCard.gender != MALE)
                LoadPalette(sKantoTrainerCardFemaleBg_Pal, BG_PLTT_ID(1), PLTT_SIZE_4BPP);
        }
        LoadPalette(sTrainerCardStar_Pal, BG_PLTT_ID(4), PLTT_SIZE_4BPP);
        break;
    case 3:
        SetBgTilemapBuffer(0, sData->cardTilemapBuffer);
        SetBgTilemapBuffer(2, sData->bgTilemapBuffer);
        break;
    case 4:
        FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 32);
        FillBgTilemapBufferRect_Palette0(2, 0, 0, 0, 32, 32);
        FillBgTilemapBufferRect_Palette0(3, 0, 0, 0, 32, 32);
    default:
        return 1;
    }
    sData->bgPalLoadState++;
    return 0;
}

static void DrawCardScreenBackground(u16 *ptr)
{
    s16 i, j;
    u16 *dst = sData->bgTilemapBuffer;

    if (sData->orchid)
    {
        OrchidCard_DrawGrid();
        return;
    }

    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 32; j++)
        {
            if (j < 30)
                dst[32 * i + j] = ptr[30 * i + j];
            else
                dst[32 * i + j] = ptr[0];
        }
    }
    CopyBgTilemapBufferToVram(2);
}

static void DrawCardFrontOrBack(u16 *ptr)
{
    FillCardTilemapBuffer(ptr);
    CopyBgTilemapBufferToVram(0);
}

static void FillCardTilemapBuffer(u16 *ptr)
{
    s16 i, j;
    u16 *dst = sData->cardTilemapBuffer;

    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 32; j++)
        {
            if (j < 30)
                dst[32 * i + j] = ptr[30 * i + j];
            else
                dst[32 * i + j] = ptr[0];
        }
    }
}

static void DrawStarsAndBadgesOnCard(void)
{
    static const u8 yOffsets[] = {7, 7};

    s16 i, x, y;
    u16 tileNum = 192;
    u8 palNum = 3;

    if (sData->orchid)
    {
        OrchidCard_DrawBadges();
        return;
    }
    FillBgTilemapBufferRect(3, 143, 15, yOffsets[sData->isHoenn], sData->trainerCard.stars, 1, 4);
    if (!sData->isLink)
    {
        x = 4;
        y = IS_FRLG ? 16 : 15;
        for (i = 0; i < NUM_BADGES; i++, tileNum += 2, x += 3)
        {
            if (sData->badgeCount[i])
            {
                FillBgTilemapBufferRect(3, tileNum, x, y, 1, 1, palNum);
                FillBgTilemapBufferRect(3, tileNum + 1, x + 1, y, 1, 1, palNum);
                FillBgTilemapBufferRect(3, tileNum + 16, x, y + 1, 1, 1, palNum);
                FillBgTilemapBufferRect(3, tileNum + 17, x + 1, y + 1, 1, 1, palNum);
            }
        }
    }
    CopyBgTilemapBufferToVram(3);
}

static void DrawCardBackStats(void)
{
    if (sData->cardType == CARD_TYPE_FRLG)
    {
        if (sData->hasTrades)
        {
            FillBgTilemapBufferRect(3, 141, 27, 9, 1, 1, 1);
            FillBgTilemapBufferRect(3, 157, 27, 10, 1, 1, 1);
        }
        if (sData->trainerCard.linkPoints.berryCrush)
        {
            FillBgTilemapBufferRect(3, 141, 21, 13, 1, 1, 1);
            FillBgTilemapBufferRect(3, 157, 21, 14, 1, 1, 1);
        }
        if (sData->trainerCard.unionRoomNum)
        {
            FillBgTilemapBufferRect(3, 141, 27, 11, 1, 1, 1);
            FillBgTilemapBufferRect(3, 157, 27, 12, 1, 1, 1);
        }
    }
    else
    {
        if (sData->hasTrades)
        {
            FillBgTilemapBufferRect(3, 141, 27, 9, 1, 1, 0);
            FillBgTilemapBufferRect(3, 157, 27, 10, 1, 1, 0);
        }
        if (sData->trainerCard.contestsWithFriends)
        {
            FillBgTilemapBufferRect(3, 141, 27, 13, 1, 1, 0);
            FillBgTilemapBufferRect(3, 157, 27, 14, 1, 1, 0);
        }
        if (sData->hasBattleTowerWins)
        {
            FillBgTilemapBufferRect(3, 141, 17, 15, 1, 1, 0);
            FillBgTilemapBufferRect(3, 157, 17, 16, 1, 1, 0);
            FillBgTilemapBufferRect(3, 140, 27, 15, 1, 1, 0);
            FillBgTilemapBufferRect(3, 156, 27, 16, 1, 1, 0);
        }
    }
    CopyBgTilemapBufferToVram(3);
}

static void BlinkTimeColon(void)
{
    if (++sData->timeColonBlinkTimer > 60)
    {
        sData->timeColonBlinkTimer = 0;
        sData->timeColonInvisible ^= 1;
        sData->timeColonNeedDraw = TRUE;
    }
}

u8 GetTrainerCardStars(u8 cardId)
{
    struct TrainerCard *trainerCards = gTrainerCards;
    return trainerCards[cardId].stars;
}

#define tFlipState data[0]
#define tCardTop   data[1]

static void FlipTrainerCard(void)
{
    u8 taskId = CreateTask(Task_DoCardFlipTask, 0);
    Task_DoCardFlipTask(taskId);
    SetHBlankCallback(HblankCb_TrainerCard);
}

static bool8 IsCardFlipTaskActive(void)
{
    if (FindTaskIdByFunc(Task_DoCardFlipTask) == TASK_NONE)
        return TRUE;
    else
        return FALSE;
}

static void Task_DoCardFlipTask(u8 taskId)
{
    while (sTrainerCardFlipTasks[gTasks[taskId].tFlipState](&gTasks[taskId]))
        ;
}

static bool8 Task_BeginCardFlip(struct Task *task)
{
    u32 i;

    // Orchid: the whole card folds (the HBlank callback scrolls BG1 and BG3 too)
    if (!sData->orchid)
    {
        HideBg(1);
        HideBg(3);
    }
    ScanlineEffect_Stop();
    ScanlineEffect_Clear();
    for (i = 0; i < DISPLAY_HEIGHT; i++)
        gScanlineEffectRegBuffers[1][i] = 0;
    task->tFlipState++;
    return FALSE;
}

// Note: Cannot be DISPLAY_HEIGHT / 2, or cardHeight will be 0
#define CARD_FLIP_Y ((DISPLAY_HEIGHT / 2) - 3)

static bool8 Task_AnimateCardFlipDown(struct Task *task)
{
    u32 cardHeight, r5, r10, cardTop, r6, var_24, cardBottom, var;
    s16 i;

    sData->allowDMACopy = FALSE;
    if (task->tCardTop >= CARD_FLIP_Y)
        task->tCardTop = CARD_FLIP_Y;
    else
        task->tCardTop += 7;

    sData->cardTop = task->tCardTop;
    UpdateCardFlipRegs(task->tCardTop);

    cardTop = task->tCardTop;
    cardBottom = DISPLAY_HEIGHT - cardTop;
    cardHeight = cardBottom - cardTop;
    r6 = -cardTop << 16;
    r5 = (DISPLAY_HEIGHT << 16) / cardHeight;
    r5 -= 1 << 16;
    var_24 = r6;
    var_24 += r5 * cardHeight;
    r10 = r5 / cardHeight;
    r5 *= 2;

    for (i = 0; i < cardTop; i++)
        gScanlineEffectRegBuffers[0][i] = -i;
    for (; i < (s16)cardBottom; i++)
    {
        var = r6 >> 16;
        r6 += r5;
        r5 -= r10;
        gScanlineEffectRegBuffers[0][i] = var;
    }
    var = var_24 >> 16;
    for (; i < DISPLAY_HEIGHT; i++)
        gScanlineEffectRegBuffers[0][i] = var;

    sData->allowDMACopy = TRUE;
    if (task->tCardTop >= CARD_FLIP_Y)
        task->tFlipState++;

    return FALSE;
}

static bool8 Task_DrawFlippedCardSide(struct Task *task)
{
    sData->allowDMACopy = FALSE;
    if (Overworld_IsRecvQueueAtMax() == TRUE)
        return FALSE;

    do
    {
        switch (sData->flipDrawState)
        {
        case 0:
            FillWindowPixelBuffer(WIN_CARD_TEXT, PIXEL_FILL(0));
            FillBgTilemapBufferRect_Palette0(3, 0, 0, 0, 0x20, 0x20);
            break;
        case 1:
            if (sData->flipTo == FACE_STAMPS)
            {
                if (!OrchidCard_PrintStamps())
                    return FALSE;
            }
            else if (sData->flipTo == FACE_BACK)
            {
                if (!PrintAllOnCardBack())
                    return FALSE;
            }
            else
            {
                if (!PrintAllOnCardFront())
                    return FALSE;
            }
            break;
        case 2:
            // Orchid: the folded sliver keeps showing the old side; everything is committed
            // to VRAM together in Task_SetCardFlipped
            if (sData->orchid)
            {
                if (sData->flipTo == FACE_BACK)
                    FillCardTilemapBuffer(sData->backTilemap);
                else if (sData->flipTo == FACE_STAMPS)
                {
                    FillCardTilemapBuffer(sData->stampsTilemap);
                    OrchidCard_DrawStamps();
                }
            }
            else if (sData->flipTo != FACE_FRONT)
            {
                DrawCardFrontOrBack(sData->backTilemap);
            }
            else
            {
                DrawTrainerCardWindow(WIN_CARD_TEXT);
            }
            break;
        case 3:
            if (sData->flipTo != FACE_FRONT)
            {
                if (!sData->orchid)
                    DrawCardBackStats();
            }
            else
            {
                FillWindowPixelBuffer(WIN_TRAINER_PIC, PIXEL_FILL(0));
            }
            break;
        case 4:
            if (sData->flipTo == FACE_FRONT)
                CreateTrainerCardTrainerPic();
            break;
        default:
            task->tFlipState++;
            sData->allowDMACopy = TRUE;
            sData->flipDrawState = 0;
            return FALSE;
        }
        sData->flipDrawState++;
    } while (!gReceivedRemoteLinkPlayers);

    return FALSE;
}

static bool8 Task_SetCardFlipped(struct Task *task)
{
    sData->allowDMACopy = FALSE;

    // If on back of card, draw front of card because its being flipped
    if (sData->flipTo == FACE_FRONT)
    {
        DrawTrainerCardWindow(WIN_TRAINER_PIC);
        DrawCardScreenBackground(sData->bgTilemap);
        DrawCardFrontOrBack(sData->frontTilemap);
        DrawStarsAndBadgesOnCard();
    }
    else if (sData->orchid)
    {
        CopyBgTilemapBufferToVram(0);
        CopyBgTilemapBufferToVram(3);
    }
    DrawTrainerCardWindow(WIN_CARD_TEXT);
    sData->face = sData->flipTo;
    sData->onBack = (sData->face != FACE_FRONT);
    task->tFlipState++;
    sData->allowDMACopy = TRUE;
    PlaySE(SE_RG_CARD_FLIPPING);
    return FALSE;
}

static bool8 Task_AnimateCardFlipUp(struct Task *task)
{
    u32 cardHeight, r5, r10, cardTop, r6, var_24, cardBottom, var;
    s16 i;

    sData->allowDMACopy = FALSE;
    if (task->tCardTop <= 5)
        task->tCardTop = 0;
    else
        task->tCardTop -= 5;

    sData->cardTop = task->tCardTop;
    UpdateCardFlipRegs(task->tCardTop);

    cardTop = task->tCardTop;
    cardBottom = DISPLAY_HEIGHT - cardTop;
    cardHeight = cardBottom - cardTop;
    r6 = -cardTop << 16;
    r5 = (DISPLAY_HEIGHT << 16) / cardHeight;
    r5 -= 1 << 16;
    var_24 = r6;
    var_24 += r5 * cardHeight;
    r10 = r5 / cardHeight;
    r5 /= 2;

    for (i = 0; i < cardTop; i++)
        gScanlineEffectRegBuffers[0][i] = -i;
    for (; i < (s16)cardBottom; i++)
    {
        var = r6 >> 16;
        r6 += r5;
        r5 += r10;
        gScanlineEffectRegBuffers[0][i] = var;
    }
    var = var_24 >> 16;
    for (; i < DISPLAY_HEIGHT; i++)
        gScanlineEffectRegBuffers[0][i] = var;

    sData->allowDMACopy = TRUE;
    if (task->tCardTop <= 0)
        task->tFlipState++;

    return FALSE;
}

static bool8 Task_EndCardFlip(struct Task *task)
{
    ShowBg(1);
    ShowBg(3);
    SetHBlankCallback(NULL);
    DestroyTask(FindTaskIdByFunc(Task_DoCardFlipTask));
    return FALSE;
}

void ShowPlayerTrainerCard(void (*callback)(void))
{
    sData = AllocZeroed(sizeof(*sData));
    sData->callback2 = callback;
    if (callback == CB2_ReshowFrontierPass || callback == CB2_ReturnToPoketopiaPass)
        sData->blendColor = RGB_WHITE;
    else
        sData->blendColor = RGB_BLACK;

    if (InUnionRoom() == TRUE)
        sData->isLink = TRUE;
    else
        sData->isLink = FALSE;

    sData->language = GAME_LANGUAGE;
    sData->ownCard = TRUE;
    TrainerCard_GenerateCardForPlayer(&sData->trainerCard);
    SetMainCallback2(CB2_InitTrainerCard);
}

void ShowTrainerCardInLink(u8 cardId, void (*callback)(void))
{
    sData = AllocZeroed(sizeof(*sData));
    sData->callback2 = callback;
    sData->isLink = TRUE;
    sData->trainerCard = gTrainerCards[cardId];
    sData->language = gLinkPlayers[cardId].language;
    SetMainCallback2(CB2_InitTrainerCard);
}

static void InitTrainerCardData(void)
{
    u8 i;

    sData->mainState = 0;
    sData->timeColonBlinkTimer = gSaveBlock2Ptr->playTimeVBlanks;
    sData->timeColonInvisible = FALSE;
    sData->onBack = (sData->certify != 0);
    sData->face = sData->certify ? FACE_STAMPS : FACE_FRONT;
    sData->flipBlendY = 0;
    sData->cardType = GetSetCardType();
    // Orchid art for the player's card in either format and for Emerald / R/S link cards;
    // FRLG-format cards keep the vanilla Kanto card
    sData->orchid = (sData->cardType != CARD_TYPE_FRLG);
    for (i = 0; i < TRAINER_CARD_PROFILE_LENGTH; i++)
        CopyEasyChatWord(sData->easyChatProfile[i], sData->trainerCard.easyChatProfile[i]);
}

static u8 GetSetCardType(void)
{
    if (sData == NULL)
    {
        if (gGameVersion == VERSION_FIRE_RED || gGameVersion == VERSION_LEAF_GREEN)
            return CARD_TYPE_FRLG;
        else if (gGameVersion == VERSION_EMERALD)
            return CARD_TYPE_EMERALD;
        else
            return CARD_TYPE_RS;
    }
    else
    {
        if (sData->trainerCard.version == VERSION_FIRE_RED || sData->trainerCard.version == VERSION_LEAF_GREEN)
        {
            sData->isHoenn = FALSE;
            return CARD_TYPE_FRLG;
        }
        else if (sData->trainerCard.version == VERSION_EMERALD)
        {
            sData->isHoenn = TRUE;
            return CARD_TYPE_EMERALD;
        }
        else
        {
            sData->isHoenn = TRUE;
            return CARD_TYPE_RS;
        }
    }
}

static u8 VersionToCardType(enum GameVersion version)
{
    if (version == VERSION_FIRE_RED || version == VERSION_LEAF_GREEN)
        return CARD_TYPE_FRLG;
    else if (version == VERSION_EMERALD)
        return CARD_TYPE_EMERALD;
    else
        return CARD_TYPE_RS;
}

static void CreateTrainerCardTrainerPic(void)
{
    if (sData->orchid)
    {
        // standing on the dais (mock_card.py: feet 3px below the stage line)
        bool32 female = (sData->trainerCard.gender != MALE);
        CreateTrainerCardTrainerPicSprite(FacilityClassToPicIndex(sTrainerPicFacilityClass[sData->cardType][sData->trainerCard.gender]),
                    TRUE,
                    female ? OCARD_PIC_X_FEMALE : OCARD_PIC_X_MALE,
                    female ? OCARD_PIC_Y_FEMALE : OCARD_PIC_Y_MALE,
                    OCARD_PAL_PIC,
                    WIN_TRAINER_PIC);
        return;
    }
    if (InUnionRoom() == TRUE && gReceivedRemoteLinkPlayers)
    {
        CreateTrainerCardTrainerPicSprite(FacilityClassToPicIndex(sData->trainerCard.unionRoomClass),
                    TRUE,
                    sTrainerPicOffset[sData->isHoenn][sData->trainerCard.gender][0],
                    sTrainerPicOffset[sData->isHoenn][sData->trainerCard.gender][1],
                    8,
                    WIN_TRAINER_PIC);
    }
    else
    {
        CreateTrainerCardTrainerPicSprite(FacilityClassToPicIndex(sTrainerPicFacilityClass[sData->cardType][sData->trainerCard.gender]),
                    TRUE,
                    sTrainerPicOffset[sData->isHoenn][sData->trainerCard.gender][0],
                    sTrainerPicOffset[sData->isHoenn][sData->trainerCard.gender][1],
                    8,
                    WIN_TRAINER_PIC);
    }
}

// ---------------------------------------------------------------- Orchid card
// Back rows: only the non-zero stats are listed, top-down, in this order (as vanilla, but packed)
static void OrchidCard_InitRows(void)
{
    u32 i;
    bool8 show[OCARD_ROW_COUNT];

    show[OCARD_ROW_HOF] = sData->hasHofResult;
    show[OCARD_ROW_LINK] = sData->hasLinkResults;
    show[OCARD_ROW_TRADES] = sData->hasTrades;
    // Union Room / Berry Crush counts are not in the Hoenn link card data: own card only
    show[OCARD_ROW_UNION] = sData->ownCard && GetGameStat(GAME_STAT_NUM_UNION_ROOM_BATTLES) != 0;
    show[OCARD_ROW_BERRY_CRUSH] = sData->ownCard && GetGameStat(GAME_STAT_PLAYED_BERRY_CRUSH) != 0;
    show[OCARD_ROW_CONTESTS] = (sData->trainerCard.contestsWithFriends != 0);
    show[OCARD_ROW_POKEBLOCKS] = (sData->trainerCard.pokeblocksWithFriends != 0);
    show[OCARD_ROW_BATTLE_POINTS] = (sData->trainerCard.frontierBP != 0);

    sData->orchidNumRows = 0;
    for (i = 0; i < OCARD_ROW_COUNT && sData->orchidNumRows < OCARD_BACK_MAX_ROWS; i++)
    {
        if (show[i])
            sData->orchidRows[sData->orchidNumRows++] = i;
    }
}

static void OrchidCard_BufferBackRows(void)
{
    u32 k;

    for (k = 0; k < sData->orchidNumRows; k++)
    {
        u8 *dst = sData->orchidRowValue[k];
        switch (sData->orchidRows[k])
        {
        case OCARD_ROW_HOF:
            StringCopy(dst, sData->textHofTime);
            break;
        case OCARD_ROW_LINK:
            StringCopy(gStringVar1, sData->textLinkBattleWins);
            StringCopy(gStringVar2, sData->textLinkBattleLosses);
            StringExpandPlaceholders(dst, sText_OrchidWinsLosses);
            break;
        case OCARD_ROW_TRADES:
            StringCopy(dst, sData->textNumTrades);
            break;
        case OCARD_ROW_UNION:
            ConvertIntToDecimalStringN(dst, GetCappedGameStat(GAME_STAT_NUM_UNION_ROOM_BATTLES, 0xFFFF), STR_CONV_MODE_LEFT_ALIGN, 5);
            break;
        case OCARD_ROW_BERRY_CRUSH:
            ConvertIntToDecimalStringN(dst, GetCappedGameStat(GAME_STAT_PLAYED_BERRY_CRUSH, 0xFFFF), STR_CONV_MODE_LEFT_ALIGN, 5);
            break;
        case OCARD_ROW_CONTESTS:
            ConvertIntToDecimalStringN(dst, sData->trainerCard.contestsWithFriends, STR_CONV_MODE_LEFT_ALIGN, 3);
            break;
        case OCARD_ROW_POKEBLOCKS:
            ConvertIntToDecimalStringN(dst, sData->trainerCard.pokeblocksWithFriends, STR_CONV_MODE_LEFT_ALIGN, 5);
            break;
        case OCARD_ROW_BATTLE_POINTS:
            ConvertIntToDecimalStringN(gStringVar1, sData->trainerCard.frontierBP, STR_CONV_MODE_LEFT_ALIGN, 5);
            StringExpandPlaceholders(dst, sText_OrchidNumBP);
            break;
        }
    }
}

// BG0 maps: base front (player or link) / back (the ghost portrait follows the bearer's gender)
// + header stars and the earned badge spots. Every label and value is text.
static void OrchidCard_BuildTilemaps(void)
{
    u32 i, j;
    u32 tier = min(sData->trainerCard.stars, OCARD_NUM_TIERS - 1);
    u16 *front = sData->frontTilemap;
    u16 *back = sData->backTilemap;

    CpuCopy16(sData->isLink ? sOrchidCardLinkFront : sOrchidCardFront, front, sizeof(sOrchidCardFront));
    CpuCopy16(sData->trainerCard.gender != MALE ? sOrchidCardBackFemale : sOrchidCardBackMale, back, sizeof(sOrchidCardBackMale));
    CpuCopy16(sOrchidCardStampsFace, sData->stampsTilemap, sizeof(sOrchidCardStampsFace));

    for (j = 0; j < OCARD_PIP_H; j++)
    {
        for (i = 0; i < OCARD_PIP_W; i++)
        {
            front[(OCARD_PIP_Y + j) * 30 + OCARD_PIP_X + i] = sOrchidCardPips[tier][j][i];
            back[(OCARD_PIP_Y + j) * 30 + OCARD_PIP_X + i] = sOrchidCardPips[tier][j][i];
            sData->stampsTilemap[(OCARD_PIP_Y + j) * 30 + OCARD_PIP_X + i] = sOrchidCardPips[tier][j][i];
        }
    }

    if (!sData->isLink)
        OrchidCard_SetSockets(OrchidCard_EarnedBadges());
}

// The badges the player has in the row that's showing, as bits
static u32 OrchidCard_EarnedBadges(void)
{
    u32 k, earned = 0;

    if (sData->badgeRow == BADGE_ROW_SEVII)
        return sData->seviiBadges;
    for (k = 0; k < NUM_BADGES; k++)
    {
        if (sData->badgeCount[k])
            earned |= 1 << k;
    }
    return earned;
}

// An empty disc for each badge that isn't there yet
static void OrchidCard_SetSockets(u32 earned)
{
    u32 i, j, k;

    for (k = 0; k < NUM_BADGES; k++)
    {
        const struct OrchidCardPatch *p = &sOrchidCardSockets[k];
        for (j = 0; j < p->h; j++)
        {
            for (i = 0; i < p->w; i++)
            {
                u32 cell = (p->y + j) * 30 + p->x + i;
                sData->frontTilemap[cell] = (earned & (1 << k)) ? p->map[j][i] : sOrchidCardFront[cell];
            }
        }
    }
}

static void OrchidCard_PrintHeader(void)
{
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, OCARD_TITLE_X, OCARD_TITLE_Y, sOrchidCardTitleColors, TEXT_SKIP_DRAW, sText_OrchidTrainerCard);
}

// One front field: small label at the left of the field column, value right-aligned
static void OrchidCard_PrintField(u32 row, const u8 *label, const u8 *value, const u8 *colors)
{
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_SMALL, OCARD_LABEL_X, sOrchidCardRowY[row] + OCARD_LABEL_DY,
                                 sOrchidCardLabelColors, TEXT_SKIP_DRAW, label);
    if (value != NULL)
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, OCARD_VALUE_RIGHT - GetStringWidth(FONT_NORMAL, value, 0),
                                     sOrchidCardRowY[row], colors, TEXT_SKIP_DRAW, value);
}

// Rows: NAME, ID No., MONEY, [POKeDEX], TIME. No POKeDEX yet: the row is left out and TIME moves up (vanilla rule).
static u32 OrchidCard_TimeRow(void)
{
    return sData->hasPokedex ? 4 : 3;
}

static bool8 OrchidCard_PrintFront(void)
{
    u8 buffer[32];

    switch (sData->printState)
    {
    case 0:
        OrchidCard_PrintHeader();
        break;
    case 1:
        StringCopy(buffer, sData->trainerCard.playerName);
        ConvertInternationalString(buffer, sData->language);
        OrchidCard_PrintField(0, sText_OrchidLabelName, buffer, sOrchidCardNameColors);
        ConvertIntToDecimalStringN(buffer, sData->trainerCard.trainerId, STR_CONV_MODE_LEADING_ZEROS, 5);
        OrchidCard_PrintField(1, sText_OrchidLabelIdNo, buffer, sOrchidCardInkColors);
        break;
    case 2:
        ConvertIntToDecimalStringN(gStringVar1, sData->trainerCard.money, STR_CONV_MODE_LEFT_ALIGN, MAX_MONEY_DIGITS);
        StringExpandPlaceholders(gStringVar4, gText_PokedollarVar1);
        OrchidCard_PrintField(2, sText_OrchidLabelMoney, gStringVar4, sOrchidCardInkColors);
        break;
    case 3:
        if (sData->hasPokedex)
        {
            ConvertIntToDecimalStringN(gStringVar4, sData->trainerCard.caughtMonsCount, STR_CONV_MODE_LEFT_ALIGN, 4);
            OrchidCard_PrintField(3, sText_OrchidLabelPokedex, gStringVar4, sOrchidCardInkColors);
        }
        break;
    case 4:
        OrchidCard_PrintField(OrchidCard_TimeRow(), sText_OrchidLabelTime, NULL, NULL);
        OrchidCard_PrintTime();
        break;
    case 5:
        if (sData->isLink)
            OrchidCard_PrintLinkProfile();
        else if (sData->seviiBadges)
            OrchidCard_PrintCaption(FALSE);
        break;
    default:
        sData->printState = 0;
        return TRUE;
    }
    sData->printState++;
    return FALSE;
}

// Link front: the easy-chat profile phrase (2 words per line, as vanilla) and the badge count under a
// BADGES label, in place of the badge row (the individual badges are not part of the link card)
static void OrchidCard_PrintLinkProfile(void)
{
    u32 i;
    s32 x;
    u8 buffer[4];

    for (i = 0; i < 2; i++)
    {
        const u8 *first = sData->easyChatProfile[i * 2];
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, OCARD_PHRASE_X, sOrchidCardPhraseY[i],
                                     sOrchidCardInkColors, TEXT_SKIP_DRAW, first);
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, OCARD_PHRASE_X + GetStringWidth(FONT_NORMAL, first, 0) + OCARD_PHRASE_GAP,
                                     sOrchidCardPhraseY[i], sOrchidCardInkColors, TEXT_SKIP_DRAW, sData->easyChatProfile[i * 2 + 1]);
    }
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_SMALL, OCARD_LINK_LABEL_X, OCARD_LINK_LABEL_Y, sOrchidCardLabelColors,
                                 TEXT_SKIP_DRAW, sText_OrchidLabelBadges);
    ConvertIntToDecimalStringN(buffer, min(sData->trainerCard.badgeCount, NUM_BADGES), STR_CONV_MODE_LEFT_ALIGN, 2);
    x = OCARD_LINK_LABEL_X + (GetStringWidth(FONT_SMALL, sText_OrchidLabelBadges, 0) - GetStringWidth(FONT_NORMAL, buffer, 0)) / 2;
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, x, OCARD_LINK_COUNT_Y, sOrchidCardInkColors, TEXT_SKIP_DRAW, buffer);
}

// TIME: the colon blinks every 61 frames (BlinkTimeColon); the width stays fixed
static void OrchidCard_PrintTime(void)
{
    u8 hours[8], minutes[4];
    u32 h = sData->isLink ? sData->trainerCard.playTimeHours : gSaveBlock2Ptr->playTimeHours;
    u32 m = sData->isLink ? sData->trainerCard.playTimeMinutes : gSaveBlock2Ptr->playTimeMinutes;
    s32 x, wHours, wColon, wMinutes;
    u32 y = sOrchidCardRowY[OrchidCard_TimeRow()];

    if (h > 999)
        h = 999;
    if (m > 59)
        m = 59;
    ConvertIntToDecimalStringN(hours, h, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(minutes, m, STR_CONV_MODE_LEADING_ZEROS, 2);
    wHours = GetStringWidth(FONT_NORMAL, hours, 0);
    wColon = GetStringWidth(FONT_NORMAL, gText_Colon2, 0);
    wMinutes = GetStringWidth(FONT_NORMAL, minutes, 0);
    x = OCARD_VALUE_RIGHT - (wHours + wColon + wMinutes);

    FillWindowPixelRect(WIN_CARD_TEXT, PIXEL_FILL(0), OCARD_VALUE_RIGHT - 48, y, 48, 16);
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, x, y, sOrchidCardInkColors, TEXT_SKIP_DRAW, hours);
    if (!sData->timeColonInvisible)
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, x + wHours, y, sOrchidCardInkColors, TEXT_SKIP_DRAW, gText_Colon2);
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, x + wHours + wColon, y, sOrchidCardInkColors, TEXT_SKIP_DRAW, minutes);
}

static bool8 OrchidCard_PrintBack(void)
{
    u32 k, y;
    u8 buffer[32];

    switch (sData->printState)
    {
    case 0:
        OrchidCard_PrintHeader();
        break;
    case 1:
        for (k = 0; k < sData->orchidNumRows; k++)
        {
            const u8 *value = sData->orchidRowValue[k];
            y = OCARD_BACK_ROW_Y0 + k * OCARD_BACK_PITCH;
            AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, OCARD_BACK_LABEL_X, y, sOrchidCardInkColors, TEXT_SKIP_DRAW,
                                         sOrchidCardRowLabels[sData->orchidRows[k]]);
            AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, OCARD_BACK_VALUE_RIGHT - GetStringWidth(FONT_NORMAL, value, 0), y,
                                         sOrchidCardInkColors, TEXT_SKIP_DRAW, value);
        }
        break;
    case 2:
        // printed signature: the name in the gender colour on the line, caption under it
        StringCopy(buffer, sData->trainerCard.playerName);
        ConvertInternationalString(buffer, sData->language);
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_NORMAL, OCARD_SIG_NAME_X, OCARD_SIG_NAME_Y, sOrchidCardNameColors, TEXT_SKIP_DRAW, buffer);
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_SMALL, OCARD_SIG_CAPTION_X, OCARD_SIG_CAPTION_Y, sOrchidCardLabelColors,
                                     TEXT_SKIP_DRAW, sText_OrchidSignature);
        break;
    case 3:
        // permit serial, like the Pokétopia Pass's machine-readable line
        ConvertIntToDecimalStringN(StringCopy(buffer, sText_OrchidSerialPrefix), sData->trainerCard.trainerId, STR_CONV_MODE_LEADING_ZEROS, 5);
        AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_SMALL, OCARD_SERIAL_RIGHT - GetStringWidth(FONT_SMALL, buffer, 0), OCARD_SERIAL_Y,
                                     sOrchidCardSerialColors, TEXT_SKIP_DRAW, buffer);
        break;
    default:
        sData->printState = 0;
        return TRUE;
    }
    sData->printState++;
    return FALSE;
}

static void OrchidCard_DrawGrid(void)
{
    u32 x, y;

    for (y = 0; y < 32; y++)
    {
        for (x = 0; x < 32; x++)
            sData->bgTilemapBuffer[y * 32 + x] = (OCARD_GRID_TILE + (x & 1) + (y & 1) * 2) | (OCARD_PAL_GRID << 12);
    }
    CopyBgTilemapBufferToVram(2);
}

// Earned badges (BG3), each pre-shifted to its socket
static void OrchidCard_DrawBadges(void)
{
    u32 i, j, k, earned = sData->isLink ? 0 : OrchidCard_EarnedBadges();
    u32 pal = (sData->badgeRow == BADGE_ROW_SEVII) ? OCARD_PAL_SEVII : OCARD_PAL_BADGES;
    const struct OrchidCardPatch *badges = (sData->badgeRow == BADGE_ROW_SEVII) ? sOrchidCardSeviiBadges : sOrchidCardBadges;
    u16 *map = GetBgTilemapBuffer(3);

    for (k = 0; k < NUM_BADGES; k++)
    {
        const struct OrchidCardPatch *p = &badges[k];
        if (!(earned & (1 << k)))
            continue;
        for (j = 0; j < p->h; j++)
        {
            for (i = 0; i < p->w; i++)
            {
                if (p->map[j][i])
                    map[(p->y + j) * 32 + p->x + i] = p->map[j][i] | (pal << 12);
            }
        }
    }
    CopyBgTilemapBufferToVram(3);
}

// ---- The second row. The card folds when it turns over and sprites can't, so a row at rest is in the BGs like everything else, and it's
// made of sprites only while it slides.
static void OrchidCard_InitBadgeRows(void)
{
    static const struct SpriteSheet sheets[] =
    {
        { gTosaBadgeIcons_Gfx, NUM_BADGES * 4 * TILE_SIZE_4BPP, TAG_BADGES_TOSA },
        { gSeviiBadgeIcons_Gfx, NUM_SEVII_BADGES * 4 * TILE_SIZE_4BPP, TAG_BADGES_SEVII },
        { gOrchidCardSocket_Gfx, 4 * TILE_SIZE_4BPP, TAG_BADGE_SOCKET },
        {}
    };
    struct SpritePalette pals[] =
    {
        { gTosaBadgeIcons_Pal, TAG_BADGES_TOSA },
        { gSeviiBadgeIcons_Pal, TAG_BADGES_SEVII },
        { &gPlttBufferUnfaded[BG_PLTT_ID(OCARD_PAL_CARD)], TAG_BADGE_SOCKET }, // the disc is the card's colour, whatever its theme
        {}
    };
    u32 row, k;

    LoadSpriteSheets(sheets);
    LoadSpritePalettes(pals);
    for (row = 0; row < BADGE_ROW_COUNT; row++)
    {
        for (k = 0; k < NUM_BADGES; k++)
        {
            bool32 have = (row == BADGE_ROW_SEVII) ? (sData->seviiBadges >> k) & 1 : sData->badgeCount[k];
            u32 tag = !have ? TAG_BADGE_SOCKET : (row == BADGE_ROW_SEVII) ? TAG_BADGES_SEVII : TAG_BADGES_TOSA;
            u8 id = CreateSprite(&sSpriteTemplate_Badge, 0, OCARD_BADGE_Y + 8, 0);

            sData->slideIds[row][k] = id;
            if (id == MAX_SPRITES)
                continue;
            gSprites[id].oam.tileNum = GetSpriteTileStartByTag(tag) + (have ? k * 4 : 0);
            gSprites[id].oam.paletteNum = IndexOfSpritePaletteTag(tag);
            gSprites[id].invisible = TRUE;
        }
    }
}

static void OrchidCard_PrintArrow(s32 x, s32 y, bool32 right)
{
    u32 i;

    for (i = 0; i < 7; i++)
        FillWindowPixelRect(WIN_CARD_TEXT, PIXEL_FILL(7), x + (right ? 3 - abs(3 - (s32)i) : abs(3 - (s32)i)), y + i, 1, 1);
}

// TOSA or SEVII ISLANDS under the row, with an arrow on each side
static void OrchidCard_PrintCaption(bool32 clear)
{
    const u8 *caption = sOrchidCardCaptions[sData->badgeRow];
    s32 w = GetStringWidth(FONT_SMALL, caption, 0);
    s32 x = OCARD_CAPTION_X - w / 2;
    s32 bob = sData->captionTimer >= CAPTION_BOB;

    if (clear)
        FillWindowPixelRect(WIN_CARD_TEXT, PIXEL_FILL(0), OCARD_CAPTION_X - 64, OCARD_CAPTION_Y, 128, 15);
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_SMALL, x, OCARD_CAPTION_Y, sOrchidCardLabelColors, TEXT_SKIP_DRAW, caption);
    OrchidCard_PrintArrow(x - 14 - bob, OCARD_CAPTION_Y + 4, FALSE);
    OrchidCard_PrintArrow(x + w + 10 + bob, OCARD_CAPTION_Y + 4, TRUE);
}

// the arrows move in and out by a pixel
static void OrchidCard_UpdateCaption(void)
{
    if (!sData->seviiBadges)
        return;
    if (++sData->captionTimer >= CAPTION_BOB * 2)
        sData->captionTimer = 0;
    if (sData->captionTimer % CAPTION_BOB == 0)
    {
        OrchidCard_PrintCaption(TRUE);
        CopyWindowToVram(WIN_CARD_TEXT, COPYWIN_GFX);
    }
}

static void OrchidCard_PlaceSlidingRows(u32 frame)
{
    u32 row, k;
    s32 gone = frame * frame * (3 * SLIDE_FRAMES - 2 * frame) * SLIDE_STEP / (SLIDE_FRAMES * SLIDE_FRAMES * SLIDE_FRAMES); // eases in and out

    for (row = 0; row < BADGE_ROW_COUNT; row++)
    {
        // badgeRow is already the one that's coming in
        s32 shift = (row == sData->badgeRow) ? (SLIDE_STEP - gone) * sData->slideDir : -gone * sData->slideDir;
        for (k = 0; k < NUM_BADGES; k++)
        {
            s32 x = OCARD_BADGE_X + (s32)k * OCARD_BADGE_PITCH + shift;
            struct Sprite *sprite;

            if (sData->slideIds[row][k] == MAX_SPRITES)
                continue;
            sprite = &gSprites[sData->slideIds[row][k]];
            sprite->x = x + 8;
            sprite->invisible = (x <= SLIDE_CLIP_L - 16 || x >= SLIDE_CLIP_R);
        }
    }
}

static void OrchidCard_ClearBadgeCells(void)
{
    FillBgTilemapBufferRect_Palette0(3, 0, 0, sOrchidCardBadges[0].y, 32, 3);
    CopyBgTilemapBufferToVram(3);
}

static void OrchidCard_StartSlide(s32 dir)
{
    OrchidCard_ClearBadgeCells();
    OrchidCard_SetSockets(0xFF);
    DrawCardFrontOrBack(sData->frontTilemap);
    sData->badgeRow ^= 1;
    sData->slideDir = dir;
    sData->slideFrame = 0;
    sData->captionTimer = 0;
    OrchidCard_PlaceSlidingRows(0);
    // the sprites stay inside the card's edge
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG_ALL);
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(SLIDE_CLIP_L, SLIDE_CLIP_R));
}

// FALSE once the new row is in its place
static bool32 OrchidCard_StepSlide(void)
{
    u32 row, k;

    if (++sData->slideFrame <= SLIDE_FRAMES)
    {
        OrchidCard_PlaceSlidingRows(sData->slideFrame);
        if (sData->slideFrame == SLIDE_FRAMES / 2)
        {
            OrchidCard_PrintCaption(TRUE);
            CopyWindowToVram(WIN_CARD_TEXT, COPYWIN_GFX);
        }
        return TRUE;
    }
    OrchidCard_SetSockets(OrchidCard_EarnedBadges());
    DrawCardFrontOrBack(sData->frontTilemap);
    OrchidCard_DrawBadges();
    for (row = 0; row < BADGE_ROW_COUNT; row++)
    {
        for (k = 0; k < NUM_BADGES; k++)
        {
            if (sData->slideIds[row][k] != MAX_SPRITES)
                gSprites[sData->slideIds[row][k]].invisible = TRUE;
        }
    }
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG2 | WINOUT_WIN01_OBJ);
    SetGpuReg(REG_OFFSET_WIN0H, DISPLAY_WIDTH);
    return FALSE;
}

// ---------------------------------------------------------------- the stamp page (G2)
// A third face, after the back: a stamp for each field move a Gym Leader certifies you for, faint until they do.
// The stamps are BG3 patches over the plain face (BG0); the Leaders' names are text. When a Leader certifies you, their
// script calls ShowPermitCertification: the Permit opens on this page and a wooden stamper presses the stamp on.

#define TAG_STAMPER     0x7C03
#define TAG_STAMP_INK   0x7C04

// the frames of a certification, counted once the page has faded in
#define CERTIFY_IMPACT  16      // the stamper drops in from above the screen and lands here: thump, the stamp is on, wet
#define CERTIFY_LIFTED  28      // the stamper has lifted away; the Leader's name shows
#define CERTIFY_WET     24      // the ink stops spreading
#define CERTIFY_DRY     34      // and is dry
#define CERTIFY_END     54

static const u16 sStampBadgeFlags[OCARD_NUM_STAMPS] = {
    FLAG_BADGE01_GET,   // Cut: Hana
    FLAG_BADGE04_GET,   // Strength: Tork
    FLAG_BADGE05_GET,   // Surf: Mo
    FLAG_BADGE06_GET,   // Dive: Marina
    FLAG_BADGE07_GET,   // Waterfall: Larry
    FLAG_BADGE03_GET,   // Rock Smash: Maria (added after G2, so last; on the page it sits between Cut and Strength)
};
static const u8 *const sStampLeaders[OCARD_NUM_STAMPS] = {
    COMPOUND_STRING("HANA"),
    COMPOUND_STRING("TORK"),
    COMPOUND_STRING("MO"),
    COMPOUND_STRING("MARINA"),
    COMPOUND_STRING("LARRY"),
    COMPOUND_STRING("MARIA"),
};
static const u8 sText_StampUnknown[] = _("???");
static const u8 sOrchidCardStampNameColors[] = {TEXT_COLOR_TRANSPARENT, 7, TEXT_COLOR_TRANSPARENT};     // ACCENT_DARK
static const u8 sOrchidCardStampUnknownColors[] = {TEXT_COLOR_TRANSPARENT, 6, TEXT_COLOR_TRANSPARENT};  // PANEL_DARK
static const s8 sCertifyShake[] = {2, 2, 1, -1, 1, 0};   // the page from CERTIFY_IMPACT, px down

static const struct OamData sOam_Stamp64 = { .shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 0 };
static const struct SpriteTemplate sSpriteTemplate_Stamper =
{
    .tileTag = TAG_STAMPER,
    .paletteTag = TAG_STAMPER,
    .oam = &sOam_Stamp64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};
static const struct SpriteTemplate sSpriteTemplate_StampInk =
{
    .tileTag = TAG_STAMP_INK,
    .paletteTag = TAG_STAMP_INK,
    .oam = &sOam_Stamp64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

// Only the player's own Permit has the page
static bool32 OrchidCard_HasStamps(void)
{
    return sData->orchid && sData->ownCard && !sData->isLink && !gReceivedRemoteLinkPlayers;
}

static bool32 OrchidCard_StampEarned(u32 k)
{
    if (sData->certify == k + 1 && sData->certifyFrame < CERTIFY_IMPACT)
        return FALSE;
    return FlagGet(sStampBadgeFlags[k]);
}

static void OrchidCard_PrintStampName(u32 k, bool32 clear)
{
    bool32 have = OrchidCard_StampEarned(k);
    const u8 *str = have ? sStampLeaders[k] : sText_StampUnknown;
    u32 x = sOrchidCardStampNameX[k] - GetStringWidth(FONT_SMALL, str, 0) / 2;

    if (clear)
        FillWindowPixelRect(WIN_CARD_TEXT, PIXEL_FILL(0), sOrchidCardStampNameX[k] - 24, sOrchidCardStampNameY[k], 48, 12);
    AddTextPrinterParameterized3(WIN_CARD_TEXT, FONT_SMALL, x, sOrchidCardStampNameY[k],
                                 have ? sOrchidCardStampNameColors : sOrchidCardStampUnknownColors, TEXT_SKIP_DRAW, str);
}

static bool8 OrchidCard_PrintStamps(void)
{
    u32 k;

    OrchidCard_PrintHeader();
    for (k = 0; k < OCARD_NUM_STAMPS; k++)
        OrchidCard_PrintStampName(k, FALSE);
    return TRUE;
}

static void OrchidCard_DrawStamp(u32 k)
{
    const struct OrchidCardStamp *st = &sOrchidCardStamps[k];
    u32 i, j, have = OrchidCard_StampEarned(k);
    u16 *map = GetBgTilemapBuffer(3);

    for (j = 0; j < st->h; j++)
    {
        for (i = 0; i < st->w; i++)
            map[(st->y + j) * 32 + st->x + i] = st->map[have][j][i] ? (st->map[have][j][i] | (OCARD_PAL_CARD << 12)) : 0;
    }
}

// BG3 buffer only: the flip commits it with the rest
static void OrchidCard_DrawStamps(void)
{
    u32 k;

    FillBgTilemapBufferRect_Palette0(3, 0, 0, 0, 32, 32);
    for (k = 0; k < OCARD_NUM_STAMPS; k++)
        OrchidCard_DrawStamp(k);
}

static void OrchidCard_FlipTo(u32 face)
{
    sData->flipTo = face;
    FlipTrainerCard();
}

// A Leader certifies the player for a field move: VAR_0x8004 = the stamp (0 Cut, 1 Strength, 2 Surf, 3 Dive, 4 Waterfall,
// 5 Rock Smash).
// Set its Badge's flag first, fade to black, then `special ShowPermitCertification` (it waits by itself: waitstate=1).
void ShowPermitCertification(void)
{
    ShowPlayerTrainerCard(CB2_ReturnToFieldContinueScriptPlayMapMusic);
    sData->certify = min(gSpecialVar_0x8004, OCARD_NUM_STAMPS - 1) + 1;
}

static void OrchidCard_StartCertify(void)
{
    const struct OrchidCardStamp *st = &sOrchidCardStamps[sData->certify - 1];
    struct CompressedSpriteSheet sheets[] =
    {
        { gOrchidCardStamper_Gfx, 2 * 64 * TILE_SIZE_4BPP, TAG_STAMPER },
        { gOrchidCardStampInk_Gfx, 2 * OCARD_NUM_STAMPS * 64 * TILE_SIZE_4BPP, TAG_STAMP_INK },
    };
    struct SpritePalette pals[] =
    {
        { gOrchidCardStamper_Pal, TAG_STAMPER },
        { &gPlttBufferUnfaded[BG_PLTT_ID(OCARD_PAL_CARD)], TAG_STAMP_INK },   // the card's own ink, whatever its theme
        {}
    };

    LoadCompressedSpriteSheet(&sheets[0]);
    LoadCompressedSpriteSheet(&sheets[1]);
    LoadSpritePalettes(pals);
    // the stamper's foot sits on the stamp's bottom row; the ink's top left is a pixel up and left of the stamp's
    sData->stamperSpriteId = CreateSprite(&sSpriteTemplate_Stamper, st->px - 2 + 32, st->py + 38 - 32, 0);
    sData->inkSpriteId = CreateSprite(&sSpriteTemplate_StampInk, st->px - 1 + 32, st->py - 1 + 32, 1);   // under the stamper
    if (sData->inkSpriteId != MAX_SPRITES)
    {
        gSprites[sData->inkSpriteId].oam.tileNum += (sData->certify - 1) * 2 * 64;
        gSprites[sData->inkSpriteId].invisible = TRUE;
    }
    if (sData->stamperSpriteId != MAX_SPRITES)
        gSprites[sData->stamperSpriteId].invisible = TRUE;
}

static void OrchidCard_SetShake(s32 px)
{
    ChangeBgY(0, -px << 8, BG_COORD_SET);
    ChangeBgY(1, -px << 8, BG_COORD_SET);
    ChangeBgY(3, -px << 8, BG_COORD_SET);
}

// One frame of a certification. FALSE when it's over (or A or B skipped it); the page is then left as it ends.
static bool32 OrchidCard_StepCertify(void)
{
    u32 f = sData->certifyFrame, k = sData->certify - 1, inkTiles;
    s32 shake = 0;
    struct Sprite *stamper, *ink;

    if (f == 0)
        OrchidCard_StartCertify();
    stamper = (sData->stamperSpriteId != MAX_SPRITES) ? &gSprites[sData->stamperSpriteId] : NULL;
    ink = (sData->inkSpriteId != MAX_SPRITES) ? &gSprites[sData->inkSpriteId] : NULL;
    inkTiles = GetSpriteTileStartByTag(TAG_STAMP_INK) + k * 2 * 64;

    if (f > 0 && JOY_NEW(A_BUTTON | B_BUTTON))
        f = CERTIFY_END;

    if (f >= CERTIFY_END)
    {
        // the end, or skipped to it: the stamp and the name on the page, nothing moving
        sData->certifyFrame = CERTIFY_END;
        OrchidCard_DrawStamp(k);
        CopyBgTilemapBufferToVram(3);
        OrchidCard_PrintStampName(k, TRUE);
        CopyWindowToVram(WIN_CARD_TEXT, COPYWIN_GFX);
        OrchidCard_SetShake(0);
        if (stamper != NULL)
            stamper->invisible = TRUE;
        if (ink != NULL)
            ink->invisible = TRUE;
        return FALSE;
    }

    if (stamper != NULL)
    {
        if (f < CERTIFY_IMPACT)
        {
            // from just above the screen to the square, faster as it falls
            s32 drop = sOrchidCardStamps[k].py + 38 + 1, t = f + 1;
            stamper->invisible = FALSE;
            stamper->y2 = -(drop * (CERTIFY_IMPACT * CERTIFY_IMPACT - t * t)) / (CERTIFY_IMPACT * CERTIFY_IMPACT);
        }
        else if (f < CERTIFY_LIFTED)
        {
            u32 lift = (f >= CERTIFY_IMPACT + 2) ? f - (CERTIFY_IMPACT + 2) : 0;
            stamper->x2 = lift * lift;
            stamper->y2 = -(s32)(2 * lift * lift);
            stamper->oam.tileNum = GetSpriteTileStartByTag(TAG_STAMPER) + (f < CERTIFY_IMPACT + 2 ? 64 : 0);   // pressed
            if (stamper->y + stamper->y2 < -32)
                stamper->invisible = TRUE;   // off the top: a sprite's y wraps round to the bottom
        }
        else
            stamper->invisible = TRUE;
    }

    if (f == CERTIFY_IMPACT)
    {
        PlaySE(SE_BANG);
        sData->certifyFrame = f;   // the stamp counts as on the page from here
        OrchidCard_DrawStamp(k);
        CopyBgTilemapBufferToVram(3);
    }
    if (ink != NULL && f >= CERTIFY_IMPACT)
    {
        ink->invisible = (f >= CERTIFY_DRY);
        ink->oam.tileNum = inkTiles + (f < CERTIFY_WET ? 0 : 64);
    }
    if (f == CERTIFY_LIFTED)
    {
        OrchidCard_PrintStampName(k, TRUE);
        CopyWindowToVram(WIN_CARD_TEXT, COPYWIN_GFX);
    }

    if (f >= CERTIFY_IMPACT && f - CERTIFY_IMPACT < ARRAY_COUNT(sCertifyShake))
        shake = sCertifyShake[f - CERTIFY_IMPACT];
    OrchidCard_SetShake(shake);
    if (stamper != NULL)
        stamper->y2 += shake;
    if (ink != NULL)
        ink->y2 = shake;

    sData->certifyFrame = f + 1;
    return TRUE;
}

