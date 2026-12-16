"""Carmine's mochi stall: three ideas on the market's own stand, so the roofs, posts and counter are tiles the town already has.
usage: .venv/bin/python -B dev_scripts/kitakami/stall.py   -> new tiles each needs in both of the town's tilesets, writes nothing"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "pinestamp_tileset"))
from core import *  # noqa: F401,F403
import stalls2 as S
from pitch_stall import new_tiles

W, H = 48, 64
BALL = ".12. 1112 1122 .22."


def ball(a, x, y, c):
    p = P[9]; a.rows(x, y, BALL, {**p, "1": p[c[0]], "2": p[c[1]]})


def goods(a):
    """a mortar of pounded rice, a board of finished mochi, and a tray piled with the rest"""
    p = P[9]
    for i in range(9):                                                      # the mallet, leaning in the mortar
        a.put(12 - i // 2, 30 + i, p["L"]), a.put(13 - i // 2, 30 + i, p["D"])
    a.rows(1, 37, "...KKKKKKKK... .KKLLLLLLLLKK. KLLDDDDDDDDLLK KLDwwwwwwsDDMK KLDwwwwwssDDDK KLLDsssssDDMDK .KLLLMMMMMDDK. .KLLMMMMMMDDK. ..KLLMMMMDDK.. ..KLMMMMMDDK.. .KLLMMMMMMDDK. .KKKKKKKKKKKK.", p)
    for x0, x1 in ((17, 30), (34, 46)):                                     # two low wooden trays
        a.rect(x0, 47, x1, 47, p["K"]), a.rect(x0, 48, x1, 48, p["L"]), a.rect(x0, 49, x1, 49, p["K"])
    for k, c in enumerate(("ws", "de", "xy")):
        ball(a, 18 + 4 * k, 44, c)
    for x, y, c in ((38, 38, "de"), (36, 41, "ws"), (40, 41, "xy"), (34, 44, "xy"), (38, 44, "de"), (42, 44, "ws")):
        ball(a, x, y, c)
    return a


def planks():
    """the satay grill's plank roof, with its curtain in Carmine's navy: the white rounds on it are already mochi"""
    return S.stall("yatai", "boards", "boards", goods, 9, "bci", cut=S.NONE)


def thatch():
    """a Kitakami farmhouse roof, as on the coconut stall, over a short navy curtain"""
    b, f = S.stall("thatch", "boards", "boards", goods, 9, cut=S.NONE); p = P[9]
    for x in range(6, 42):
        n = (x - 6) % 12
        for y in range(24, 30):
            if n == 11 and y > 25 or (y == 29 and n in (0, 10)):
                continue
            f.put(x, y, p["i"] if y in (24, 29) or n == 10 else p["b"] if n == 0 else p["c"])
    for k in range(3):
        f.rows(10 + 12 * k, 25, ".ww. wwws wsss", p)
    return b, f


def awning():
    """the usual awning in navy and white"""
    return S.stall("awning", "boards", "boards", goods, 9, "bci", cut=S.NONE)


IDEAS = [("A", "Plank roof, navy curtain with white mochi on it", planks), ("B", "Straw roof, short navy curtain", thatch), ("C", "Navy and white awning", awning)]

if __name__ == "__main__":
    for k, n, f in IDEAS:
        print(k, n, {rel: new_tiles(f(), rel) for rel in ("pinestamp", "pinestamp_festival")})
