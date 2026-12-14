"""V1 / V2 sheets for the picked reserve props (picks.py). Nothing is installed.
usage: .venv/bin/python dev_scripts/tosa_reserve_tileset/mockups_picks.py   -> mockups/r2_*.png and a tile / palette report"""
import os, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mockups_props as S  # noqa: E402
import picks as Q  # noqa: E402

S.PALS[10] = set(S.PAIR.pal(10)[1:11]) | set(Q.PAL10_NEW)
assert len(S.PALS[10]) == 15
g = S.g
RIVER_SHADE, POND_SHADE = (57, 82, 156), (74, 115, 172)


def cross(s, kind, v, x, y, n, ns=False):
    a = Q.bridge(kind, n, ns, v)
    s.put("%s bridge V%d" % (kind, v), s.bank(a, x * 16, y * 16, 2 if kind == "mossy" and v == 2 else 9), x * 16, y * 16)
    if v == 2:                                              # its shadow, on open water cells only
        for i in range(n):
            cx, cy = (x + 1, y + i) if ns else (x + i, y + 1)
            m = s.g[cy][cx]
            if m in (S.RW, S.RD, 0xA1):
                s.put("bridge shadow V2", Q.water_shadow(1, ns, POND_SHADE if m == 0xA1 else RIVER_SHADE), cx * 16, cy * 16)
            elif m in (S.RL, S.RR) and not ns:              # the bank's water half
                h = Q.water_shadow(1, ns, RIVER_SHADE).crop(0, 0, 8, 8)
                s.put("bridge shadow V2", h, cx * 16 + (8 if m == S.RL else 0), cy * 16)
    return s


def field(w, h, m=g):
    return S.Scene([[m] * w for _ in range(h)])


def groups(v):
    t = lambda n: "%s V%d" % (n, v)  # noqa: E731
    out = []
    for k in ("rope", "mossy"):
        r = cross(S.Scene(S.river()), k, v, 2, 1, 4).npc("hiker.png", 64, 16, 2).im
        p = cross(S.Scene(S.pond_ns()), k, v, 2, 1, 4, True).npc("camper.png", 32, 64, 0).im
        out.append(("bridges", k, [r, p]))
    s = field(13, 5)
    s.put(t("log plain"), Q.log(3, "plain", v), 16, 16).put(t("log plain"), Q.log(2, "plain", v), 80, 16)
    s.put(t("log mossy"), Q.log(3, "mossy", v), 16, 48).put(t("log mossy"), Q.log(2, "mossy", v), 80, 48)
    s.put(t("log plain"), Q.log(4, "plain", v), 128, 16).put(t("log mossy"), Q.log(4, "mossy", v), 128, 48)
    out.append(("logs", "logs", [s.im]))
    s = field(13, 4)
    s.put(t("stump"), Q.stump("plain", v), 16, 32).put(t("stump"), Q.stump("mossy", v), 40, 32)
    s.put(t("bench"), Q.bench("front", 2, v), 72, 8).put(t("bench"), Q.bench("back", 2, v), 72, 36 + 4)
    s.put(t("bench"), Q.bench("front", 3, v), 112, 8).put(t("bench"), Q.bench("back", 3, v), 112, 40)
    s.put(t("bench"), Q.bench("east", 2, v), 168, 16).put(t("bench"), Q.bench("west", 2, v), 184, 16)
    out.append(("logs", "seats", [s.im]))
    s = field(7, 6).put(t("shelter"), Q.shelter(v), 16, 16).npc("hiker.png", 48, 64)
    r = field(7, 6).put(t("trail map"), Q.trail_map(v), 16, 16).put(t("nest box"), Q.nest_box(v), 72, 16)
    r.put(t("fire ring"), Q.fire_ring(v), 24, 64).put(t("toadstools"), Q.toadstools(v), 72, 64).npc("picnicker.png", 48, 64, 1)
    out.append(("rest", "rest", [s.im, r.im]))
    s = S.Scene([[0xB0] + [0xB1] * 4 + [0xB2]] + [[0xB8] + [0xA1] * 4 + [0xBA]] * 3 + [[2] * 6])
    s.put(t("lily pads"), Q.lily(0, v), 24, 16).put(t("lily pads"), Q.lily(1, v), 48, 24).put(t("reeds"), Q.reeds(0, v), 32, 48)
    s.put(t("reeds"), Q.reeds(1, v), 48, 48).put(t("reeds"), Q.reeds(0, v), 64, 40)
    out.append(("rest", "pond", [s.im]))
    return out


def sheet(name, title, sub, rows, scale):
    """rows: [(caption, V1 images, V2 images)]: V1 on the left, V2 on the right"""
    gap, head = 14, 92
    side = lambda ims: sum(i.width for i in ims) * scale + gap * (len(ims) - 1)  # noqa: E731
    cw = max(side(r[1]) for r in rows)
    hs = [max(i.height for i in r[1]) * scale for r in rows]
    im = S.Image.new("RGB", (cw * 2 + gap * 4, head + sum(h + 24 + gap for h in hs)), S.BG); d = S.ImageDraw.Draw(im)
    d.text((gap, 8), title, fill=S.FG, font=S.font(26)), d.text((gap, 40), sub, fill=S.DIM, font=S.font(15))
    for i in (0, 1):
        d.text((gap + i * (cw + gap * 2), 66), "V%d" % (i + 1), fill=S.GOLD, font=S.font(20))
    y = head
    for (cap, *two), h in zip(rows, hs):
        for i, ims in enumerate(two):
            x = gap + i * (cw + gap * 2)
            d.text((x, y), cap, fill=S.FG, font=S.font(15))
            for one in ims:
                im.paste(one.resize((one.width * scale, one.height * scale), S.Image.NEAREST), (x, y + 24)); x += one.width * scale + gap
        y += h + 24 + gap
    im.save(os.path.join(S.OUT, name + ".png"))


CAP = {"rope": "Rope-lashed bridge, no handrail", "mossy": "Old and mossy bridge, now lashed", "logs": "Sideways logs, plain and mossy: 3, 2 and 4 wide",
       "seats": "Stumps and slatted benches: front, behind, side on", "rest": "Thatched shelter, trail map, nest box, fire ring, toadstools",
       "pond": "Lily pads and reeds"}


def in_place(v):
    raw = open(os.path.join(S.P.ROOT, "data/layouts/SouthTosaReserve/map.bin"), "rb").read()
    s = S.Scene([[struct.unpack_from("<H", raw, ((y + 18) * 80 + x + 16) * 2)[0] & 0x3FF for x in range(27)] for y in range(15)])
    c = lambda n, a, x, y, dy=0: s.put("%s V%d" % (n, v), a, x * 16, y * 16 + dy)  # noqa: E731
    cross(s, "rope", v, 10, 5, 3), cross(s, "mossy", v, 9, 8, 4)
    c("shelter", Q.shelter(v), 20, 10), c("trail map", Q.trail_map(v), 14, 7), c("nest box", Q.nest_box(v), 4, 9)
    c("bench", Q.bench("front", 2, v), 17, 2, 8), c("bench", Q.bench("back", 2, v), 14, 9, 8), c("bench", Q.bench("west", 2, v), 14, 11)
    c("log mossy", Q.log(3, "mossy", v), 4, 13), c("log plain", Q.log(2, "plain", v), 24, 7), c("log plain", Q.log(3, "plain", v), 17, 7)
    c("stump", Q.stump("plain", v), 17, 12), c("stump", Q.stump("mossy", v), 19, 13), c("fire ring", Q.fire_ring(v), 18, 12), c("toadstools", Q.toadstools(v), 1, 11)
    s.npc("hiker.png", 176, 80, 2).npc("picnicker.png", 17 * 16, 13 * 16 + 8, 1).npc("bug_catcher.png", 21 * 16, 13 * 16)
    return s.im


if __name__ == "__main__":
    one, two = groups(1), groups(2)
    for key, name, title in (("bridges", "r2_1_bridges", "Footbridges"), ("logs", "r2_2_logs_seats", "Logs, stumps and benches"),
                             ("rest", "r2_3_rest_pond", "Rest stop, undergrowth and pond")):
        rows = [(CAP[a[1]], a[2], b[2]) for a, b in zip(one, two) if a[0] == key]
        sheet(name, title, "V1: your picks with the corrections. V2: second perspective, shading and colour pass.", rows, 3)
    for v in (1, 2):
        S.page("r2_4_in_place_v%d" % v, "In place: South Tosa Reserve, V%d" % v, "On the map as it is today. Positions are only for show.", [("", in_place(v))], 1, 3)
    for b in S.BAD:
        print("CLASH", b)
    T = {k: t for k, t in S.TILES.items() if k.endswith(("V1", "V2"))}
    for k, t in T.items():
        print("%-18s %3d tiles" % (k, len(t)))
    for v in ("V1", "V2"):
        print(v, len(set().union(*(t for k, t in T.items() if k.endswith(v)))), "tiles of 281 free")
