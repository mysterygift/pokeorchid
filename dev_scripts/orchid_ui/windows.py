"""
Orchid window pieces: std frame (3x3 tiles, text_window format), dialogue box, menu cursor.

All frames are drawn on the 8px tile border *outside* a window's text rect,
exactly where DrawStdFrameWithCustomTileAndPalette / DrawDialogFrame put them.
"""
from kit import *


def std_frame(cv, tx, ty, tw, th, fill=WHITE):
    """Frame around a window whose text area is tile rect (tx, ty, tw, th): the plain message-box look
    (2026-12-11, user: every text box / YES/NO matches the plain message box). White rounded panel, one
    ink edge, Gen 3 bevel (shade on the bottom/right) and the bottom hairline 3px below the window, exactly
    as dialogue_box draws them, on the std frame's 8px border."""
    x0, y0 = tx * 8 - 8, ty * 8 - 8
    w, h = tw * 8 + 16, th * 8 + 16
    rounded_box(cv, x0 + 2, y0 + 2, w - 4, h - 4, 4, fill, INK, WHITE, PANEL_SHADE)
    cv.hline(x0 + 6, x0 + w - 7, y0 + h - 5, PANEL_SHADE)


def band_frame(cv, tx, ty, tw, th, fill=WHITE):
    """The old Orchid std frame: chunky 3px accent band. Kept for FRAME types 2-8 (system_ext.kit_frame)."""
    x0, y0 = tx * 8 - 8, ty * 8 - 8
    w, h = tw * 8 + 16, th * 8 + 16
    # 2px transparent margin, then ink / light / accent / accent / ink, then fill
    rounded_box(cv, x0 + 2, y0 + 2, w - 4, h - 4, 3, ACCENT, INK, ACCENT_LIGHT, ACCENT_DARK)
    rounded_box(cv, x0 + 6, y0 + 6, w - 12, h - 12, 1, fill, INK, fill, fill, bevel=False)
    # inner corners: fill the 1px notch so text area is a clean rectangle
    cv.rect(x0 + 7, y0 + 7, x0 + w - 8, y0 + h - 8, fill)


def std_frame_tiles(theme="orchid", frame=None):
    """24x24 sheet in graphics/text_window/N.png layout (TL T TR / L C R / BL B BR).
    frame: the drawing function (default std_frame, the plain box; band_frame for the banded one)."""
    im = new_sheet(24, 24, theme)
    (frame or std_frame)(Canvas(im), 1, 1, 1, 1)
    return im


def dialogue_box(cv, tx, ty, tw, th, fill=WHITE):
    """Speech box: chunkier rounded panel (Gen 3 message box shape), no accent bars.
    The user dropped the right-hand bar (2026-11-18) and the left one (2026-12-10): the coloured
    end-caps looked busy, and the right one used to cover the text window's last column."""
    # Gen 3 dialogue frames take 2 tiles on the left and 1 on the right
    x0, y0 = tx * 8 - 16, ty * 8 - 8
    w, h = tw * 8 + 24, th * 8 + 16
    rounded_box(cv, x0 + 2, y0 + 2, w - 4, h - 4, 4, fill, INK, WHITE, PANEL_SHADE)
    # inner hairline
    cv.hline(x0 + 12, x0 + w - 13, y0 + h - 5, PANEL_SHADE)


def selection_bar(cv, x, y, w, h=14):
    """Highlight used for the current row in custom screens (gold pill)."""
    rounded_box(cv, x, y, w, h, 4, SELECT, INK, SELECT_LIGHT, SELECT_DARK)
