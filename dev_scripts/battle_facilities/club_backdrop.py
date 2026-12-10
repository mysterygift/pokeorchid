"""Battle Club backdrop (BATTLE_ENVIRONMENT_CLUB) and its vibe palettes.

Draws the club as palette SLOTS, so every vibe and every beat is only a palette or blend change:
  graphics/battle_environment/orchid_club/{tiles.png, map.bin, palette.pal}
  src/data/orchid_club_fx_palettes.h   (one 16-colour palette per ORCHID_LIGHTS_*)

The palette is the LIT club. In battle, src/orchid_club_fx.c darkens BG3 + the backdrop colour with
BLDY and lets Encore's spotlight (an OBJ window) show the lit club through it.

Run from the repo root: python3 dev_scripts/battle_facilities/club_backdrop.py
Design review: "Battle Club Effects Review" artifact, round 2 (approved 2026-12-10).
"""
import os
import struct
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "graphics", "battle_environment", "orchid_club")
HDR = os.path.join(ROOT, "src", "data", "orchid_club_fx_palettes.h")
W, H = 256, 256          # one 32x32 screen block; rows 14+ sit under the battle tray

# palette slots (index 0 stays unused: BG3 never shows the backdrop colour)
(WALL, PANEL, TRUSS, LATTICE, SPK, CONE, LAMP, FLOOR_A, FLOOR_B, LED, RIM,
 HAZE_A, HAZE_B, HAZE_L, SPARE) = range(1, 16)
FLOOR_TOP = 56
LAMPS = [24, 64, 104, 136, 176, 216]

grid = [[WALL] * W for _ in range(H)]


def put(x, y, s):
    if 0 <= x < W and 0 <= y < H:
        grid[y][x] = s


def draw():
    for y in range(H):
        for x in range(W):
            if x % 24 == 0 and y < 60:
                grid[y][x] = PANEL
    for y in range(10):                                   # truss
        for x in range(W):
            if y in (0, 1, 8, 9):
                grid[y][x] = TRUSS
            elif (x + y) % 8 in (0, 1) or (x - y) % 8 in (0, 1):
                grid[y][x] = LATTICE
    for lx in LAMPS:                                      # par cans
        for y in range(10, 14):
            for x in range(lx - 3, lx + 3):
                put(x, y, TRUSS if y < 12 else LAMP)
    for sx in (0, 214):                                   # speaker stacks
        for y in range(26, 74):
            for x in range(sx, sx + 26):
                put(x, y, SPK)
        for cy in (36, 52, 66):
            for y in range(cy - 5, cy + 6):
                for x in range(sx + 4, sx + 22):
                    if (x - sx - 13) ** 2 + ((y - cy) * 1.5) ** 2 <= 30:
                        put(x, y, CONE)
    for y in range(FLOOR_TOP, H):                         # LED dance floor, fake perspective
        d = y - FLOOR_TOP
        row = acc = 0
        for yy in range(FLOOR_TOP, y + 1):
            acc += 1
            if acc > 3 + (yy - FLOOR_TOP) // 10:
                acc = 1
                row += 1
        tw = 10 + min(d, 60) // 3
        for x in range(W):
            col = int((x - 120) / tw + 100)
            edge = acc == 1 or int((x - 1 - 120) / tw + 100) != col
            s = LATTICE if edge else (FLOOR_A if (row + col) % 2 else FLOOR_B)
            if 70 <= y < 90 and (x + y) % 2 == 0:         # a dithered haze band: only Lo-fi Haze colours it
                s = {LATTICE: HAZE_L, FLOOR_A: HAZE_A, FLOOR_B: HAZE_B}[s]
            grid[y][x] = s

    def ellipse(cx, cy, rx, ry):
        for y in range(cy - ry, cy + ry + 1):
            for x in range(cx - rx, cx + rx + 1):
                v = ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2
                if v <= 1:
                    put(x, y, RIM if v > 0.72 else LED)

    ellipse(176, 64, 46, 9)                               # foe stage
    ellipse(72, 106, 62, 12)                              # player stage


# ------------------------------------------------------------------ palettes
def q(c):
    return tuple((v >> 3) << 3 for v in c)


def blend(c, t, a):
    return q(tuple(int(c[i] + (t[i] - c[i]) * a) for i in range(3)))


# beam outer, beam inner, lamp, led, rim, floor A, floor B (same order as the review mockups)
THEMES = [
    ("DEFAULT",    [(96, 40, 128), (200, 96, 216), (248, 200, 248), (64, 200, 232), (248, 248, 248), (40, 24, 72), (24, 16, 48)]),
    ("ELECTRIC",   [(112, 96, 24), (240, 216, 64), (248, 248, 200), (248, 224, 64), (248, 248, 248), (64, 56, 24), (32, 32, 16)]),
    ("MISTY",      [(120, 72, 120), (240, 176, 224), (248, 224, 248), (248, 184, 232), (248, 248, 248), (72, 48, 88), (48, 32, 64)]),
    ("PSYCHIC",    [(128, 32, 96), (248, 88, 176), (248, 192, 224), (232, 72, 200), (248, 248, 248), (72, 16, 64), (40, 8, 40)]),
    ("GRASSY",     [(24, 104, 40), (96, 232, 96), (200, 248, 200), (112, 232, 120), (248, 248, 248), (16, 64, 32), (8, 40, 24)]),
    ("TRICK_ROOM", [(24, 104, 112), (112, 232, 216), (216, 248, 248), (248, 120, 64), (248, 248, 248), (16, 72, 80), (8, 40, 48)]),
    ("ROOMS",      [(56, 56, 144), (128, 128, 248), (216, 216, 248), (152, 120, 248), (248, 248, 248), (32, 32, 88), (16, 16, 56)]),
    ("LIGHTS_OUT", [(16, 16, 32), (16, 16, 32), (72, 72, 96), (40, 40, 64), (96, 96, 120), (12, 12, 24), (8, 8, 16)]),
]
STATIC = {WALL: (80, 64, 136), PANEL: (104, 88, 160), TRUSS: (136, 136, 160), LATTICE: (112, 96, 168),
          SPK: (40, 40, 56), CONE: (96, 96, 120), SPARE: (0, 0, 0)}


def palette(name, cols):
    bo, bi, lamp, led, rim, fa, fb = cols
    p = dict(STATIC)
    p.update({LAMP: lamp, LED: led, RIM: rim, FLOOR_A: blend(fa, bi, 0.45), FLOOR_B: blend(fb, bi, 0.25)})
    p[WALL] = blend(p[WALL], bo, 0.35)
    p[PANEL] = blend(p[PANEL], bo, 0.35)
    if name == "LIGHTS_OUT":
        for k in (LAMP, LED, RIM, FLOOR_A, FLOOR_B, TRUSS, LATTICE, PANEL, CONE, WALL):
            p[k] = blend(p[k], (8, 8, 16), 0.3)
    fog = blend(bi, (248, 248, 248), 0.3) if name == "MISTY" else None
    p[HAZE_A] = fog or p[FLOOR_A]
    p[HAZE_B] = fog or p[FLOOR_B]
    p[HAZE_L] = fog or p[LATTICE]
    return [(0, 0, 0)] + [q(p[i]) for i in range(1, 16)]


def gba(c):
    return (c[0] >> 3) | ((c[1] >> 3) << 5) | ((c[2] >> 3) << 10)


# ------------------------------------------------------------------ tiles + map
def tile(cx, cy):
    return tuple(tuple(grid[cy * 8 + y][cx * 8 + x] for x in range(8)) for y in range(8))


def variants(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0), (h, 1), (t[::-1], 2), (h[::-1], 3)]


def main():
    draw()
    tiles, index, cells = [], {}, []
    for cy in range(32):
        for cx in range(32):
            t = tile(cx, cy)
            for v, flip in variants(t):
                if v in index:
                    cells.append(index[v] | (flip << 10))
                    break
            else:
                index[t] = len(tiles)
                tiles.append(t)
                cells.append(index[t])
    assert len(tiles) <= 512, len(tiles)
    os.makedirs(OUT, exist_ok=True)
    pals = [palette(n, c) for n, c in THEMES]
    rows = (len(tiles) + 15) // 16
    im = Image.new("P", (128, rows * 8))
    flat = []
    for c in pals[0] * 16:
        flat += list(c)
    im.putpalette(flat[:768])
    px = im.load()
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[(i % 16) * 8 + x, (i // 16) * 8 + y] = t[y][x]
    im.save(os.path.join(OUT, "tiles.png"))
    entries = [c | (2 << 12) for c in cells]                 # BG palette 2
    with open(os.path.join(OUT, "map.bin"), "wb") as f:
        f.write(struct.pack("<2048H", *(entries + entries)))   # both screens alike (intro slide, shake)
    with open(os.path.join(OUT, "palette.pal"), "w", newline="\r\n") as f:
        f.write("JASC-PAL\n0100\n48\n")
        for c in pals[0] * 3:
            f.write("%d %d %d\n" % c)
    with open(HDR, "w") as f:
        f.write("// Generated by dev_scripts/battle_facilities/club_backdrop.py: the lit club, one palette per vibe light\n")
        f.write("static const u16 sClubLightPalettes[ORCHID_LIGHTS_COUNT][16] =\n{\n")
        for (n, _), p in zip(THEMES, pals):
            f.write("    [ORCHID_LIGHTS_%s] = {%s},\n" % (n, ", ".join("0x%04X" % gba(c) for c in p)))
        f.write("};\n\n")
        f.write("#define CLUB_SLOT_FLOOR_A %d\n#define CLUB_SLOT_FLOOR_B %d\n#define CLUB_SLOT_HAZE_A %d\n#define CLUB_SLOT_HAZE_B %d\n"
                % (FLOOR_A, FLOOR_B, HAZE_A, HAZE_B))
    print("tiles", len(tiles))


if __name__ == "__main__":
    main()
