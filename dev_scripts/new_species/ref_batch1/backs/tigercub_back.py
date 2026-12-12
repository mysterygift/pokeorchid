import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/tigercub'
b = Back(D)
b.mirror().grow(1.12).place(cx=32, bottom=62)
fur = b.ramp('#f4e735', '#e1b417', '#a4732b')
dark = b.ramp('#707d6c', '#494330', '#2b271c')
# the round body seen from behind: all fur, no white face or belly
body = {p for p in b.ellipse(33.5, 48, 14.5, 11.5) if p[0] >= 20}
b.paint(b.inner(body), fur, keep_outline=False, weights=(0.25, 0.58, 0.17))
# bold tiger stripes: dark wedges from the spine down both flanks, like the front's
stripe = dict(K='#2b271c', k='#494330')
b.patch(25, 37, '''
    KK.........KK.........
    kKK.......kKK......KK.
    .kK.......kK......KKk.
    .kKK.....KKk.....KKk..
    ..kK.....Kk......Kk...
    ...k.....k.......k....''', **stripe)
b.patch(21, 44, '''
    KK...
    kKK..
    .kK..
    ..k..''', **stripe)
b.patch(43, 45, '''
    ..KK
    .KKk
    .Kk.
    .k..''', **stripe)
# backs of the ears: dark fur instead of the white inner ear
for cx, cy in ((24, 36), (44, 36)):
    b.paint(b.inner(b.ellipse(cx, cy, 3.5, 3.2)), dark, keep_outline=False)
b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/tc3.png')
b.check()
b.save()
