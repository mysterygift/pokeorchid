"""Turn a battle background mockup into the game's files, and check that they draw back exactly.

    .venv/bin/python -B dev_scripts/battle_backgrounds/install.py OUT_DIR [key ...] [--from DIR]

Reads <key>_wide.png and <key>_night.png (272x112) from --from (default mockups/v1) and writes, for each key,
OUT_DIR/<key>/tiles.png, map.bin, palette.pal and palette_night.pal in the format of
graphics/battle_environment/orchid_*/ (4bpp tiles, a 64x32 map of two screen blocks using BG palettes 2-4,
48-colour JASC palettes). Nothing goes into graphics/ until a background is approved and wired up.

Colours are shared out as day/night pairs, so a night palette never needs different tiles. Tiles are matched
with their flips. The visible 240 px are map columns 0-29; columns 30-31 and 62-63 hold the 16 px margins either
side, so a sideways shake wraps round onto real picture; columns 32-61 repeat 0-29 and rows 14-31 repeat row 13
(both are always hidden: past the shake, or under the tray).
"""
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
MARGIN, VIS_W, H = 16, 240, 112
W = VIS_W + 2 * MARGIN
MAX_TILES, PALS, PER_PAL, BASE_PAL = 512, 3, 15, 2


def five(c):
    return tuple(v >> 3 for v in c[:3])


def eight(c):
    return tuple(v << 3 | v >> 2 for v in c)


def flips(t):
    rows = [t[i * 8:i * 8 + 8] for i in range(8)]
    h = [r[::-1] for r in rows]
    for f, r in ((0, rows), (0x400, h), (0x800, rows[::-1]), (0xC00, h[::-1])):
        yield f, tuple(v for q in r for v in q)


def _greedy(order, limit):
    pals = []
    for s in order:
        if any(s <= p for p in pals):
            continue
        best = None
        for i, p in enumerate(pals):
            u = p | s
            if len(u) <= limit and (best is None or len(u) - len(p) < best[0]):
                best = (len(u) - len(p), i)
        if best is None:
            pals.append(set(s))
        else:
            pals[best[1]] |= s
    merged = True
    while merged and len(pals) > 1:
        merged = False
        for i in range(len(pals)):
            for j in range(i + 1, len(pals)):
                if len(pals[i] | pals[j]) <= limit:
                    pals[i] |= pals.pop(j)
                    merged = True
                    break
            if merged:
                break
    return pals


def pack(sets, limit=PER_PAL, n=PALS, tries=400):
    """Share colours out between at most n palettes of `limit` so every tile's colours sit in one of them.
    Greedy best-fit, biggest tiles first, then again from shuffled orders until one fits."""
    import random
    uniq = sorted(set(sets.values()), key=lambda s: -len(s))
    big = [s for s in uniq if len(s) > limit]
    assert not big, "a tile has %d colours" % len(big[0])
    uniq = [s for s in uniq if not any(s < t for t in uniq)]      # only the tiles no other tile contains
    best = _greedy(uniq, limit)
    rnd = random.Random(1)
    k = 0
    while len(best) > n and k < tries:
        order = sorted(uniq, key=lambda s: -len(s) + rnd.uniform(0, 4))
        got = _greedy(order, limit)
        if len(got) < len(best) or (len(got) == len(best) and sum(map(len, got)) < sum(map(len, best))):
            best = got
        k += 1
    assert len(best) <= n, "needs %d palettes %s" % (len(best), [len(p) for p in best])
    return [sorted(p, key=lambda c: (sum(c[0]) if isinstance(c[0], tuple) else sum(c), c)) for p in best]


def jasc(path, cols):
    cols = list(cols) + [(0, 0, 0)] * (48 - len(cols))
    with open(path, "w", newline="\r\n") as f:
        f.write("JASC-PAL\n0100\n48\n" + "".join("%d %d %d\n" % c for c in cols))


def convert(key, day, night, out):
    assert day.size == (W, H) and (night is None or night.size == (W, H)), (key, day.size)
    dp, np_ = day.convert("RGB").load(), (night or day).convert("RGB").load()
    px = lambda x, y: (five(dp[x, y]), five(np_[x, y]))
    cells = {}
    for ty in range(H // 8):
        for tx in range(W // 8):
            cells[tx, ty] = tuple(px(tx * 8 + i, ty * 8 + j) for j in range(8) for i in range(8))
    pals = pack({k: frozenset(v) for k, v in cells.items()})
    slot = [{c: i + 1 for i, c in enumerate(p)} for p in pals]
    tiles, where, ent = [], {}, {}

    def add(t):
        for f, q in flips(t):
            if q in where:
                return where[q] | f
        where[t] = len(tiles)
        tiles.append(t)
        return where[t]
    for pos, t in cells.items():
        k = next(i for i, p in enumerate(pals) if set(t) <= set(p))
        ent[pos] = add(tuple(slot[k][c] for c in t)) | (BASE_PAL + k) << 12
    assert len(tiles) <= MAX_TILES, (key, len(tiles))

    def col(c):                                                   # map column -> canvas tile column
        if c >= 62:
            return c - 62
        if c >= 32:
            return col(c - 32)
        return c + MARGIN // 8
    tm = [0] * 2048
    for r in range(32):
        for c in range(64):
            e = ent[col(c), min(r, H // 8 - 1)]
            tm[(c // 32) * 1024 + r * 32 + c % 32] = e
    os.makedirs(out, exist_ok=True)
    sheet = Image.new("P", (128, (len(tiles) + 15) // 16 * 8), 0)
    for n, t in enumerate(tiles):
        sheet.paste(Image.frombytes("P", (8, 8), bytes(t)), (n % 16 * 8, n // 16 * 8))
    day_pal = [(0, 0, 0)] * 48
    night_pal = [(0, 0, 0)] * 48
    for k, p in enumerate(pals):
        for i, (d, n) in enumerate(p):
            day_pal[k * 16 + 1 + i], night_pal[k * 16 + 1 + i] = eight(d), eight(n)
    sheet.putpalette([v for c in day_pal for v in c])
    sheet.save(os.path.join(out, "tiles.png"), bits=4)
    open(os.path.join(out, "map.bin"), "wb").write(struct.pack("<2048H", *tm))
    jasc(os.path.join(out, "palette.pal"), day_pal)
    jasc(os.path.join(out, "palette_night.pal"), night_pal)
    return len(tiles), len(pals), sum(len(p) for p in pals)


def draw(folder, pal="palette.pal", scroll=0):
    """The game's view of a converted background: BG3 at scroll x, the top 112 rows."""
    im = Image.open(os.path.join(folder, "tiles.png"))
    cols = im.width // 8
    raw = open(os.path.join(folder, "map.bin"), "rb").read()
    tm = struct.unpack("<2048H", raw)
    lines = open(os.path.join(folder, pal)).read().split()[3:]
    P = [tuple(int(v) for v in lines[i * 3:i * 3 + 3]) for i in range(48)]
    out = Image.new("RGB", (VIS_W, H))
    o, src = out.load(), im.load()
    for y in range(H):
        for x in range(VIS_W):
            mx, my = (x + scroll) % 512, y
            c, r = mx // 8, my // 8
            e = tm[(c // 32) * 1024 + r * 32 + c % 32]
            t, i, j = e & 0x3FF, mx % 8, my % 8
            if e & 0x400:
                i = 7 - i
            if e & 0x800:
                j = 7 - j
            v = src[t % cols * 8 + i, t // cols * 8 + j]
            assert v, "colour 0 used"
            o[x, y] = P[((e >> 12) - BASE_PAL) * 16 + v]
    return out


def check(key, day, night, out):
    """Every shake from -16 to +16 px must show exactly the mockup, by day and at night."""
    for im, pal in ((day, "palette.pal"), (night or day, "palette_night.pal")):
        want = im.convert("RGB")
        for s in (-16, -9, 0, 7, 16):
            got = draw(out, pal, s % 512)
            exp = want.crop((MARGIN + s, 0, MARGIN + s + VIS_W, H))
            g, e = got.load(), exp.load()
            bad = sum(1 for y in range(H) for x in range(VIS_W) if g[x, y] != eight(five(e[x, y])))
            assert bad == 0, (key, pal, s, bad)


HEADER = os.path.join(HERE, "..", "..", "src", "data", "battle_backdrops.h")


def game_table():
    """Collect WHERE from every scene file and write src/data/battle_backdrops.h. Returns {key: [places]}."""
    import importlib
    sys.path.insert(0, HERE)
    import build
    where, keep, src = {}, [], os.path.join(HERE, "mockups", "v1")
    for mod in build.modules():
        keep += getattr(importlib.import_module(mod), "KEEP", [])
        for key, places in getattr(importlib.import_module(mod), "WHERE", {}).items():
            if os.path.exists(os.path.join(src, key + "_wide.png")):
                assert key not in where, "two scene files draw " + key
                where[key] = places
    camel = lambda key: "".join(w[:1].upper() + w[1:] for w in key.split("_"))
    lines = ["// Orchid: places with a battle background of their own. Written by",
             "// dev_scripts/battle_backgrounds/install.py --game: don't edit by hand. Graphics only:",
             "// the battle environment itself (Secret Power, Nature Power, Camouflage, the intro",
             "// and the entry animation) still comes from the ground the player stands on.", ""]
    for k in sorted(where):
        n, f = camel(k), "graphics/battle_environment/place_" + k
        lines += ['static const u32 sBattleBackdropTiles_%s[] = INCGFX_U32("%s/tiles.png", ".4bpp.smol");' % (n, f),
                  'static const u32 sBattleBackdropTilemap_%s[] = INCGFX_U32("%s/map.bin", ".smolTM");' % (n, f),
                  'static const u16 sBattleBackdropPalette_%s[] = INCGFX_U16("%s/palette.pal", ".gbapal");' % (n, f),
                  'static const u16 sBattleBackdropPaletteNight_%s[] = INCGFX_U16("%s/palette_night.pal", ".gbapal");' % (n, f),
                  "static const struct BattleBackdrop sBattleBackdrop_%s =" % n, "{",
                  "    .tileset = sBattleBackdropTiles_%s," % n, "    .tilemap = sBattleBackdropTilemap_%s," % n,
                  "    .palette = sBattleBackdropPalette_%s," % n, "    .paletteNight = sBattleBackdropPaletteNight_%s," % n,
                  "};", ""]
    lines += [
              "// A single map. Checked first, so a map can differ from the rest of its section (NULL: no picture).",
              "static const struct { u8 mapGroup, mapNum; const struct BattleBackdrop *backdrop; } sBattleBackdropsByMap[] =", "{"]
    maps = sorted((p, k) for k, ps in where.items() for p in ps if not p.startswith("MAPSEC_"))
    secs = sorted((p, k) for k, ps in where.items() for p in ps if p.startswith("MAPSEC_"))
    assert len(set(p for p, _ in maps + secs)) == len(maps + secs), "a place has two pictures"
    lines += ["    { MAP_GROUP(%s), MAP_NUM(%s), &sBattleBackdrop_%s }," % (p, p, camel(k)) for p, k in maps]
    assert not set(keep) & set(p for p, _ in maps), "a map both kept and given a picture"
    lines += ["    { MAP_GROUP(%s), MAP_NUM(%s), NULL }, // keeps its environment's background" % (p, p) for p in sorted(keep)]
    if not maps and not keep:
        lines.append("    { 0xFF, 0xFF, NULL },")
    lines += ["};", "",
              "// Every outdoor or underground map in a region map section (indoor maps keep theirs).",
              "static const struct { u16 mapSec; const struct BattleBackdrop *backdrop; } sBattleBackdropsByMapSec[] =", "{"]
    lines += ["    { %s, &sBattleBackdrop_%s }," % (p, camel(k)) for p, k in secs]
    lines += ["};", ""]
    open(HEADER, "w").write("\n".join(lines))
    return where


if __name__ == "__main__":
    args = sys.argv[1:]
    src = os.path.join(HERE, "mockups", "v1")
    if "--from" in args:
        i = args.index("--from")
        src = args[i + 1]
        del args[i:i + 2]
    if "--game" in args:                                          # straight into the game: graphics and the table
        args.remove("--game")
        out = os.path.join(HERE, "..", "..", "graphics", "battle_environment")
        where = game_table()
        keys = args or sorted(where)
        folder = lambda key: os.path.join(out, "place_" + key)
    else:
        out, keys = args[0], args[1:]
        folder = lambda key: os.path.join(out, key)
    if not keys:
        keys = sorted(f[:-9] for f in os.listdir(src) if f.endswith("_wide.png"))
    for key in keys:
        day = Image.open(os.path.join(src, key + "_wide.png"))
        np_ = os.path.join(src, key + "_night.png")
        night = Image.open(np_) if os.path.exists(np_) else None
        n_t, n_p, n_c = convert(key, day, night, folder(key))
        check(key, day, night, folder(key))
        print("%-18s %3d tiles, %d palettes, %2d slots used; draws back exactly, day and night, shakes -16..16" % (key, n_t, n_p, n_c))
