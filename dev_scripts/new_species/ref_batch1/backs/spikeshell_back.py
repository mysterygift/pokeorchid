import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/spikeshell'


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
    b.grow(1.1).place(cx=32, bottom=62)
    K, NV, DG, OL = b.colour('#101010'), b.colour('#363f52'), b.colour('#52525a'), b.colour('#616356')
    grey = b.ramp('#deded5', '#b4bdbd', '#8b9494', '#52525a')
    solid = {(x, y) for y in range(64) for x in range(64) if b.g[y][x] is not None}
    hi, md, sh, dk = grey
    # From behind there is no face, eyes or fangs: the shell's lower tier carries on down to
    # a rim that sags towards the camera, and below it shows the plain grey back of the body.
    rim = {17: 47, 18: 47, 19: 48, 20: 48, 21: 48, 22: 49, 23: 49, 24: 49, 25: 50, 26: 50,
           27: 50, 28: 50, 29: 50, 30: 50, 31: 50, 32: 50, 33: 50, 34: 49, 35: 49, 36: 49,
           37: 48, 38: 48, 39: 48, 40: 48, 41: 48}
    inner = b.inner(solid)
    above = {(x, y) for x, y in inner if 17 <= x <= 40 and 45 <= y < rim[x]}
    below = {(x, y) for x, y in inner if 17 <= x <= 41 and rim[x] < y and not (x >= 41 and y >= 52)}
    contour_shade(b, above, grey[:3], (0.1, 0.7, 0.2), light=(-1.0, -0.15), rim=0.0, dome=1.0)
    contour_shade(b, below, grey[1:], (0.62, 0.3, 0.08), rim=0.8, dome=0.8)
    for x, y in rim.items():
        b.g[y][x] = dk
    # the body tucks under the rim: a band of shadow right below it
    for x, y in rim.items():
        if (x, y + 1) in below:
            b.g[y + 1][x] = sh
    # the left side spike, cleaned of the fang colours that sat over it
    ink = dict(K=K, D=DG, l=hi, m=md, s=sh)
    b.patch(12, 47, '''
        DDDDDD
        Kllmms
        .KKmss
        .KKKss
        ...KD.
        ....D.''', **ink)
    # one more hole on the back of the lower tier
    b.patch(31, 45, '''
        .NN.
        NNND
        .DD.''', N=NV, **ink)
    b.set({(21, 57), (22, 57)}, md).set({(28, 58)}, sh)
    return b
    return b


if __name__ == '__main__':
    b = build()
    b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/backs/sp5/spikeshell_prev.png')
    if b.check():
        b.save()
