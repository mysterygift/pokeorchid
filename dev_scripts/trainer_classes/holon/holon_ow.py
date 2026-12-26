"""Holon overworld people, mockups (2026-12-26): Farmer, Mentor, Fieldworker and Adventurer,
after the owner's TCG cards. Each starts from a vanilla sheet and is repainted, never drawn from scratch.

All four share one palette, npc_holon (written to holon/out/npc_holon.pal), so a Holon street full
of them costs a single OBJ palette slot.

    ../../.venv/bin/python holon/holon_ow.py      (from dev_scripts/trainer_classes)

Edits are made on the three standing frames (0 down, 1 up, 2 left) and carried over to the walk
frames by `carry`: the head is rigid, so everything above HEAD_ROW is moved with the walk bob; below
it a pixel only changes where the walk frame still shows the same original pixel (arms swing).
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..'))
import kit  # noqa: E402
from kit import Pic, load_ow, write_jasc, ow_preview, ow_gif  # noqa: E402
from PIL import Image  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, 'out')
os.makedirs(OUT, exist_ok=True)

PAL = [
    (115, 197, 164),                                      # 0 transparent
    (255, 213, 180), (255, 197, 148), (222, 148, 115),    # 1-3 skin
    (123, 65, 65),                                        # 4 skin outline
    (222, 172, 90), (156, 98, 57), (82, 49, 24),          # 5-7 brown: overalls, jacket, hat, pack, cane
    (164, 172, 82), (106, 115, 49), (49, 57, 24),         # 8-A olive: cap, field jacket, shirt, hair
    (197, 197, 213), (115, 123, 156), (41, 49, 82),       # B-D slate: shading on white, navy hair, steel
    (255, 255, 255), (0, 0, 0),                           # E white, F black
]
WALKS = {0: (3, 4), 1: (5, 6), 2: (7, 8)}
HEAD_ROW = 22


def holon_base(name, index_map):
    """A vanilla sheet with its indices moved onto npc_holon."""
    o = load_ow(name)
    o.remap(index_map)
    o.pal = list(PAL)
    return o


def bob(orig, stand, walk):
    """How far the walk frame's head sits below the stand frame's (usually 1)."""
    best = None
    for dy in (0, 1, -1, 2):
        miss = 0
        for y in range(6, HEAD_ROW):
            for x in range(16):
                a = orig.px[y][stand * 16 + x]
                b = orig.px[y + dy][walk * 16 + x] if 0 <= y + dy < 32 else 0
                miss += a != b
        if best is None or miss < best[0]:
            best = (miss, dy)
    return best[1]


def carry(orig, new, rigid_to=HEAD_ROW):
    """Copy the standing frames' edits onto their walk frames."""
    for s, ws in WALKS.items():
        for w in ws:
            dy = bob(orig, s, w)
            for y in range(32):
                ty = y + dy
                if not 0 <= ty < 32:
                    continue
                for x in range(16):
                    o0, n0 = orig.px[y][s * 16 + x], new.px[y][s * 16 + x]
                    if o0 == n0:
                        continue
                    if y < rigid_to or orig.px[ty][w * 16 + x] == o0:
                        new.px[ty][w * 16 + x] = n0


def stamp(o, frame, x, y, art, flip=False):
    """ASCII stamp into one frame: '.'/' ' keep, '_' clear, hex = index."""
    rows = [r for r in art.strip('\n').split('\n')]
    ind = min(len(r) - len(r.lstrip()) for r in rows if r.strip())
    rows = [r[ind:] for r in rows]
    for dy, r in enumerate(rows):
        for dx, ch in enumerate(r):
            if ch in ' .':
                continue
            px = x + (len(r) - 1 - dx if flip else dx)
            py = y + dy
            if 0 <= px < 16 and 0 <= py < 32:
                o.px[py][frame * 16 + px] = 0 if ch == '_' else kit.HEX.index(ch)


def prop(o, orig, views, rigid=False):
    """Stamp a held prop on every frame of a view, following the walk bob."""
    for s, (x, y, art) in views.items():
        stamp(o, s, x, y, art)
        for w in WALKS[s]:
            stamp(o, w, x, y + bob(orig, s, w), art)


def save(o, name):
    o.to_image().save(os.path.join(OUT, f'{name}.png'))
    ow_preview(o).save(os.path.join(OUT, f'{name}_x6.png'))
    ow_gif(o, os.path.join(OUT, f'{name}_walk.gif'))
    used = sorted({v for r in o.px for v in r})
    assert max(used) < 16
    for i in range(9):
        assert not any(o.px[y][i * 16 + x] for y in range(6) for x in range(16)), f'{name} frame {i} above row 6'
    return o


# ---------------------------------------------------------------- Fieldworker

def region(o, frame, x0, y0, x1, y1, m):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            v = o.px[y][frame * 16 + x]
            if v in m:
                o.px[y][frame * 16 + x] = m[v]


SLEEVE = {0xD: 0xA, 0xE: 0x8, 0xB: 0x9}
GLOVE = {4: 0xC, 2: 0xE, 3: 0xB}
SHORTS = {0xC: 6, 0xB: 5}


def fieldworker():
    """Ranger F: olive cap and field jacket, navy pigtails, yellow undershirt, brown pack, white gloves."""
    o = holon_base('pokemon_ranger_f', {})               # Ranger F's ramps already sit where npc_holon wants them
    # (frame, sleeve rows, shorts rows, glove boxes): the arms swing, so each frame gets its own boxes
    plan = [
        (0, (22, 25), (26, 27), [(0, 24, 3, 25), (12, 24, 15, 25)]),
        (1, (22, 25), (26, 27), [(0, 24, 3, 25), (12, 24, 15, 25)]),
        (3, (22, 25), (27, 28), [(1, 22, 2, 23), (10, 26, 12, 27)]),
        (4, (22, 25), (27, 28), [(13, 22, 14, 23), (3, 26, 5, 27)]),
        (5, (22, 25), (27, 28), [(1, 22, 2, 23), (10, 26, 12, 27)]),
        (6, (22, 25), (27, 28), [(13, 22, 14, 23), (3, 26, 5, 27)]),
        (2, (23, 24), (27, 27), [(6, 25, 9, 26)]),
        (7, (24, 25), (27, 28), [(7, 26, 10, 27)]),
        (8, (24, 25), (27, 28), [(6, 26, 8, 26)]),
    ]
    for f, (s0, s1), (p0, p1), gloves in plan:
        region(o, f, 0, s0, 15, s1, {**SLEEVE, 0xC: 0x9} if f in (2, 7, 8) else SLEEVE)
        region(o, f, 0, p0, 15, p1, SHORTS)
        for x0, y0, x1, y1 in gloves:
            region(o, f, x0, y0, x1, y1, GLOVE)
    orig = load_ow('pokemon_ranger_f')
    prop(o, orig, {
        0: (6, 23, "5555\n.55."),                         # the yellow undershirt at the open collar
        1: (5, 22, """
            777777
            755557
            766667
            767767
            766667
            .7777.
        """),                                             # the pack on her back
        2: (10, 22, """
            77.
            757
            767
            767
            777
        """),
    })
    return o


# ---------------------------------------------------------------- Adventurer
HAT = {                                                   # wide brown brim, dented crown, dark band; rows 8-16
    0: """
        ......7777......
        ....77655677....
        ...7655556667...
        ...7655566667...
        ..777777777777..
        7766666666666677
        .7755555666667 7
        ..777777777777..
    """,
    1: """
        ......7777......
        ....77666677....
        ...7666666667...
        ...7666666667...
        ..777777777777..
        7766666666666677
        .77666666666777.
        ..777777777777..
    """,
    2: """
        .....7777.......
        ....765567......
        ...76555667.....
        ...76566667.....
        ...77777777.....
        .7766666666677..
        7755556666666677
        .77777777777777.
    """,
}


# V2 (owner, 2026-12-26): the hat cut from the owner's supplied cowgirl sheet (2x art, sampled back to
# 1x), its black and three browns put 1:1 on F/7/6/5. The sheet draws the same hat in every direction,
# and its row under the brim is the dark shade band; both kept as supplied.
HAT_V2 = """
    ......7..7......
    .....757757.....
    ....75555557....
    ...7655555567...
    .FF7666666667FF.
    F55576666667555F
    FF555777777655FF
    ..FF55666666FF..
"""
UNDER_BRIM_V2 = {0: ".41DF777777FD14.", 1: ".4FDF777777FDF4.", 2: "__43F777777FDF__"}


def adventurer(v=2):
    """Ranger M: wide-brimmed brown hat (V2: the owner's supplied hat), dark hair, brown jacket. No rope (owner, 2026-12-26)."""
    orig = load_ow('pokemon_ranger_m')
    o = holon_base('pokemon_ranger_m', {8: 6, 9: 6, 0xA: 7})
    for f in range(9):
        region(o, f, 0, 21, 15, 24, {0xE: 5, 0xD: 7} if f not in (2, 7, 8) else {0xE: 5, 0xB: 5})   # ranger armbands -> jacket
    for s, ws in WALKS.items():
        for f in (s,) + ws:
            dy = 0 if f == s else bob(orig, s, f)
            for y in range(6, (16 if v == 1 else 17) + dy):
                for x in range(16):
                    o.px[y][f * 16 + x] = 0
            if s == 0:
                if v == 1:
                    stamp(o, f, 0, 16 + dy, ".41D13333331D14.")      # forehead in the brim's shade, dark sideburns
            elif s == 1:
                region(o, f, 0, 16 + dy, 15, 19 + dy, {7: 0xD, 6: 0xC, 5: 0xC})
                if v == 1:
                    stamp(o, f, 0, 16 + dy, "..FDDDDDDDDDDF..")
            else:
                if v == 1:
                    stamp(o, f, 0, 16 + dy, "._4333333FDDDF..")
                region(o, f, 8, 17 + dy, 15, 19 + dy, {7: 0xD})
            if v == 1:
                stamp(o, f, 0, 8 + dy, HAT[s])
            else:
                stamp(o, f, 0, 9 + dy, HAT_V2)
                stamp(o, f, 0, 17 + dy, UNDER_BRIM_V2[s])
    return o


# ---------------------------------------------------------------- Farmer
def farmer():
    """Mart Employee: olive-brown hair, white T-shirt, the apron turned into brown overalls. No tool (owner, 2026-12-26)."""
    orig = load_ow('mart_employee')
    o = load_ow('mart_employee')
    for s, ws in WALKS.items():
        for f in (s,) + ws:
            dy = 0 if f == s else bob(orig, s, f)
            region(o, f, 0, 0, 15, 20 + dy, {0xB: 8, 0xC: 9, 0xD: 0xA})                 # hair
            region(o, f, 0, 21 + dy, 15, 27 + dy, {8: 0xE, 9: 0xB, 0xA: 0xC, 0xE: 6, 0xD: 7, 0xC: 6})   # shirt, bib
            region(o, f, 0, 28 + dy, 15, 31, {0xC: 6, 0xD: 7, 0xE: 6, 5: 0xC, 6: 0xD, 7: 0xF})      # legs, boots
    for f in (1, 5, 6):                                   # the back: two straps over the shirt, then the seat of the overalls
        dy = 0 if f == 1 else bob(orig, 1, f)
        for y in range(22 + dy, 25 + dy):
            for x in (5, 10):
                if o.px[y][f * 16 + x] in (0xB, 0xC, 0xE):
                    o.px[y][f * 16 + x] = 6
        region(o, f, 4, 25 + dy, 11, 27 + dy, {0xE: 6, 5: 6, 0xB: 6, 0xC: 6})
    o.pal = list(PAL)
    return o


# ---------------------------------------------------------------- Mentor
CANE = {                                                  # a plain walking stick in his right hand
    0: (0, 24, "5\n.6\n.6\n.6\n.7\n.7\n.7"),
    1: (14, 24, ".5\n6.\n6.\n6.\n7.\n7.\n7."),
    2: (1, 24, "...5\n...6\n..6.\n..6.\n.7..\n.7..\n.7.."),
}


def mentor():
    """Old Man 2: a full head of swept-back white hair, the big moustache kept, brown jacket,
    green shirt with a bolo tie, a walking stick."""
    orig = load_ow('old_man_2')
    o = load_ow('old_man_2')
    o.pal = list(PAL)
    for s, ws in WALKS.items():
        for f in (s,) + ws:
            dy = 0 if f == s else bob(orig, s, f)
            if s == 0:
                stamp(o, f, 0, 13 + dy, """
                    .....DDDDDD.....
                    ...DBEEEEEEBD...
                    ..CBEEBEEEEBBC..
                    .CEEB11BB11BEEC.
                """)                                      # swept-back hair over the bald crown, a small peak
                stamp(o, f, 5, 24 + dy, "A9BB9A\n89FF98\n.9779.")   # green shirt, bolo tie with a silver clasp
            elif s == 1:
                region(o, f, 0, 13 + dy, 15, 19 + dy, {1: 0xE, 2: 0xE, 3: 0xB, 4: 0xC})
                region(o, f, 0, 13 + dy, 15, 13 + dy, {0xC: 0xD})
            else:
                region(o, f, 0, 13 + dy, 15, 15 + dy, {1: 0xE, 2: 0xE, 3: 0xB, 4: 0xD})
                region(o, f, 6, 16 + dy, 13, 17 + dy, {1: 0xE, 2: 0xE, 3: 0xB})
    o.remap({5: 6, 6: 7})                                 # a darker brown jacket, as on the card
    prop(o, orig, CANE)
    return o


def main():
    write_jasc(os.path.join(OUT, 'npc_holon.pal'), PAL)
    sheets = {'holon_fieldworker': fieldworker(), 'holon_adventurer': adventurer(2), 'holon_farmer': farmer(), 'holon_mentor': mentor()}
    for n, o in sheets.items():
        save(o, n)
    return sheets


if __name__ == '__main__':
    main()
