"""Since 26 December the crater's map and art are crater2.py's (26 x 26, the 3 x 3 meteorite at (12, 18), its own tileset);
this file still gives the triangle's squares (SPOTS) and the mouth, which did not move. The grid below is the first version.

G17: the meteorite's crater off Ruin Valley (Six Island), as a grid of metatile ids. Read only; install.py writes it.

Everything is an existing General (0x000-0x1FF) or Sevii Islands (0x200-) metatile, drawn the way Ruin Valley and Outcast Island draw
their mountain: rock top 0x071 all round, walls 0x075 / 0x07C, a south-facing face 0x0A9 with Altering Cave's mouth (0x09F over 0x0A7).
The meteorite (METEOR, 2 x 2) and the scorched sand round it are the new art (meteor.py).

The triangle's eleven squares are Birth Island's, moved by (DX, DY): its floor (x 11-19, y 8-15 there) and a square round it are open
sand, so the shortest walks between them are what Birth Island's step limits expect.
"""
W, H = 26, 24
DX, DY = -2, 0                       # Birth Island (15, 12) -> (13, 12)
BIRTH = [(15, 12), (11, 14), (15, 8), (19, 14), (12, 11), (18, 11), (15, 14), (11, 14), (19, 14), (15, 15), (15, 10)]
SPOTS = [(x + DX, y + DY) for x, y in BIRTH]
MOUTH = (13, 3)                      # the warp back to Ruin Valley (0x0A7); you arrive on (13, 4)
METEOR = (12, 18)                    # top-left of the 2 x 2 meteorite
ROCK, WALL_V, WALL_S, FACE = 0x071, 0x075, 0x07C, 0x0A9
SAND = 0x124


SPANS = {4: (11, 15), 5: (8, 18), 6: (6, 20), 17: (6, 20), 18: (7, 19), 19: (8, 18), 20: (10, 16)}
for _y in range(7, 17):
    SPANS[_y] = (5, 21)
FLOOR = {(x, y) for y, (a, b) in SPANS.items() for x in range(a, b + 1)}


def grid(meteor_ids=None, scorch_ids=None):
    import walls
    g = [[ROCK] * W for _ in range(H)]
    for (x, y) in FLOOR:
        g[y][x] = SAND
    frame, missing = walls.pick(FLOOR, W, H)
    assert not missing, missing
    for (x, y), v in frame.items():
        g[y][x] = v
    mx, my = MOUTH
    g[my][mx] = 0x0A7
    g[my - 1][mx] = 0x09F
    if scorch_ids:
        for (x, y), v in scorch_ids.items():
            g[y][x] = v
    if meteor_ids:
        for j in range(2):
            for i in range(2):
                g[METEOR[1] + j][METEOR[0] + i] = meteor_ids[j][i]
    return g


def solid():
    """squares you can't stand on"""
    return {(x, y) for y in range(H) for x in range(W) if (x, y) not in FLOOR} | \
           {(METEOR[0] + i, METEOR[1] + j) for i in range(2) for j in range(2)}
