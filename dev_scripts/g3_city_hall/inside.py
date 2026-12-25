"""G3: City Hall inside. Writes mockups/03_hall_1f.png, 04_chamber_2f.png, 05_function_room_3f.png and
06_new_pieces_v1_v2.png.

Built from vanilla pieces that are still in the project, lifted off their own floors and set on City Hall's:
  * gTileset_LilycoveMuseum (no map uses it now): cream and green walls, marble and checker floors, gold frames,
    stairs, the long counter, the low walls;
  * gTileset_KantuFallsVisitorCentre: the wall board (the residents' noticeboard);
  * gTileset_TVStudio: red armchairs and potted plants;
  * gTileset_PokemonSchool: desks (the councillors' desks);
  * gTileset_HawkerCentre: the round tables and stools (the dinner);
and new pieces (art.py), each with a V1 and a V2: five portraits, the framed petition result, the Permit placard, two
cubicle doors, a vanity with two basins and a mirror. All three rooms go in one new secondary,
gTileset_ChanguCityHall, on gTileset_Building.

    python3 dev_scripts/g3_city_hall/inside.py
"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from common import *  # noqa
import art

HERE = os.path.dirname(__file__)
OUT = os.path.join(HERE, "mockups")

LMS = "gTileset_LilycoveMuseum"
KV = ("gTileset_KantuFallsVisitorCentre", "gTileset_General")
TV = "gTileset_TVStudio"
SC = "gTileset_PokemonSchool"
HW = "gTileset_HawkerCentre"

# Lilycove Museum ids (from the vanilla 1F and 2F)
WALL_T, WALL_B, WALL_FOOT, FLOOR = 0x20B, 0x213, 0x203, 0x202
STAIRS = [[0x205, 0x206, 0x207], [0x20D, 0x20E, 0x20F]]
PAINT_BIG = [[0x21E, 0x21F], [0x226, 0x227]]
MAT = [0x216, 0x217]
G_WALL_T, G_WALL_B, G_FOOT_A, G_FOOT_B, G_FL_A, G_FL_B = 0x281, 0x289, 0x270, 0x271, 0x268, 0x269
G_STAIRS = [[0x26A, 0x26B, 0x26C], [0x272, 0x273, 0x274]]


def lm(mid):
    return tset(LMS).metatile(mid)


def counter(r, x, y, w, windows=(), lift=None):
    """Lilycove's straight counter: top edge, then the front with papers and screens on the windows. lift: on a floor
    other than the marble, take the marble out from under it (it then goes in the top layer)."""
    k = FLOOR if lift else None
    r.put(LMS, 0x23A, x, y, key=k).put(LMS, 0x23C, x + w - 1, y, key=k)
    for i in range(1, w - 1):
        r.put(LMS, 0x23B, x + i, y, key=k)
    r.put(LMS, 0x252, x, y + 1, key=k).put(LMS, 0x254, x + w - 1, y + 1, key=k)
    for i in range(1, w - 1):
        r.put(LMS, (0x241 if (i // 2) % 2 == 0 else 0x240) if (x + i) in windows else 0x253, x + i, y + 1, key=k)
    return r


KEEP = (6, 7, 8, 9, 11, 12)   # the Lilycove Museum's own palettes (10 is blank)
POOL = pool_of(LMS, KEEP)


def museum_room(w, h):
    r = Room(w, h)
    r.snap_pool, r.home = POOL, LMS
    return r


def museum_hall(w, h):
    r = museum_room(w, h)
    r.floor(LMS, FLOOR, (0, 2, w, h)).floor(LMS, WALL_FOOT, (0, 2, w, 3))
    r.floor(LMS, WALL_T, (0, 0, w, 1)).floor(LMS, WALL_B, (0, 1, w, 2))
    return r


def wall2x2(x, y):
    im = Image.new("RGBA", (32, 32))
    for j, row in enumerate(((WALL_T, WALL_T), (WALL_B, WALL_B))):
        for i, m in enumerate(row):
            im.alpha_composite(lm(m), (i * 16, j * 16))
    return im


def noticeboard(r, x, y=0):
    """Kantu visitor centre's wall board, off its green wall, on City Hall's cream one."""
    r.block(KV, [[0x205, 0x206, 0x207], [0x20C, 0x20D, 0x20E]], x, y, key=[[0x201] * 3, [0x208] * 3])


def plant(r, x, y):
    r.put(TV, 0x22F, x, y - 1, key=[0x213, 0x214], by_colour=True).put(TV, 0x230, x, y, key=[0x213, 0x214], by_colour=True)


def armchair(r, x, y):
    r.put(TV, 0x21A, x, y, key=0x214)


V = 2  # the version shown in the rooms


# -------------------------------------------------------------------------------------------- 1F, the hall
def hall_1f():
    W, H = 22, 14
    r = museum_hall(W, H)
    r.block(LMS, STAIRS, 1, 0)
    r.art(art.certificate(V, wall2x2(5, 0)), 5, 0, under=wall2x2(5, 0))
    r.block(LMS, PAINT_BIG, 10, 0)
    noticeboard(r, 16)
    r.art(art.portrait(0, V, lm(WALL_T)), 20, 0, under=lm(WALL_T))
    # the clerks' counter: three windows
    counter(r, 8, 3, 7, windows=(9, 11, 13))
    # the Permit desk: its own counter in the south-east, with the placard
    counter(r, 16, 8, 4)
    r.art(art.placard(V, lm(0x23B)), 17, 8, under=lm(0x23B))
    # seats and plants
    for y in (7, 8, 9):
        armchair(r, 2, y)
        armchair(r, 4, y)
    plant(r, 7, 12)
    plant(r, 14, 12)
    plant(r, 0, 12)
    plant(r, 21, 12)
    r.put(LMS, MAT[0], 10, 13).put(LMS, MAT[1], 11, 13)
    # people
    r.npc("woman_1", 9, 2, "S").npc("man_2", 11, 2, "S").npc("worker_f", 13, 2, "S")
    r.npc("old_woman", 9, 5, "N").npc("fat_man", 13, 5, "N")
    for i, n in enumerate(("sailor", "woman_4", "boy_1", "hiker")):
        r.npc(n, 11, 5 + i, "N")
    r.npc("pokefan_m", 17, 2, "N")
    r.npc("expert_f", 18, 7, "S")
    r.npc("player", 18, 10, "N")
    r.npc("little_girl", 3, 8, "W")
    r.label("stairs to 2F", 1, 2.2).label("petition result", 4.6, 2.2).label("noticeboard", 15.8, 0.2)
    r.label("Permit desk", 15.6, 10.4).label("queue", 11.3, 9.6)
    return r


# -------------------------------------------------------------------------------------------- 2F, the chamber
def chamber_2f():
    W, H = 19, 12
    r = museum_room(W, H)
    for y in range(2, H):
        for x in range(W):
            r.put(LMS, G_FL_A if (x + y) % 2 == 0 else G_FL_B, x, y)
    for x in range(W):
        r.put(LMS, G_WALL_T, x, 0).put(LMS, G_WALL_B, x, 1)
        r.put(LMS, G_FOOT_A if x % 2 == 0 else G_FOOT_B, x, 2)
    r.block(LMS, G_STAIRS, 0, 0)     # down to 1F
    r.block(LMS, G_STAIRS, 16, 0)    # up to 3F
    gwall = tset(LMS).metatile(G_WALL_T)
    for i, x in enumerate((4, 6, 12, 14)):
        r.art(art.portrait(i + 1, V, gwall), x, 0, under=gwall)
    r.art(art.portrait(0, V, gwall), 9, 0, under=gwall)
    # the dais: the Speaker's chair, the clerks' table in front of it
    r.put(TV, 0x220, 9, 2, key=0x213)
    counter(r, 8, 4, 3, lift=True)
    # councillors' desks, facing each other across the floor, as in Singapore's chamber
    for x in (3, 5):
        for y in (4, 6, 8):
            r.put(SC, 0x20C, x, y, key=0x201).put(SC, 0x214, x, y + 1, key=0x201)
    for x in (13, 15):
        for y in (4, 6, 8):
            r.put(SC, 0x20C, x, y, key=0x201).put(SC, 0x214, x, y + 1, key=0x201)
    # the public gallery: chairs at the back
    for x in (7, 8, 10, 11):
        armchair(r, x, 10)
    r.npc("old_man", 9, 2, "S").npc("gentleman", 8, 3, "S").npc("executive", 10, 3, "S")
    for (x, y, n) in ((3, 5, "man_4"), (5, 7, "woman_5"), (3, 9, "expert_m"), (13, 5, "woman_2"),
                      (15, 7, "man_3"), (13, 9, "gentleman")):
        r.npc(n, x, y, "N")
    r.npc("school_kid_m", 8, 10, "N").npc("player", 9, 11, "N")
    r.label("portraits", 4, 0.1).label("Speaker", 10.2, 2.3).label("public gallery", 12.2, 10.3)
    r.label("down", 0.2, 2.2).label("up to 3F", 15.8, 2.2)
    return r


# -------------------------------------------------------------------------------------------- 3F, the dinner
def function_3f(evening=True):
    W, H = 21, 12
    r = museum_hall(W, H)
    r.block(LMS, STAIRS, 1, 0)
    r.block(LMS, PAINT_BIG, 7, 0)
    r.art(art.portrait(3, V, lm(WALL_T)), 10, 0, under=lm(WALL_T))
    # the buffet along the back wall
    counter(r, 5, 3, 7, windows=(6, 8, 10))
    # round tables, as at the hawker centre
    for (tx, ty) in ((3, 7), (7, 9), (11, 7)):
        r.put(HW, 0x22F, tx, ty, key=0x200)
        for dx, dy in ((0, -1), (-1, 0), (1, 0), (0, 1)):
            r.put(HW, 0x22E, tx + dx, ty + dy, key=0x200)
    # the washroom, behind a wall in the north-east: green tiles, two cubicles, the basins and the mirror
    wx = 15
    for y in range(0, 2):
        for x in range(wx, W):
            r.put(LMS, G_WALL_T if y == 0 else G_WALL_B, x, y)
    for y in range(2, 7):
        for x in range(wx, W):
            r.put(LMS, G_FL_A if (x + y) % 2 == 0 else G_FL_B, x, y)
    for x in range(wx, W):
        r.put(LMS, G_FOOT_A if x % 2 == 0 else G_FOOT_B, x, 2)
    r.block(LMS, [[0x211], [0x211], [0x211], [0x211], [0x204], [0x20C], [0x214]], wx - 1, 0)
    for y in range(7, 8):
        for x in range(wx, W):
            pass
    r.block(LMS, [[0x208, 0x209, 0x209, 0x212]], wx + 2, 7)
    gw_t, gw_b, gf = lm(G_WALL_T), lm(G_WALL_B), lm(G_FOOT_A)
    r.art(art.cubicle(V, gw_t, gw_b, gf), wx + 4, 0, under=_col(gw_t, gw_b, gf))
    r.art(art.cubicle(V, gw_t, gw_b, gf, open_=True), wx + 5, 0, under=_col(gw_t, gw_b, gf))
    mw = Image.new("RGBA", (32, 16))
    mw.alpha_composite(gw_t, (0, 0)), mw.alpha_composite(gw_t, (16, 0))
    r.art(art.mirror(V, mw), wx, 0, under=mw)
    r.art(art.vanity(V, gw_b, gf), wx, 1, under=_pair(gw_b, gf))
    r.put(LMS, MAT[0], 9, 11).put(LMS, MAT[1], 10, 11)
    if evening:
        r.npc("hotelier", 3, 6, "S").npc("banker", 2, 7, "E").npc("big_boss", 11, 6, "S")
        r.npc("woman_2", 12, 7, "W").npc("gentleman", 8, 9, "W").npc("woman_5", 7, 8, "S")
        r.npc("cook", 7, 2, "S").npc("man_1", 9, 5, "N").npc("rich_boy", 16, 5, "N")
        r.npc("player", 16, 3, "N")
        # the key card: an object, not a tile (a casino card: red and gold)
        card = art.grid_art(["rrrrrrr", "rgggrrr", "rrrrrrr", "rrrrrWr"],
                            {"r": art.LM["red"], "g": art.LM["gold_hi"], "W": art.LM["white"]})
        r.obj(card, 17 + 4 / 16, 3 + 9 / 16)
        r.label("key card", 17.3, 4.0)
        for t, x, y in (("Lee", 3.3, 4.5), ("Pak", 0.6, 5.6), ("Choi", 11.3, 4.5), ("Quek", 9.3, 3.6),
                        ("patron", 15.4, 6.3)):
            r.label(t, x, y)
    r.label("buffet", 5, 5.2).label("washroom", 15.2, 0.1)
    return r


def pieces_sheet():
    """Every new piece, V1 beside V2, beside the vanilla pieces it sits with."""
    rows = []
    wall = lm(WALL_T)
    gwall = lm(G_WALL_T)

    def strip(ims, gap=4):
        w = sum(i.width for i in ims) + gap * (len(ims) - 1)
        out = Image.new("RGBA", (w, max(i.height for i in ims)), (0, 0, 0, 0))
        x = 0
        for i in ims:
            out.alpha_composite(i, (x, 0))
            x += i.width + gap
        return out

    van = [lm(0x21C), lm(0x21D)]
    rows.append(("Portraits. Vanilla frames (left), then V1, then V2",
                 strip(van + [art.portrait(i, 1, wall) for i in range(5)] + [art.portrait(i, 2, wall) for i in range(5)])))
    big = Image.new("RGBA", (32, 32))
    for j, row in enumerate(PAINT_BIG):
        for i, m in enumerate(row):
            big.alpha_composite(lm(m), (i * 16, j * 16))
    rows.append(("Petition result. Lilycove's painting (vanilla), V1, V2",
                 strip([big, art.certificate(1, wall2x2(0, 0)), art.certificate(2, wall2x2(0, 0))])))
    rows.append(("Permit placard on the counter. V1, V2", strip([art.placard(1, lm(0x23B)), art.placard(2, lm(0x23B))])))
    gw_t, gw_b, gf = lm(G_WALL_T), lm(G_WALL_B), lm(G_FOOT_A)
    mw = Image.new("RGBA", (32, 16))
    mw.alpha_composite(gw_t, (0, 0)), mw.alpha_composite(gw_t, (16, 0))
    rows.append(("Washroom: cubicles V1 (shut, open), V2 (shut, open); mirror and vanity V1, V2",
                 strip([art.cubicle(1, gw_t, gw_b, gf), art.cubicle(1, gw_t, gw_b, gf, open_=True),
                        art.cubicle(2, gw_t, gw_b, gf), art.cubicle(2, gw_t, gw_b, gf, open_=True),
                        _stack(art.mirror(1, mw), art.vanity(1, gw_b, gf)),
                        _stack(art.mirror(2, mw), art.vanity(2, gw_b, gf))], gap=8)))
    return rows


def _col(*cells):
    out = Image.new("RGBA", (16, 16 * len(cells)))
    for i, c in enumerate(cells):
        out.alpha_composite(c, (0, 16 * i))
    return out


def _pair(top, bot):
    out = Image.new("RGBA", (32, 32))
    for x in (0, 16):
        out.alpha_composite(top, (x, 0))
        out.alpha_composite(bot, (x, 16))
    return out


def _stack(a, b):
    out = Image.new("RGBA", (max(a.width, b.width), a.height + b.height))
    out.alpha_composite(a, (0, 0))
    out.alpha_composite(b, (0, a.height))
    return out


def main():
    rooms = {"1F": hall_1f(), "2F": chamber_2f(), "3F": function_3f()}
    prim = tset(LMS)
    each = {k: set_budget([r], LMS, KEEP, prim) for k, r in rooms.items()}
    tot = set_budget(list(rooms.values()), LMS, KEEP, prim)
    tail = ("gTileset_ChanguCityHall (new secondary on gTileset_Building), all three rooms: %d tiles of 512 (%d from "
            "the museum as they are, %d for borrowed and new pieces in the top layer), %d palettes of 7 (the museum's "
            "own six), clashes %d, %d tiles left." % (tot["tiles"], tot["vanilla"], tot["pieces"], tot["palettes"],
                                                     tot["clashes"], 512 - tot["tiles"]))
    moved = {k: v["remapped"] for k, v in each.items()}
    capt = {
        "1F": ("03_hall_1f.png", "G3  City Hall 1F, the hall (22 x 14, 3x)", [
            "Clerks at three windows with a queue for unrelated things (a fishing licence, a birth certificate, a "
            "complaint about a neighbour's Exploud). The Permit desk is its own counter in the south-east, with a "
            "placard in the invented script; it shows your ranks and stamps.",
            "On the wall: the petition's result framed (new), the residents' noticeboard (Kantu visitor centre's "
            "board), a painting and a portrait. Stairs to 2F at the top left.",
            "This room: %d tiles, %d palettes, clashes %d (%d borrowed tiles put onto one museum palette)." % (
                each["1F"]["tiles"], each["1F"]["palettes"], each["1F"]["clashes"], moved["1F"]), tail]),
        "2F": ("04_chamber_2f.png", "G3  City Hall 2F, the council chamber (19 x 12, 3x)", [
            "Councillors sit in two blocks either side of the aisle, facing the Speaker's chair and the clerks' table. "
            "Five portraits of past mayors (new) on the green wall. The Pokémon School's desks are the councillors' "
            "desks. The public gallery sits at the back; stairs down and up at the top corners.",
            "This room: %d tiles, %d palettes, clashes %d (%d borrowed tiles put onto one museum palette)." % (
                each["2F"]["tiles"], each["2F"]["palettes"], each["2F"]["clashes"], moved["2F"]), tail]),
        "3F": ("05_function_room_3f.png", "G3  City Hall 3F, the function room on the evening of the dinner (21 x 12, 3x)", [
            "The dinner for the water fund after Larry's Badge: the three Tycoons (Lee, Pak, Choi) at the round "
            "tables, Quek, a cook at the buffet. A casino patron leaves the washroom; his key card is on the floor "
            "by the basins (an object event, not a tile). Finding it opens the casino's second way in.",
            "The washroom: green tiles from Lilycove's 2F, two cubicles, two basins and a mirror (all new). The room is "
            "empty on other days (no NPCs, tables bare).",
            "This room: %d tiles, %d palettes, clashes %d (%d borrowed tiles put onto one museum palette)." % (
                each["3F"]["tiles"], each["3F"]["palettes"], each["3F"]["clashes"], moved["3F"]), tail]),
    }
    for k, r in rooms.items():
        fn, title, notes = capt[k]
        compose([("", r.render())], title, notes, os.path.join(OUT, fn))
    rows = pieces_sheet()
    compose([(c, up(i, 5)) for c, i in rows[:2]], "G3  New pieces inside, V1 and V2 (5x)", [], os.path.join(OUT, "_p1.png"))
    sheet_rows = [(c, up(i, 5)) for c, i in rows]
    compose(sheet_rows, "G3  New pieces inside, V1 then V2, beside the vanilla pieces they sit with (5x)", [
        "V1: first pass, flat. V2: lit frames (light top and left, darker right and foot), a 1 px wall shadow, faces "
        "and shoulders shaded from the left, the placard leaning back with a lit top edge, the cubicle partitions' "
        "lit tops and a gap at the foot, basins as ovals you look into, one glint on the mirror.",
        "Colours: only the Lilycove Museum's own (its palettes 6-9, 11 and 12). Writing is the invented alphabet "
        "(dev_scripts/gateways/sign_font.txt); the petition's lines are too small to be letters.",
    ], os.path.join(OUT, "06_new_pieces_v1_v2.png"), cols=1)
    os.remove(os.path.join(OUT, "_p1.png"))
    print(tail, moved)
    for k, v in each.items():
        print(k, v)


if __name__ == "__main__":
    main()
