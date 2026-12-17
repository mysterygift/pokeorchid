"""One Island's Net Center gets its old network machine back (S1).

FireRed's One Island Center had the machine that runs on the Ruby and the Sapphire, and the League's story needs it. The room is today's
Pokémon Center with eight more squares on the right, so nothing in it moves. The machine is FireRed's own art, tile for tile, with its own
palette. It goes at the end of the OrchidCentre set, in a palette that set didn't use.

Run once, on a clean tileset: it stops if the machine's already there.   .venv/bin/python -B dev_scripts/sevii/net_center.py
"""
import json, os, struct, subprocess, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [os.path.join(ROOT, 'dev_scripts', p) for p in ('voyages/sevii', 'rail_tileset')]
import frlg_ref as R                                                  # noqa: E402
import tsio                                                           # noqa: E402

D = os.path.join(ROOT, 'data/tilesets/secondary/orchid_centre')
W, H, MX, MY, MW, MH = 22, 10, 15, 1, 6, 5                              # the room, and where the machine goes
WALL, WALL_FOOT, SKIRT, FLOOR, SHADE, SHADE_END = 0x201, 0x20E, 0x217, 0x221, 0x22C, 0x22D
PLANT, STOOL = (0x20A, 0x216), 0x259
PAL, FIRST = 11, 512
# the League's book, open on the stool (palette 9, drawn over the stool's own pixels; '.' leaves the stool)
BOOK = '''
................
..11111..11111..
.12222311322221.
.12ff2233222ff1.
.12222233222221.
.12fff233222ff1.
.18222233222281.
.18888811888881.
.b1111111111111.
..bbbccccccccd..
'''.split()


def machine():
    """its 30 squares: four tiles each, as 8x8 lists of palette indices"""
    R.DIRS['gTileset_PokemonCenterFrlg'] = 'secondary/pokemon_center_frlg'
    P, Q = R.FTileset('gTileset_BuildingFrlg'), R.FTileset('gTileset_PokemonCenterFrlg')
    v = struct.unpack('<209H', R._git('data/layouts/OneIsland_PokemonCenter_1F_Frlg/map.bin'))
    out = []
    for y in range(MH):
        for x in range(MW):
            q = []
            for e in Q.meta[(v[(y + 1) * 19 + 12 + x] & 1023) - 640][4:]:
                t = e & 1023
                assert e == 0 or e >> 12 == PAL
                ts, t = (P, t) if t < 640 else (Q, t - 640)
                ox, oy = t % ts.w * 8, t // ts.w * 8
                q.append([[ts.px[ox + (7 - i if e & 1024 else i), oy + (7 - j if e & 2048 else j)] & 15 for i in range(8)] for j in range(8)])
            out.append(q)
    return out, Q.pals[PAL]


def main():
    s = tsio.Tileset('secondary/orchid_centre')
    assert len(s.metatiles) == 92, 'the machine is in already'
    n0 = 224                                                          # tiles in the set before this
    tiles, look, metas = [], {}, []

    def key(t): return tuple(map(tuple, t))

    def flips(t): return {0: t, 1024: [r[::-1] for r in t], 2048: t[::-1], 3072: [r[::-1] for r in t[::-1]]}

    cells, pal = machine()
    p = tsio.Pair('primary/building', 'secondary/orchid_centre')
    for k, q in enumerate(cells):
        y = MY + k // MW
        under = p.meta(WALL_FOOT if y == 1 else SKIRT if y == 2 else FLOOR)[:4]
        top = []
        for t in q:
            if not any(map(any, t)):
                top.append(0)
                continue
            if key(t) not in look:
                for f, u in flips(t).items():
                    look.setdefault(key(u), (FIRST + n0 + len(tiles)) | f)
                tiles.append(t)
            top.append(look[key(t)] | PAL << 12)
        metas.append(tuple(under) + tuple(top))
    metas.append(p.meta(FLOOR)[:4] + p.meta(0x247)[4:])               # the corner plant, off the old chair's shadow
    metas.append(p.meta(0x247)[:4] + (0, 0, 0, 0))                    # and that shadow, without the plant
    q = []                                                            # the book: four new tiles on the stool's own floor
    for i, e in enumerate(p.meta(STOOL)[4:]):
        t = [list(r) for r in flips(p.tile(e & 1023))[e & 3072]]
        for y in range(8):
            for x in range(8):
                r = i // 2 * 8 + y
                c = BOOK[r][i % 2 * 8 + x] if r < len(BOOK) else '.'
                if c != '.': t[y][x] = int(c, 16)
        q.append(FIRST + n0 + len(tiles) | e & 0xF000)
        tiles.append(t)
    metas.append(p.meta(STOOL)[:4] + tuple(q))
    # tiles.png, a row of 16 at a time
    im = Image.open(os.path.join(D, 'tiles.png'))
    rows = (n0 + len(tiles) + 15) // 16
    new = Image.new('P', (128, rows * 8), 0); new.putpalette(im.getpalette()); new.paste(im, (0, 0))
    px = new.load()
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[(n0 + i) % 16 * 8 + x, (n0 + i) // 16 * 8 + y] = t[y][x]
    new.save(os.path.join(D, 'tiles.png'), bits=4)
    with open(os.path.join(D, 'metatiles.bin'), 'ab') as f:
        for m in metas: f.write(struct.pack('<8H', *m))
    with open(os.path.join(D, 'metatile_attributes.bin'), 'ab') as f:
        f.write(struct.pack('<H', 0x1000) * len(metas))
    with open(os.path.join(D, 'palettes', '%02d.pal' % PAL), 'w', newline='') as f:
        f.write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in pal))
    # the room
    old = struct.unpack('<140H', open(os.path.join(ROOT, 'data/layouts/PokemonCenter_1F/map.bin'), 'rb').read())
    solid = lambda m: m | 0x400                                       # noqa: E731
    walk = lambda m: m | 0x3000                                       # noqa: E731
    floor_walk = [c for c in old if c & 1023 == FLOOR][0]
    top_solid = [c for c in old if c & 1023 == WALL][0]
    g = [[0] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            if x < 14: g[y][x] = old[y * 14 + x]
            elif y < 2: g[y][x] = top_solid & ~1023 | (WALL, WALL_FOOT)[y]
            else: g[y][x] = floor_walk & ~1023 | (SKIRT if y == 2 else FLOOR)
    for y in (8, 9):                                                  # the plant in the old corner moves to the new one
        g[y][21], g[y][13] = g[y][13], floor_walk
    g[8][21] = g[8][21] & ~1023 | (FIRST + 92 + MW * MH); g[8][13] = floor_walk & ~1023 | (FIRST + 93 + MW * MH)
    for y in (1, 2): g[y][21] = top_solid & ~1023 | PLANT[y - 1]
    for k in range(MW * MH): g[MY + k // MW][MX + k % MW] = top_solid & ~1023 | (FIRST + 92 + k)
    for x in range(MX, MX + MW): g[MY + MH][x] = floor_walk & ~1023 | SHADE
    g[MY + MH][MX + MW] = floor_walk & ~1023 | SHADE_END
    g[5][14] = top_solid & ~1023 | (FIRST + 94 + MW * MH)             # the League's book is on it
    d = os.path.join(ROOT, 'data/layouts/OneIsland_PokemonCenter_1F'); os.makedirs(d, exist_ok=True)
    open(os.path.join(d, 'map.bin'), 'wb').write(struct.pack('<%dH' % (W * H), *sum(g, [])))
    open(os.path.join(d, 'border.bin'), 'wb').write(open(os.path.join(ROOT, 'data/layouts/PokemonCenter_1F/border.bin'), 'rb').read())
    f = os.path.join(ROOT, 'data/layouts/layouts.json')
    t = open(f).read()
    i = t.index('"id": "LAYOUT_ONE_ISLAND_POKEMON_CENTER_1F"'); j = t.index('}', i)
    e = json.loads('{' + t[i:j] + '}')
    e.update(width=W, height=H, primary_tileset='gTileset_Building', secondary_tileset='gTileset_OrchidCentre', layout_version='emerald',
             border_filepath='data/layouts/OneIsland_PokemonCenter_1F/border.bin', blockdata_filepath='data/layouts/OneIsland_PokemonCenter_1F/map.bin')
    e.pop('border_width'); e.pop('border_height')
    t = t[:i] + json.dumps(e, indent=2)[1:-1].strip().replace('\n  ', '\n      ') + '\n    ' + t[j:]
    open(f, 'w').write(t)
    print(len(tiles), 'tiles,', len(metas), 'squares')


if __name__ == '__main__': main()
