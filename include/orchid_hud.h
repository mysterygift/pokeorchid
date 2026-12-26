#ifndef GUARD_ORCHID_HUD_H
#define GUARD_ORCHID_HUD_H

// U1d field boxes in the BW2 look (dev_scripts/orchid_ui/mock_start_bw2.py, pieces from export_start_bw2.py):
// the start menu's gold tab, the place / clock boxes beside it and the radio's now-playing toast. Each is drawn
// into a window's pixel buffer from graphics/start_menu/hud_pieces.png; colours are start_obj.pal roles, with
// the pill colours in its accent ramp (OrchidHud_LoadPalette).

// Loads start_obj.pal at palOffset (BG_PLTT_ID / OBJ_PLTT_ID) with `ramp` (dark, face, light) as the accent.
void OrchidHud_LoadPalette(u32 palOffset, const u16 *ramp);
// Gold tab from x to the window's right edge, 20 rows from y; the label right-aligned to labelRight.
void OrchidHud_DrawTab(u8 windowId, s32 x, s32 y, const u8 *label, s32 labelRight, bool32 nameColours);
// Two-tier place box (white tier: place; rail: the weather pill), or the white tier alone for no pill. Box top y.
void OrchidHud_DrawPlaceBox(u8 windowId, s32 y, const u8 *place, u32 cap);
// Clock box: the time over its time-of-day pill.
void OrchidHud_DrawClockBox(u8 windowId, s32 y, const u8 *clock, u32 cap);
// Radio toast: station name (accent ramp) + frequency pill over the note and the song title. Returns the box width.
s32 OrchidHud_DrawToast(u8 windowId, s32 y, u32 stationId, const u8 *station, const u8 *song);

#endif // GUARD_ORCHID_HUD_H
