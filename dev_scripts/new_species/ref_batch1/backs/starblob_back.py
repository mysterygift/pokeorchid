import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/starblob'


def contour_shade(b, region, ramp, weights, light=(-0.6, -0.8), rim=0.55, reach=2.5, dome=1.0):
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
        b.g[y][x] = ramp[k]


def build():
    b = Back(D)
    b.mirror().grow(1.15).place(cx=32, bottom=62)
    K, R1, R2 = b.colour('#101010'), b.colour('#622018'), b.colour('#c54a41')
    skin = b.ramp('#ffe1d5', '#ffc5ac', '#ff9c8a', '#de7b6a')
    # the ball on its stalk, redrawn so the thin neck survives the grow
    b.erase(b.box(20, 28, 44, 40))
    b.patch(27, 33, '''
        ...2222..
        ..265551.
        ..255441.
        ...2441..
        ..255541.
        .2555541.
        .25555541
        255555541''', **{'1': R1, '2': R2, '4': skin[2], '5': skin[1], '6': skin[0]})
    # the star seen from behind: all smooth pink back, no face, hands or arm mark
    body = {(x, y) for y in range(64) for x in range(64) if b.g[y][x] is not None and y >= 37}
    contour_shade(b, b.inner(body), skin[1:], (0.58, 0.27, 0.15), light=(-0.45, -0.9), rim=1.2, dome=0.6)
    # outline: coloured on the lit top-left edges, darker going round to the shadow side
    for y in range(64):
        for x in range(64):
            c = b.g[y][x]
            if c in (R1, R2) and y >= 37:
                b.g[y][x] = K if y >= 47 else R2 if x <= 32 else R1
    # a small highlight up on the lit shoulder, like the front's
    b.patch(27, 42, '''
        ..6
        .66
        666
        66.''', **{'6': skin[0]})
    b.set({(29, 61), (35, 58), (36, 58)}, skin[3])
    # the lower-left flank turns away from the light too: no lit strip down the left foot
    b.set(b.of(skin[1], region=b.box(20, 52, 27, 63)), skin[2])
    b.set(b.of(skin[1], region=b.box(20, 50, 23, 63)), skin[2])
    return b


if __name__ == '__main__':
    b = build()
    b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/backs/starblob_prev.png')
    if b.check():
        b.save()
