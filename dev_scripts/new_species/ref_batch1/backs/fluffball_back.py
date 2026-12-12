import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/fluffball'


def contour_shade(b, region, ramp, weights, light=(-0.6, -0.8), rim=0.55, reach=2.5, dome=1.0,
                  write=None):
    """Shade a region as a soft dome whose shadow also follows its own contour: pixels near
    an edge facing away from the top-left light darken, near a lit edge brighten."""
    region = set(region)
    xs = [p[0] for p in region]; ys = [p[1] for p in region]
    cx, cy = (min(xs) + max(xs)) / 2, (min(ys) + max(ys)) / 2
    rx, ry = (max(xs) - min(xs)) / 2 + 0.5, (max(ys) - min(ys)) / 2 + 0.5
    lx, ly = light
    vals = []
    for x, y in region:
        nx, ny = (x - cx) / rx, (y - cy) / ry
        nz = max(0.0, 1 - nx * nx - ny * ny) ** 0.5
        v = dome * (lx * nx + ly * ny + 0.35 * nz)
        ex = ey = 0.0
        for dy in range(-3, 4):
            for dx in range(-3, 4):
                if (x + dx, y + dy) not in region and (dx or dy):
                    w = 1.0 / (dx * dx + dy * dy)
                    ex += dx * w; ey += dy * w
        n = (ex * ex + ey * ey) ** 0.5
        if n:
            v += rim * (lx * ex + ly * ey) / n * min(1.0, n / reach)
        vals.append((v, (x, y)))
    vals.sort(key=lambda t: -t[0])
    cuts, acc = [], 0.0
    for f in weights:
        acc += f; cuts.append(acc * len(vals))
    for i, (_, (x, y)) in enumerate(vals):
        k = next((j for j, c in enumerate(cuts) if i < c), len(ramp) - 1)
        if write is None or (x, y) in write:
            b.g[y][x] = ramp[k]


def build():
    b = Back(D)
    b.mirror().grow(1.12).place(cx=32, bottom=62)
    K, G4 = b.colour('#101010'), b.colour('#667e84')
    fur = b.ramp('#dadee9', '#9bb5b9', '#667e84')
    solid = {(x, y) for y in range(64) for x in range(64) if b.g[y][x] is not None}
    # wipe the front's patches: from behind they sit elsewhere (redrawn below)
    spots = set()
    for box in ((29, 44, 36, 49), (19, 45, 24, 53), (40, 49, 46, 54)):
        spots |= b.of('#1e211d', '#2d2f2d', '#4f5450', '#101010', region=b.box(*box))
    b.set(spots, fur[0])
    # depth of every pixel below the silhouette edge (1 = outline)
    depth, ring = {}, [p for p in solid if any((p[0] + dx, p[1] + dy) not in solid
                                              for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))]
    d = 1
    while ring:
        for p in ring:
            depth[p] = d
        d += 1
        ring = {(x + dx, y + dy) for x, y in ring for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))
                if (x + dx, y + dy) in solid and (x + dx, y + dy) not in depth}
    ball = {p for p in solid if 32 <= p[1] <= 57 and depth[p] > 1}
    face = b.of('#e29a60', '#fbfffd', region=ball) | b.box(33, 37, 47, 49) & ball
    # the deep inside, face and all, is repainted as fur lit from the top-left...
    core = {p for p in ball if depth[p] > 3} | face
    contour_shade(b, ball, fur, (0.6, 0.3, 0.1), rim=0.9, dome=0.8, write=core)
    # ...and the fluffy edge keeps the front's own tufts, re-toned for the mirrored light:
    # a step lighter on the left (now lit), a step darker on the right (now in shadow)
    G6, G8, G3 = fur[1], fur[0], b.colour('#4f5450')
    up = {G6: G8, G4: G6, G3: G4}
    down = {G8: G6, G6: G4}
    for p in ball - core:
        x, y = p
        c = b.g[y][x]
        lit = (x - 31) * 0.8 + (y - 45) * 0.6 < 0
        if p in spots:
            continue
        b.g[y][x] = (up if lit else down).get(c, c)
    # outline: grey on the lit top-left edges, black round the rest, as on the front
    for x, y in solid:
        out = [(dx, dy) for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)) if (x + dx, y + dy) not in solid]
        if 32 <= y <= 57 and x >= 24 and out and b.g[y][x] in (K, G4, G6):
            ex, ey = sum(d[0] for d in out), sum(d[1] for d in out)
            b.g[y][x] = G4 if (ex < 0 or ey < 0) and ex <= 0 and y < 50 else K
    # tufts of light fur combed over the shading line so it doesn't run dead straight
    b.set({(31, 50), (32, 50), (32, 49), (37, 47), (38, 47), (38, 46), (43, 43), (44, 42)}, G8)
    # dark patches on the back: the rear one (on the front's back edge) now faces the camera,
    # the side one is foreshortened near the right edge; the one by the mouth is out of view
    spot = dict(a=b.colour('#1e211d'), b=b.colour('#2d2f2d'), c=b.colour('#4f5450'))
    b.patch(23, 43, '''
        .aaa.
        acccb
        accbb
        acbbb
        abbbb
        .bbb.''', **spot)
    b.patch(38, 46, '''
        .aa.
        acca
        acba
        abba
        .aa.''', **spot)
    return b


if __name__ == '__main__':
    b = build()
    b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/backs/sp5/fluffball_prev.png')
    if b.check():
        b.save()
