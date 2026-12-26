#include "global.h"
#include "orchid_canvas.h"
#include "text.h"
#include "window.h"

void OCanvas_Init(struct OCanvas *cv, u8 windowId)
{
    cv->tiles = (u8 *)GetWindowAttribute(windowId, WINDOW_TILE_DATA);
    cv->tilesW = GetWindowAttribute(windowId, WINDOW_WIDTH);
    cv->x0 = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT) * 8;
    cv->y0 = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP) * 8;
    cv->w = cv->tilesW * 8;
    cv->h = GetWindowAttribute(windowId, WINDOW_HEIGHT) * 8;
}


// A filled rectangle, inclusive, written a tile row (8 px, one word) at a time
void OCanvas_Rect(struct OCanvas *cv, s32 x0, s32 y0, s32 x1, s32 y1, u32 color)
{
    u32 fill = color * 0x11111111;
    s32 y, tx;

    x0 -= cv->x0, x1 -= cv->x0, y0 -= cv->y0, y1 -= cv->y0;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= cv->w)
        x1 = cv->w - 1;
    if (y1 >= cv->h)
        y1 = cv->h - 1;
    if (x0 > x1 || y0 > y1)
        return;
    for (y = y0; y <= y1; y++)
    {
        u32 *row = (u32 *)(cv->tiles + (((y >> 3) * cv->tilesW) << 5) + ((y & 7) << 2));
        for (tx = x0 >> 3; tx <= (x1 >> 3); tx++)
        {
            s32 a = (x0 > tx * 8) ? x0 - tx * 8 : 0;
            s32 b = (x1 < tx * 8 + 7) ? x1 - tx * 8 : 7;
            u32 mask = (b - a == 7) ? 0xFFFFFFFF : (((1u << ((b - a + 1) * 4)) - 1) << (a * 4));
            u32 *p = row + tx * (TILE_SIZE_4BPP / 4);
            *p = (*p & ~mask) | (fill & mask);
        }
    }
}


// The ROM font's glyphs, cell top-left at (x, y); a new line is 16 px down. shadow OCANVAS_NO_COLOUR = none;
// outline != OCANVAS_NO_COLOUR rings the glyphs' fg pixels in that colour (and drops the shadow), like the
// mock's text(..., outline=INK). Returns the x after the last glyph of the last line.
s32 OCanvas_Print(struct OCanvas *cv, s32 x, s32 y, const u8 *str, u32 fontId, u32 fg, u32 shadow, u32 outline)
{
    union TextColor saved = SaveTextColors();
    union TextColor color = {.background = 0, .foreground = 1, .shadow = 2, .accent = 3};
    s32 pass, cx = x;

    GenerateFontHalfRowLookupTable(color);
    for (pass = (outline == OCANVAS_NO_COLOUR) ? 1 : 0; pass < 2; pass++)
    {
        const u8 *s = str;
        s32 cy = y;

        cx = x;
        for (; *s != EOS; s++)
        {
            u32 gx, gy;

            if (*s == CHAR_NEWLINE || *s == CHAR_PROMPT_SCROLL || *s == CHAR_PROMPT_CLEAR)
            {
                cx = x;
                cy += 16;
                continue;
            }
            if (*s == EXT_CTRL_CODE_BEGIN)
            {
                s++;
                continue;
            }
            DecodeGlyphForFont(fontId, *s);
            for (gy = 0; gy < gCurGlyph.height && gy < 16; gy++)
            {
                const u32 *buf = (gy < 8) ? gCurGlyph.gfxBufferTop : gCurGlyph.gfxBufferBottom;
                for (gx = 0; gx < gCurGlyph.width && gx < 16; gx++)
                {
                    u32 v = (buf[(gx < 8 ? 0 : 8) + (gy % 8)] >> ((gx % 8) * 4)) & 0xF;
                    if (pass == 0)
                    {
                        if (v == 1)
                        {
                            s32 dx, dy;
                            for (dy = -1; dy <= 1; dy++)
                                for (dx = -1; dx <= 1; dx++)
                                    OCanvas_Plot(cv, cx + gx + dx, cy + gy + dy, outline);
                        }
                    }
                    else if (v == 1)
                    {
                        OCanvas_Plot(cv, cx + gx, cy + gy, fg);
                    }
                    else if (v == 2 && shadow != OCANVAS_NO_COLOUR && outline == OCANVAS_NO_COLOUR)
                    {
                        OCanvas_Plot(cv, cx + gx, cy + gy, shadow);
                    }
                }
            }
            cx += gCurGlyph.width;
        }
    }
    RestoreTextColors(saved);
    return cx;
}

// A pixel of a 4bpp tile sheet sheetW px wide
u32 OCanvas_SheetPixel(const u8 *sheet, u32 sheetW, u32 x, u32 y)
{
    u32 b = sheet[((y / 8) * (sheetW / 8) + x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2];
    return (x & 1) ? (b >> 4) : (b & 0xF);
}

// A piece of width pieceW whose `end` columns at each side are kept and whose column `end` repeats to fill x0..x1
void OCanvas_DrawStretched(struct OCanvas *cv, const u8 *sheet, u32 sheetW, u32 pieceY, u32 pieceW, u32 pieceH, u32 end, s32 x0, s32 x1, s32 y0)
{
    s32 x;
    u32 y;

    for (y = 0; y < pieceH; y++)
    {
        u32 mid = OCanvas_SheetPixel(sheet, sheetW, end, pieceY + y);

        for (x = 0; x < (s32)end; x++)
        {
            u32 l = OCanvas_SheetPixel(sheet, sheetW, x, pieceY + y);
            u32 r = OCanvas_SheetPixel(sheet, sheetW, pieceW - end + x, pieceY + y);
            if (l != 0)
                OCanvas_Plot(cv, x0 + x, y0 + y, l);
            if (r != 0)
                OCanvas_Plot(cv, x1 - end + 1 + x, y0 + y, r);
        }
        if (mid != 0)
            OCanvas_Rect(cv, x0 + end, y0 + y, x1 - end, y0 + y, mid);
    }
}
