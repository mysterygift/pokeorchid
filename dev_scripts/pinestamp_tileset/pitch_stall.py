"""The player's own stall for their pitch on the green, farm phase 7: three ideas, built from the same stand as every other stall.
usage: .venv/bin/python -B dev_scripts/pinestamp_tileset/pitch_stall.py   -> tiles each needs in the installed tilesets, writes nothing
The mockup sheet is drawn by dev_scripts/pinestamp_allotments/mock_phase7.py stalls"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from core import *  # noqa: F401,F403
import stalls as V1, stalls2 as S
from mockups2 import layers
import sheet as Z

W, H, SPROUT = 48, 64, ".wwws. wcwwcs wbccbs wwcwss .wsss."


def goods(a):
    """a bit of everything: pumpkins, jam and greens"""
    p = P[10]
    V1.tray(a, p, 1, 15, V1.heap(p, "..c.. .dee. deeef eeeff .eff.", 5))    # pumpkins
    for x, y in ((19, 41), (25, 41), (17, 45), (22, 45), (27, 45)):         # jam jars with green lids
        a.rows(x, y, "abbc xwxK xwxK xxxK .KK.", p)
    V1.tray(a, p, 32, 15, V1.heap(p, ".aba. awabb aabbc babbc .bcc.", 5))   # cabbages
    return a


def curtain_stall():
    """plank roof and a green curtain with the farm's sprout on it"""
    b, f = S.stall("yatai", "boards", "crates", goods, 10, cut=S.NONE)
    for k in range(3):
        f.rows(5 + 16 * k, 21, SPROUT, P[10])
    return b, f


def striped_stall():
    """the usual awning in green and gold, the farm's colours, where the others have white"""
    b, f = S.stall("awning", "boards", "crates", goods, 10, cut=S.NONE)
    p = P[10]
    for y in range(27):
        for x in range(W):
            c = f.px[y][x]
            if c in (p["w"], p["s"]):
                f.px[y][x] = p["f"] if x > W / 2 and S.hip_parts(x, y) == "r" else p["d"] if c == p["w"] else p["e"]
    return b, f


def thatch_stall():
    """thatched with the farm's own straw, and bunting under the eave"""
    b, f = S.stall("thatch", "boards", "crates", goods, 10, cut=S.NONE)
    p = P[10]
    for x in range(5, 43):
        f.put(x, 24, p["K"])
        n = (x - 5) % 8; k = (x - 5) // 8
        if n in (1, 2, 3, 4, 5):
            c = "bexdb"[k % 5]
            for y in range(25, 28):
                if abs(n - 3) <= 27 - y:
                    f.put(x, y, p[c])
    return b, f


IDEAS = [("A", "Plank roof, green curtain with the farm's sprout", curtain_stall), ("B", "Green and gold awning", striped_stall), ("C", "Straw roof and bunting", thatch_stall)]


def variants(t):
    h = tuple(r[::-1] for r in t)
    return t, h, t[::-1], h[::-1]


def new_tiles(art, rel):
    """8 x 8 tiles of both layers that the installed tileset doesn't have, and how many it has free"""
    s = tsio.Tileset("secondary/" + rel); g = tsio.Tileset("primary/general")
    have = {tuple(map(tuple, t)) for t in g.tiles + s.tiles}; used = {e & 1023 for m in s.metatiles for e in m if e & 1023 >= 512}
    free = sum(1 for i in range(1, 496) if 512 + i not in used and not any(map(any, s.tiles[i]))); new, clash = {}, []
    for a in layers(*art):
        for y in range(0, a.h, 8):
            for x in range(0, a.w, 8):
                px = [a.px[y + j][x:x + 8] for j in range(8)]; cols = {c for r in px for c in r if c}
                if not cols:
                    continue
                fit = [n for n in (8, 9, 10, 12, 2, 3) if cols <= set(Z.PALS[n])]
                if not fit:
                    clash.append((x, y)); continue
                keys = [tuple(tuple(Z.PALS[n].index(c) + 1 if c else 0 for c in r) for r in px) for n in fit]
                if not any(v in have or v in new for k in keys for v in variants(k)):
                    new[keys[0]] = 1
    return len(new), free, clash


if __name__ == "__main__":
    for k, n, f in IDEAS:
        print(k, n, {rel: new_tiles(f(), rel) for rel in ("pinestamp", "pinestamp_festival")})
