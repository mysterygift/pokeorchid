#ifndef GUARD_ORCHID_CANVAS_H
#define GUARD_ORCHID_CANVAS_H

// Drawing straight into a window's 4bpp pixel buffer in screen coordinates: the Orchid PC's and the
// Bag's docks (pieces cut from a sheet and stretched, rectangles, the ROM font with a shadow or an outline).

struct OCanvas
{
    u8 *tiles;
    s16 tilesW;   // the window's width in tiles
    s16 x0, y0;   // its top-left on the screen
    s16 w, h;     // its size in px
};

#define OCANVAS_NO_COLOUR 0xFF

static inline void OCanvas_Plot(struct OCanvas *cv, s32 x, s32 y, u32 color)
{
    u32 ux = x - cv->x0, uy = y - cv->y0;
    u8 *b;

    if (ux >= (u32)cv->w || uy >= (u32)cv->h)
        return;
    b = &cv->tiles[(((uy >> 3) * cv->tilesW + (ux >> 3)) << 5) + ((uy & 7) << 2) + ((ux & 7) >> 1)];
    if (ux & 1)
        *b = (*b & 0x0F) | (color << 4);
    else
        *b = (*b & 0xF0) | color;
}

void OCanvas_Init(struct OCanvas *cv, u8 windowId);
void OCanvas_Rect(struct OCanvas *cv, s32 x0, s32 y0, s32 x1, s32 y1, u32 color);
s32 OCanvas_Print(struct OCanvas *cv, s32 x, s32 y, const u8 *str, u32 fontId, u32 fg, u32 shadow, u32 outline);
u32 OCanvas_SheetPixel(const u8 *sheet, u32 sheetW, u32 x, u32 y);
void OCanvas_DrawStretched(struct OCanvas *cv, const u8 *sheet, u32 sheetW, u32 pieceY, u32 pieceW, u32 pieceH, u32 end, s32 x0, s32 x1, s32 y0);

#endif // GUARD_ORCHID_CANVAS_H
