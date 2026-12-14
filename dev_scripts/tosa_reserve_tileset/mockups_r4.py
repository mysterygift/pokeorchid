"""Round 4 sheets: the picks as V1 and V2, by tileset. Nothing is installed.
usage: .venv/bin/python dev_scripts/tosa_reserve_tileset/mockups_r4.py"""
import os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mockups_r3 as R  # noqa: E402
import temples as T  # noqa: E402
import water as A  # noqa: E402

S = R.S
HOUSE = ["V1", "V2"]


def pair(title, f, w, h, ground, npc=None, pad=1):
    """(caption, [V1 image, V2 image]); f(v) -> [(name, art, x, y)] in pixels"""
    out = []
    for v in (1, 2):
        s = S.Scene([[ground] * w for _ in range(h)])
        for n, a, x, y in f(v):
            s.put("%s V%d" % (n, v), a, x, y)
        if npc:
            s.npc(*npc)
        out.append(s.im)
    return title, out


def big(kind, style, ground=1):
    h = 8 if style == "tower" else 7
    return lambda v: [("%s %s" % (kind, style), T.temple(kind, style, v), 16, 8)], h


def compare(name, title, sub, rows, scale=3):
    """each row: [(caption, [V1, V2]), ...]"""
    gap, head = 14, 66
    cell = lambda c: max(sum(i.width * scale for i in c[1]) + 8, 250)  # noqa: E731
    w = max(sum(cell(c) + gap * 2 for c in r) for r in rows) + gap
    hs = [max(i.height for c in r for i in c[1]) * scale for r in rows]
    im = S.Image.new("RGB", (w, head + sum(h + 50 + gap for h in hs)), S.BG); d = S.ImageDraw.Draw(im)
    d.text((gap, 8), title, fill=S.FG, font=S.font(26)), d.text((gap, 40), sub, fill=S.DIM, font=S.font(15))
    y = head
    for r, h in zip(rows, hs):
        x = gap
        for c in r:
            d.text((x, y), c[0], fill=S.GOLD, font=S.font(16)); xx = x
            for n, i in zip(HOUSE, c[1]):
                d.text((xx, y + 22), n, fill=S.FG, font=S.font(14))
                im.paste(i.resize((i.width * scale, i.height * scale), S.Image.NEAREST), (xx, y + 42)); xx += i.width * scale + 8
            x += cell(c) + gap * 2
        y += h + 50 + gap
    im.save(os.path.join(S.OUT, name + ".png"))


def lions(title, ground, stone=None):
    return pair(title, lambda v: [("lion" + (" basalt" if stone else ""), T.lion(v, stone), 16, 16), ("lion" + (" basalt" if stone else ""), T.lion(v, stone).flip() if v == 1 else T.lion(v, stone), 64, 16)], 6, 4, ground, ("hiker.png", 40, 32, 1))


def shrine_rows(kind):
    small = pair("Roped stone, stone lantern, incense burner (new, V2 only)", lambda v: [(kind + " stone", T.stone(kind, v), 16, 16), (kind + " lantern", T.lantern(kind, v), 48, 16)]
                 + ([(kind + " burner", T.small(T.BURNER, kind), 80, 16)] if v == 2 else []), 8, 4, 1, ("hiker.png", 104, 32))
    rows = [[small]]
    for st, t in (("gate", "A  Gate hall, dragons and pearl"), ("double", "B  Double roof"), ("tower", "C  Hall with a tower behind (6 tall)")):
        f, h = big(kind, st)
        rows.append([pair(t, f, 7, h, 1, ("hiker.png", 88, h * 16 - 20))])
    return [[rows[0][0], lions("Arcanine guardian lions, a pair", 1)], [rows[1][0], rows[2][0]], [rows[3][0]]]


def collar(v):
    """V2: the foam passes behind the rock instead of across it, so only the water tiles change"""
    a = A.splash("lapping")
    if v == 2:
        for j in range(32):
            for i in range(32):
                e = S.PAIR.meta((0x150, 0x151, 0x158, 0x159)[i // 16 + j // 16 * 2])[4 + i % 16 // 8 + j % 16 // 8 * 2]
                if e & 0x3FF and S.PAIR.tile(e & 0x3FF)[7 - j % 8 if e >> 11 & 1 else j % 8][7 - i % 8 if e >> 10 & 1 else i % 8]:
                    a.px[j][i] = None
    return a


def water_rows():
    out = [[], []]
    ims = []
    for v in (1, 2):
        s = S.Scene([[0x170] * 4 for _ in range(4)])
        for i, m in enumerate((0x150, 0x151, 0x158, 0x159)):
            S.PAIR.render_meta(s.im, m, 16 + i % 2 * 16, 16 + i // 2 * 16)
        a = collar(v)
        for j in range(32):
            for i in range(32):
                if a.px[j][i]:
                    s.im.putpixel((16 + i, 16 + j), a.px[j][i])
        ims.append(s.im)
    row = [("General's rock, lapping collar", ims)]
    row.append(pair("Mossy rock", lambda v: [("mossy", A.rock("mossy", "mossy") if v == 1 else A.mossy2(), 16, 16), ("mossy", A.rock("mossy", "mossy") if v == 1 else A.mossy2(), 40, 40)], 5, 4, 0x170))
    ims = []
    for v in (1, 2):
        s = S.Scene([[0x1, 0x190] + [0x170] * 3 + [0x192, 0x1]] * 4)
        for i in range(3):
            s.put("bump V%d" % v, A.bump(v), 32 + i * 16, 32)
        s.put("bump V%d" % v, A.bump(v), 32, 16)
        R.bike(s, 56, 22, 18, True); ims.append(s.im)
    row.append(("Jagged Pass hop stones", ims))
    return [row]


def places():
    """V2 pieces set out together"""
    out = []
    for t, kind, style, m in (("Waterfall: double roof", "falls", "double", 1), ("Forest: gate hall", "forest", "gate", 1)):
        s = S.Scene([[m] * 11 for _ in range(9)])
        s.put("x", T.temple(kind, style, 2), 48, 8).put("x", T.lion(2), 48, 96).put("x", T.lion(2), 112, 96)
        s.put("x", T.lantern(kind, 2), 16, 56).put("x", T.lantern(kind, 2), 144, 56).put("x", T.stone(kind, 2), 16, 8).put("x", T.small(T.BURNER, kind), 144, 96)
        out.append((t, s.npc("picnicker.png", 80, 112, 1).im))
    q = [(189, 205, 230), (156, 180, 222), (131, 131, 139), (98, 98, 123), (65, 74, 106), (41, 49, 90)]
    s = S.Scene([[0x71] * 11 for _ in range(9)])
    s.put("x", T.lava_hall(2), 48, 8).put("x", T.lion(2, q), 48, 96).put("x", T.lion(2, q), 112, 96).put("x", T.fang(2), 16, 40).put("x", T.lava_wide(2), 136, 40)
    out.append(("Volcano: large hall", s.npc("hiker.png", 80, 112, 1).im))
    s = S.Scene([[0x121] * 11 for _ in range(9)]).put("x", T.desert(2), 48, 8)
    out.append(("Desert: stepped temple", s.npc("picnicker.png", 80, 112, 1).im))
    return out


if __name__ == "__main__":
    compare("r4_0_water", "Water set (Tosa Reserve tileset)", "The waterfall itself stays as it is.", water_rows())
    S.page("r4_5_in_place", "Put together, all V2", "Positions only for show.", places(), 2, 3)
    for i, k in enumerate(("falls", "forest")):
        compare("r4_%d_%s" % (i + 1, k), {"falls": "Waterfall", "forest": "Forest"}[k] + " shrines (Tosa Reserve tileset)",
                "V1: first drawing. V2: second perspective, shading and colour pass.", shrine_rows(k))
    compare("r4_3_desert", "Desert temple (Tanoby Delta tileset)", "Flat roof, no dome.",
            [[pair("F  Stepped temple", lambda v: [("desert temple", T.desert(v), 16, 8)], 7, 7, 0x121, ("hiker.png", 90, 92))]])
    compare("r4_4_volcano", "Volcano shrines (Lavaridge tileset)", "V1: as you picked them.",
            [[pair("C  Cracked fang, D  Wide shrine", lambda v: [("volcano fang", T.fang(v), 16, 16), ("volcano wide", T.lava_wide(v), 48, 16)], 7, 4, 0x71, ("hiker.png", 88, 32)), lions("Arcanine guardian lions, in basalt", 0x71, [(189, 205, 230), (156, 180, 222), (131, 131, 139), (98, 98, 123), (65, 74, 106), (41, 49, 90)])],
             [pair("E  Large hall", lambda v: [("volcano hall", T.lava_hall(v), 16, 8)], 7, 7, 0x71, ("hiker.png", 88, 92))]])
    for b in S.BAD:
        print("CLASH", b)
    for k, t in sorted(S.TILES.items()):
        if k[-2:] in HOUSE:
            print("%-26s %d tiles" % (k, len(t)))
