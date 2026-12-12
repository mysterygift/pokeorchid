import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/pinkegg'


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
    b.grow(1.1).place(cx=32, bottom=62)
    K, BR = b.colour('#101010'), b.colour('#9e4c48')
    skin = b.ramp('#fed6cb', '#f0a491')
    # wipe the face: eyes, blush, mouth, the arm crossing the belly, the cream belly
    face = {(23, 35), (23, 36), (23, 37), (30, 35), (30, 36), (30, 37),
            (20, 38), (21, 38), (22, 38), (32, 38), (33, 38), (34, 38), (35, 38),
            (24, 39), (25, 39), (30, 39), (36, 39), (36, 40), (35, 41), (34, 42), (34, 43),
            (35, 44), (35, 45), (36, 43), (36, 44), (36, 45), (37, 43), (38, 43), (39, 43)}
    face |= b.box(25, 40, 30, 41)
    b.set(face, skin[0])
    # the heart-shaped hair sits on the front of the crown: from behind only its top half
    # shows above the head, so its lower point becomes the back of the head
    HD, HM, HS = b.colour('#98395a'), b.colour('#ee9db4'), b.colour('#d06c7d')
    arc = {22: 26, 23: 26, 24: 25, 25: 25, 26: 24, 27: 24, 28: 24, 29: 24, 30: 24, 31: 24,
           32: 24, 33: 24, 34: 24, 35: 24, 36: 23}
    hair = b.of('#98395a', '#d06c7d', '#ee9db4', '#f7d2dc', '#9e4c48', region=b.box(22, 20, 36, 31))
    b.set({(x, y) for x, y in hair if y > arc[x]}, skin[0])
    b.set({(x, y - 1) for x, y in arc.items() if x >= 31 and b.g[y - 1][x] == HM}, HS)
    b.set({(x, y) for x, y in arc.items()}, BR)          # the crown of the head, in front of the hair
    back = b.flood(28, 44, colours=['#fed6cb', '#f0a491', '#d4cdae', '#fcfcfc'])
    keep = {p for p in back if p[0] >= 40 and p[1] <= 37}    # right head frills keep their shading
    contour_shade(b, back, skin, (0.78, 0.22), rim=1.0, dome=0.7, write=back - keep)
    b.set({(40, 42)}, skin[1])            # leftover of the arm line that crossed the belly
    return b
    return b


if __name__ == '__main__':
    b = build()
    b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/backs/sp5/pinkegg_prev.png')
    if b.check():
        b.save()
