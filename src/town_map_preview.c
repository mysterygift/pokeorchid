#include "global.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "malloc.h"
#include "map_preview_screen.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "region_map.h"
#include "string_util.h"
#include "text.h"
#include "town_map_preview.h"
#include "window.h"
#include "constants/region_map_sections.h"

/*
 *  Orchid: Town Map previews (Z4, the owner picked layout B on 2026-12-26).
 *
 *  Once the cursor has rested on a place the player has been to for half a second, a panel covers the map: the
 *  place's preview picture (a 240x72 strip of its scene) with its description underneath, or for a place with no
 *  picture the description on its own, at the top or bottom of the map, away from the cursor. Any move puts the map
 *  back. Places not yet visited show their name only, as before.
 *
 *  The Town Map's screen is BG mode 1, so the panel goes on BG0 with the text windows:
 *    - the picture's tiles at BG0 tile 512 (char block 1, unused), its palette in BG palette 9, which none of the
 *      terrain maps' 8bpp art reaches (they stop at colour 143);
 *    - the description in a window at tile 160, after the Town Map's own windows (which end at 148);
 *    - WIN0 over the panel shows BG0 alone there, hiding the nodes, the cursor and the terrain underneath.
 *
 *  Descriptions: src/data/region_map/town_map_descriptions.h, generated from
 *  dev_scripts/townmap_previews/descriptions.md by dev_scripts/townmap_previews/export.py, already broken into lines.
 *
 *  Visits: a bit per map section in SaveBlock3.townMapVisited, set on every change of map. Those bytes held the old
 *  "caught twice" bits, so they are cleared the first time and a mark is written after the bits to say so.
 */

#include "data/region_map/town_map_descriptions.h"

#define PANEL_DELAY         30    // frames the cursor rests before the panel opens
#define PANEL_DELAY_OFF     0xFFFF

#define PANEL_TOP           16    // under the header
#define PANEL_BOTTOM        136   // above the tray
#define PIC_TILE_ROW        2     // the picture's first row of tiles on screen (y 16)
#define PIC_ROWS            9     // 72 px
#define PIC_TILE_BASE       512   // BG0 tiles of the picture
#define PIC_TILES_MAX       (1024 - PIC_TILE_BASE)
#define PIC_PALETTE         9
#define PIC_SCENE_FIRST_ROW 3     // the previews' scene runs from row 3 to row 16 (y 24-136), between the letterbox bars
#define PIC_SCENE_LAST_ROW  16
#define PIC_DEFAULT_ROW     5     // y 40-112 of the preview
#define TEXT_BASE_BLOCK     160
#define LINE_HEIGHT         14
#define TEXT_LEFT           7
#define MAX_LINES           3

// Frame palette (BG palette 1, orchid_frame.pal)
#define COL_INK         1
#define COL_WHITE       3
#define COL_PANEL       4
#define COL_PANEL_SHADE 5

#define VISIT_MARK_0 'T'
#define VISIT_MARK_1 'M'
#define VISIT_MARK_2 'V'
#define VISIT_MARK_3 '1'
#define VISIT_BITS_BYTES (TOWN_MAP_VISITED_BYTES - 4)

STATIC_ASSERT(MAPSEC_COUNT <= VISIT_BITS_BYTES * 8, townMapVisitedTooSmall);
STATIC_ASSERT(NUM_DEX_FLAG_BYTES > TOWN_MAP_VISITED_BYTES, townMapVisitedTakesTooMuch);

// Which strip of a picture to show, where the middle one isn't the best (the crops of the approved mockups)
static const u8 sPictureRows[MPS_COUNT] =
{
    [MPS_KANTU_FALLS] = 3,
    [MPS_MT_BATOK] = 4,
    [MPS_MOONGROVE_MARSH] = 4,
};

static const u8 sTextColors[3] = {TEXT_COLOR_TRANSPARENT, COL_INK, COL_PANEL_SHADE};

static EWRAM_DATA struct {
    u16 timer;
    bool8 open;
    u8 windowId;
} sPanel;

// ---------------------------------------------------------------------------------------------------------------
// Visits

static bool32 IsVisitMarkSet(void)
{
    const u8 *mark = &gSaveBlock3Ptr->townMapVisited[VISIT_BITS_BYTES];

    return mark[0] == VISIT_MARK_0 && mark[1] == VISIT_MARK_1 && mark[2] == VISIT_MARK_2 && mark[3] == VISIT_MARK_3;
}

bool32 TownMap_HasVisitBit(u32 mapsec)
{
    if (mapsec >= MAPSEC_NONE || !IsVisitMarkSet())
        return FALSE;
    return (gSaveBlock3Ptr->townMapVisited[mapsec / 8] >> (mapsec % 8)) & 1;
}

// Called on every change of map (a warp or on foot) and when a save is loaded
void TownMap_RecordCurrentVisit(void)
{
    u8 *bits = gSaveBlock3Ptr->townMapVisited;
    u32 mapsec = Overworld_GetMapHeaderByGroupAndId((u8)gSaveBlock1Ptr->location.mapGroup,
                                                    (u8)gSaveBlock1Ptr->location.mapNum)->regionMapSectionId;

    if (!IsVisitMarkSet())
    {
        memset(bits, 0, VISIT_BITS_BYTES);
        bits[VISIT_BITS_BYTES + 0] = VISIT_MARK_0;
        bits[VISIT_BITS_BYTES + 1] = VISIT_MARK_1;
        bits[VISIT_BITS_BYTES + 2] = VISIT_MARK_2;
        bits[VISIT_BITS_BYTES + 3] = VISIT_MARK_3;
    }
    if (mapsec < MAPSEC_NONE)
        bits[mapsec / 8] |= 1 << (mapsec % 8);
}

// ---------------------------------------------------------------------------------------------------------------
// The panel

// Shows the place's picture on BG0 rows 2-10. FALSE if it has none the Town Map can show.
static bool32 DrawPicture(u32 mapsec)
{
    const void *tiles, *tilemapSrc, *pal;
    u32 id = MapPreview_GetIdForMapSec(mapsec);
    u32 row0, r, c;
    u16 *tilemap, *dest = GetBgTilemapBuffer(0);

    if (dest == NULL || !MapPreview_GetPicture(id, &tiles, &tilemapSrc, &pal))
        return FALSE;
    if (GetDecompressedDataSize(tiles) > PIC_TILES_MAX * TILE_SIZE_4BPP || GetDecompressedDataSize(tilemapSrc) < 32 * 20 * 2)
        return FALSE;
    tilemap = Alloc(GetDecompressedDataSize(tilemapSrc));
    if (tilemap == NULL)
        return FALSE;

    DecompressDataWithHeaderVram(tiles, (void *)(BG_CHAR_ADDR(0) + PIC_TILE_BASE * TILE_SIZE_4BPP));
    DecompressDataWithHeaderWram(tilemapSrc, tilemap);
    LoadPalette(pal, BG_PLTT_ID(PIC_PALETTE), PLTT_SIZE_4BPP);   // the scene uses the first of its three

    row0 = sPictureRows[id] != 0 ? sPictureRows[id] : PIC_DEFAULT_ROW;
    if (row0 < PIC_SCENE_FIRST_ROW)
        row0 = PIC_SCENE_FIRST_ROW;
    if (row0 + PIC_ROWS - 1 > PIC_SCENE_LAST_ROW)
        row0 = PIC_SCENE_LAST_ROW - PIC_ROWS + 1;
    for (r = 0; r < PIC_ROWS; r++)
    {
        for (c = 0; c < DISPLAY_TILE_WIDTH; c++)
        {
            u16 entry = tilemap[(row0 + r) * 32 + c];
            dest[(PIC_TILE_ROW + r) * 32 + c] = (((entry & 0x3FF) + PIC_TILE_BASE) & 0x3FF) | (entry & 0x0C00) | (PIC_PALETTE << 12);
        }
    }
    Free(tilemap);
    return TRUE;
}

static void PrintLines(const u8 *desc, u32 y)
{
    u32 line, i;
    u8 *buf = gStringVar4;

    for (line = 0; line < MAX_LINES && *desc != EOS; line++)
    {
        for (i = 0; *desc != EOS && *desc != CHAR_NEWLINE; i++)
            buf[i] = *desc++;
        buf[i] = EOS;
        if (*desc == CHAR_NEWLINE)
            desc++;
        AddTextPrinterParameterized4(sPanel.windowId, FONT_NORMAL, TEXT_LEFT, y + line * LINE_HEIGHT, 0, 0,
                                     sTextColors, TEXT_SKIP_DRAW, buf);
    }
}

static u32 CountLines(const u8 *desc)
{
    u32 lines = 1;

    while (*desc != EOS)
    {
        if (*desc++ == CHAR_NEWLINE)
            lines++;
    }
    return lines < MAX_LINES ? lines : MAX_LINES;
}

static void OpenPanel(const struct RegionMap *regionMap)
{
    u32 mapsec = regionMap->mapSecId;
    const u8 *desc;
    struct WindowTemplate template = {.bg = 0, .tilemapLeft = 0, .width = DISPLAY_TILE_WIDTH, .paletteNum = 1, .baseBlock = TEXT_BASE_BLOCK};
    u32 winTop, winBottom, inkY, whiteY, panelY, panelH, textY;

    if (regionMap->mapSecType == MAPSECTYPE_NONE || mapsec >= MAPSEC_COUNT || !RegionMap_IsOrchidPlaceVisited(mapsec))
        return;
    desc = sTownMapDescriptions[mapsec];
    if (desc == NULL)
        return;

    if (DrawPicture(mapsec))
    {
        // the box under the picture: ink line at y 88, then the panel to y 136
        winTop = PANEL_TOP + PIC_ROWS * 8;
        winBottom = PANEL_BOTTOM;
        template.tilemapTop = winTop / 8;
        template.height = (winBottom - winTop) / 8;
        inkY = 0;
        whiteY = 1;
        panelY = 1;
        panelH = winBottom - winTop - 1;
        textY = 3;
        SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(PANEL_TOP, PANEL_BOTTOM));
    }
    else
    {
        // the box alone, on the side away from the cursor (the cursor's y is in tiles)
        u32 h = 8 + LINE_HEIGHT * CountLines(desc);

        if (regionMap->cursorPosY * 8 + 4 > 76)
        {
            winTop = PANEL_TOP;   // panel y 16 to 16+h, ink line under it
            winBottom = PANEL_TOP + h + 1;
            template.tilemapTop = winTop / 8;
            template.height = (winBottom - winTop + 7) / 8;
            whiteY = 0;
            panelY = 0;
            panelH = h;
            inkY = h;
            textY = 2;
        }
        else
        {
            winTop = PANEL_BOTTOM - h - 1;   // ink line, then panel to y 136
            winBottom = PANEL_BOTTOM;
            template.tilemapTop = winTop / 8;
            template.height = (winBottom - template.tilemapTop * 8 + 7) / 8;
            inkY = winTop - template.tilemapTop * 8;
            whiteY = inkY + 1;
            panelY = inkY + 1;
            panelH = h;
            textY = inkY + 3;
        }
        SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(winTop, winBottom));
    }

    sPanel.windowId = AddWindow(&template);
    if (sPanel.windowId == WINDOW_NONE)
    {
        FillBgTilemapBufferRect_Palette0(0, 0, 0, PIC_TILE_ROW, DISPLAY_TILE_WIDTH, PIC_ROWS);
        return;
    }
    FillWindowPixelBuffer(sPanel.windowId, PIXEL_FILL(0));
    FillWindowPixelRect(sPanel.windowId, PIXEL_FILL(COL_PANEL), 0, panelY, DISPLAY_WIDTH, panelH);
    FillWindowPixelRect(sPanel.windowId, PIXEL_FILL(COL_WHITE), 0, whiteY, DISPLAY_WIDTH, 1);
    FillWindowPixelRect(sPanel.windowId, PIXEL_FILL(COL_INK), 0, inkY, DISPLAY_WIDTH, 1);
    PrintLines(desc, textY);
    PutWindowTilemap(sPanel.windowId);
    CopyWindowToVram(sPanel.windowId, COPYWIN_GFX);
    ScheduleBgCopyTilemapToVram(0);

    // the tilemap reaches VRAM in the same VBlank as the window
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, DISPLAY_WIDTH));
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_ALL);
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
    sPanel.open = TRUE;
}

void TownMapPanel_Close(void)
{
    if (!sPanel.open)
        return;
    ClearWindowTilemap(sPanel.windowId);
    RemoveWindow(sPanel.windowId);
    FillBgTilemapBufferRect_Palette0(0, 0, 0, PIC_TILE_ROW, DISPLAY_TILE_WIDTH, PANEL_BOTTOM / 8 - PIC_TILE_ROW);
    ScheduleBgCopyTilemapToVram(0);
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
    sPanel.open = FALSE;
}

// When the map opens: nothing until the cursor has moved, so the map is seen first
void TownMapPanel_Reset(void)
{
    sPanel.open = FALSE;
    sPanel.timer = PANEL_DELAY_OFF;
}

// Every frame the Town Map takes input, with what DoRegionMapInputCallback returned
void TownMapPanel_Update(u32 input, const struct RegionMap *regionMap)
{
    switch (input)
    {
    case MAP_INPUT_MOVE_START:
    case MAP_INPUT_MOVE_CONT:
        TownMapPanel_Close();
        sPanel.timer = PANEL_DELAY_OFF;
        break;
    case MAP_INPUT_MOVE_END:
        sPanel.timer = 0;
        break;
    case MAP_INPUT_NONE:
        if (sPanel.timer < PANEL_DELAY && ++sPanel.timer == PANEL_DELAY && !sPanel.open)
            OpenPanel(regionMap);
        break;
    default:   // A, B and R leave the map
        TownMapPanel_Close();
        break;
    }
}
