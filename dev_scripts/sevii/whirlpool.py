"""The whirlpool, after Heart Gold and Soul Silver's (the owner's reference): two arms of white foam lying on the sea, three
squares across and two down, an ellipse because we see the sea from the south. Only General's sea colours (palette 4), over
General's own animated water, so it sits in any sea.

V1 was a deep dark funnel five squares across. V2 is this.
usage: .venv/bin/python -B dev_scripts/sevii/whirlpool.py [out.png]      (a sheet: two frames large, then all eight)
       .venv/bin/python -B dev_scripts/sevii/whirlpool.py --install    (gTileset_SeviiWhirl)
"""
import math, os, re, sys
from PIL import Image
FRAMES, W, H = 8, 48, 32                                            # eight steps of the turn; three squares across and two down
# palette 4 of General, by index: the colours a whirlpool may use
P4 = {1: (255, 255, 255), 2: (222, 230, 238), 11: (172, 197, 230), 12: (139, 164, 222), 13: (106, 131, 213), 7: (82, 106, 213), 8: (65, 90, 189), 9: (57, 82, 156), 10: (41, 65, 139), 5: (40, 40, 48)}
DEEP, DARK, MID, SEA, HI, FOAM, LIGHT, PALE, WHITE = 10, 9, 8, 7, 13, 12, 11, 2, 1
CX, CY, RX, RY = 24, 16, 23, 14                                      # the swirl's ellipse: lying flat on the sea, seen from the south
ARMS = 2


def frame(phase):
    """one frame, as Heart Gold's: arms of white foam lying on the sea, thick at the eye and trailing off, with the water between
    them a shade darker where it dips. A 4-bit index image (0 is clear, so General's own animated sea shows)"""
    im = Image.new('P', (W, H), 0); pal = [0, 0, 0] * 16
    for k, v in P4.items(): pal[k * 3:k * 3 + 3] = v
    im.putpalette(pal + [0] * (768 - 48))
    for y in range(H):
        for x in range(W):
            dx, dy = (x + .5 - CX) / RX, (y + .5 - CY) / RY; u = math.hypot(dx, dy)
            if u > 1: continue
            t = math.atan2(dy, dx); arm = (ARMS * (t / (2 * math.pi) + .42 * math.log(u + .06)) - phase * ARMS) % 1
            width = .42 * (1 - u) ** .8 + .06                         # arms thin out towards the rim
            lit = dy < .15 and dx < .35                                # the top left catches the light
            if u < .12: col = DARK if u < .07 else MID
            elif arm < width * .45: col = WHITE if lit or u < .5 else PALE
            elif arm < width: col = PALE if lit else LIGHT
            elif arm < width + .07 and u < .8: col = FOAM
            elif u < .55 and arm > .6: col = MID if u < .35 else HI   # the water dips a little between the arms
            else: continue                                             # the sea itself
            im.putpixel((x, y), col)
    return im


def frames(): return [frame(f / FRAMES / ARMS) for f in range(FRAMES)]   # half a turn in all, as two arms look the same after it


def on_sea(im, scale=4):
    """the frame over plain sea, for looking at"""
    o = Image.new('RGB', im.size, P4[SEA]); a = im.convert('RGB'); m = Image.new('L', im.size); m.putdata([255 if v else 0 for v in im.get_flattened_data()]); o.paste(a, (0, 0), m)
    return o.resize((im.width * scale, im.height * scale), 0)


if __name__ == '__main__' and '--install' not in sys.argv:
    fs = frames(); k = 4; o = Image.new('RGB', (W * k * 2 + 20 + 4 * (W * 2 + 8), max(H * k, 2 * (H * 2 + 8)) + 20), (40, 40, 48))
    o.paste(on_sea(fs[0], k), (0, 10)); o.paste(on_sea(fs[FRAMES // 2], k), (W * k + 10, 10))
    for i, f in enumerate(fs): o.paste(on_sea(f, 2), (W * k * 2 + 20 + (i % 4) * (W * 2 + 8), 10 + (i // 4) * (H * 2 + 8)))
    o.save(sys.argv[1] if len(sys.argv) > 1 else 'whirlpool.png'); print(o.size)


# ---------------------------------------------------------------- gTileset_SeviiWhirl: the whirlpool, the Bronze Shrine and the hollow's way out
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
TS = os.path.join(ROOT, 'data/tilesets/secondary/sevii_whirl')
WHIRL = 0x200                                                        # its six squares, row by row (src/fldeff_whirlpool.c counts on this)
SHRINE = {0x215: 0x206, 0x216: 0x207, 0x21D: 0x208, 0x21E: 0x209, 0x206: 0x20A, 0x20E: 0x20B}   # Tosa Reserve's shrine, recoloured bronze: its square -> ours
EXIT = 0x20C                                                         # grass you walk off the bottom of the hollow by
BRONZE = {3: (104, 64, 40), 4: (168, 104, 56), 9: (208, 152, 88), 12: (240, 208, 152), 5: (168, 104, 56), 13: (240, 208, 152), 10: (136, 96, 64), 11: (176, 120, 72), 14: (208, 152, 88), 15: (232, 192, 128)}
SEA_BOTTOM = (454 | 4 << 12, 455 | 4 << 12, 455 | 4 << 12, 454 | 4 << 12)   # General's sea, as its square 0x170 has it
MB_WHIRLPOOL, MB_SOUTH_ARROW_WARP, COVERED = 0x2F, 0x65, 0x1000


def tiles_of(im, x0, y0):
    return tuple(tuple(im.getpixel((x0 + x, y0 + y)) for x in range(8)) for y in range(8))


def install():
    import struct
    sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'rail_tileset')); import tsio
    src = tsio.Pair('primary/general', 'secondary/tosa_reserve_shrines')
    fs = frames(); blank = tuple(tuple([0] * 8) for _ in range(8)); tiles = [blank]; slots = {}
    for j in range(H // 8):                                           # every quarter that ever shows foam gets a fixed slot
        for i in range(W // 8):
            seq = [tiles_of(f, i * 8, j * 8) for f in fs]
            if any(t != blank for t in seq): slots[i, j] = len(tiles); tiles.append(seq[0])
    anim = [[tiles_of(f, i * 8, j * 8) for (i, j) in sorted(slots, key=slots.get)] for f in fs]
    first, count = 1, len(slots)
    remap = {}
    for m in SHRINE:
        for e in src.meta(m)[4:]:
            n = e & 1023
            if n >= 512 and n not in remap: remap[n] = len(tiles); tiles.append(tuple(tuple(r) for r in src.tile(n)))
    metas, attrs = [], []
    for j in range(H // 16):                                          # the whirlpool: General's sea underneath, the foam on top
        for i in range(W // 16):
            top = [512 + slots[q] | 4 << 12 if q in slots else 512 | 4 << 12 for q in ((i * 2, j * 2), (i * 2 + 1, j * 2), (i * 2, j * 2 + 1), (i * 2 + 1, j * 2 + 1))]
            metas.append(list(SEA_BOTTOM) + top); attrs.append(COVERED | MB_WHIRLPOOL)
    for m in SHRINE:
        e = src.meta(m); metas.append(list(e[:4]) + [(512 + remap[x & 1023] | (x & 0xC00) | 6 << 12) if (x & 1023) >= 512 else x for x in e[4:]]); attrs.append(src.attr(m))
    g = tsio.Pair('primary/general', 'secondary/sevii_islands'); metas.append(list(g.meta(1))); attrs.append(MB_SOUTH_ARROW_WARP)
    assert len(metas) == EXIT - 0x200 + 1
    os.makedirs(os.path.join(TS, 'palettes'), exist_ok=True); os.makedirs(os.path.join(TS, 'anim', 'whirl'), exist_ok=True)
    bronze = list(src.pal(8));
    for k, v in BRONZE.items(): bronze[k] = v
    sea = [(0, 0, 0)] * 16
    for k, v in P4.items(): sea[k] = v
    for n in range(16):
        cols = bronze if n == 6 else [(0, 0, 0)] * 16
        open(os.path.join(TS, 'palettes', '%02d.pal' % n), 'w', newline='\r\n').write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in cols))
    def sheet(ts, path, colours):
        n = len(ts); w = 16; im = Image.new('P', (w * 8, ((n + w - 1) // w) * 8), 0); im.putpalette([c for col in colours for c in col] + [0] * (768 - 48))
        for k, t in enumerate(ts):
            for y in range(8):
                for x in range(8): im.putpixel(((k % w) * 8 + x, (k // w) * 8 + y), t[y][x])
        im.save(path)
    sheet(tiles, os.path.join(TS, 'tiles.png'), bronze)
    for k, a in enumerate(anim):                                      # one row of exactly the animated slots
        im = Image.new('P', (len(a) * 8, 8), 0); im.putpalette([c for col in sea for c in col] + [0] * (768 - 48))
        for s, t in enumerate(a):
            for y in range(8):
                for x in range(8): im.putpixel((s * 8 + x, y), t[y][x])
        im.save(os.path.join(TS, 'anim', 'whirl', '%d.png' % k))
    open(os.path.join(TS, 'metatiles.bin'), 'wb').write(b''.join(struct.pack('<8H', *m) for m in metas))
    open(os.path.join(TS, 'metatile_attributes.bin'), 'wb').write(struct.pack('<%dH' % len(attrs), *attrs))
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import kit as K
    K.tileset('SeviiWhirl', 'sevii_whirl', callback='InitTilesetAnim_SeviiWhirl', note="the whirlpools round the Bronze Shrine, and the shrine (dev_scripts/sevii/whirlpool.py)")
    f = 'src/tileset_anims.c'; t = K.rd(f)
    if 'SeviiWhirl' not in t:
        a = ''.join('const u16 gTilesetAnims_SeviiWhirl_Frame%d[] = INCGFX_U16("data/tilesets/secondary/sevii_whirl/anim/whirl/%d.png", ".4bpp");\n' % (k, k) for k in range(FRAMES))
        a = '\n// Orchid: the whirlpools round the Bronze Shrine on Sevii (dev_scripts/sevii/whirlpool.py writes the frames and the slot count)\n' + a + '\nconst u16 *const gTilesetAnims_SeviiWhirl[] = {\n' + ',\n'.join('    gTilesetAnims_SeviiWhirl_Frame%d' % k for k in range(FRAMES)) + '\n};\n\n#define SEVII_WHIRL_SLOT  %d\n#define SEVII_WHIRL_TILES %d\n' % (first, count)
        t = t.replace('#define TIMAH_GYM_WATER_TILES', a + '\n#define TIMAH_GYM_WATER_TILES', 1)
        t = t.replace('static void TilesetAnim_TimahGym(u16);\n', 'static void TilesetAnim_TimahGym(u16);\nstatic void TilesetAnim_SeviiWhirl(u16);\n', 1)
        t = t.replace('void InitTilesetAnim_TimahGym(void)\n', 'void InitTilesetAnim_SeviiWhirl(void)\n{\n    sSecondaryTilesetAnimCounter = 0;\n    sSecondaryTilesetAnimCounterMax = 256;\n    sSecondaryTilesetAnimCallback = TilesetAnim_SeviiWhirl;\n}\n\nvoid InitTilesetAnim_TimahGym(void)\n', 1)
        t = t.replace('static void TilesetAnim_TimahGym(u16 timer)\n', 'static void TilesetAnim_SeviiWhirl(u16 timer)\n{\n    if (timer % 6 == 0)\n    {\n        u16 i = (timer / 6) % ARRAY_COUNT(gTilesetAnims_SeviiWhirl);\n        AppendTilesetAnimToBuffer(gTilesetAnims_SeviiWhirl[i], (u16 *)(BG_VRAM + TILE_OFFSET_4BPP(NUM_TILES_IN_PRIMARY + SEVII_WHIRL_SLOT)), SEVII_WHIRL_TILES * TILE_SIZE_4BPP);\n    }\n}\n\nstatic void TilesetAnim_TimahGym(u16 timer)\n', 1)
        K.wr(f, t); K.ins('include/tileset_anims.h', 'void InitTilesetAnim_TimahGym(void);\n', 'void InitTilesetAnim_SeviiWhirl(void);\n')
    else: t = re.sub(r'#define SEVII_WHIRL_TILES \d+', '#define SEVII_WHIRL_TILES %d' % count, t); K.wr(f, t)
    print('gTileset_SeviiWhirl:', len(tiles), 'tiles,', count, 'of them turning,', len(metas), 'squares')


if __name__ == '__main__' and '--install' in sys.argv: install()
