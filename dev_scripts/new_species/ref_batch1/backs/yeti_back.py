import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/yeti'
b = Back(D)
b.mirror().grow(1.08).place(cx=32, bottom=63)
C = dict(K='#101010', k='#1e211d', j='#2d2f2d', G='#4f5450', D='#475669', S='#6099ae', B='#94c1e2',
         c='#c4d2bf', H='#b9e1ee', W='#f9f9f9')
ALL = list(C.values())


def rim(region, depth, dirs=((1, 0), (0, 1), (1, 1))):
    return {(x, y) for x, y in region
            if any((x + dx * k, y + dy * k) not in region for dx, dy in dirs for k in range(1, depth + 1))}


def shade(region, hi=None, sd=3):
    """Gen 3 shading on a region inside the outline: mid-tone, a shadow band on the lower-right,
    a dark rim on its very edge, a small highlight up top-left."""
    b.set(region, C['B'])
    b.set(rim(region, sd), C['S'])
    b.set(rim(region, 1, ((1, 1), (0, 1))), C['D'])
    if hi:
        b.set(hi & region, C['H'])


# the shaggy body seen from behind: all blue fur, no eyes, fangs or belly mouth
body = b.flood(40, 30, colours=ALL, box=(21, 12, 55, 57))
body = b.inner(body)
shade(body, hi=b.ellipse(34, 22, 9, 5, inside=False), sd=4)
# the bushy tail, now on the near side
tail = b.inner(b.flood(8, 40, colours=ALL, box=(0, 30, 22, 57)))
shade(tail, hi=b.ellipse(6, 35, 6, 2.5, inside=False), sd=3)
# shaggy fur: the shade and highlight edges break into pointed clumps, plus a few long strands
def clumps(region, col, into, step, d, length):
    """Spikes of `col` growing from its edge into `into`-coloured fur, every `step` px."""
    edge = [(x, y) for x, y in region if b.g[y][x] == C[col]
            and b.g[y - d[1]][x - d[0]] == C[into] and (x + 2 * y) % step == 0]
    for x, y in edge:
        for k in range(1, length + 1):
            q = (x - d[0] * k, y - d[1] * k)
            if q in region and b.g[q[1]][q[0]] == C[into]:
                b.g[q[1]][q[0]] = C[col]


for reg in (body, tail):
    clumps(reg, 'S', 'B', 5, (1, 1), 3)
    clumps(reg, 'S', 'B', 7, (0, 1), 2)
    clumps(reg, 'H', 'B', 5, (-1, -1), 2)
STRAND = '''
    S.
    S.
    .S
    .S
    .S'''
for x, y in ((29, 36), (36, 41), (43, 34), (32, 47), (24, 42), (9, 42)):
    b.patch(x, y, STRAND, S=C['S'])
# the back of the clawed arm reaching out on the right, claw tips showing
b.patch(54, 37, '''
    ..KKKK____
    .KBBBBKK__
    .BHBBBBSK_
    .BBBBBSSDK
    .SBBBSSDKW
    .SSBSSDKWG
    ..SSSDDKWK
    ..DSDDKWGK
    ..KDDKKGK_
    ...KKK_K__
    __________''', **C)
b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/backs/yt.png')
b.check()
b.save()
