import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/micdoll'
OUT = '/private/tmp/claude-501/s/205438372216/scratchpad/backs/micdoll.png'
b = Back(D)
b.mirror().grow(1.12).place(cx=32, bottom=62)
C = dict(K='#101010', k='#2b2c2f', s='#64637a', B='#a77645', S='#9797a4', T='#cfad65',
         L='#c7c8cb', t='#f0da97', w='#f9efd0')
col = {k: b.colour(v) for k, v in C.items()}


def shade(R, ramp, band=2, hl=()):
    '''Gen 3 shading lit from the top-left: a `band`-px shadow along the bottom and right
    contours of region R, a 1 px darker rim where both meet, mid-tone elsewhere, and the
    pixels in `hl` as highlight. ramp = (highlight, mid, shade, rim).'''
    def run(x, y, dx, dy):
        n = 0
        while (x + dx * (n + 1), y + dy * (n + 1)) in R:
            n += 1
        return n + 1
    for x, y in R:
        dn, rt, dg = run(x, y, 0, 1), run(x, y, 1, 0), run(x, y, 1, 1)
        t = 1
        if min(dn, dg) <= band or rt <= 1:
            t = 2
        if dn <= 1 and dg <= 1 and rt <= 2:
            t = 3
        b.g[y][x] = ramp[t]
    for p in hl:
        if p in R:
            b.g[p[1]][p[0]] = ramp[0]


# back of the round head: plain tan, no eye and no grin
head = {(x, y) for x, y in b.ellipse(29.6, 38.8, 9.6, 6.9) if x >= 21 and y >= 32}
head -= {(x, y) for x, y in head if x >= 34 and y <= 35 and b.g[y][x] in (col['k'], col['K'])}
head = b.inner(head | b.box(17, 25, 40, 31)) & head
shade(head, [col['w'], col['t'], col['T'], col['B']],
      hl={(26, 34), (27, 34), (28, 34), (25, 35), (26, 35), (25, 36)})
# shadow-side contour of the head: near-black like the rest of its outline
for y in range(36, 42):
    if b.g[y][39] == col['B']:
        b.g[y][39] = col['K']
# the mic is held out in front: from behind only its head and the top of the handle show
# above the right arm; the hand and the lower handle are hidden by the body
b.patch(35, 48, '''
    ..K...
    TTK...
    TTBK..
    TTBK..
    TTBK..
    T.....''', **C)
b.preview(OUT)
b.check()
b.save()
