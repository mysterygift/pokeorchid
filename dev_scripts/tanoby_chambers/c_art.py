"""New tiles for option C: a one-cell-wide run of the Sealed Chamber's blocks (Emerald only has them three or more
cells wide; halves of the two ends make a pointed 'fir tree', see B).

Drawn in palette 7's ramp (1 lightest .. 7 darkest), top layer: 0 lets the cell's own floor show, which is what the
Sealed Chamber's blocks do on their top face (the top face *is* the floor texture, 0x2F1 == 0x333).

V1  first pass: straight sides, a flat cap
V2  perspective / shading pass: the rock's 8 px lumps on both sides, lit lip on the left (light from the top left),
    dark right side, a joint between stacked stones every cell, a rounded cap with its lip, widths matched to
    0x2F8 / 0x2FA so the column runs into the front piece below without a step
"""


def blank():
    return [[0] * 16 for _ in range(16)]


def body(version):
    g = blank()
    for y in range(16):
        if version == 1:
            row = {1: 7, 2: 5, 3: 5, 12: 6, 13: 7, 14: 7}
        else:
            o = 1 if (y // 4) % 2 else 0                # the lumps: in by a pixel every other 4 rows
            row = {1 + o: 7, 2 + o: 5, 3 + o: 4, 12 - o: 6, 13 - o: 6, 14 - o: 7}
            if o == 0 and y % 8 == 0:
                row[3] = 3                               # a lump catches the light
            if o and y % 8 == 4:
                row[1] = 7                               # keep the outline closed where the side steps in
        for x, c in row.items():
            g[y][x] = c
    if version == 2:
        for x in range(4, 12):
            g[15][x] = 6                                 # joint: the stone below starts here
            g[0][x] = 3 if x < 9 else 0                  # the next stone's lit lip, fading to the right
    return g


def cap(version):
    """the top of a one-cell run (its rim cell, drawn over the player)"""
    g = body(version)
    if version == 1:
        for x in range(1, 15):
            g[0][x] = 6
            g[1][x] = 3 if 2 <= x <= 13 else 7
        return g
    for y in range(0, 3):
        for x in range(16):
            g[y][x] = 0
    for x in range(4, 12):
        g[0][x] = 6
    g[1][2], g[1][3] = 6, 6
    g[1][12], g[1][13] = 7, 7
    for x in range(4, 12):
        g[1][x] = 3 if x < 10 else 4
    g[2][1], g[2][2], g[2][13], g[2][14] = 7, 5, 6, 7
    for x in range(3, 13):
        g[2][x] = 3 if x < 7 else 0
    return g
