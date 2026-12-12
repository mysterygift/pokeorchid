import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/bubblemonkey'
b = Back(D)
b.mirror().grow(1.1).place(cx=32, bottom=61)
# From behind, facing up-right: the ring of blue bubbles round the plain pink back of the
# head (no eyes, muzzle, nose or red mouth), the pink back, the top of the red shorts, the
# backs of the bubble feet (no pink soles) and the tail running out to its bubble on the left.
C = dict(K='#101010', n='#313962', p='#5a394a', q='#94416a', B='#31739c', R='#ee5a62',
         b='#4a9cd5', s='#c87777', a='#eeac9c', c='#8bd5ff', f='#f6d5c5')
skin = b.ramp(C['f'], C['a'], C['s'])
BUB = {b.colour(C[k]) for k in 'bBcn'}


def inside_ring(seed, box):
    """Everything inside the bubble ring (skin, eyes, muzzle lines, red mouth), minus the
    bubbles and their outlines."""
    ok = set()
    for y in range(box[1], box[3] + 1):
        for x in range(box[0], box[2] + 1):
            c = b.g[y][x]
            if c is None or c in BUB:
                continue
            if c == b.colour(C['K']) and any(b.g[y + dy][x + dx] in BUB or b.g[y + dy][x + dx] is None
                                             for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                continue
            ok.add((x, y))
    seen, st = set(), [seed]
    while st:
        p = st.pop()
        if p in seen or p not in ok:
            continue
        seen.add(p)
        st += [(p[0] + 1, p[1]), (p[0] - 1, p[1]), (p[0], p[1] + 1), (p[0], p[1] - 1)]
    return seen


# back of the head: plain pink inside the bubble ring (no eyes, muzzle or red mouth)
face = inside_ring((38, 36), (27, 30, 46, 45))
b.paint(b.inner(face), skin, keep_outline=False, weights=(0.12, 0.6, 0.28))
# back of the body: pink, no belly
torso = inside_ring((36, 50), (28, 47, 46, 53))
b.paint(b.inner(torso), skin, keep_outline=False, weights=(0.1, 0.6, 0.3))
b.set({(37, 39)}, C['a'])
b.set(b.of(C['s'], region=b.box(35, 53, 41, 53)), C['R'])   # top of the red shorts                       # the blue nose tip, now hidden
# backs of the bubble feet: no pink soles
b.set(b.of(C['s'], C['a'], region=b.box(29, 56, 35, 61) | b.box(42, 56, 48, 61)), C['B'])
b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/bk_fpwb/bubblemonkey.png', zoom=8)
b.check()
if 'nosave' not in sys.argv:
    b.save()
