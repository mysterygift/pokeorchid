import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/panda'
b = Back(D)
b.mirror().grow(1.1).place(cx=32, bottom=61)
# From behind, facing up-right: the striped hat (kept from the front), the plain white back
# of the head with big dark ear backs (no eyes, patches or mouth), the dark back with no white
# chest patch, the white pompom hands out to the sides, the pompom tail moved onto the lower
# back, the tucked left leg and the right foot sticking out.
C = dict(K='#101010', k='#25282e', d='#343b43', r='#9b3f31', m='#4d5e67', l='#747c7e',
         R='#e95641', o='#e4a545', s='#c4c8c8', y='#f5d565', w='#f9f9f9')
dark = b.ramp(C['l'], C['m'], C['d'])
white = b.ramp(C['w'], C['s'], C['l'])


def ring(region, col, top=None, cx=None, cy=None):
    """1 px outline just outside region (over whatever is there); top-left part in `top`."""
    for x, y in {(x + dx, y + dy) for x, y in region
                 for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))} - set(region):
        if 0 <= x < 64 and 0 <= y < 64:
            lit = top and (x - cx) + (y - cy) * 1.4 < -2.5
            b.g[y][x] = b.colour(C[top] if lit else C[col])


# the white tail-ball at the side goes (the tail sits on the lower back instead)
b.erase(b.box(9, 47, 18, 58))
# back: dark fur all over, no white chest patch, shaded as one rounded mass
torso = b.flood(30, 50, colours=[C['w'], C['s'], C['l'], C['m'], C['d'], C['k']],
                box=(19, 37, 45, 61))
b.paint(b.inner(torso), dark, keep_outline=False, weights=(0.05, 0.7, 0.25))
b.set(b.box(19, 50, 19, 55), C['K'])                       # close the left side
# hand-placed shoulder light instead of the painted band: a thin lit rim on the upper left
b.patch(19, 37, '''
    .....KllmmmmmKKKKKKk
    ....Klllmmmmmmmmmmdk
    ..KKllmmmmmmmmmmmmddkk
    .lmmlmmmmmmmmmmmmmmmdd
    .mmlmmmmmmmmmmmmmmmdddmmmd
    .mlmmmmmmmmmmmmmmmmdddmmddd
    mmmmmmmmmmmmmmmmmmmdddddd
    ..mmmmmmmmmmmmmmmmmddddKK
    mmKmmmmmmmmmmmmmmdddddk
    ..lmmmmmmmmmmmmmmddddddk
    ..lmmmmmmmmmmmmmdddddddk''', **C)
# right foot sticking out: its own rounded shape and a contour against the body
foot = b.box(41, 53, 49, 58) & torso
b.paint(b.inner(foot), dark, keep_outline=False, weights=(0.1, 0.55, 0.35))
b.patch(40, 52, '''
    KK
    K.
    K.
    K.
    K.
    K.''', **C)
# left leg tucked under: a haunch contour
b.patch(20, 53, '''
    K.............
    .KK...........
    ...KKK........
    ......KKKKK...
    ...........KK.''', **C)
# the white pompom tail on the lower back
tail = b.ellipse(31.5, 51.5, 3.6, 3.4, inside=False)
b.set(tail, C['w'])
b.paint(tail, white, weights=(0.55, 0.33, 0.12))
ring(tail, 'K')
# back of the head: all white, no eyes, patches, nose or mouth
head = b.ellipse(30.5, 29.5, 11, 7.5)
b.paint(b.inner(head), white, keep_outline=False, weights=(0.62, 0.3, 0.08))
# backs of the ears: big round dark fur, in front of the head's edge
b.patch(15, 22, '''
    ..KKK..
    .KlmmK.
    KlmmmmK
    KlmmmmK
    KmmmmdK
    KdmmddK
    .Kdddk.
    ..KKK..''', **C)
b.patch(40, 21, '''
    ..KKK.
    .KlmmK
    kllmmK
    klmmdK
    kmmddK
    kmdddK
    .kKKK.''', **C)
b.patch(37, 23, '''
    sss
    .ss''', **C)
pv = '/private/tmp/claude-501/s/205438372216/scratchpad/bk_fpwb/panda.png'
b.preview(pv, zoom=8)
b.check()
if 'nosave' not in sys.argv:
    b.save()
