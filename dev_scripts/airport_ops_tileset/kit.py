"""Plumbing for gTileset_ChanguAirportOps: palettes, the list of pieces, and the packer (pieces -> 8x8 tiles and
metatiles). The drawings live in art_cargo.py and art_tower.py. Nothing here writes to data/."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
for d in ("tile_depth", "airport_tileset", "rail_tileset"):
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts", d))
from art import Art, numeral  # noqa: E402,F401  (the airport set's canvas and painted numerals)
import depth  # noqa: E402,F401


class C:
    """every colour, by name"""
    # cargo shell: warm concrete, pale ribbed cladding, safety yellow
    FH, F, FL, FS = (208, 200, 184), (184, 176, 160), (168, 160, 144), (144, 136, 128)
    Y, YD, CH, CL = (248, 200, 56), (200, 144, 40), (72, 72, 88), (104, 104, 120)
    WH, W, WD, WX = (240, 240, 232), (216, 216, 208), (184, 184, 184), (144, 144, 152)
    OR, OD = (232, 128, 56), (176, 80, 48)
    WHITE = (248, 248, 248)
    # cargo goods: timber, cardboard, rack blue and red
    BK, TD, T, TL = (88, 56, 56), (136, 88, 56), (184, 128, 72), (224, 176, 104)
    KD, K, KL = (176, 136, 96), (208, 168, 120), (240, 208, 160)
    R, RD, G, B, BD, SM = (224, 96, 56), (160, 56, 48), (88, 168, 104), (80, 136, 200), (56, 88, 144), (152, 160, 176)
    # cargo machines: steel, orange, blue
    IN, SD, SL, SH, RU = (64, 64, 88), (112, 120, 144), (192, 200, 208), (232, 240, 240), (88, 88, 104)
    OL, O, OX, BL, BM = (248, 168, 88), (224, 112, 48), (160, 72, 48), (112, 160, 216), (64, 104, 168)
    LG = (88, 216, 120)
    # tower shell: indigo carpet, cool pale panelling, teal band
    PH, P, PL, PS = (96, 112, 152), (80, 96, 136), (64, 80, 120), (48, 64, 104)
    NH, NL, NM, ND, NK = (232, 240, 248), (200, 208, 224), (160, 168, 192), (112, 120, 152), (56, 56, 88)
    TE, TX, LN, LD, AM = (72, 184, 176), (40, 120, 128), (184, 192, 208), (168, 176, 192), (248, 208, 88)
    # tower consoles
    AD, A, AL, AH = (72, 72, 104), (104, 104, 136), (144, 152, 176), (192, 200, 216)
    SC, GD, GR, GL = (24, 48, 56), (32, 112, 88), (72, 208, 128), (176, 248, 176)
    AB, RE, CY, BB = (248, 184, 72), (232, 80, 72), (104, 200, 232), (56, 112, 176)
    # the view from the cab
    S1, S2, S3 = (112, 176, 240), (152, 208, 248), (208, 232, 248)
    GA, GB, RW, RX = (120, 192, 120), (88, 160, 104), (136, 144, 160), (112, 120, 136)
    # tower furniture: coral chairs, oak, leaves
    VD, V, VL = (152, 56, 64), (216, 88, 80), (248, 144, 120)
    ED, E, EL, EH = (112, 72, 64), (168, 112, 72), (208, 160, 104), (240, 208, 152)
    LX, LF, LL = (40, 104, 72), (72, 160, 88), (144, 216, 120)


PALETTES = {
    6: [C.FH, C.F, C.FL, C.FS, C.Y, C.YD, C.CH, C.CL, C.WH, C.W, C.WD, C.WX, C.OR, C.OD, C.WHITE],
    7: [C.FS, C.BK, C.TD, C.T, C.TL, C.KD, C.K, C.KL, C.WHITE, C.R, C.RD, C.G, C.B, C.BD, C.SM],
    8: [C.FS, C.IN, C.SD, C.SM, C.SL, C.SH, C.RU, C.OL, C.O, C.OX, C.BL, C.BM, C.Y, C.YD, C.LG],
    9: [C.PH, C.P, C.PL, C.PS, C.NH, C.NL, C.NM, C.ND, C.NK, C.TE, C.TX, C.LN, C.LD, C.AM, C.WHITE],
    10: [C.PS, C.NK, C.AD, C.A, C.AL, C.AH, C.SC, C.GD, C.GR, C.GL, C.AB, C.RE, C.CY, C.BB, C.WHITE],
    11: [C.NK, C.ND, C.NM, C.NL, C.NH, C.S1, C.S2, C.S3, C.WHITE, C.GA, C.GB, C.RW, C.RX, C.TE, C.TX],
    12: [C.PS, C.NK, C.VD, C.V, C.VL, C.ED, C.E, C.EL, C.EH, C.LX, C.LF, C.LL, C.ND, C.NL, C.WHITE],
}
BACKDROP = (64, 64, 88)                      # index 0 of every palette (never shown)
assert all(len(p) == 15 == len(set(p)) for p in PALETTES.values())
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

    def __init__(self):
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
        fits = [p for p, pal in PALETTES.items() if cols <= set(pal)]
        if not fits:
            best = min(PALETTES, key=lambda p: len(cols - set(PALETTES[p])))
            self.clash.append((label, best, [NAMES.get(c, c) for c in cols - set(PALETTES[best])]))
            return 0
        out = None                              # the palette that reuses an existing tile, else the first
        for p in fits:
            pal = PALETTES[p]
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
                under = self.metas[self.pieces[piece.floor].ids[0][0]][0] if piece.floor else None
                if under and piece.floor and self.pieces[piece.floor].floor:
                    under = self.metas[self.pieces[piece.floor].ids[0][0]][0]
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
        return PALETTES[p][v - 1] if v else None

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
