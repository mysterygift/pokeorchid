"""Plumbing for gTileset_ChanguCargo, gTileset_ChanguTower and gTileset_ChanguBase: palettes, the list of pieces, and the packer (pieces -> 8x8 tiles and
metatiles). The drawings live in art_cargo.py, art_tower.py
and art_base.py; install.py writes the tilesets, lay_maps.py the rooms."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
for d in ("tile_depth", "airport_tileset", "rail_tileset"):
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts", d))
import art as airport  # noqa: E402  (the airport set's canvas)
import depth  # noqa: E402,F401


class Art(airport.Art):
    def put(self, x, y, c):                     # chains, like rect()
        super().put(x, y, c)
        return self


class C:
    """every colour, by name"""
    # cargo shell: the airfield's tarmac and paint (exact), pale ribbed steel, an orange band
    FH, F, FS, G7 = (164, 156, 164), (123, 131, 156), (98, 98, 123), (65, 74, 106)
    Y, YD, VO = (248, 208, 88), (200, 144, 56), (48, 48, 72)
    WH, W, WD, WX = (240, 240, 240), (216, 216, 224), (184, 184, 200), (144, 144, 168)
    OR, OD, WHITE = (232, 128, 56), (176, 80, 48), (248, 248, 248)
    # cargo goods: the airfield crates (exact), cardboard, rack blue and orange-red
    TL, T, TD, MV = (222, 205, 148), (172, 164, 106), (139, 115, 74), (148, 139, 164)
    G1, G2 = (0, 213, 156), (65, 164, 115)
    KD, K, KL = (168, 120, 88), (208, 160, 112), (240, 208, 160)
    R, RD, B = (224, 96, 56), (160, 56, 48), (80, 128, 184)
    # machines: steel, belt rubber (exact), orange, blue
    IN, SD, SM, SL, SH = (64, 64, 88), (112, 120, 144), (152, 160, 176), (192, 200, 208), (216, 216, 248)
    U1, U2, U3 = (56, 48, 48), (96, 80, 72), (176, 176, 160)
    OL, O, OX, BL, BM = (248, 168, 88), (224, 112, 48), (160, 72, 48), (112, 160, 216), (64, 104, 168)
    # tower shell: sea-blue carpet, cool pale panelling, teal band
    PH, P, PL, PS = (88, 136, 152), (72, 112, 136), (56, 96, 120), (56, 80, 112)
    NH, NL, NM, ND, NK = (232, 240, 248), (200, 208, 224), (160, 168, 192), (112, 120, 152), (64, 72, 104)
    TE, TX, LN, LD = (72, 184, 176), (40, 120, 128), (184, 192, 208), (168, 176, 192)
    # machines and desks: gTileset_Facility's own greys and lilacs (exact), so its bin can be used as it is
    AD, A, AG, AL, AH = (96, 96, 120), (136, 144, 160), (168, 176, 184), (160, 168, 216), (208, 216, 240)
    SC, GD, GR = (48, 64, 80), (48, 128, 104), (88, 208, 136)
    # the Oceanic Museum's stair arch (exact)
    M4, M5, M6, M7, M8 = (200, 200, 200), (160, 160, 160), (120, 120, 120), (80, 80, 80), (40, 64, 88)
    AB, RE, CY, BB = (248, 184, 72), (232, 80, 72), (104, 200, 232), (56, 112, 176)
    # the view from the cab
    S1, S2, S3 = (112, 176, 240), (152, 208, 248), (208, 232, 248)
    GA, GB, RW = (120, 192, 120), (88, 160, 104), (136, 144, 160)
    M1, M2, M3 = (0, 72, 104), (8, 96, 128), (64, 64, 64)                # the exit mat (exact)
    # tower furniture: coral chairs, oak, leaves
    VD, V, VL = (152, 56, 64), (216, 88, 80), (248, 144, 120)
    ED, E, EL, EH = (112, 72, 64), (168, 112, 72), (208, 160, 104), (240, 208, 152)
    LX, LF, LL = (40, 104, 72), (72, 160, 88), (144, 216, 120)

    # hidden base: gunmetal plates, cut rock, steel panels, a blue glow
    QH, Q, QL, QV = (112, 112, 136), (88, 88, 112), (72, 72, 96), (32, 32, 48)
    N1, N2, N3 = (128, 104, 104), (96, 80, 88), (72, 56, 72)
    Z1, Z2, Z3, Z4 = (200, 208, 216), (160, 168, 184), (128, 136, 152), (96, 104, 128)
    GW, GX = (120, 232, 240), (48, 144, 192)


PALETTES = {
    6: [C.FH, C.F, C.FS, C.G7, C.Y, C.YD, C.VO, C.WH, C.W, C.WD, C.WX, C.OR, C.OD, C.WHITE, C.IN],
    7: [C.FS, C.G7, C.TL, C.T, C.TD, C.MV, C.G1, C.G2, C.KD, C.K, C.KL, C.WHITE, C.R, C.RD, C.B],
    8: [C.FS, C.IN, C.SD, C.SM, C.SL, C.SH, C.U1, C.U2, C.U3, C.OL, C.O, C.OX, C.BL, C.BM, C.Y],
    9: [C.PH, C.P, C.PL, C.PS, C.NH, C.NL, C.NM, C.ND, C.NK, C.TE, C.TX, C.LN, C.LD, C.Y, C.WHITE],
    10: [C.PS, C.NK, C.AD, C.A, C.AG, C.AL, C.AH, C.SC, C.GD, C.GR, C.AB, C.RE, C.CY, C.BB, C.WHITE],
    11: [C.NK, C.ND, C.NM, C.NL, C.NH, C.S1, C.S2, C.S3, C.WHITE, C.GA, C.GB, C.RW, C.M1, C.M2, C.M3],
    12: [C.PS, C.NK, C.VD, C.V, C.VL, C.ED, C.E, C.EL, C.EH, C.LX, C.LF, C.LL, C.ND, C.NL, C.WHITE],
}
CARGO = {**{n: PALETTES[n] for n in (6, 7, 8)}, 11: [C.M1, C.M2, C.M3]}    # 9, 10 and 12 are free
BASE = [C.QH, C.Q, C.QL, C.QV, C.N1, C.N2, C.N3, C.Z1, C.Z2, C.Z3, C.Z4, C.GW, C.GX, C.Y]

def cast(pal, shadow):
    """the same palette for things standing on another floor: only the shadow's colour changes"""
    return [shadow if c in (C.FS, C.PS) else c for c in pal]


TOWER = {7: [C.M4, C.M5, C.M6, C.M7, C.M8], 8: cast(PALETTES[12], C.NM), **{n: PALETTES[n] for n in (9, 10, 11, 12)}}    # 6 is free
HIDDEN = {6: BASE, **{n: cast(PALETTES[n], C.QL) for n in (7, 8, 10, 12)}}                   # 9 and 11 are free
BACKDROP = (64, 64, 88)                      # index 0 of every palette (never shown)
assert all(len(p) == len(set(p)) <= 15 for s in (CARGO, TOWER, HIDDEN) for p in s.values())
NAMES = {v: k for k, v in vars(C).items() if isinstance(v, tuple)}


class Piece:
    def __init__(self, name, art, floor=None, solid=True, over=0, group="", note=""):
        """floor: name of the floor piece under it (None = the art is the whole cell). solid: True, False or a string
        of # and . per cell. over: how many rows, from the top, draw over people."""
        assert art.w % 16 == 0 and art.h % 16 == 0, (name, art.w, art.h)
        self.name, self.art, self.floor, self.solid, self.over, self.group, self.note = \
            name, art, floor, solid, over, group, note
        self.w, self.h = art.w // 16, art.h // 16
        self.ids = None


def cut(art, tx, ty):
    return tuple(tuple(art.px[ty * 8 + y][tx * 8 + x] for x in range(8)) for y in range(8))


class Pack:
    """tiles: index 0 is the empty one. clash: 8x8 squares whose colours fit no palette"""

    def __init__(self, pals):
        self.pals = pals
        self.tiles, self.where, self.clash, self.metas, self.meta_at = [], {}, [], [], {}
        self.tile(((0,) * 8,) * 8)
        self.pieces = {}

    def tile(self, t):
        for hf, vf in ((0, 0), (1, 0), (0, 1), (1, 1)):
            v = tuple(r[::-1] if hf else r for r in (t[::-1] if vf else t))
            if v in self.where:
                return self.where[v] | hf << 10 | vf << 11
        self.where[t] = len(self.tiles)
        self.tiles.append(t)
        return self.where[t]

    def entry(self, px, label):
        cols = {c for r in px for c in r if c is not None}
        if not cols:
            return 0
        fits = [p for p, pal in self.pals.items() if cols <= set(pal)]
        if not fits:
            best = min(self.pals, key=lambda p: len(cols - set(self.pals[p])))
            self.clash.append((label, best, [NAMES.get(c, c) for c in cols - set(self.pals[best])]))
            return 0
        out = None                              # the palette that reuses an existing tile, else the first
        for p in fits:
            pal = self.pals[p]
            t = tuple(tuple(0 if c is None else pal.index(c) + 1 for c in r) for r in px)
            n = len(self.tiles)
            e = self.tile(t)
            if len(self.tiles) == n:
                return e | p << 12
            self.tiles.pop(), self.where.pop(t)
            out = out or (t, p)
        return self.tile(out[0]) | out[1] << 12

    def add(self, piece):
        self.pieces[piece.name] = piece
        piece.ids = []
        for cy in range(piece.h):
            row = []
            for cx in range(piece.w):
                top = [self.entry(cut(piece.art, cx * 2 + i, cy * 2 + j), "%s %d,%d" % (piece.name, cx * 2 + i, cy * 2 + j))
                       for j in range(2) for i in range(2)]
                under = None
                if piece.floor:                 # a floor or wall piece; bigger ones repeat. A list: one per row
                    f, fy = (piece.floor, cy) if isinstance(piece.floor, str) else piece.floor[min(cy, len(piece.floor) - 1)]
                    ids = self.pieces[f].ids
                    under = self.metas[ids[fy % len(ids)][cx % len(ids[0])]][0][:4]
                if under is None:               # whole cell: opaque, so it goes in the bottom layer
                    cell, layer = top + [0] * 4, 1
                elif not any(top):
                    cell, layer = list(under) + [0] * 4, 1
                else:
                    cell, layer = list(under) + top, 0 if cy < piece.over else 1
                key = (tuple(cell), layer)
                if key not in self.meta_at:
                    self.meta_at[key] = len(self.metas)
                    self.metas.append((cell, layer))
                row.append(self.meta_at[key])
            piece.ids.append(row)
        return self

    def colour(self, e, x, y):
        t, p = self.tiles[e & 1023], e >> 12
        v = t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x]
        return self.pals[p][v - 1] if v else None

    def draw(self, img, m, ox, oy):
        cell, _ = self.metas[m]
        px = img.load()
        for k, e in enumerate(cell):
            if k >= 4 and not e & 1023:
                continue
            for y in range(8):
                for x in range(8):
                    c = self.colour(e, x, y) if e & 1023 else None
                    if c:
                        X, Y = ox + (k % 2) * 8 + x, oy + (k // 2 % 2) * 8 + y
                        if 0 <= X < img.width and 0 <= Y < img.height:
                            px[X, Y] = c
