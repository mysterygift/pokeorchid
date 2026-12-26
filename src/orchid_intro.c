// The new-game intro (direction B, "The call": dev_scripts/new_intro/mock.py, bow.py, arrive.py, approved 2026-12-26).
// Replaces the Birch speech.
//
//  1. Black screen, the phone rings, white text types out: "That's my phone, I best pick it up."
//  2. Prof. Palm calling, in the Rotom Phone CALL app's own look. Answer only.
//  3. The call: Palm, then your Rotom pops out, then the Seagallop boarding pass prints onto the phone.
//  4. Two ID photos for your Tosa Pass: which one's you (sets the player's gender), then the naming screen.
//  5. The pass filled in with your photo and name. Palm hangs up.
//  6. "Three days later..." on black.
//  7. Out over the Seagallop-20's bow: the sea is an affine (mode 7) BG2 plane redrawn every scanline by HBlank DMA,
//     the ferry bobs, whitewater peels out under the bow, the title screen's island grows on the horizon.
//  8. Fade to black, then Tosa Port: you hop out of the ship onto the dock (data/maps/TosaPort/scripts.pory).
#include "global.h"
#include "bg.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_effect_helpers.h"
#include "script.h"
#include "constants/field_effects.h"
#include "field_player_avatar.h"
#include "gpu_regs.h"
#include "main.h"
#include "main_menu.h"
#include "malloc.h"
#include "menu.h"
#include "naming_screen.h"
#include "orchid_intro.h"
#include "overworld.h"
#include "palette.h"
#include "phone_ui.h"
#include "random.h"
#include "rotom_phone.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "trainer_pokemon_sprites.h"
#include "trig.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "data/rotom_phone_call_layout.h"
#include "data/orchid_intro_layout.h"

EWRAM_DATA bool8 gOrchidIntroArrival = FALSE;

// ---------------------------------------------------------------- art
static const u32 sPalm_Gfx[] = INCGFX_U32("graphics/orchid_intro/palm.png", ".4bpp");
static const u16 sPalm_Pal[] = INCGFX_U16("graphics/orchid_intro/palm.png", ".gbapal");
static const u32 sTicket_Gfx[] = INCGFX_U32("graphics/orchid_intro/ticket.png", ".4bpp.smol");
static const u32 sTicket_Map[] = INCGFX_U32("graphics/orchid_intro/ticket.bin", ".smolTM");
static const u16 sTicket_Pal[] = INCGFX_U16("graphics/orchid_intro/ticket.pal", ".gbapal");
static const u8 sPhotoM_Gfx[] = INCGFX_U8("graphics/orchid_intro/photo_m.png", ".4bpp");
static const u16 sPhotoM_Pal[] = INCGFX_U16("graphics/orchid_intro/photo_m.pal", ".gbapal");
static const u8 sPhotoF_Gfx[] = INCGFX_U8("graphics/orchid_intro/photo_f.png", ".4bpp");
static const u16 sPhotoF_Pal[] = INCGFX_U16("graphics/orchid_intro/photo_f.pal", ".gbapal");
static const u32 sGoldFrame_Gfx[] = INCGFX_U32("graphics/orchid_intro/gold_frame.png", ".4bpp");
static const u16 sGoldFrame_Pal[] = INCGFX_U16("graphics/orchid_intro/gold_frame.pal", ".gbapal");

static const u32 sSky_Gfx[] = INCGFX_U32("graphics/orchid_intro/sky.png", ".4bpp.smol");
static const u32 sSky_Map[] = INCGFX_U32("graphics/orchid_intro/sky.bin", ".smolTM");
static const u16 sSky_Pal[] = INCGFX_U16("graphics/orchid_intro/sky.pal", ".gbapal");
static const u32 sBow_Gfx[] = INCGFX_U32("graphics/orchid_intro/bow.png", ".4bpp.smol");
static const u32 sBow_Map[] = INCGFX_U32("graphics/orchid_intro/bow.bin", ".smolTM");
static const u16 sBow_Pal[] = INCGFX_U16("graphics/orchid_intro/bow.pal", ".gbapal");
static const u32 sSea_Gfx[] = INCGFX_U32("graphics/orchid_intro/sea.png", ".8bpp.smol");
static const u8 ALIGNED(4) sSea_Map[] = INCBIN_U8("graphics/orchid_intro/sea_map.bin");
static const u16 sSea_Pal[] = INCGFX_U16("graphics/orchid_intro/sea.pal", ".gbapal");
static const u32 sIsle_Gfx[] = INCGFX_U32("graphics/orchid_intro/island.png", ".4bpp", "-mwidth 8 -mheight 8");
static const u16 sIsle_Pal[] = INCGFX_U16("graphics/orchid_intro/island.pal", ".gbapal");
static const u32 sFoam0_Gfx[] = INCGFX_U32("graphics/orchid_intro/foam_0.png", ".4bpp");
static const u32 sFoam1_Gfx[] = INCGFX_U32("graphics/orchid_intro/foam_1.png", ".4bpp");
static const u16 sFoam_Pal[] = INCGFX_U16("graphics/orchid_intro/foam.pal", ".gbapal");

static const u8 sIsleHorizonRows[ISLE_FRAMES] = ISLE_HORIZON_ROWS;

#define TAG_PORTRAIT    0x7C00
#define TAG_GOLD        0x7C01
#define TAG_ISLE        0x7C02
#define TAG_FOAM0       0x7C03
#define TAG_FOAM1       0x7C04
#define TAG_FOAM_PAL    0x7C05
#define ROTOM_PAL_SLOT  14

#define TILES_64x64     64
#define RING_CX         120
#define RING_CY         58
#define RING_SE_FRAMES  90      // the ringtone again every 1.5 s until you answer
#define TICKET_TILE     (512 + 16)  // BG2 tiles from char block 3 + 16 (past the ring window's spill)
#define TICKET_TOP      2           // ticket rows start under the header
#define TICKET_ROWS     12          // rows 2-13 (y 16-111)

#define BOB_PERIOD      96          // frames a bob (mock: 1.6 s)
#define BOW_FRAMES      480         // 8 s out at sea
#define BOW_FADE_AT     (BOW_FRAMES - 40)

// ---------------------------------------------------------------- text
static const u8 sText_PhoneRings[] = _("That's my phone, I best pick it up.");
static const u8 sText_ThreeDaysLater[] = _("Three days later...");
static const u8 sText_Hello[] = _("PALM: Hello? Ah, there you are!\nSorry, it's late in Galar, isn't it?");
static const u8 sText_Rotom[] = _("ROTOM: Bzzt! Zzt-zzt!\nPALM: Ha! Lively as ever, I see.");
static const u8 sText_Ferry[] = _("PALM: I've booked your ferry. I'll\nsend the ticket to your phone now.");
static const u8 sText_Photos[] = _("PALM: The office sent two photos for\nyour Tosa Pass. Which one's you?");
static const u8 sText_AllDone[] = _("PALM: {PLAYER}... there, all done!\nIt sails at dawn. See you in Tosa!");

static const u8 sColors_Title[] = {0, KIT_WHITE, KIT_ACCENT_DARK};
static const u8 sColors_Ink[] = {0, KIT_INK, KIT_PANEL_SHADE};
static const u8 sColors_Soft[] = {0, KIT_INK_SOFT, KIT_PANEL_SHADE};
static const u8 sColors_Calling[] = {0, KIT_WHITE, KIT_INK_SOFT};
static const u8 sColors_Line[] = {0, 1, 2};
static const u8 sColors_Name[] = {TICKET_IDX_PAPER, TICKET_IDX_VALUE, TICKET_IDX_VALUE_SH};
static const u16 sLine_Pal[] = {RGB(0, 0, 0), RGB(31, 31, 31), RGB(11, 11, 13)};

// ---------------------------------------------------------------- state
enum
{
    SCENE_RINGS_LINE,   // black, ringing, the opening line
    SCENE_INCOMING,     // Palm calling: Answer
    SCENE_TALK,         // the call, through the photo pick
    SCENE_PASS_DONE,    // back from naming: the filled pass, goodbye
    SCENE_LATER_LINE,   // "Three days later..."
    SCENE_BOW,          // out at sea
};

enum
{
    STEP_HELLO,
    STEP_ROTOM,
    STEP_FERRY,
    STEP_PRINT_PASS,
    STEP_PHOTOS,
    STEP_CHOOSE,
    STEP_TO_NAMING,
};

enum
{
    WIN_TITLE,
    WIN_RINGTEXT,
    WIN_HINT,
    WIN_DLG,
    WIN_RINGS,
    WIN_NAME,
    WIN_SLOT,
    WIN_PRINT0,
    WIN_PRINT1,
    WIN_COUNT
};

static const struct WindowTemplate sCallWindows[] =
{
    [WIN_TITLE]    = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 0,  .width = 30, .height = 2,  .paletteNum = 0, .baseBlock = 1 },
    [WIN_RINGTEXT] = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 11, .width = 30, .height = 4,  .paletteNum = 0, .baseBlock = 61 },
    [WIN_HINT]     = { .bg = 0, .tilemapLeft = 0,  .tilemapTop = 17, .width = 30, .height = 3,  .paletteNum = 0, .baseBlock = 0x2B0 },
    [WIN_DLG]      = { .bg = 0, .tilemapLeft = 2,  .tilemapTop = 15, .width = 27, .height = 4,  .paletteNum = DLG_WINDOW_PALETTE_NUM, .baseBlock = 0x240 },
    [WIN_RINGS]    = { .bg = 1, .tilemapLeft = 9,  .tilemapTop = 2,  .width = 12, .height = 11, .paletteNum = 0, .baseBlock = 0x180 },
    [WIN_NAME]     = { .bg = 0, .tilemapLeft = 7,  .tilemapTop = 9,  .width = 6,  .height = 2,  .paletteNum = TICKET_PAL_ROW, .baseBlock = 181 },
    [WIN_SLOT]     = { .bg = 0, .tilemapLeft = 1,  .tilemapTop = 5,  .width = 6,  .height = 6,  .paletteNum = 4, .baseBlock = 193 },
    [WIN_PRINT0]   = { .bg = 0, .tilemapLeft = 8,  .tilemapTop = 4,  .width = 6,  .height = 7,  .paletteNum = 4, .baseBlock = 229 },
    [WIN_PRINT1]   = { .bg = 0, .tilemapLeft = 16, .tilemapTop = 4,  .width = 7,  .height = 7,  .paletteNum = 5, .baseBlock = 271 },
    DUMMY_WIN_TEMPLATE
};

static const struct WindowTemplate sLineWindows[] =
{
    { .bg = 0, .tilemapLeft = 0, .tilemapTop = 8, .width = 30, .height = 2, .paletteNum = 0, .baseBlock = 1 },
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sCallBgTemplates[] =
{
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 28, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0 },
    { .bg = 1, .charBaseIndex = 2, .mapBaseIndex = 29, .screenSize = 0, .paletteMode = 0, .priority = 1, .baseTile = 0 },
    { .bg = 2, .charBaseIndex = 2, .mapBaseIndex = 30, .screenSize = 0, .paletteMode = 0, .priority = 2, .baseTile = 0 },
    { .bg = 3, .charBaseIndex = 2, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 3, .baseTile = 0 },
};

struct AffineLine
{
    s16 pa, pb, pc, pd;
    s32 x, y;
};

struct OrchidIntro
{
    u16 bg1Tilemap[32 * 32];
    u16 bg2Tilemap[32 * 32];
    u16 bg3Tilemap[32 * 32];
    u16 ticketMap[32 * 32];
    u8 ALIGNED(4) portraitTiles[64 * 64 / 2];
    struct AffineLine lines[2][DISPLAY_HEIGHT + 1];
    u8 scene;
    u8 next;
    u8 step;
    u8 state;
    u8 choice;
    u8 shownRows;
    u8 portraitId;
    u8 rotomId;
    u8 goldId;
    u8 isleIds[2];
    u8 foamIds[4];
    u8 isleFrame;
    u8 foamFrame;
    bool8 isleDirty;
    bool8 foamDirty;
    u8 front;           // the affine table the DMA reads this frame
    bool8 backReady;
    s8 bob;
    u16 timer;
    u16 ringTimer;
    u16 talkFrames;
    u16 gridTimer;
    u32 travel;         // texels travelled, 24.8
    s32 hz256;
};

static EWRAM_DATA struct OrchidIntro *sIntro = NULL;

static void CB2_Intro(void);
static void VBlankCB_Call(void);
static void VBlankCB_Bow(void);
static void UpdateIntro(void);
static void LoadScene(u32 scene);
static void CB2_ReturnFromNaming(void);

// ---------------------------------------------------------------- entry
void CB2_StartOrchidIntro(void)
{
    if (sIntro == NULL)
        sIntro = AllocZeroed(sizeof(*sIntro));
    FadeOutBGM(4);
    LoadScene(SCENE_RINGS_LINE);
}

static void CB2_Intro(void)
{
    if (sIntro->scene <= SCENE_PASS_DONE && (++sIntro->gridTimer & 3) == 0)
    {
        ChangeBgX(3, 1 << 8, BG_COORD_SUB);
        ChangeBgY(3, 1 << 8, BG_COORD_SUB);
    }
    RunTasks();
    UpdateIntro();
    if (gMain.callback2 != CB2_Intro)
        return;
    RunTextPrinters();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_Call(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

// ---------------------------------------------------------------- resetting between scenes
static void DestroySpriteIfAny(u8 *id)
{
    if (*id != MAX_SPRITES)
    {
        DestroySprite(&gSprites[*id]);
        *id = MAX_SPRITES;
    }
}

static void ResetForScene(void)
{
    u32 i;

    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    DmaStop(0);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
    DmaClear32(3, OAM, OAM_SIZE);
    ResetBgsAndClearDma3BusyFlags(0);
    FreeAllWindowBuffers();
    DeactivateAllTextPrinters();
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetAllPicSprites();
    ResetPaletteFade();
    CpuFill16(RGB_BLACK, gPlttBufferUnfaded, PLTT_SIZE);
    CpuFill16(RGB_BLACK, gPlttBufferFaded, PLTT_SIZE);
    for (i = 0; i < 4; i++)
    {
        SetGpuReg(REG_OFFSET_BG0HOFS + i * 4, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS + i * 4, 0);
    }
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    sIntro->portraitId = sIntro->rotomId = sIntro->goldId = MAX_SPRITES;
    for (i = 0; i < 2; i++)
        sIntro->isleIds[i] = MAX_SPRITES;
    for (i = 0; i < 4; i++)
        sIntro->foamIds[i] = MAX_SPRITES;
    sIntro->timer = 0;
    sIntro->state = 0;
}

static void FadeIn(void)
{
    BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
}

// ---------------------------------------------------------------- the black-screen lines
static void LoadLineScene(const u8 *text)
{
    InitBgsFromTemplates(0, sCallBgTemplates, 1);
    InitWindows(sLineWindows);
    LoadPalette(sLine_Pal, BG_PLTT_ID(0), sizeof(sLine_Pal));
    FillWindowPixelBuffer(0, PIXEL_FILL(0));
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_FULL);
    ScheduleBgCopyTilemapToVram(0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    SetVBlankCallback(VBlankCB_Call);
}

static void PrintLine(const u8 *text)
{
    s32 w = GetStringWidth(FONT_NORMAL, text, 0);
    AddTextPrinterParameterized4(0, FONT_NORMAL, (DISPLAY_WIDTH - w) / 2, 0, 0, 0, sColors_Line, 3, text);
}

// ---------------------------------------------------------------- the call
static void PrintTitle(const u8 *right)
{
    union TextColor saved = SaveTextColors();
    FillWindowPixelBuffer(WIN_TITLE, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_TITLE, FONT_NORMAL, 23, 0, 0, 0, sColors_Title, TEXT_SKIP_DRAW, COMPOUND_STRING("CALL"));
    if (right != NULL)
        AddTextPrinterParameterized4(WIN_TITLE, FONT_NARROW, 236 - GetStringWidth(FONT_NARROW, right, 0), 0, 0, 0,
                                     sColors_Title, TEXT_SKIP_DRAW, right);
    CopyWindowToVram(WIN_TITLE, COPYWIN_GFX);
    RestoreTextColors(saved);
}

static void PrintTalkTimer(void)
{
    u32 secs = sIntro->talkFrames / 60;
    u8 *p = ConvertIntToDecimalStringN(gStringVar3, secs / 60, STR_CONV_MODE_LEFT_ALIGN, 2);
    *p++ = CHAR_COLON;
    ConvertIntToDecimalStringN(p, secs % 60, STR_CONV_MODE_LEADING_ZEROS, 2);
    PrintTitle(gStringVar3);
}

static void DrawNamePill(bool32 incoming)
{
    static const u8 sName[] = _("PROF. PALM");
    s32 nw = GetStringWidth(FONT_NORMAL, sName, 0);

    FillWindowPixelBuffer(WIN_RINGTEXT, PIXEL_FILL(0));
    PhoneUI_RoundBox(WIN_RINGTEXT, RING_CX - nw / 2 - 8, 92 - 88, nw + 16, 14, 4, KIT_PANEL, KIT_INK, KIT_WHITE, KIT_PANEL_SHADE, TRUE);
    AddTextPrinterParameterized4(WIN_RINGTEXT, FONT_NORMAL, RING_CX - nw / 2, 91 - 88, 0, 0, sColors_Ink, TEXT_SKIP_DRAW, sName);
    if (incoming)
    {
        static const u8 sIncoming[] = _("Incoming call");
        AddTextPrinterParameterized4(WIN_RINGTEXT, FONT_NARROW, RING_CX - GetStringWidth(FONT_NARROW, sIncoming, 0) / 2, 108 - 88,
                                     0, 0, sColors_Calling, TEXT_SKIP_DRAW, sIncoming);
    }
    CopyWindowToVram(WIN_RINGTEXT, COPYWIN_GFX);
}

static void DrawRings(void)
{
    u32 k;
    FillWindowPixelBuffer(WIN_RINGS, PIXEL_FILL(0));
    for (k = 0; k < 3; k++)
    {
        s32 r = 30 + (((sIntro->timer / 4) * 2 + k * 8) % 24);
        if (RING_CY - r > 17)
            PhoneUI_Ring(WIN_RINGS, RING_CX - 72, RING_CY - 16, r, r < 40 ? KIT_ACCENT_LIGHT : KIT_ACCENT);
    }
    CopyWindowToVram(WIN_RINGS, COPYWIN_GFX);
}

static void DrawAnswerHint(void)
{
    static const u8 sAnswer[] = _("Answer");
    s32 w = 11 + GetStringWidth(FONT_NARROW, sAnswer, 0);
    s32 x = (DISPLAY_WIDTH - w) / 2;
    FillWindowPixelBuffer(WIN_HINT, PIXEL_FILL(0));
    BlitBitmapRectToWindow(WIN_HINT, gCallGlyphs_Gfx, 24, 0, 40, 16, x, 4 + 4, 8, 8);
    AddTextPrinterParameterized4(WIN_HINT, FONT_NARROW, x + 11, 4, 0, 0, sColors_Soft, TEXT_SKIP_DRAW, sAnswer);
    CopyWindowToVram(WIN_HINT, COPYWIN_GFX);
}

// Palm's picture cut to a circle for the portrait disc (as the CALL app cuts a contact's trainer pic)
static void CreatePortrait(void)
{
    static const struct OamData sOam = { .shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 1 };
    static const struct SpriteTemplate sTemplate =
    {
        .tileTag = TAG_PORTRAIT, .paletteTag = TAG_PORTRAIT, .oam = &sOam, .anims = gDummySpriteAnimTable,
        .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy,
    };
    struct SpriteSheet sheet = { sIntro->portraitTiles, sizeof(sIntro->portraitTiles), TAG_PORTRAIT };
    struct SpritePalette pal = { sPalm_Pal, TAG_PORTRAIT };
    u32 x, y;

    CpuCopy32(sPalm_Gfx, sIntro->portraitTiles, sizeof(sIntro->portraitTiles));
    for (y = 0; y < 64; y++)
    {
        for (x = 0; x < 64; x++)
        {
            s32 dx = 2 * (s32)x - 2 * 8 - 47, dy = 2 * (s32)y - 47;
            if (dx * dx + dy * dy > 49 * 49)
            {
                u8 *b = &sIntro->portraitTiles[((y / 8) * 8 + x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2];
                *b &= (x & 1) ? 0x0F : 0xF0;
            }
        }
    }
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&pal);
    sIntro->portraitId = CreateSprite(&sTemplate, 88 + 32, 34 + 32, 1);
}

static void SpriteCB_RotomPop(struct Sprite *sprite)
{
    // up out of the phone with a little overshoot
    static const s8 sRise[] = {14, 10, 6, 3, 0, -3, -4, -3, -1, 0};
    if (sprite->data[0] < ARRAY_COUNT(sRise))
        sprite->y2 = sRise[sprite->data[0]++];
    else
        sprite->y2 = (gSineTable[(sprite->data[0]++ * 4) & 0xFF] * 2) >> 8;    // hovers
}

static void PopRotom(void)
{
    u16 id = CreateMonPicSprite(SPECIES_ROTOM, FALSE, 0, TRUE, 168 + 32, 44 + 32, ROTOM_PAL_SLOT, TAG_NONE);
    if (id == 0xFFFF)
        return;
    sIntro->rotomId = id;
    gSprites[id].oam.priority = 1;
    gSprites[id].callback = SpriteCB_RotomPop;
    gSprites[id].data[0] = 0;
    PlayCry_Normal(SPECIES_ROTOM, 0);
}

static void RemoveRotom(void)
{
    if (sIntro->rotomId != MAX_SPRITES)
    {
        FreeAndDestroyMonPicSprite(sIntro->rotomId);
        sIntro->rotomId = MAX_SPRITES;
    }
}

static void Say(const u8 *text)
{
    StringExpandPlaceholders(gStringVar4, text);
    FillWindowPixelBuffer(WIN_DLG, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_DLG, FONT_NORMAL, gStringVar4, 0, 1, GetPlayerTextSpeedDelay(), NULL);
}

// the CALL app's ring/talk art (BG2) with everything under the header cleared, then the pass's rows on top
static void ShowHeaderOnly(void)
{
    DecompressDataWithHeaderWram(gCallRing_Tilemap, sIntro->bg2Tilemap);
    FillBgTilemapBufferRect_Palette0(2, 0, 0, 2, 32, 30);
    ScheduleBgCopyTilemapToVram(2);
}

static void ShowTicketRows(u32 rows)
{
    u32 r, x;
    for (r = 0; r < rows && r < TICKET_ROWS; r++)
    {
        u32 row = TICKET_TOP + r;
        for (x = 0; x < 32; x++)
        {
            u16 cell = sIntro->ticketMap[row * 32 + x];
            if (cell & 0x3FF)
                sIntro->bg2Tilemap[row * 32 + x] = cell + TICKET_TILE;
        }
    }
    ScheduleBgCopyTilemapToVram(2);
}

static void ClearPortraitArea(void)
{
    DestroySpriteIfAny(&sIntro->portraitId);
    FreeSpriteTilesByTag(TAG_PORTRAIT);
    FreeSpritePaletteByTag(TAG_PORTRAIT);
    RemoveRotom();
    FillWindowPixelBuffer(WIN_RINGTEXT, PIXEL_FILL(0));
    CopyWindowToVram(WIN_RINGTEXT, COPYWIN_GFX);
}

static void ShowPrints(void)
{
    static const u8 sPrintX[2] = {0, 4};
    const u8 *gfx[2] = {sPhotoM_Gfx, sPhotoF_Gfx};
    u32 i;
    for (i = 0; i < 2; i++)
    {
        u32 win = WIN_PRINT0 + i;
        FillWindowPixelBuffer(win, PIXEL_FILL(0));
        BlitBitmapRectToWindow(win, gfx[i], 0, 0, PHOTO_SHEET_W, 56, sPrintX[i], 2, PHOTO_PRINT_W, PHOTO_PRINT_H);
        PutWindowTilemap(win);
        CopyWindowToVram(win, COPYWIN_FULL);
    }
    ScheduleBgCopyTilemapToVram(0);
}

static void MoveGoldFrame(void)
{
    static const u8 sX[2] = {PHOTO_PRINT_X0, PHOTO_PRINT_X1};
    if (sIntro->goldId == MAX_SPRITES)
    {
        static const struct OamData sOam = { .shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 0 };
        static const struct SpriteTemplate sTemplate =
        {
            .tileTag = TAG_GOLD, .paletteTag = TAG_GOLD, .oam = &sOam, .anims = gDummySpriteAnimTable,
            .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy,
        };
        struct SpriteSheet sheet = { sGoldFrame_Gfx, TILES_64x64 * TILE_SIZE_4BPP, TAG_GOLD };
        struct SpritePalette pal = { sGoldFrame_Pal, TAG_GOLD };
        LoadSpriteSheet(&sheet);
        LoadSpritePalette(&pal);
        sIntro->goldId = CreateSprite(&sTemplate, 0, 0, 0);
    }
    gSprites[sIntro->goldId].x = sX[sIntro->choice] - 4 + 32;
    gSprites[sIntro->goldId].y = PHOTO_PRINT_Y - 4 + 32;
}

static void DimTicket(bool32 dim)
{
    if (dim)
    {
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3 | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_BLDY, 7);
    }
    else
    {
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDY, 0);
    }
}

// the pass, filled in: the chosen slot photo and the name over the blank line
static void FillPass(void)
{
    const u8 *gfx = sIntro->choice == 0 ? sPhotoM_Gfx : sPhotoF_Gfx;
    u32 font = FONT_NORMAL;

    SetWindowAttribute(WIN_SLOT, WINDOW_PALETTE_NUM, 4 + sIntro->choice);
    FillWindowPixelBuffer(WIN_SLOT, PIXEL_FILL(0));
    BlitBitmapRectToWindow(WIN_SLOT, gfx, PHOTO_SLOT_SRC_X, 0, PHOTO_SHEET_W, 56,
                           TICKET_SLOT_X - 8, TICKET_SLOT_Y - 40, PHOTO_SLOT_W, PHOTO_SLOT_H);
    PutWindowTilemap(WIN_SLOT);
    CopyWindowToVram(WIN_SLOT, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_NAME, PIXEL_FILL(TICKET_IDX_PAPER));
    if (GetStringWidth(FONT_NORMAL, gSaveBlock2Ptr->playerName, 0) > TICKET_NAME_W - 4)
        font = FONT_NARROW;
    AddTextPrinterParameterized4(WIN_NAME, font, TICKET_NAME_X - 56, TICKET_NAME_Y - 72, 0, 0, sColors_Name, TEXT_SKIP_DRAW,
                                 gSaveBlock2Ptr->playerName);
    PutWindowTilemap(WIN_NAME);
    CopyWindowToVram(WIN_NAME, COPYWIN_FULL);
    ScheduleBgCopyTilemapToVram(0);
}

static void LoadCallScene(u32 scene)
{
    u32 x, y, i;

    InitBgsFromTemplates(0, sCallBgTemplates, ARRAY_COUNT(sCallBgTemplates));
    SetBgTilemapBuffer(1, sIntro->bg1Tilemap);
    SetBgTilemapBuffer(2, sIntro->bg2Tilemap);
    SetBgTilemapBuffer(3, sIntro->bg3Tilemap);
    InitWindows(sCallWindows);
    DecompressDataWithHeaderVram(gCallBg_Gfx, (void *)BG_CHAR_ADDR(2));
    DecompressDataWithHeaderVram(sTicket_Gfx, (void *)(BG_CHAR_ADDR(2) + TICKET_TILE * TILE_SIZE_4BPP));
    DecompressDataWithHeaderWram(sTicket_Map, sIntro->ticketMap);
    for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
            sIntro->bg3Tilemap[y * 32 + x] = (CALL_BG_TILES + (x & 1) + (y & 1) * 2) | (2 << 12);
    CpuFill16(0, sIntro->bg1Tilemap, sizeof(sIntro->bg1Tilemap));
    LoadPalette(gCallBg_Pal, BG_PLTT_ID(0), 3 * PLTT_SIZE_4BPP);
    LoadPalette(sTicket_Pal, BG_PLTT_ID(TICKET_PAL_ROW), PLTT_SIZE_4BPP);
    LoadPalette(sPhotoM_Pal, BG_PLTT_ID(4), PLTT_SIZE_4BPP);
    LoadPalette(sPhotoF_Pal, BG_PLTT_ID(5), PLTT_SIZE_4BPP);
    LoadMessageBoxAndBorderGfx();
    for (i = 0; i < WIN_COUNT; i++)
    {
        FillWindowPixelBuffer(i, PIXEL_FILL(0));
        if (i != WIN_DLG && i < WIN_NAME)
            PutWindowTilemap(i);
    }
    DecompressDataWithHeaderWram(gCallRing_Tilemap, sIntro->bg2Tilemap);

    if (scene == SCENE_INCOMING)
    {
        PrintTitle(COMPOUND_STRING("Incoming"));
        CreatePortrait();
        DrawNamePill(TRUE);
        DrawRings();
        DrawAnswerHint();
    }
    else    // SCENE_PASS_DONE: back from the naming screen
    {
        PrintTalkTimer();
        ShowHeaderOnly();
        ShowTicketRows(TICKET_ROWS);
        FillPass();
        FillWindowPixelBuffer(WIN_DLG, PIXEL_FILL(1));
        PutWindowTilemap(WIN_DLG);
        DrawDialogueFrame(WIN_DLG, FALSE);
        Say(sText_AllDone);
    }
    for (i = 0; i < WIN_COUNT; i++)
        CopyWindowToVram(i, COPYWIN_FULL);
    ScheduleBgCopyTilemapToVram(0);
    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(2);
    ScheduleBgCopyTilemapToVram(3);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    for (i = 0; i < 4; i++)
        ShowBg(i);
    SetVBlankCallback(VBlankCB_Call);
}

// incoming -> talking: same screen, the hint goes, the dialogue box comes up
static void AnswerCall(void)
{
    sIntro->talkFrames = 0;
    PrintTalkTimer();
    FillWindowPixelBuffer(WIN_RINGS, PIXEL_FILL(0));
    CopyWindowToVram(WIN_RINGS, COPYWIN_GFX);
    FillWindowPixelBuffer(WIN_HINT, PIXEL_FILL(0));
    CopyWindowToVram(WIN_HINT, COPYWIN_GFX);
    DrawNamePill(FALSE);
    FillWindowPixelBuffer(WIN_DLG, PIXEL_FILL(1));
    PutWindowTilemap(WIN_DLG);
    DrawDialogueFrame(WIN_DLG, FALSE);
    ScheduleBgCopyTilemapToVram(0);
    sIntro->scene = SCENE_TALK;
    sIntro->step = STEP_HELLO;
    Say(sText_Hello);
}

// ---------------------------------------------------------------- the bow (mode 1)
#define SKY_MAP     30
#define BOW_MAP     31
#define SEA_MAP     29

static void BuildAffineLines(struct AffineLine *lines, s32 hz256, u32 travel)
{
    u32 y;
    for (y = 0; y <= DISPLAY_HEIGHT; y++)
    {
        struct AffineLine *l = &lines[y];
        s32 dy256 = (s32)y * 256 + 128 - hz256;
        if (dy256 < 64)
        {
            l->pa = 0, l->pb = 0, l->pc = 0, l->pd = 0, l->x = 0, l->y = 0;     // above the horizon: the window hides it
            continue;
        }
        {
            u32 z256 = ((u32)BOW_CAM_FX << 8) / (u32)dy256;                       // units ahead, 24.8
            s32 pa = (s32)(z256 * SEA_TEXELS_PER_UNIT / BOW_FOCAL);              // texels a pixel, 8.8
            if (pa > 0x7FFF)
                pa = 0x7FFF;
            l->pa = pa;
            l->pb = 0;
            l->pc = 0;
            l->pd = 0;
            l->x = -(DISPLAY_WIDTH / 2) * pa;
            l->y = -(s32)(z256 * SEA_TEXELS_PER_UNIT) - (s32)travel;
        }
    }
}

static void VBlankCB_Bow(void)
{
    struct AffineLine *l;

    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    if (sIntro->backReady)
    {
        sIntro->front ^= 1;
        sIntro->backReady = FALSE;
    }
    l = sIntro->lines[sIntro->front];
    DmaStop(0);
    REG_BG2PA = l[0].pa;
    REG_BG2PB = 0;
    REG_BG2PC = 0;
    REG_BG2PD = 0;
    REG_BG2X = l[0].x;
    REG_BG2Y = l[0].y;
    REG_DMA0SAD = (u32)&l[1];
    REG_DMA0DAD = (u32)&REG_BG2PA;
    REG_DMA0CNT = ((DMA_ENABLE | DMA_START_HBLANK | DMA_REPEAT | DMA_32BIT | DMA_DEST_RELOAD | DMA_SRC_INC) << 16)
                | (sizeof(struct AffineLine) / 4);
    if (sIntro->isleDirty)
    {
        CpuFastCopy(&sIsle_Gfx[sIntro->isleFrame * 2 * TILES_64x64 * TILE_SIZE_4BPP / 4],
                    (void *)(OBJ_VRAM0 + GetSpriteTileStartByTag(TAG_ISLE) * TILE_SIZE_4BPP), 2 * TILES_64x64 * TILE_SIZE_4BPP);
        sIntro->isleDirty = FALSE;
    }
    if (sIntro->foamDirty)
    {
        u32 off = sIntro->foamFrame * TILES_64x64 * TILE_SIZE_4BPP / 4;
        CpuFastCopy(&sFoam0_Gfx[off], (void *)(OBJ_VRAM0 + GetSpriteTileStartByTag(TAG_FOAM0) * TILE_SIZE_4BPP), TILES_64x64 * TILE_SIZE_4BPP);
        CpuFastCopy(&sFoam1_Gfx[off], (void *)(OBJ_VRAM0 + GetSpriteTileStartByTag(TAG_FOAM1) * TILE_SIZE_4BPP), TILES_64x64 * TILE_SIZE_4BPP);
        sIntro->foamDirty = FALSE;
    }
}

static const struct OamData sOam_Bow64 = { .shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 1 };
static const union AnimCmd sAnim_Tile0[] = { ANIMCMD_FRAME(0, 0), ANIMCMD_END };
static const union AnimCmd sAnim_Tile64[] = { ANIMCMD_FRAME(TILES_64x64, 0), ANIMCMD_END };
static const union AnimCmd *const sAnims_Isle[] = { sAnim_Tile0, sAnim_Tile64 };

static void PlaceBowSprites(void)
{
    s32 top = (sIntro->hz256 >> 8) + 1 - sIsleHorizonRows[sIntro->isleFrame];
    gSprites[sIntro->isleIds[0]].x = ISLE_X - 64 + 32;
    gSprites[sIntro->isleIds[1]].x = ISLE_X + 32;
    gSprites[sIntro->isleIds[0]].y = gSprites[sIntro->isleIds[1]].y = top + 32;
}

static void LoadBowScene(void)
{
    static const struct SpriteTemplate sIsleTemplate =
    {
        .tileTag = TAG_ISLE, .paletteTag = TAG_ISLE, .oam = &sOam_Bow64, .anims = sAnims_Isle,
        .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy,
    };
    static const struct SpriteTemplate sFoamTemplates[2] =
    {
        { .tileTag = TAG_FOAM0, .paletteTag = TAG_FOAM_PAL, .oam = &sOam_Bow64, .anims = gDummySpriteAnimTable,
          .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy },
        { .tileTag = TAG_FOAM1, .paletteTag = TAG_FOAM_PAL, .oam = &sOam_Bow64, .anims = gDummySpriteAnimTable,
          .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy },
    };
    static const s16 sFoamX[4] = {0, 64, DISPLAY_WIDTH - 64, DISPLAY_WIDTH - 128};    // the right two mirrored
    struct SpriteSheet sheets[] =
    {
        { sIsle_Gfx, 2 * TILES_64x64 * TILE_SIZE_4BPP, TAG_ISLE },
        { sFoam0_Gfx, TILES_64x64 * TILE_SIZE_4BPP, TAG_FOAM0 },
        { sFoam1_Gfx, TILES_64x64 * TILE_SIZE_4BPP, TAG_FOAM1 },
        {}
    };
    struct SpritePalette pals[] = { { sIsle_Pal, TAG_ISLE }, { sFoam_Pal, TAG_FOAM_PAL }, {} };
    u32 i;

    SetGpuReg(REG_OFFSET_BG0CNT, BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(BOW_MAP) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(3) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(SKY_MAP) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(SEA_MAP) | BGCNT_256COLOR
                                  | BGCNT_WRAP | BGCNT_AFF128x128);
    DecompressDataWithHeaderVram(sBow_Gfx, (void *)BG_CHAR_ADDR(0));
    DecompressDataWithHeaderVram(sBow_Map, (void *)BG_SCREEN_ADDR(BOW_MAP));
    DecompressDataWithHeaderVram(sSky_Gfx, (void *)BG_CHAR_ADDR(1));
    DecompressDataWithHeaderVram(sSky_Map, (void *)BG_SCREEN_ADDR(SKY_MAP));
    DecompressDataWithHeaderVram(sSea_Gfx, (void *)BG_CHAR_ADDR(2));
    DmaCopy16(3, sSea_Map, (void *)BG_SCREEN_ADDR(SEA_MAP), sizeof(sSea_Map));
    LoadPalette(sBow_Pal, BG_PLTT_ID(BOW_PAL_ROW), PLTT_SIZE_4BPP);
    LoadPalette(sSky_Pal, BG_PLTT_ID(SKY_PAL_ROW), PLTT_SIZE_4BPP);
    LoadPalette(sSea_Pal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);

    LoadSpriteSheets(sheets);
    LoadSpritePalettes(pals);
    for (i = 0; i < 2; i++)
    {
        sIntro->isleIds[i] = CreateSprite(&sIsleTemplate, 0, 0, 2);
        StartSpriteAnim(&gSprites[sIntro->isleIds[i]], i);
    }
    for (i = 0; i < 4; i++)
    {
        sIntro->foamIds[i] = CreateSprite(&sFoamTemplates[i & 1], sFoamX[i] + 32, FOAM_Y0 + 32, 1);
        gSprites[sIntro->foamIds[i]].oam.matrixNum = (i >= 2) ? ST_OAM_HFLIP : 0;
    }
    sIntro->isleFrame = 0;
    sIntro->foamFrame = 0;
    sIntro->isleDirty = sIntro->foamDirty = TRUE;
    sIntro->travel = 0;
    sIntro->hz256 = BOW_HZ << 8;
    sIntro->front = 0;
    BuildAffineLines(sIntro->lines[0], sIntro->hz256, 0);
    BuildAffineLines(sIntro->lines[1], sIntro->hz256, 0);
    sIntro->backReady = FALSE;
    PlaceBowSprites();

    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, DISPLAY_WIDTH));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(BOW_HZ + 1, DISPLAY_HEIGHT));
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0 | WININ_WIN0_BG2 | WININ_WIN0_OBJ);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_OBJ);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON
                                | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON);
    SetVBlankCallback(VBlankCB_Bow);
    PlayBGM(MUS_SAILING);
}

static void UpdateBow(void)
{
    u32 t = sIntro->timer;
    s32 bob256 = (gSineTable[(t * 256 / BOB_PERIOD) & 0xFF] * 640) >> 8;    // 2.5 px, 8.8
    u32 isle = t * ISLE_FRAMES / BOW_FRAMES;
    u32 foam = (t % BOB_PERIOD) * FOAM_FRAMES / BOB_PERIOD;
    s32 hz;

    sIntro->hz256 = (BOW_HZ << 8) + bob256;
    hz = (sIntro->hz256 + 128) >> 8;
    sIntro->travel += BOW_SPEED;
    if (!sIntro->backReady)
    {
        BuildAffineLines(sIntro->lines[sIntro->front ^ 1], sIntro->hz256, sIntro->travel);
        sIntro->backReady = TRUE;
    }
    if (isle >= ISLE_FRAMES)
        isle = ISLE_FRAMES - 1;
    if (isle != sIntro->isleFrame)
    {
        sIntro->isleFrame = isle;
        sIntro->isleDirty = TRUE;
    }
    if (foam != sIntro->foamFrame)
    {
        sIntro->foamFrame = foam;
        sIntro->foamDirty = TRUE;
    }
    SetGpuReg(REG_OFFSET_BG1VOFS, (u16)(-(hz - BOW_HZ)));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(hz + 1, DISPLAY_HEIGHT));
    PlaceBowSprites();
}

// ---------------------------------------------------------------- scenes
static void LoadScene(u32 scene)
{
    ResetForScene();
    sIntro->scene = scene;
    switch (scene)
    {
    case SCENE_RINGS_LINE:
        LoadLineScene(sText_PhoneRings);
        break;
    case SCENE_LATER_LINE:
        LoadLineScene(sText_ThreeDaysLater);
        break;
    case SCENE_INCOMING:
    case SCENE_PASS_DONE:
        LoadCallScene(scene);
        break;
    case SCENE_BOW:
        LoadBowScene();
        break;
    }
    SetMainCallback2(CB2_Intro);
    FadeIn();
}

#define NEXT_NAMING 0xFE
#define NEXT_FINISH 0xFF

static void FadeToScene(u32 next)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    sIntro->next = next;
    sIntro->state = 0xFF;
}

static bool32 Pressed(void)
{
    return JOY_NEW(A_BUTTON | B_BUTTON);
}

static void Ring(void)
{
    if (sIntro->ringTimer++ % RING_SE_FRAMES == 0)
        PlaySE(SE_POKENAV_CALL);
}

static void FinishIntro(void)
{
    DmaStop(0);
    SetHBlankCallback(NULL);
    SetVBlankCallback(NULL);
    ResetForScene();
    FREE_AND_SET_NULL(sIntro);
    gOrchidIntroArrival = TRUE;
    SetMainCallback2(CB2_NewGame);
}

static void UpdateIntro(void)
{
    sIntro->timer++;
    if (sIntro->scene <= SCENE_PASS_DONE && sIntro->scene >= SCENE_TALK)
    {
        sIntro->talkFrames++;
        if (sIntro->talkFrames % 60 == 0)
            PrintTalkTimer();
    }
    if (sIntro->scene == SCENE_BOW)
        UpdateBow();
    if (sIntro->state == 0xFF)      // fading out to the next scene
    {
        if (!gPaletteFade.active)
        {
            u32 next = sIntro->next;
            if (next == NEXT_FINISH)
                FinishIntro();
            else if (next == NEXT_NAMING)
            {
                ResetForScene();
                SetRandomPresetPlayerName();
                DoNamingScreen(NAMING_SCREEN_PLAYER, gSaveBlock2Ptr->playerName, gSaveBlock2Ptr->playerGender, 0, 0, CB2_ReturnFromNaming);
            }
            else
                LoadScene(next);
        }
        return;
    }
    if (gPaletteFade.active && sIntro->scene != SCENE_BOW)
        return;

    switch (sIntro->scene)
    {
    case SCENE_RINGS_LINE:
        Ring();
        if (sIntro->state == 0 && sIntro->timer > 40)
        {
            PrintLine(sText_PhoneRings);
            sIntro->state = 1;
        }
        else if (sIntro->state == 1 && !IsTextPrinterActiveOnWindow(0) && JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            FadeToScene(SCENE_INCOMING);
        }
        break;
    case SCENE_INCOMING:
        Ring();
        if (sIntro->timer % 4 == 0)
            DrawRings();
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            AnswerCall();
        }
        break;
    case SCENE_TALK:
        if (IsTextPrinterActiveOnWindow(WIN_DLG))
            break;
        switch (sIntro->step)
        {
        case STEP_HELLO:
            if (Pressed())
            {
                PopRotom();
                Say(sText_Rotom);
                sIntro->step = STEP_ROTOM;
            }
            break;
        case STEP_ROTOM:
            if (Pressed())
            {
                ClearPortraitArea();
                ShowHeaderOnly();
                Say(sText_Ferry);
                sIntro->step = STEP_FERRY;
            }
            break;
        case STEP_FERRY:        // the pass prints onto the phone, a row at a time
            PlaySE(SE_DING_DONG);
            sIntro->shownRows = 0;
            sIntro->timer = 0;
            sIntro->step = STEP_PRINT_PASS;
            break;
        case STEP_PRINT_PASS:
            if (sIntro->shownRows < TICKET_ROWS)
            {
                if (sIntro->timer % 2 == 0)
                    ShowTicketRows(++sIntro->shownRows);
            }
            else if (Pressed())
            {
                DimTicket(TRUE);
                sIntro->choice = 0;
                ShowPrints();
                MoveGoldFrame();
                Say(sText_Photos);
                sIntro->step = STEP_PHOTOS;
            }
            break;
        case STEP_PHOTOS:
        case STEP_CHOOSE:
            if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
            {
                PlaySE(SE_SELECT);
                sIntro->choice ^= 1;
                MoveGoldFrame();
            }
            else if (JOY_NEW(A_BUTTON))
            {
                PlaySE(SE_SELECT);
                gSaveBlock2Ptr->playerGender = sIntro->choice == 0 ? MALE : FEMALE;
                FadeToScene(NEXT_NAMING);
            }
            break;
        }
        break;
    case SCENE_PASS_DONE:
        if (!IsTextPrinterActiveOnWindow(WIN_DLG) && Pressed())
        {
            PlaySE(SE_POKENAV_HANG_UP);
            FadeToScene(SCENE_LATER_LINE);
        }
        break;
    case SCENE_LATER_LINE:
        if (sIntro->state == 0 && sIntro->timer > 30)
        {
            PrintLine(sText_ThreeDaysLater);
            sIntro->state = 1;
            sIntro->timer = 0;
        }
        else if (sIntro->state == 1 && !IsTextPrinterActiveOnWindow(0) && sIntro->timer > 90)
        {
            FadeToScene(SCENE_BOW);
        }
        break;
    case SCENE_BOW:
        if (sIntro->timer == BOW_FADE_AT)
        {
            FadeOutBGM(4);
            BeginNormalPaletteFade(PALETTES_ALL, 2, 0, 16, RGB_BLACK);
        }
        else if (sIntro->timer > BOW_FADE_AT && !gPaletteFade.active)
        {
            sIntro->next = NEXT_FINISH;
            sIntro->state = 0xFF;
        }
        break;
    }
}

static void CB2_ReturnFromNaming(void)
{
    if (gSaveBlock2Ptr->playerName[0] == EOS)
        SetRandomPresetPlayerName();
    LoadScene(SCENE_PASS_DONE);
}

// ---------------------------------------------------------------- Tosa Port: out of the ship onto the dock
// The player warps in as usual at (16,36), facing north, hidden. The hop offsets their sprite (y2, which the field
// camera ignores) from two tiles down, behind the Seagallop's bow, up onto the dock with a little arc, so the view stays
// put as in the mock. The shadow rides the same ground offset.
#define HOP_FRAMES      18
#define HOP_FROM        32      // px below the dock tile
#define HOP_ARC         16
#define tFrame          data[0]

bool8 OrchidIntro_IsArrival(void)
{
    bool8 arrival = gOrchidIntroArrival;
    gOrchidIntroArrival = FALSE;
    return arrival;
}

void OrchidIntro_HidePlayer(void)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    player->invisible = TRUE;
    gSprites[player->spriteId].y2 = HOP_FROM;
}

static u8 FindPlayerShadow(void)
{
    u32 i;
    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == UpdateShadowFieldEffect
         && gSprites[i].data[0] == gObjectEvents[gPlayerAvatar.objectEventId].localId)
            return i;
    }
    return MAX_SPRITES;
}

// Every object keeps a shadow here (OW_OBJECT_VANILLA_SHADOWS FALSE), so the player's own one is steered: kept
// off-screen while they're behind the bow, then riding the same ground offset.
static void Task_HopOffShip(u8 taskId)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s32 t = ++gTasks[taskId].tFrame;
    s32 ground = HOP_FROM * (HOP_FRAMES - t) / HOP_FRAMES;
    u8 shadow = FindPlayerShadow();

    gSprites[player->spriteId].y2 = ground - (4 * HOP_ARC * t * (HOP_FRAMES - t)) / (HOP_FRAMES * HOP_FRAMES);
    if (shadow != MAX_SPRITES)
        gSprites[shadow].y2 = (t < HOP_FRAMES * 35 / 100) ? DISPLAY_HEIGHT : ground;
    if (t >= HOP_FRAMES)
    {
        gSprites[player->spriteId].y2 = 0;
        if (shadow != MAX_SPRITES)
            gSprites[shadow].y2 = 0;
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

void OrchidIntro_HopOffShip(void)
{
    u8 taskId;
    gObjectEvents[gPlayerAvatar.objectEventId].invisible = FALSE;
    PlaySE(SE_LEDGE);
    taskId = CreateTask(Task_HopOffShip, 80);
    Task_HopOffShip(taskId);    // place the shadow before this frame draws
}
