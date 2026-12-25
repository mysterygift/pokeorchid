"""The restyles of the Tanoby chambers (Sevii's seven and Tanoby Delta's six layouts), built as real metatiles in a copy
of gTileset_TanobyChamber held in memory (kit.Kit), so every count is of what an install would add. Mockups only.

Every option keeps each map's collision, elevation, warps, events and behaviours: a cell gets new art, never a new
behaviour (where a piece's own behaviour differs, a variant with the cell's old behaviour is made and counted).
The Delta's approved pieces (the pillar, the TIME / SPACE / VOID stones, the doors and the line cut over them, the worn
squares, the eye slabs Sevii borrowed) are never redrawn.

  A  FRLG's own chamber art (the owner's picture), each colour moved 1:1 onto an Emerald colour: the stone onto the
     Sky Pillar's grey, the floor onto the Delta's sand, the bricks onto the Delta's gold. Delta: its back walls take
     the same bricks
  B  Emerald's own ruins: the Sealed Chamber's braille blocks fitted to the same wall cells, with the Delta's frame and
     floor, all in the Delta's sand palette (7). Delta: unchanged, Sevii comes to it
  C  B plus a braille tablet in each back wall (Sealed Chamber) and building-style shadows under and right of the
     blocks (new tiles; V1 a first pass, V2 the perspective pass). Delta: the same tablets
  D  the owner's supplied ruin blocks and stone floor (sheet3_cliffs_ruins.png, cut as they are, colours moved 1:1 onto
     vanilla Emerald colours). Delta: its back walls and floor take the same pieces
"""
import io
import subprocess

from PIL import Image

import kit as K
import render as R

CHAMBERS = R.CHAMBERS
SEVII = {n: f"LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_{n.upper()}_CHAMBER" for n in CHAMBERS}
DELTA = {
    "Middle": "LAYOUT_TANOBY_DELTA_MIDDLE",
    "Time": "LAYOUT_TANOBY_DELTA_CHAMBER",
    "Space": "LAYOUT_TANOBY_DELTA_SPACE_CHAMBER",
    "Void": "LAYOUT_TANOBY_DELTA_VOID_CHAMBER",
    "Heart": "LAYOUT_TANOBY_DELTA_HEART_CHAMBER",
    "Origin": "LAYOUT_TANOBY_DELTA_ORIGIN",
}
CARVING = 0x3A9
COLL = 0xFC00                      # collision + elevation bits of a map.bin cell


def load(layout_id):
    _, w, h, cells = R.layout(layout_id, R.BASE_REV)
    return w, h, list(cells)


def beh(kit, mid):
    return kit.attr(mid) & 0xFF


def with_beh(kit, mid, b):
    """mid, or a copy of it with the cell's own behaviour b"""
    a = kit.attr(mid)
    want = b | (a & 0xF000)
    return mid if a == want else kit.add_meta(kit.entries(mid), want)


def blocked(cells, w, x, y):
    return cells[y * w + x] & 0xC00 != 0


# ------------------------------------------------------------------ wall shapes (the same in FRLG and on dev)
def shape(w, h, cells, interior=(1, 2, 21, 15)):
    """kind of each interior wall cell: 'rim' (the passable row its top face shows in, drawn over the player),
    'body', 'front'"""
    x0, y0, x1, y1 = interior
    inside = lambda x, y: x0 <= x <= x1 and y0 <= y <= y1 and blocked(cells, w, x, y)
    kinds = {}
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if inside(x, y):
                kinds[(x, y)] = "front" if not inside(x, y + 1) else "body"
                if not inside(x, y - 1) and y - 1 >= y0:
                    kinds[(x, y - 1)] = "rim"
    return kinds


def flags(kinds, x, y):
    """(left, right, up, down): does the wall go on that way"""
    k = kinds[(x, y)]
    same = (lambda o: o == "rim") if k == "rim" else (lambda o: o in ("body", "front"))
    L = same(kinds.get((x - 1, y)))
    Rt = same(kinds.get((x + 1, y)))
    U = k != "rim" and (x, y - 1) in kinds
    D = (x, y + 1) in kinds
    return L, Rt, U, D


# ------------------------------------------------------------------ the Delta's pieces (palette 7, sand)
FLOOR_ENC, FLOOR, EXIT = 0x31B, 0x333, 0x323          # rough floor (wild Unown), plain floor, exit mat
D_WALL, D_TL, D_TR, D_L, D_R, D_BOT = 0x329, 0x31C, 0x31D, 0x322, 0x320, 0x332
D_EXIT = (0x338, 0x339, 0x33A)
APPROVED = {0x39F, 0x3A0, 0x3A1, 0x3A2, 0x3A3, 0x3A4, 0x3A5, 0x3A6, 0x3A7, 0x3A8, 0x3A9, 0x3AA, 0x3AB, 0x3AC, 0x3AD,
            0x3AE, 0x3AF, 0x3B0, 0x3B1, 0x3B2, 0x3B3, 0x338, 0x339, 0x33A}


def floor_for(b):
    return FLOOR_ENC if b == 0x08 else FLOOR


def frame_sevii(x, y, w, h):
    """the Delta's frame round a Sevii chamber (rows 0-1, the side columns, the bottom row)"""
    if y == 0:
        return D_TL if x == 0 else D_WALL if x == w - 1 else D_WALL
    if y == 1:
        return D_L if x == 0 else D_R if x == w - 1 else D_WALL
    if y == h - 1:
        if x in (0, w - 1):
            return FLOOR
        c = w // 2
        return D_EXIT[x - c + 1] if c - 1 <= x <= c + 1 else D_BOT
    return D_L if x == 0 else D_R


# ------------------------------------------------------------------ option B: the Sealed Chamber's blocks
# rim / body / front, each left / middle / right, from the Sealed Chamber's inner room. Drawn there in palette 10 (grey);
# the Delta's palette 7 is the same ramp in sand, so moving 10 -> 7 recolours them with no new tiles.
SEALED = {"rim": (0x2E8, 0x2E9, 0x2EA), "body": (0x2F0, 0x2F1, 0x2F2), "front": (0x2F8, 0x237, 0x2FA)}


def to7(e):
    return K.repal(e, 7) if K.e_pal(e) in (6, 10) else e


def sealed_cell(kit, kinds, x, y, b, narrow=None):
    """narrow: 1 or 2 draws one-cell-wide runs with c_art's new pieces (option C, V1 or V2)"""
    k = kinds[(x, y)]
    L, Rt, U, D = flags(kinds, x, y)
    fl = kit.entries(floor_for(b))
    if narrow and not L and not Rt and k in ("body", "rim"):
        import c_art
        g = (c_art.body if k == "body" else c_art.cap)(narrow)
        top = [kit.add_tile_entry([g[(q >> 1) * 8 + j][(q & 1) * 8:(q & 1) * 8 + 8] for j in range(8)], 7)
               for q in range(4)]
        layer = K.NORMAL if k == "rim" else K.COVERED
        return kit.add_meta(list(fl[:4]) + top, b | layer << 12)
    bot, top = [], []
    for q in range(4):
        col = (1 if L else 0) if q & 1 == 0 else (1 if Rt else 2)
        piece = SEALED[k][col]
        e = kit.entries(piece)
        b_e, t_e = to7(e[q]), to7(e[4 + q])
        if piece != 0x237:                     # pieces drawn over floor: keep the cell's own floor under them
            b_e = fl[q]
        bot.append(b_e)
        top.append(t_e)
    layer = K.NORMAL if k == "rim" else K.COVERED
    return kit.add_meta(bot + top, b | layer << 12)


def sevii_b(kit, name, narrow=None):
    w, h, cells = load(SEVII[name])
    kinds = shape(w, h, cells)
    out = []
    for i, c in enumerate(cells):
        x, y = i % w, i // w
        m, b = c & 0x3FF, beh(kit, c & 0x3FF)
        if m == CARVING:
            n = m
        elif y <= 1 or x in (0, w - 1) or y == h - 1:
            n = with_beh(kit, frame_sevii(x, y, w, h), b)
        elif (x, y) in kinds:
            n = sealed_cell(kit, kinds, x, y, b, narrow)
        elif m == 0x23C:
            n = EXIT
        else:
            n = floor_for(b)
        out.append(n | (c & COLL))
    return w, h, out


def delta_now(kit, name):
    return load(DELTA[name])


# ------------------------------------------------------------------ flattening helpers (C and D)
def cell_px(kit, mid):
    """a metatile as 16 x 16 (palette, index) pairs, top layer over bottom"""
    e = kit.entries(mid)
    out = [[None] * 16 for _ in range(16)]
    for L in range(2):
        for q in range(4):
            px = kit.quad_px(e[L * 4 + q])
            for y in range(8):
                for x in range(8):
                    c = px[y][x]
                    if L == 1 and c == 0:
                        continue
                    out[(q >> 1) * 8 + y][(q & 1) * 8 + x] = (K.e_pal(e[L * 4 + q]), c)
    return out


def quads_from_px(kit, px, attr, top=None):
    """16 x 16 (palette, index) -> a bottom-layer metatile (each quadrant must be one palette)"""
    ents = []
    for q in range(4):
        ox, oy = (q & 1) * 8, (q >> 1) * 8
        pals = {px[oy + y][ox + x][0] for y in range(8) for x in range(8)}
        assert len(pals) == 1, pals
        ents.append(kit.add_tile_entry([[px[oy + y][ox + x][1] for x in range(8)] for y in range(8)], pals.pop()))
    return kit.add_meta(ents + (top or [0, 0, 0, 0]), attr)


# ------------------------------------------------------------------ option C: tablets and shadows
def tablet_runs(cells, w, h, wall=D_WALL):
    """2-row runs of the Delta's back wall (329 over 329), as (row, x0, x1)"""
    runs = []
    for y in range(h - 1):
        x = 0
        while x < w:
            if cells[y * w + x] & 0x3FF == wall and cells[(y + 1) * w + x] & 0x3FF == wall:
                x0 = x
                while x < w and cells[y * w + x] & 0x3FF == wall and cells[(y + 1) * w + x] & 0x3FF == wall:
                    x += 1
                runs.append((y, x0, x - 1))
            else:
                x += 1
    # a run's first row only (rows y and y+1 both match for the two rows of a wall: keep the top one)
    tops = {(y, a, b) for y, a, b in runs if (y - 1, a, b) not in runs}
    return sorted(tops)


def add_tablets(kit, w, h, cells):
    """a Sealed Chamber braille tablet set into each long back wall: rim over the wall's top row, braille front below"""
    out = list(cells)
    for y, a, b in tablet_runs(cells, w, h):
        n = b - a + 1
        if n < 5:
            continue
        tw = 5 if n >= 15 else 3
        x0 = a + (n - tw) // 2
        for row, kind in ((y, "rim"), (y + 1, "front")):
            for i in range(tw):
                x = x0 + i
                col = 0 if i == 0 else 2 if i == tw - 1 else 1
                piece = SEALED[kind][col]
                base = cell_px(kit, out[row * w + x] & 0x3FF)
                pe = kit.entries(piece)
                for q in range(4):
                    for L in (0, 1):
                        e = to7(pe[L * 4 + q])
                        if L == 0 and piece != 0x237:
                            continue                    # the piece's own floor: the wall shows there instead
                        px = kit.quad_px(e)
                        for yy in range(8):
                            for xx in range(8):
                                if px[yy][xx] or (L == 0):
                                    base[(q >> 1) * 8 + yy][(q & 1) * 8 + xx] = (7, px[yy][xx])
                old = out[row * w + x]
                out[row * w + x] = quads_from_px(kit, base, kit.attr(old & 0x3FF)) | (old & COLL)
    return out


def shadow_mask(kinds_all, passable, w, h, version):
    """pixel mask of the blocks' shadows on the ground, light from the top left: along the foot and up the right side.
    V1: a flat 4 px band below every front cell and a 4 px strip right of every wall cell.
    V2: 3 px, one step darker, tucked 2 px in at the left end, the right strip starting 6 px below the top of the rim
        at 45 degrees and turning the corner into the foot band."""
    m = set()
    def put(cx, cy, px, py):
        if (cx, cy) in passable:
            m.add((cx * 16 + px, cy * 16 + py))
    for (x, y), k in kinds_all.items():
        right_free = (x + 1, y) not in kinds_all or (kinds_all[(x + 1, y)] == "rim" and k != "rim")
        left_free = (x - 1, y) not in kinds_all or (kinds_all[(x - 1, y)] == "rim" and k != "rim")
        if version == 1:
            if k == "front" and (x, y + 1) not in kinds_all:
                for px in range(16):
                    for py in range(4):
                        put(x, y + 1, px, py)
            if right_free:
                for px in range(4):
                    for py in range(16):
                        put(x + 1, y, px, py)
        else:
            if k == "front" and ((x, y + 1) not in kinds_all or kinds_all[(x, y + 1)] == "rim"):
                start = 2 if left_free else 0
                for px in range(start, 16):
                    for py in range(3):
                        put(x, y + 1, px, py)
                if right_free:                      # the corner, where the foot band meets the right strip
                    for px in range(3):
                        for py in range(3):
                            put(x + 1, y + 1, px, py)
            if right_free:
                for px in range(3):
                    top = 6 + px if k == "rim" else 0  # 45 degrees, a little below the top
                    for py in range(top, 16):
                        put(x + 1, y, px, py)
    return m


def apply_shadow(kit, w, h, cells, mask):
    """darken the ground one step in its own ramp under the mask (bottom layer only), as new tiles"""
    out = list(cells)
    by_cell = {}
    for (px, py) in mask:
        by_cell.setdefault((px // 16, py // 16), set()).add((px % 16, py % 16))
    for (cx, cy), pts in by_cell.items():
        c = out[cy * w + cx]
        mid = c & 0x3FF
        e = kit.entries(mid)
        bottom = [[None] * 16 for _ in range(16)]
        for q in range(4):
            px = kit.quad_px(e[q])
            for y in range(8):
                for x in range(8):
                    bottom[(q >> 1) * 8 + y][(q & 1) * 8 + x] = (K.e_pal(e[q]), px[y][x])
        for (x, y) in pts:
            p, i = bottom[y][x]
            if p == 7 and 1 <= i <= 6:
                bottom[y][x] = (p, i + 1)
        out[cy * w + cx] = quads_from_px(kit, bottom, kit.attr(mid), top=list(e[4:])) | (c & COLL)
    return out


def sevii_c(kit, name, version=2):
    w, h, cells = sevii_b(kit, name, narrow=version)
    _, _, old = load(SEVII[name])
    kinds = shape(w, h, old)
    passable = {(i % w, i // w) for i, c in enumerate(old) if not c & 0xC00}
    cells = add_tablets(kit, w, h, cells)
    cells = apply_shadow(kit, w, h, cells, shadow_mask(kinds, passable, w, h, version))
    return w, h, cells


def delta_c(kit, name):
    w, h, cells = load(DELTA[name])
    return w, h, add_tablets(kit, w, h, cells)


# ------------------------------------------------------------------ option A: FRLG's chamber, recoloured
# FRLG palette 7 (the stone, and the floor) and 8 (the bricks; 9-12 are the same with other accents) -> two new
# palettes in slots 8 and 9 (free: no placed metatile uses them). Every colour is a vanilla Emerald one:
# greys from the Sky Pillar (General palette 0, Pacifidlog 6), sand from the Delta's palette 7 (Emerald's cave sand),
# gold from the Delta's door stone.
A_STONE = {1: (65, 74, 106), 7: (98, 98, 123), 6: (115, 115, 148), 11: (131, 131, 139), 3: (148, 148, 172),
           8: (156, 180, 222), 4: (189, 205, 230), 5: (222, 230, 238),
           10: (176, 144, 96), 9: (208, 192, 136), 14: (213, 197, 131), 13: (224, 208, 152), 12: (240, 232, 184),
           15: (0, 0, 0)}
A_WALL = {1: (72, 56, 64), 13: (90, 74, 82), 10: (131, 106, 106), 4: (128, 96, 80), 12: (164, 139, 115),
          3: (172, 148, 74), 6: (176, 144, 96), 7: (197, 172, 106), 5: (213, 189, 106), 2: (230, 222, 164),
          11: (224, 208, 152), 9: (238, 230, 139), 8: (248, 248, 224),
          14: (213, 139, 172),       # pink accent (Viapois), Secret Base 01
          15: (205, 156, 82)}        # orange accent (Weepth), General 05
# FRLG gives each chamber's back wall its own accent colour (index 14 or 15 of palettes 8-12). Palette 9 holds two of
# them; palette 11 (free) is palette 9 again with the other five in the indices the accent tiles never use (6, 9, 11,
# 14, 15), so every chamber keeps its own. Each accent tile uses one accent index only.
A_ACCENT_COLOURS = {6: (222, 222, 238),    # white (Liptoo), Sootopolis Gym 07
                    9: (148, 148, 139),    # grey (Monean), Lavaridge 08
                    11: (148, 189, 222),   # blue (Dilford), Sootopolis Gym 08
                    14: (131, 197, 98),    # green (Rixy), General 02
                    15: (222, 213, 82)}    # yellow (Scufib), Building 00
A_WALL2 = {**A_WALL, **A_ACCENT_COLOURS}
# (FRLG palette, accent index) -> (palette slot, index)
A_ACCENT = {(8, 14): (9, 14), (8, 15): (9, 15), (9, 15): (11, 15), (9, 14): (11, 14), (10, 15): (11, 6),
            (11, 15): (11, 9), (12, 15): (11, 11)}
# the Delta's walls (Monean's bricks) keep the shared cream accent the mockup showed: palette 9's own (224, 208, 152)
A_ACCENT_DELTA = {(11, 15): (9, 11)}
A_PAL = {7: 8, 5: 8, 8: 9, 9: 9, 10: 9, 11: 9, 12: 9}


def palette(d, zero=(115, 197, 164)):
    return [zero] + [d.get(i, (0, 0, 0)) for i in range(1, 16)]


class FrlgImport:
    def __init__(self, kit):
        self.kit, self.ft = kit, R.FrlgTilesets()
        kit.set_pal(8, palette(A_STONE))
        kit.set_pal(9, palette(A_WALL))
        kit.set_pal(11, palette(A_WALL2))
        self.cache = {}
        self.delta = False

    def entry(self, e):
        t, p = e & 0x3FF, e >> 12
        tile = self.ft.tile(t)
        if tile is None or (t == 0 and p == 0):
            return K.ent(0, 8)                          # blank
        px = [list(r) for r in tile]
        if e & 0x400:
            px = [list(reversed(r)) for r in px]
        if e & 0x800:
            px = list(reversed(px))
        if not any(any(r) for r in px):
            return K.ent(0, 8)
        acc = {c for r in px for c in r} & {14, 15}
        if p in (8, 9, 10, 11, 12) and acc:
            assert len(acc) == 1
            a = acc.pop()
            slot, i = (A_ACCENT_DELTA if self.delta else A_ACCENT)[(p, a)]
            px = [[i if c == a else c for c in r] for r in px]
            return self.kit.add_tile_entry(px, slot)
        return self.kit.add_tile_entry(px, A_PAL[p])

    def meta(self, fm, b):
        key = (fm, b, self.delta)
        if key not in self.cache:
            ents = [self.entry(e) for e in self.ft.entries(fm)]
            layer = (self.ft.sattr[fm - 640] >> 29) & 3 if fm >= 640 else 0
            self.cache[key] = self.kit.add_meta(ents, b | layer << 12)
        return self.cache[key]


def sevii_a(kit, imp, name):
    w, h, cells = load(SEVII[name])
    _, _, fr = R.frlg_chamber(name)
    out = []
    for c, f in zip(cells, fr):
        m = c & 0x3FF
        n = m if m == CARVING else imp.meta(f & 0x3FF, beh(kit, m))
        out.append(n | (c & COLL))
    return w, h, out


def delta_a(kit, imp, name):
    """the Delta's 2-row back walls take FRLG's bricks and pillars; everything else stays"""
    w, h, cells = load(DELTA[name])
    out = list(cells)
    imp.delta = True
    for y, a, b in tablet_runs(cells, w, h):
        for x in range(a, b + 1):
            pillar = (x - a) % 3 == 1
            for row, fm in ((y, 0x286 if pillar else 0x284), (y + 1, 0x28C if pillar else 0x287)):
                c = out[row * w + x]
                out[row * w + x] = imp.meta(fm, beh(kit, c & 0x3FF)) | (c & COLL)
    imp.delta = False
    return w, h, out


# ------------------------------------------------------------------ option D: the owner's supplied ruin pieces
SHEET = "dev_scripts/supplied_art/sevii_tilesets_2026-12-25/sheet3_cliffs_ruins.png"


def sheet3():
    try:
        b = open(f"{R.ROOT}/{SHEET}", "rb").read()
    except OSError:
        b = subprocess.run(["git", "-C", R.ROOT, "show", f"origin/dev:{SHEET}"], capture_output=True, check=True).stdout
    return Image.open(io.BytesIO(b)).convert("RGB")


WHITE = (255, 255, 255)
# every colour of the pieces used, moved 1:1 onto its nearest vanilla Emerald colour (source palette in the comment);
# light-to-dark order checked by order_kept()
D_COLOURS = {
    # the teal stone: vanilla Emerald has no dark teal ramp (its darks are navy), so it goes onto the slate of
    # Slateport 12 / the Sootopolis Gym, one hue all the way down, close to the Sky Pillar grey A uses
    (32, 48, 56): (40, 48, 88),        # Slateport 12
    (40, 72, 80): (57, 65, 98),        # Sootopolis Gym 07
    (48, 88, 88): (64, 72, 104),       # Slateport 12
    (56, 104, 96): (74, 98, 123),      # Sootopolis Gym 09 (kept darker than the grey edge line below)
    (96, 96, 120): (98, 98, 123),      # General 00 (Sky Pillar grey)
    (128, 128, 136): (131, 131, 139),  # General 03
    (114, 113, 132): (115, 115, 131),  # Battle Frontier 07
    (145, 147, 158): (148, 148, 156),  # Secret Base 03
    (154, 153, 172): (156, 156, 172),  # Mossdeep Gym 06
    (170, 169, 188): (172, 172, 180),  # Lab 10
    (194, 193, 212): (189, 189, 205),  # Sootopolis Gym 07
    (111, 148, 120): (115, 148, 131),  # Lilycove Museum 08
    (135, 172, 144): (131, 164, 148),  # Inside Ship 08
    (154, 204, 156): (148, 197, 156),  # Shop 11
}
D_SLOT = 8
# 16 x 16 cells of the sheet (x, y in pixels) with what they are: kind, and whether the wall goes on left, right, up, down
FRAME = (96, 704)                      # the hollow block, 6 x 6 cells
BAR = (96, 800)                        # the short bar, 4 x 2 cells
POST = (208, 704)                      # the one-cell post, 1 x 2 cells
D_FLOOR, D_FLOOR_MOSS = (144, 304), (176, 336)


def d_library():
    lib = []
    def add(x, y, k, L, Rt, U, D):
        lib.append(((x, y), k, L, Rt, U, D))
    fx, fy = FRAME
    for cx in range(6):
        L, Rt = cx > 0, cx < 5
        add(fx + cx * 16, fy, "rim", L, Rt, False, True)
        if 0 < cx < 5:
            add(fx + cx * 16, fy + 16, "front", True, True, True, False)
            add(fx + cx * 16, fy + 64, "rim", True, True, False, True)
            add(fx + cx * 16, fy + 80, "front", True, True, True, False)
    for cx, side in ((0, (False, True)), (5, (True, False))):
        add(fx + cx * 16, fy + 16, "body", side[0], side[1], True, True)
        add(fx + cx * 16, fy + 32, "body", False, False, True, True)
        add(fx + cx * 16, fy + 48, "body", False, False, True, True)
        add(fx + cx * 16, fy + 64, "body", side[0], side[1], True, True)
        add(fx + cx * 16, fy + 80, "front", side[0], side[1], True, False)
    bx, by = BAR
    for cx in range(4):
        L, Rt = cx > 0, cx < 3
        add(bx + cx * 16, by, "rim", L, Rt, False, True)
        add(bx + cx * 16, by + 16, "front", L, Rt, True, False)
    px, py = POST
    add(px, py, "rim", False, False, False, True)
    add(px, py + 16, "front", False, False, True, False)
    return lib


class Supplied:
    def __init__(self, kit):
        self.kit, self.im = kit, sheet3()
        cols = list(D_COLOURS)
        self.index = {c: i + 1 for i, c in enumerate(cols)}
        kit.set_pal(D_SLOT, [(115, 197, 164)] + [D_COLOURS[c] for c in cols])
        self.lib = d_library()
        self.misses = []
        self.cache = {}

    def patch(self, x, y):
        px = self.im.load()
        return [[self.index.get(px[x + i, y + j], 0) if px[x + i, y + j] != WHITE else 0 for i in range(8)]
                for j in range(8)]

    def unmapped(self, boxes):
        px = self.im.load()
        return {px[x + i, y + j] for (x, y, w, h) in boxes for i in range(w) for j in range(h)} - set(D_COLOURS) - {WHITE}

    def quad(self, k, q, flag_h, flag_v, rev=False):
        qx, qy = q & 1, q >> 1
        def find(match):
            for (sx, sy), kk, L, Rt, U, D in (reversed(self.lib) if rev else self.lib):
                fh = L if qx == 0 else Rt
                fv = U if qy == 0 else D
                if match(kk, fh, fv):
                    return sx + qx * 8, sy + qy * 8
        hit = find(lambda kk, fh, fv: kk == k and fh == flag_h and fv == flag_v) or \
            find(lambda kk, fh, fv: kk == k and fh == flag_h)
        if hit is None:
            hit = find(lambda kk, fh, fv: fh == flag_h and fv == flag_v)
            self.misses.append((k, q, flag_h, flag_v))
        return hit

    def floor_entries(self, b):
        x, y = D_FLOOR_MOSS if b == 0x08 else D_FLOOR
        return [self.kit.add_tile_entry(self.patch(x + (q & 1) * 8, y + (q >> 1) * 8), D_SLOT) for q in range(4)]

    def floor(self, b):
        key = ("floor", b)
        if key not in self.cache:
            self.cache[key] = self.kit.add_meta(self.floor_entries(b) + [0] * 4, b)
        return self.cache[key]

    def wall(self, kinds, x, y, b, right_edge=False):
        """right_edge: a post on the map's east edge takes the block's east side, its shadow falling inside the room"""
        k = kinds[(x, y)]
        L, Rt, U, D = flags(kinds, x, y)
        key = ("wall", k, L, Rt, U, D, b, right_edge)
        if key not in self.cache:
            top = []
            for q in range(4):
                fh = L if q & 1 == 0 else Rt
                fv = U if q >> 1 == 0 else D
                sx, sy = self.quad(k, q, fh, fv, rev=right_edge and k == "body" and not L)
                top.append(self.kit.add_tile_entry(self.patch(sx, sy), D_SLOT))
            layer = K.NORMAL if k == "rim" else K.COVERED
            self.cache[key] = self.kit.add_meta(self.floor_entries(b) + top, b | layer << 12)
        return self.cache[key]


def frame_kinds(w, h, kinds):
    """D's frame: a long wall across the back (rows 0-1), posts down both sides, the south wall's top along the bottom"""
    k = dict(kinds)
    for x in range(0, w):
        k[(x, 0)] = "rim"
        k[(x, 1)] = "front" if 0 < x < w - 1 else "body"
        k[(x, h - 1)] = "rim"
    for y in range(2, h - 1):
        k[(0, y)] = "body"
        k[(w - 1, y)] = "body"
    return k


def sevii_d(kit, sup, name):
    w, h, cells = load(SEVII[name])
    kinds = frame_kinds(w, h, shape(w, h, cells))
    out = []
    for i, c in enumerate(cells):
        x, y = i % w, i // w
        m, b = c & 0x3FF, beh(kit, c & 0x3FF)
        if m == CARVING:
            n = m
        elif m == 0x23C:
            n = with_beh(kit, sup.floor(0), b)
        elif y == h - 1 and w // 2 - 1 <= x <= w // 2 + 1:
            n = sup.floor(0)                         # the opening below the exit
            n = with_beh(kit, n, b)
        elif (x, y) in kinds:
            n = sup.wall(kinds, x, y, b, right_edge=x == w - 1)
        else:
            n = sup.floor(b)
        out.append(n | (c & COLL))
    return w, h, out


def delta_d(kit, sup, name):
    """the Delta: its back walls become the supplied wall, its floors the supplied floor; the cave-rock sides and every
    approved piece stay"""
    w, h, cells = load(DELTA[name])
    kinds = {}
    for y, a, b in tablet_runs(cells, w, h):
        for x in range(a, b + 1):
            kinds[(x, y)] = "rim"
            kinds[(x, y + 1)] = "front"
    out = []
    for i, c in enumerate(cells):
        x, y = i % w, i // w
        m, b = c & 0x3FF, beh(kit, c & 0x3FF)
        if (x, y) in kinds:
            n = sup.wall(kinds, x, y, b)
        elif m in (FLOOR, FLOOR_ENC) and not c & 0xC00:
            n = sup.floor(b)
        else:
            n = m
        out.append(n | (c & COLL))
    return w, h, out


def order_kept(mapping):
    """pairs of source colours whose light/dark order the mapping swaps (should be empty)"""
    lum = lambda c: 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]
    bad = []
    src = list(mapping)
    for a in src:
        for b in src:
            if lum(a) + 6 < lum(b) and lum(mapping[a]) > lum(mapping[b]):
                bad.append((a, b))
    return bad
