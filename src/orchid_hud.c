// U1d field boxes in the BW2 look: see include/orchid_hud.h.
#include "global.h"
#include "orchid_hud.h"
#include "graphics.h"
#include "menu.h"
#include "palette.h"
#include "text.h"
#include "window.h"

#define OSM_HUD_PIECES
#include "data/start_menu_bw2.h"

static const u8 sColors_Dark[3] = {TEXT_COLOR_TRANSPARENT, OSM_C_INK, OSM_C_SHADE};
static const u8 sColors_Rail[3] = {TEXT_COLOR_TRANSPARENT, OSM_C_WHITE, OSM_C_INK};
static const u8 sColors_Tab[3] = {TEXT_COLOR_TRANSPARENT, OSM_C_INK, OSM_C_GOLD_DARK};
static const u8 sColors_TabName[3] = {TEXT_COLOR_TRANSPARENT, OSM_C_SPARE_A, OSM_C_SPARE_B};
static const u8 sColors_Accent[3] = {TEXT_COLOR_TRANSPARENT, OSM_C_ACCENT_DARK, OSM_C_ACCENT_LIGHT};

void OrchidHud_LoadPalette(u32 palOffset, const u16 *ramp)
{
    LoadPalette(gOrchidStartObj_Pal, palOffset, PLTT_SIZE_4BPP);
    if (ramp != NULL)
        LoadPalette(ramp, palOffset + OSM_C_ACCENT_DARK, 3 * sizeof(u16));
}

// One colour per row, from x0 to x1 (the repeating middle of a shape)
static void DrawColumn(u8 windowId, const u8 *col, u32 rows, s32 x0, s32 x1, s32 y)
{
    u32 r;

    if (x0 < 0)
        x0 = 0;
    if (x1 < x0)
        return;
    for (r = 0; r < rows; r++)
    {
        if (col[r] != 0)
            FillWindowPixelRect(windowId, PIXEL_FILL(col[r]), x0, y + r, x1 - x0 + 1, 1);
    }
}

static void DrawPiece(u8 windowId, u32 srcX, u32 srcY, u32 w, u32 h, s32 x, s32 y)
{
    BlitBitmapRectToWindow(windowId, gOrchidHudPieces_Gfx, srcX, srcY, 32, OSM_PIECES_H, x, y, w, h);
}

static void DrawPill(u8 windowId, u32 srcY, u32 w, s32 x, s32 y)
{
    if (w != 0)
        DrawPiece(windowId, 0, srcY, w, OSM_PILL_ROWS, x, y);
}

static void Print(u8 windowId, const u8 *str, s32 x, s32 y, const u8 *colors, u32 maxWidth)
{
    AddTextPrinterParameterized4(windowId, GetFontIdToFit(str, FONT_SMALL, 0, maxWidth), x, y, 0, 0, colors, TEXT_SKIP_DRAW, str);
}

static s32 WindowWidth(u8 windowId)
{
    return gWindows[windowId].window.width * 8;
}

// Two-tier box from the window's left edge (open) to its point at x1
static void DrawBox2(u8 windowId, s32 x1, s32 y)
{
    DrawColumn(windowId, sOsmBox2Column, OSM_BOX2_ROWS, 0, x1 - OSM_END_W, y);
    DrawPiece(windowId, OSM_BOX2_END_X, OSM_BOX2_END_Y, OSM_BOX2_END_W, OSM_BOX2_END_H, x1 - OSM_END_W + 1, y);
}

// The widest content a box can hold in this window
static s32 MaxContent(u8 windowId)
{
    return WindowWidth(windowId) - 1 - OSM_TEXT_X - OSM_BOX2_PAD;
}

void OrchidHud_DrawTab(u8 windowId, s32 x, s32 y, const u8 *label, s32 labelRight, bool32 nameColours)
{
    s32 w = GetStringWidth(FONT_SMALL, label, 0);

    DrawPiece(windowId, OSM_TAB_END_X, OSM_TAB_END_Y, OSM_TAB_END_W, OSM_TAB_END_H, x, y);
    DrawColumn(windowId, sOsmTabColumn, OSM_TAB_H, x + OSM_END_W, WindowWidth(windowId) - 1, y);
    AddTextPrinterParameterized4(windowId, FONT_SMALL, labelRight - w, y + OSM_TAB_TEXT_DY, 0, 0,
                                 nameColours ? sColors_TabName : sColors_Tab, TEXT_SKIP_DRAW, label);
}

void OrchidHud_DrawPlaceBox(u8 windowId, s32 y, const u8 *place, u32 cap)
{
    u32 pillW = cap < ARRAY_COUNT(sOsmPillWidths) ? sOsmPillWidths[cap] : 0;
    s32 room = MaxContent(windowId), w = GetStringWidth(FONT_SMALL, place, 0), x1;

    if (w > room)
        w = room;
    if (pillW == 0)
    {
        x1 = OSM_TEXT_X + w + OSM_BOX1_PAD;
        DrawColumn(windowId, sOsmBox1Column, OSM_BOX1_ROWS, 0, x1 - OSM_END_W, y);
        DrawPiece(windowId, OSM_BOX1_END_X, OSM_BOX1_END_Y, OSM_BOX1_END_W, OSM_BOX1_END_H, x1 - OSM_END_W + 1, y);
    }
    else
    {
        x1 = OSM_TEXT_X + max(w, (s32)pillW) + OSM_BOX2_PAD;
        DrawBox2(windowId, x1, y);
        DrawPill(windowId, OSM_PILLS_Y + cap * OSM_PILL_ROWS, pillW, OSM_TEXT_X, y + OSM_RAIL_PILL_DY);
    }
    Print(windowId, place, OSM_TEXT_X, y + OSM_PLACE_TEXT_DY, sColors_Dark, room);
}

void OrchidHud_DrawClockBox(u8 windowId, s32 y, const u8 *clock, u32 cap)
{
    u32 pillW = cap < ARRAY_COUNT(sOsmPillWidths) ? sOsmPillWidths[cap] : 0;
    s32 x1 = OSM_TEXT_X + max(GetStringWidth(FONT_SMALL, clock, 0), (s32)pillW) + OSM_BOX2_PAD;

    DrawBox2(windowId, x1, y);
    DrawPill(windowId, OSM_PILLS_Y + cap * OSM_PILL_ROWS, pillW, OSM_TEXT_X, y + OSM_RAIL_PILL_DY);
    AddTextPrinterParameterized4(windowId, FONT_SMALL, OSM_TEXT_X, y + OSM_CLOCK_TEXT_DY, 0, 0, sColors_Dark, TEXT_SKIP_DRAW, clock);
}

s32 OrchidHud_DrawToast(u8 windowId, s32 y, u32 stationId, const u8 *station, const u8 *song)
{
    u32 pillW = stationId < ARRAY_COUNT(sOsmFreqPillWidths) ? sOsmFreqPillWidths[stationId] : 0;
    s32 room = MaxContent(windowId);
    s32 nameRoom = room - OSM_NAME_PILL_GAP - (s32)pillW, songRoom = room - OSM_NOTE_W - OSM_PART_GAP;
    s32 nameW = min(GetStringWidth(FONT_SMALL, station, 0), nameRoom);
    s32 songW = min(GetStringWidth(FONT_SMALL, song, 0), songRoom);
    s32 x1 = OSM_TEXT_X + max(nameW + OSM_NAME_PILL_GAP + (s32)pillW, OSM_NOTE_W + OSM_PART_GAP + songW) + OSM_BOX2_PAD;

    DrawBox2(windowId, x1, y);
    Print(windowId, station, OSM_TEXT_X, y + OSM_PLACE_TEXT_DY, sColors_Accent, nameRoom);
    nameW = GetStringWidth(GetFontIdToFit(station, FONT_SMALL, 0, nameRoom), station, 0);
    DrawPill(windowId, OSM_FREQ_PILLS_Y + stationId * OSM_PILL_ROWS, pillW, OSM_TEXT_X + nameW + OSM_NAME_PILL_GAP,
             y + OSM_TOAST_PILL_DY);
    DrawPiece(windowId, OSM_NOTE_X, OSM_NOTE_Y, OSM_NOTE_W, OSM_NOTE_H, OSM_TEXT_X, y + OSM_NOTE_DY);
    Print(windowId, song, OSM_TEXT_X + OSM_NOTE_W + OSM_PART_GAP, y + OSM_RAIL_TEXT_DY, sColors_Rail, songRoom);
    return x1 + 1;
}
