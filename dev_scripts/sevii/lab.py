"""S10: Faba's laboratory under the strait between Six and Seven Island, drawn in Emerald's own lab pieces (the Weather Institute's, gTileset_Lab).
Nothing new is drawn. The hall has a stair at each end, up to the Dotted Hole on Six and the quarry on Seven; the machine room is through the mat.

usage: .venv/bin/python -B dev_scripts/sevii/lab.py [picture.png]      writes the two layouts
"""
import json, struct, sys
import kit as K
C = 0x400                                                                # collision
# from LAYOUT_ROUTE119_WEATHER_INSTITUTE_1F and HOLON_RESEARCH_TOWER_2F, as they are
WALL, FACE, BASE, LIT, FLOOR, EDGE = 0x25F | C, 0x267 | C, 0x27A, 0x26A, 0x252, 0x272
WARM = 0x24E                                                             # the floor the domes were drawn on
STAIR = [[0x27C | C, 0x27D | C, 0x27E | C], [0x284 | C, 0x285, 0x286 | C], [0x28C, 0x28D, 0x28E]]
BOOKS = [[0x22C | C, 0x22D | C], [0x234 | C, 0x235 | C]]
PC = [[0x288 | C, 0x289 | C], [0x290 | C, 0x291 | C], [0x298, 0x299]]
DESK = [[0x25E, 0x253 | C, 0x254 | C, 0x256], [FLOOR, 0x28A | C, 0x28B | C, FLOOR]]
UNIT = [[0x264 | C, 0x265 | C], [0x253 | C, 0x254 | C], [0x28A | C, 0x28B | C]]
DOME = [[0x214 | C, 0x215 | C], [0x21C | C, 0x21D | C]]                # the Weather Institute's machine
POT, MAT = 0x25D | C, [0x206, 0x207]
PILLAR = [0x273 | C, 0x270 | C, 0x278 | C, 0x280]                          # a partition's end, top to bottom


class Room:
    def __init__(s, w, h):
        s.w, s.h = w, h; s.g = [[FLOOR] * w for _ in range(h)]
        for x in range(w): s.g[0][x], s.g[1][x], s.g[2][x] = WALL, FACE, BASE
        s.g[2][0] = LIT
        for y in range(3, h): s.g[y][0] = EDGE

    def put(s, x, y, piece):
        for j, r in enumerate(piece):
            for i, v in enumerate(r):
                if v is not None: s.g[y + j][x + i] = v

    def partition(s, y, gaps):
        """a wall across the room at rows y and y+1, open where gaps says, with a pillar at each side of an opening"""
        for x in range(s.w):
            if any(a <= x <= b for a, b in gaps): continue
            s.g[y][x], s.g[y + 1][x], s.g[y + 2][x] = WALL, FACE, BASE
        for a, b in gaps:
            for x in (a - 1, b + 1):
                if 0 <= x < s.w:
                    for j, v in enumerate(PILLAR): s.g[y - 1 + j][x] = v

    def warm(s, y0):
        for y in range(y0, s.h):
            for x in range(s.w):
                if s.g[y][x] == FLOOR: s.g[y][x] = WARM

    def cells(s): return [v | (0x3000 if not v & C else 0) for r in s.g for v in r]


def hall():
    r = Room(26, 14)
    r.put(1, 0, STAIR); r.put(22, 0, STAIR)                              # up to the Dotted Hole, and up to the quarry
    r.put(5, 0, PC); r.put(8, 1, BOOKS); r.put(10, 1, BOOKS); r.put(14, 1, BOOKS); r.put(16, 1, BOOKS); r.put(19, 0, PC)
    r.put(4, 4, DESK); r.put(18, 4, DESK); r.put(9, 4, DESK); r.put(13, 4, DESK)
    r.partition(8, [(12, 13)])
    r.warm(11); r.put(2, 11, DOME); r.put(22, 11, DOME); r.put(6, 11, UNIT[1:]); r.put(18, 11, UNIT[1:])
    r.g[13][11], r.g[13][14] = POT, POT; r.put(12, 13, [MAT])
    return r


def machine():
    """Faba's machine: three of the Institute's domes, the middle one with a desk of screens before it"""
    r = Room(20, 13)
    for x in (2, 4, 14, 16): r.put(x, 1, BOOKS)
    r.put(6, 3, DOME); r.put(9, 2, DOME); r.put(12, 3, DOME); r.put(9, 4, UNIT[1:])
    r.put(3, 7, DESK); r.put(13, 7, DESK)
    r.warm(3); r.g[12][8], r.g[12][11] = POT, POT; r.put(9, 12, [MAT])
    return r


def main():
    wi = json.load(open(K.P('data/layouts/layouts.json')))['layouts']; border = [l for l in wi if l.get('id') == 'LAYOUT_ROUTE119_WEATHER_INSTITUTE_1F'][0]['border_filepath']
    border = list(struct.unpack('<4H', open(K.P(border), 'rb').read()))
    out = []
    for name, r in (('SeviiLab', hall()), ('SeviiLab_Machine', machine())):
        K.layout(name, r.cells(), r.w, 'gTileset_Building', 'gTileset_Lab', border); out.append((name, r))
    if len(sys.argv) > 1:
        sys.path.insert(0, K.P('dev_scripts/sevii')); import sv
        from PIL import Image
        t = sv.Tiles('lab', 'building'); ims = [sv.draw([[v & 1023 for v in row] for row in r.g], t) for _, r in out]
        o = Image.new('RGB', (sum(i.width + 16 for i in ims), max(i.height for i in ims)), (30, 30, 36)); x = 0
        for i in ims: o.paste(i.convert('RGB'), (x, 0)); x += i.width + 16
        o.save(sys.argv[1])


if __name__ == '__main__': main()
