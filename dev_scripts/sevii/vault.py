"""Morty's Gym, Five Island: the lobby and the Vault under it (S4). Sky Pillar's paving and walls in slate and violet, with tombs, stone lanterns
and barred doorways made of solids (tile_depth's Stage).

The rooms and their solver are in wisps.py; src/sevii_gyms.c moves the wisps. Each lantern's two squares and each door's two squares are pairs of
metatiles, an even one for dark (or shut) and the odd one after it for lit (or open). usage: .venv/bin/python -B dev_scripts/sevii/vault.py [shot.png]
"""
import sys
from PIL import Image
import kit as K
import wisps as Z
from depth_kit import *

W = Z.W + 2; MID = 1 + Z.W // 2                                        # the map's width, and the column of every doorway
PLAN = ['top', 'wall'] + ['hall'] * 5 + sum((['top', 'wall'] + ['r%d' % k] * Z.H + ['ante'] * 2 for k in (2, 1, 0)), []) + ['ante']
LOBBY = ['top', 'wall'] + ['lobby'] * 6
ROOM_Y = [PLAN.index('r%d' % k) for k in range(3)]                     # the map row of each room's first line; its door is in the two rows above
S, WALK = 0x400, 0x3000

# ---------------------------------------------------------------- colours. 6: the paving and walls, recoloured. 11: stone, iron and flame. 12: the Gym's statues
G0, G1, G2, G3, G4, G5 = (222, 222, 238), (180, 180, 205), (139, 139, 172), (106, 106, 139), (74, 74, 106), (49, 49, 82)
VOID = (24, 16, 41)
M1, M2 = (123, 148, 123), (90, 115, 106)                                # moss
FL0, FL1, FL2, FL3 = (255, 255, 255), (222, 205, 255), (172, 139, 246), (115, 82, 205)
W0, W1 = (152, 136, 184), (112, 96, 136)                                # the wall's top, for what hangs over a doorway
PAL11 = [(115, 197, 164), G0, G1, G2, G3, G4, G5, VOID, M1, M2, FL0, FL1, FL2, FL3, W0, W1]
STONE = (G0, G1, G2, G3, G4)


def cool(r, g, b):
    """Sky Pillar's tan and grey, towards slate and violet"""
    if r > b + 8: v = (r + g + b) / 3; return int(v * .86 + 4), int(v * .80), int(v * 1.04 + 8)       # its tan walls
    return int(r * .84), int(g * .80), int(b * .98)


# ---------------------------------------------------------------- the pieces. Each is drawn at its own square, with room above
def headstone(st, x, y, kind):
    """kind 0 and 2: a round-topped stone on a plinth, with a Poké Ball cut in it. kind 1: a low chest with a lid"""
    if kind == 1:
        st.block(chamfer(x + 1, x + 14, y + 6, y + 13, 1), 0, 1, G4, G5)
        st.block(chamfer(x + 2, x + 13, y + 7, y + 12, 1), 1, 5, G3, lambda a, z, f: G5 if z == 1 else G3 if f == 'l' else G5 if f == 'r' else G4 if (a - x) % 4 == 1 else G3)
        top = chamfer(x + 1, x + 14, y + 6, y + 13, 2)
        st.block(top, 5, 7, lambda a, b: G0 if (a, b - 1) not in top or (a - 1, b) not in top else G3 if a in (x + 7, x + 8) and y + 8 <= b <= y + 11 or b == y + 9 and x + 5 <= a <= x + 10 else M1 if (a * 7 + b * 3) % 23 == 0 else G1, lambda a, z, f: G2 if f != 'r' else G4)
        return
    st.block(chamfer(x + 1, x + 14, y + 8, y + 14, 1), 0, 2, lambda a, b: G1 if b < y + 10 or a == x + 2 else M1 if (a + b * 5) % 11 == 0 else G2, lambda a, z, f: G4 if f != 'r' else G5)
    h = lambda a: 13 - {0: 3, 1: 1, 9: 1, 10: 3}.get(a - x - 3, 0)     # noqa: E731
    for a in range(x + 3, x + 14):
        for b in range(y + 9, y + 12): st.dot(a, b, h(a), G0 if b == y + 9 or a < x + 5 else G1)
        for z in range(2, h(a)): st.dot(a, y + 12, z, G1 if a == x + 3 else G4 if a >= x + 12 else G5 if z == 2 else M2 if kind == 2 and (a * 3 + z * 5) % 13 < 2 and z < 6 else G2)
    for j, r in enumerate(('.kkk.', 'k...k', 'kkokk', 'k...k', '.kkk.')):
        for i, c in enumerate(r):
            if c != '.': st.dot(x + 6 + i, y + 12, 10 - j, G4 if c == 'k' else G0)


def lantern(lit):
    """a stone lantern, 16x32: a foot, a post, a firebox with a window in front, and a wide roof you look down on"""
    a = Art(16, 32); st = Stage(a, 16)
    st.block(chamfer(2, 13, 8, 14, 2), 0, 2, lambda x, y: G1 if y == 8 or x == 2 else G2, lambda x, z, f: G3 if f != 'r' else G5)
    st.block(chamfer(5, 10, 9, 13, 1), 2, 6, G2, lambda x, z, f: G5 if z == 2 or x == 10 else G1 if x == 5 else G4 if x == 9 else G3)
    st.block(chamfer(3, 12, 7, 13, 1), 6, 7, G0, lambda x, z, f: G1 if f != 'r' else G4)
    st.block(chamfer(3, 12, 7, 13, 1), 7, 18, G2, lambda x, z, f: G5 if x == 12 else G4 if z == 7 or x == 11 else G0 if x == 3 else G1)
    for i in range(5, 11):
        for z in range(8, 16): st.dot(i, 13, z, (FL0 if i in (7, 8) and 9 <= z <= 13 else FL1 if i in (6, 7, 8, 9) and z < 15 else FL2) if lit else G5 if i in (5, 10) or z == 15 else VOID)
    roof = chamfer(1, 14, 5, 14, 3); u, v = lambda x: abs(x - 7.5) / 7, lambda y: abs(y - 9.5) / 5                        # noqa: E731
    st.surface(roof, lambda x, y: 18 + 4.2 * (1 - max(u(x), v(y))), lambda x, y, z: (G0 if x < 8 else G3) if u(x) > v(y) else G1 if y > 9 else G2, (G4,))
    turned(st, 8, 9, [1.8, 1.4, 1.9], 22, (G0, G1, G2, G3))
    return a


def door(shut):
    """a doorway in the wall, 16x32. Its passage goes under the people who walk through; the lintel and the wall's top go over them"""
    low, top = Art(16, 32), Art(16, 32)
    for y in range(32):
        for x in range(16): low.put(x, y, G4)
    for y in range(13, 32):
        for x in range(1, 15): low.put(x, y, VOID if y < 22 else G5 if y < 28 or x < 4 or shut else G4)
    for y in range(12, 32):
        for x, c in ((0, G1), (1, G2), (14, G4), (15, G5)): top.put(x, y, c)
    for x in range(16):
        for y in range(9): top.put(x, y, W0 if 1 <= y <= 5 else W1)
        top.put(x, 9, G0); top.put(x, 10, G1); top.put(x, 11, G2 if x % 6 else G4); top.put(x, 12, G4 if 1 < x < 14 else G3)
    if shut:
        for x in (3, 6, 9, 12):
            for y in range(13, 30): top.put(x, y, G1 if y < 28 else G2); top.put(x + 1, y, G4)
        for y in (17, 26):
            for x in range(2, 14): top.put(x, y, G1 if (x - 3) % 3 else G0); top.put(x, y + 1, G4)
        for j, r in enumerate(('.pqqp.', '.q..q.', 'wwwwww', 'wvvvvp', 'wvxxvp', 'wvvvvp', 'ppppqq')):                   # a lock the colour of the flames
            for i, c in enumerate(r):
                if c != '.': top.put(5 + i, 18 + j, {'w': FL1, 'v': FL2, 'p': FL3, 'q': G4, 'x': VOID}[c])
    return low, top


def side(left):
    """the top of a wall that runs away from you: the void outside, and a lit edge"""
    a = Art()
    for y in range(16):
        for x in range(16):
            u = x if left else 15 - x; a.put(x, y, VOID if u < 8 else G4 if u == 8 else (G1 if left else G0) if u == 9 else G2 if u < 14 else G3 if u == 14 else G4)
    return a


def main():
    s = K.Set('pacifidlog', 'vault', 'general'); s.palette(11, PAL11); src = K.tsio.Pair('primary/building', 'secondary/sootopolis_gym')
    s.tint(6, cool); s.palette(12, [(int(r * .88), int(g * .86), min(248, int(b * 1.12))) for r, g, b in src.pal(8)]); arch = {0x23B: 0, 0x23C: 0, 0x23D: 0, 0x243: 0, 0x244: 0x60, 0x245: 0}
    keep = {0x222, 0x223, *arch}; pic = {n: s.img(n) for n in (0x2BD, 0x2BE, 0x227, 0x22F)}; s.keep(keep); floor = pic[0x2BD]; pal = s.pair.pal(6)
    dark = {c: min(pal[1:15], key=lambda p: sum((u * .78 - v) ** 2 for u, v in zip(c, p))) for c in pal}
    out = []; pieces = {'lantern': (lantern(False).img(), lantern(True).img()), 'door': [a.img() for k in (True, False) for a in door(k)[::-1]]}; first = {}

    def pair(low0, t0, t1, kind, low1=None):
        """two metatiles in a row, the first on an even number"""
        if len(s.metas) % 2: s.add(floor, None, 6)
        n = None
        for low, t in ((low0, t0), (low1 or low0, t1)):
            im, p = low if isinstance(low, tuple) else (low, 6); k = s.add(im, t, 11, kind, lowpal=p); n = k if n is None else n
        return n

    for plan in (PLAN, LOBBY):
        h = len(plan); ground = Image.new('RGBA', (W * 16, h * 16)); a = Art(W * 16, h * 16); st = Stage(a, 0); solid, lamps, lit, doors, foot = {}, [], [], [], set()
        for y, k in enumerate(plan):
            for x in range(W): ground.paste(pic[0x227 if k == 'top' else 0x22F if k == 'wall' else 0x2BE if plan[y - 1] == 'wall' else 0x2BD], (x * 16, y * 16))
        if plan is PLAN:
            for k, r in enumerate(Z.ROOMS):
                y0 = ROOM_Y[k]; doors.append((MID, y0 - 2)); n = 0
                for y, l in enumerate(r):
                    for x, c in enumerate(l):
                        if c == '#': headstone(st, (x + 1) * 16, (y0 + y) * 16, (x + y) % 3 if x < Z.W // 2 else (Z.W - 1 - x + y) % 3); solid[x + 1, y0 + y] = 1
                        if c == 'o': lamps.append((x + 1, y0 + y))
            lit = [(x, y) for x in (2, W - 3) for y in (3, 5)]
        else: lit = [(1, 2), (6, 2)]
        for x, y in lamps + lit: solid[x, y] = 1; foot |= {(x * 16 + i, y * 16 + j) for i in range(3, 13) for j in range(6, 14)}
        for x, y in solid:
            if (x, y) not in lamps + lit: foot |= {(x * 16 + i, y * 16 + j) for i in range(1, 15) for j in range(7, 15)}
        gp = ground.load(); shade = floor_shade(a, foot, 2)
        for y, k in enumerate(plan):
            if k not in ('top', 'wall'): shade |= {(16 + i, y * 16 + j) for i in range(3) for j in range(16)}
            else: shade |= {(16 + i, y * 16 + j) for i in range(2) for j in range(8 if k == 'top' else 0, 16)}
        for p in shade: gp[p] = (*dark[min(pal, key=lambda q: sum((u - v) ** 2 for u, v in zip(q, gp[p])))], 255)
        art = a.img(); g = []; part = lambda im, x, y: im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))          # noqa: E731
        L, R = s.add(side(True).img(), None, 11), s.add(side(False).img(), None, 11); known = {}
        for y, k in enumerate(plan):
            row = [L | S]
            for x in range(1, W - 1):
                lo, up = part(ground, x, y), part(art, x, y); over = any(up.tobytes()[3::4]); wall = k in ('top', 'wall'); key = lo.tobytes(), up.tobytes() if over else b''; v = None
                for at, what in ([(p, 'lantern') for p in lamps + lit] + [(p, 'door') for p in doors]):
                    top = at if what == 'door' else (at[0], at[1] - 1); part_ = 0 if (x, y) == top else 1 if (x, y) == (top[0], top[1] + 1) else None
                    if part_ is None: continue
                    t = [q.crop((0, part_ * 16, 16, part_ * 16 + 16)) for q in pieces[what]]; kk = (what, part_) + key
                    if kk not in first:
                        under = [lo, None]
                        if what == 'door':
                            under = [(t[1], 11), (t[3], 11)]; t = [t[0], t[2]]
                        first[kk] = pair(under[0], t[0], t[1], K.NORMAL if not part_ else K.COVERED, under[1])
                    v = first[kk] + (at in lit); v |= S if what == 'door' or part_ or wall else WALK
                if v is None:
                    if key not in known: known[key] = s.add(lo, up if over else None, 11 if over else 6, K.COVERED, lowpal=6)
                    v = known[key] | (S if wall or (x, y) in solid else WALK)
                row.append(v)
            g.append(row + [R | S])
        for i in (0, 1): g[-1][MID + i] = 0x222 + i | WALK
        if plan is LOBBY:
            for i in range(3): g[0][7 + i], g[1][7 + i] = 0x23B + i | S, 0x243 + i | (0 if i == 1 else S)
            for n, b in arch.items(): s.attrs[n - 512] = b
            p_ = [Image.new('RGBA', (16, 16)) for _ in 'ab']
            for im, n in zip(p_, (0x217, 0x21F)):
                for i in range(4): src.render_entry(im, src.meta(n)[4 + i], i % 2 * 8, i // 2 * 8, transparent=True)
            for x in (MID - 2, MID + 3): g[-3][x], g[-2][x] = s.add(floor, p_[0], 12, lowpal=6) | S, s.add(floor, p_[1], 12, lowpal=6) | S
        out.append(g)
    void = s.add(Image.new('RGBA', (16, 16), (*VOID, 255)), None, 11); s.save()
    for n, g in zip(('FiveIsland_Gym_B1F', 'FiveIsland_Gym_1F'), out): K.layout(n, [v for r in g for v in r], W, 'gTileset_General', 'gTileset_Vault', [void | S] * 4)
    K.tileset('Vault', 'vault', note="Morty's Gym (dev_scripts/sevii/vault.py)")
    print(len(s.metas), 'metatiles', len(s.tiles), 'tiles,', len(s.free), 'free; rooms start at', ROOM_Y, 'map', W, 'by', len(PLAN), {k: hex(v) for k, v in first.items() if 0} or sorted(hex(v) for v in set(first.values())))
    return s, out


if __name__ == '__main__':
    s, out = main()
    if len(sys.argv) > 1:
        b, l = out; on = [[v | 1 if v & 1023 in SW else v for v in r] for SW in [set()] for r in b]; ims = [s.draw([v for r in g for v in r], W, 2) for g in (b, l)]
        o = Image.new('RGB', (ims[0].width * 2 + 10, ims[0].height // 2 + 20)); half = ims[0].height // 2 // 32 * 32
        o.paste(ims[0].crop((0, 0, ims[0].width, half + 20)), (0, 0)); o.paste(ims[0].crop((0, half, ims[0].width, ims[0].height)), (ims[0].width + 10, 0)); o.save(sys.argv[1]); ims[1].save(sys.argv[1].replace('.png', '_1f.png'))
