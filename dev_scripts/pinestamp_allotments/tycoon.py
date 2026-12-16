"""Mockups of the tycoon for phase T1 (docs/orchid/pinestamp_tycoon.md), for the owner to pick from. Nothing in graphics/ is touched.
Picked 16 December 2026: all three men (install_tycoons.py puts them in), and none of the stalls. He keeps the spare orange one.
Three looks, each a battle sprite (64x64) and an overworld sheet (9 frames of 16x32), made the way the Gym Leaders' were
(dev_scripts/gym_leaders/leaders.py): a vanilla body, recoloured, with the gear drawn on top. And three stalls in his colours, built
from the market's own parts (dev_scripts/pinestamp_tileset/stalls2.py) in the palettes gTileset_Pinestamp already has.
Run:  .venv/bin/python -B dev_scripts/pinestamp_allotments/tycoon.py   -> mockups/tycoon_*.png"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
for d in ("gym_leaders", "pinestamp_tileset"):
    sys.path.insert(0, os.path.join(HERE, "..", d))
import leaders as L  # noqa: E402
from leaders import F, FLESH, SKIN, TAN, WX, load, ow_sheet, remap, stamp  # noqa: E402
import mockups2 as M2  # noqa: E402
import sheet as Z  # noqa: E402
import stalls as V1  # noqa: E402
import stalls2 as S2  # noqa: E402
from core import P  # noqa: E402

OUT = L.OUT = os.path.join(HERE, "mockups")
L.PAL.update({
    # s S D K suit, light to dark; g G greys; t T the tie or shirt; y Y gold
    "tycoon_a": {**SKIN, **WX, "s": "fff6de", "S": "e6d5ac", "D": "b49c73", "K": "5a4a41", "g": "d5d5cd", "G": "a4a49c", "t": "4ab483", "T": "207352"},
    "tycoon_b": {**SKIN, **WX, "s": "528b7b", "S": "31625a", "D": "204541", "K": "182929", "g": "dedee6", "G": "acacb4", "e": "73737b", "y": "ffd55a", "Y": "bd8329"},
    "tycoon_c": {**TAN, **WX, "s": "fff6de", "S": "e6d5ac", "D": "b49c73", "k": "292931", "h": "5a5a6a", "t": "e65a4a", "T": "9c2939", "y": "ffd55a", "o": "f68b31", "n": "5aa44a"},
})


# ---------------------------------------------------------------- A, the hotelier: linen suit, Panama hat, jade cane (Gentleman)
def a_front():
    c = load(F + "gentleman.png", (0, 0, 64, 64))

    def f(x, y, v):
        if v in FLESH:
            return FLESH[v]
        if y <= 15 and v in "5678" and x >= 28:
            return "t" if y == 10 and v == "6" else "T" if y == 11 and v in "678" else {"5": "s", "6": "S", "7": "D", "8": "K"}[v]
        if y >= 55 and v in "7":
            return "D"
        return {"5": "s", "6": "S", "7": "D", "8": "K", "9": "g", "a": "g", "b": "G", "c": "t", "d": "T", "e": "w", "f": "K" if y < 55 else "x"}[v]
    remap(c, f)
    for y in range(44, 62):                                                    # the cane's dark side
        for x in range(40, 46):
            if c[y][x] == "K" and y < 60 and x >= 42:
                c[y][x] = "T" if c[y][x - 1] in "tT" else c[y][x]
    return c


def a_ow(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v in FLESH:
            return FLESH[v]
        if v in "89a":
            return {"8": "t", "9": "t", "a": "T"}[v]
        if v in "567":
            return {"5": "g", "6": "G", "7": "K"}[v]
        if v == "f" and face == "up" and 23 <= y <= 26 and 4 < x < 11:
            return "D"                                                          # the vents, or they look like eyes
        return {"b": "s", "c": "S", "d": "K" if y <= 12 or y >= 27 else "D", "e": "w", "f": "x"}[v]
    remap(f, m)


# ---------------------------------------------------------------- B, the banker: bottle-green suit, gold tie, silver hair (FRLG Gentleman)
def b_front():
    c = load(F + "gentleman_frlg.png", (0, 0, 64, 64))

    def f(x, y, v):
        if v in FLESH:
            return "K" if v == "4" and y >= 50 else FLESH[v]
        if y <= 18 and v in "5679abf8":
            return {"9": "w", "a": "g", "b": "G", "5": "e", "6": "e", "7": "e", "8": "K", "f": "K"}[v]
        return {"5": "s", "6": "S", "7": "D", "8": "K", "9": "w", "a": "g", "b": "G", "c": "y", "d": "Y", "e": "w", "f": "x"}[v]
    remap(c, f)
    stamp(c, 37, 24, ["yy", "Yy"])                                             # a gold pocket square
    return c


def b_ow(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v in FLESH:
            return FLESH[v]
        if y <= 21 and v in "dc7bf":
            edge = v == "f" and not (face == "down" and 18 <= y <= 20 and 4 < x < 11) and not (face == "side" and x == 5 and y >= 18)
            return {"d": "G", "c": "g", "7": "e", "b": "w", "f": "e" if edge else "x"}[v]
        return {"c": "s", "d": "S", "b": "g", "e": "w", "7": "K", "5": "y", "6": "Y", "8": "y", "9": "x", "a": "x"}.get(v, "x")
    remap(f, m)
    if face == "down":
        stamp(f, 7, 23 + dy, ["yY", "yY", "yY"]), stamp(f, 6, 21 + dy, ["gggg"])
    if face == "side":
        stamp(f, 3, 21 + dy, ["gg"])


# ---------------------------------------------------------------- C, the big boss: batik shirt, sunglasses, a carrot (Giovanni's pose, like Larry)
def c_front():
    c = load(F + "leader_giovanni_frlg.png", (0, 0, 64, 64))
    stamp(c, 13, 12, ["_________"] * 7)

    def f(x, y, v):
        if v in FLESH:
            return FLESH[v]
        if y <= 8 and v in "bcf9":
            return {"b": "h", "c": "k", "f": "k", "9": "k"}[v]
        if v in "567":
            return "S"
        if v in "da8e" and y < 34 and x > 33 and y > 18:
            return "S"                                                          # Giovanni's badge
        if v in "da8e" and y < 34:
            return "T" if v in "a8" else "t"
        if y >= 59 and v in "bc9":
            return "k"
        return {"b": "s", "c": "S", "9": "D", "d": "S", "a": "D", "8": "D", "e": "w", "f": "x"}[v]
    remap(c, f)
    for y in range(15, 34):                                                    # the shirt's print
        for x in range(28, 42):
            if c[y][x] == "t" and (x * 3 + y * 5) % 7 == 0:
                c[y][x] = "y"
    stamp(c, 29, 9, ["kkkkkkkkkk", ".khkk.khkk", "..kk...kk."])                # sunglasses
    stamp(c, 12, 14, ["..n.n..",                                              # a carrot, out of the mud
                      "n.nnn.n",
                      ".nnnnn.",
                      ".xnnnx.",
                      "xoyoxx.",
                      "xoyoox.",
                      ".xoyox.",
                      ".xooox.",
                      "..xox..",
                      "..xx..."])
    return c


def c_ow(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v in FLESH:
            return FLESH[v]
        if y <= 20:
            return {"d": "k", "c": "h", "7": "k"}.get(v, "k")
        return {"c": "s", "d": "S", "b": "t", "e": "t", "7": "k", "8": "T", "9": "k", "a": "k"}.get(v, "x")
    remap(f, m)
    if face == "down":
        stamp(f, 4, 16 + dy, ["kaaaaaak", "aaaaaaaa", "kkkkkkkk", "akhaakha"]), stamp(f, 7, 23 + dy, ["tt", "yt", "ty"])
    if face == "side":
        stamp(f, 3, 18 + dy, ["kkkkk", "khk.."])


LOOKS = [("tycoon_a", "A  The hotelier", "Linen suit, Panama hat, jade cane", a_front, "gentleman", a_ow),
         ("tycoon_b", "B  The banker", "Bottle-green suit, gold tie, silver hair", b_front, "giovanni", b_ow),
         ("tycoon_c", "C  The big boss", "Cream suit, batik shirt, sunglasses, carrot", c_front, "giovanni", c_ow)]


# ---------------------------------------------------------------- the stalls
def sign(p, board, edge):
    """a plaque over the front of the roof: a plate between a fork and a knife"""
    a = Z.Art(48, 64)
    e, b, w, s = p[edge], p[board], p["w"], p["s"]
    for y, r in enumerate((".eeeeeeeeeeeeeeee.", "ebbbbbbbbbbbbbbbbe", "ebwbwbbwwwwbbbwwbe", "ebwbwbwwsswwbbwwbe", "ebwwwbwswwswbbwwbe", "ebbwbbwswwswbbwwbe",
                           "ebbwbbwwsswwbbwbbe", "ebbwbbbwwwwbbbwbbe", "ebbbbbbbbbbbbbbbbe", ".eeeeeeeeeeeeeeee.")):
        for x, ch in enumerate(r):
            if ch != ".":
                a.put(15 + x, 6 + y, {"e": e, "b": b, "w": w, "s": s}[ch])
    return a


def tags(a, ink):
    """price tags on the front of the crates, all the same"""
    for x in (5, 21, 37):
        for y, r in enumerate(("wwwwww", "wiwiis", "wiwiis", "ssssss")):
            for i, ch in enumerate(r):
                a.put(x + i, 54 + y, {"w": P[10]["w"], "s": P[10]["s"], "i": ink}[ch])


def his(roof, front, goods, n, r, gold=None, board="c", edge="e"):
    """a stall with its white stripes turned gold where asked, the plaque and the tags"""
    b, f = S2.stall(roof, "boards", front, goods, n, r, cut=S2.NONE)
    p = P[n]
    if gold:
        for y in range(28):
            for x in range(48):
                if f.px[y][x] in (p["w"], p["s"]):
                    f.px[y][x] = p[gold[0] if f.px[y][x] == p["w"] else gold[1]]
    f.blit(sign(p, board, edge))
    tags(f, P[10]["x"])
    return b, f


STALLS = [("1  Green and gold", "The greengrocer's colours, gone up in the world", lambda: his("awning", "crates", V1.produce, 10, "abc", "de", "c", "d")),
          ("2  Red and gold", "Luck and money: a hint of the casino", lambda: his("tent", "crates", V1.produce, 8, "abc", "de", "c", "e")),
          ("3  White and gold", "A hotel marquee, too clean for a market", lambda: his("awning", "crates", V1.produce2, 8, "def", None, "f", "e"))]


def scene(stall, ow):
    """7 x 6 cells of the green: the stall with its hand, him in front of it, the player"""
    im = Z.ground(7, 6)
    Z.paste(im, stall[0], 32, 16), Z.npc(im, "team_aqua/aqua_member_m.png", 3, 3), Z.paste(im, stall[1], 32, 16)
    fig = L.rgba(ow)
    im = im.convert("RGBA")
    im.alpha_composite(fig.crop((0, 0, 16, 32)), (16, 56)), im.alpha_composite(fig.crop((32, 0, 48, 32)), (96, 64))
    return im.convert("RGB")


def board(cells, path, title, sub):
    Z.board(os.path.join(OUT, path), title, sub, cells, 1, 1700)


def up(im, k):
    return im.resize((im.width * k, im.height * k), 0)


def look(front, ow):
    """the battle sprite 6x, the overworld sheet 4x under it"""
    im = Z.Image.new("RGBA", (9 * 64, 384 + 140), (150, 190, 180, 255))
    im.alpha_composite(up(L.rgba(front), 6), (0, 0))
    im.alpha_composite(up(L.rgba(ow).crop((0, 4, 16, 32)), 8), (416, 130))
    for j, k in enumerate((0, 3, 4, 1, 5, 6, 2, 7, 8)):
        im.alpha_composite(up(L.rgba(ow).crop((k * 16, 0, k * 16 + 16, 32)), 4), (j * 64, 392))
    return im.convert("RGB")


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    art = [(t, n, L.image(fr(), L.PAL[k], k + "_front"), L.image(ow_sheet(body, fn), L.PAL[k], k + "_ow")) for k, t, n, fr, body, fn in LOOKS]
    built = [(t, n, d()) for t, n, d in STALLS]
    for n, d in S2.STALLS + [("packed", lambda: M2.S2.packed())]:                # what the tileset has already
        s = d()
        for a in (M2.layers(*s) if isinstance(s, tuple) else (s,)):
            Z.check("old", a)
    for t, n, s in built:
        for a in M2.layers(*s):
            Z.check(t, a)
    print("clashes:", [b for b in Z.BAD if b[0] != "old"])
    board([("%s: %s" % (t, n), look(fr, ow)) for t, n, fr, ow in art], "tycoon_1_looks.png", "Grand Table's owner: three looks",
          "Pick one. Battle sprite and overworld sheet, each a vanilla body recoloured with the gear drawn on. 15 colours at most")
    board([("%s: %s. %d new tiles" % (t, n, Z.BY[t]), up(scene(s, art[i][3]), 5)) for i, (t, n, s) in enumerate(built)], "tycoon_2_stalls.png",
          "Grand Table's stall: three looks", "Pick one, with any of the three men. No new palettes; the tileset has 64 free tiles")
