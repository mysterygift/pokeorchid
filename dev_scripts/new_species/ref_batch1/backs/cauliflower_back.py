import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/cauliflower'
OUT = '/private/tmp/claude-501/s/205438372216/scratchpad/backs/cauliflower.png'
b = Back(D)
b.mirror().grow(1.1).place(cx=32, bottom=63)
C = dict(K='#101010', R='#b02d39', M='#914848', d='#29834a', r='#ee4152', g='#57a85b', P='#df937c',
         c='#c6ab4f', l='#83cd7b', e='#e3d78c', p='#ffd7bb', W='#fff9ca')
col = {k: b.colour(v) for k, v in C.items()}
h = b.add_colour('#ffece0')       # a pale pink for the highlight on the back of the head


def shade(R, ramp, band=2, hl=None):
    '''Gen 3 shading lit from the top-left: a `band`-px shadow along the bottom and right
    contours of region R, a 1 px darker rim where both meet, the rest mid-tone; `hl` is a set
    of pixels for the highlight. ramp = (highlight, mid, shade, rim).'''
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
    for x, y in hl or ():
        if (x, y) in R:
            b.g[y][x] = ramp[0]


# back of the head and ears: all pink skin, no eyes, nose or mouth
skin = {col[k] for k in 'pPRr'}
face = b.box(33, 35, 46, 44)
head = {(x, y) for y in range(25, 49) for x in range(14, 52)
        if b.g[y][x] in skin or ((x, y) in face and b.g[y][x] == col['M'])}
head -= {(x, y) for x, y in head if y >= 46 and x <= 28}      # the tail is shaded on its own
hl = {(30, 33), (31, 33), (32, 33), (29, 34), (30, 34), (28, 35)}
shade(head, [h, col['p'], col['P'], col['M']], hl=hl)
# the curd from behind: same florets, but lit from the top-left, so shade its right side
for x, y in ((41, 15), (42, 16), (42, 17), (42, 18), (42, 19), (41, 19), (41, 20), (42, 20),
             (42, 21), (43, 22), (43, 23), (42, 23), (20, 19), (21, 20), (21, 21), (20, 20),
             (20, 21), (22, 20), (22, 21), (20, 22), (20, 23), (20, 26), (21, 26)):
    if b.g[y][x] in (col['W'], col['e']):
        b.g[y][x] = col['e'] if x > 30 else col['W']
b.preview(OUT)
b.check()
b.save()
