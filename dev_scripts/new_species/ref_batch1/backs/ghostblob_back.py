import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/ghostblob'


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
    b.mirror().grow(1.12).place(cx=32, bottom=62)
    K, P1, P2 = b.colour('#101010'), b.colour('#884048'), b.colour('#b05870')
    skin = b.ramp('#f8e8e8', '#f8b8b0', '#f89898', '#c880a8', '#b05870')
    solid = {(x, y) for y in range(64) for x in range(64) if b.g[y][x] is not None}
    body = b.inner(solid)
    contour_shade(b, body, skin, (0.02, 0.12, 0.58, 0.2, 0.08), light=(-0.85, -0.5), rim=1.0, dome=0.6)
    # outline: the front's mauve lit edge goes back to the top-left, black round the rest
    for x, y in solid - body:
        if b.g[y][x] in (K, P1, P2):
            ex = sum(dx for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)) if (x + dx, y + dy) not in solid)
            ey = sum(dy for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)) if (x + dx, y + dy) not in solid)
            b.g[y][x] = P1 if (ex < 0 or ey < 0) and ex <= 0 and y < 58 else K
    # base: the body spreads into a puddle with a lobe either side, shadowed underneath;
    # the right lobe is a little tongue tucked under the body's shadow side
    hi, lt, md, sh, rim = skin
    ink = dict(K=K, m=P1, d=P2, s=sh, p=md, l=lt)
    b.patch(19, 58, 'mlpppppppppppppppppssssdKKK', **ink)
    b.patch(18, 59, 'mlppppppppppppppppppssdmllppK', **ink)
    b.patch(18, 60, 'KpssssssssssssssssddddKKKKK', **ink)
    b.patch(18, 61, 'KssssdKKKKKKKKsssssdddK', **ink)
    b.patch(15, 56, '''
        ....m
        ..mml
        .mlll
        .mlp.
        .Kps.
        ..Kss
        ...KK''', **ink)
    b.set({(19, 59)}, md).set({(19, 60)}, sh)
    return b


if __name__ == '__main__':
    b = build()
    b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/backs/ghostblob_prev.png')
    if b.check():
        b.save()
