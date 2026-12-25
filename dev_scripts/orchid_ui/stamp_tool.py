"""
The wooden stamper that presses a certification stamp onto the Permit's stamp page (G2, animation V2, the owner's pick).
Slate rubber on a pale wooden block the size of the stamp (52 x 38), extruded in 3/4 view, with a turned handle. Matte,
lit from the top left. Used by mock_permit_stamp_anim.py (the mockup) and export_permit.py (the game's sprite).

    stamper(squash, shaded)   RGBA image, 56 wide; squash 0-2 presses the handle and block down by that many pixels
"""
from PIL import Image, ImageDraw

W = 52 + 4
WOOD = [(72, 48, 24), (144, 96, 48), (200, 136, 72), (224, 184, 112)]     # outline, shade, face, light (GBA steps)
EDGE = (240, 208, 152)                                                        # the top face's far edge, catching the light
SLATE = [(40, 40, 64), (64, 72, 88), (96, 104, 120)]                          # rubber: outline, face, lit edge
COLOURS = WOOD + [EDGE] + SLATE


def stamper(squash=0, shaded=True):
    """the block's footprint is the stamp's, extruded: top face 28 deep, front 8, rubber 4"""
    w, h = W, 92
    im = Image.new("RGBA", (w, h), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    rb = h - 1; rt = rb - 3                                                                       # rubber at the foot
    d.rectangle([1, rt, w - 2, rb], fill=SLATE[1], outline=SLATE[0]); d.line([2, rt + 1, w - 3, rt + 1], fill=SLATE[2])
    bt = rt - 8 + squash                                                                          # block front
    d.rectangle([0, bt, w - 1, rt], fill=WOOD[2], outline=WOOD[0])
    d.line([1, rt - 1, w - 2, rt - 1], fill=WOOD[1]); d.line([w - 2, bt + 1, w - 2, rt - 1], fill=WOOD[1])
    tt = bt - 28 + squash                                                                         # block top, seen from above
    d.polygon([(3, tt), (w - 4, tt), (w - 1, bt), (0, bt)], fill=WOOD[3], outline=WOOD[0])
    d.line([4, tt + 1, w - 5, tt + 1], fill=EDGE)                                                 # the far edge catches light
    d.line([w - 3, tt + 2, w - 2, bt - 1], fill=WOOD[2])
    cx = w // 2; cy = (tt + bt) // 2 + 2
    if shaded:
        d.line([1, bt + 1, 1, rt - 2], fill=WOOD[3])                                              # front: lit left edge
        for y in range(tt + 2, bt):                                                               # top: a band of shade down the right
            x1 = w - 4 + (y - tt) * 3 // 28
            d.line([x1 - 3, y, x1 - 2, y], fill=WOOD[2])
        d.ellipse([cx - 7, cy - 1, cx + 13, cy + 6], fill=WOOD[2])                               # the handle's shadow, down and right
        d.line([w - 6, rt + 1, w - 3, rt + 1], fill=SLATE[1])                                     # rubber: the right end in shade
    d.ellipse([cx - 10, cy - 4, cx + 10, cy + 4], fill=WOOD[2], outline=WOOD[0])                  # collar, sat on the top
    if shaded:
        d.arc([cx - 8, cy - 3, cx + 8, cy + 2], 190, 300, fill=WOOD[3])
    nt = cy - 22 + squash
    d.rectangle([cx - 5, nt, cx + 5, cy], fill=WOOD[2], outline=WOOD[0])                          # neck
    d.line([cx + 3, nt + 1, cx + 3, cy - 1], fill=WOOD[1]); d.line([cx - 3, nt + 1, cx - 3, cy - 1], fill=WOOD[3])
    if shaded:
        d.line([cx - 4, nt + 2, cx + 4, nt + 2], fill=WOOD[1]); d.line([cx - 4, nt + 3, cx + 4, nt + 3], fill=WOOD[1])   # under the knob
    d.ellipse([cx - 10, nt - 11, cx + 10, nt + 2], fill=WOOD[2], outline=WOOD[0])                 # knob
    d.arc([cx - 8, nt - 9, cx + 8, nt], 200, 320, fill=WOOD[3]); d.arc([cx - 8, nt - 9, cx + 8, nt], 20, 140, fill=WOOD[1])
    if shaded:
        d.ellipse([cx - 6, nt - 8, cx - 1, nt - 6], fill=WOOD[3])                                 # the knob's lit top
        d.arc([cx - 9, nt - 10, cx + 9, nt + 1], 30, 150, fill=WOOD[1])
    return im.crop((0, max(0, nt - 12), w, h))
