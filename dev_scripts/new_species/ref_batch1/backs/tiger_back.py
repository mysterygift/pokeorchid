import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/tiger'
b = Back(D)
b.mirror().grow(1.08).place(cx=32, bottom=63)
C = dict(K='#010101', d='#383029', e='#615b47', o='#8a4f26', s='#d29515', c='#c9bf9c', Y='#f8d64e',
         W='#f6f1ed', g='#85755c')
C['h'] = b.add_colour('#fbe98f')     # small fur highlight
# Like the cub's back: round striped fur seen from behind, backs of the ears dark, the zigzag
# tail on the near side. Keep the mirrored tail; redraw the rest from shapes.
tail = {(x, y): b.g[y][x] for x in range(0, 15) for y in range(7, 34) if b.g[y][x] is not None}
b.erase(b.box(0, 0, 63, 63))


def E(cx, cy, rx, ry):
    return b.ellipse(cx, cy, rx, ry, inside=False)


def rim(region, depth, dirs=((1, 0), (0, 1), (1, 1))):
    return {(x, y) for x, y in region
            if any((x + dx * k, y + dy * k) not in region for dx, dy in dirs for k in range(1, depth + 1))}


def part(region, mid='Y', shadow='s', dark='o', hi=None, sd=3):
    """Gen 3 shading: mid-tone fill, a shadow band along the lower-right edge, a darker rim on
    its very edge, a small highlight up top-left; 1 px dark outline."""
    b.set(region, C[mid])
    b.set(rim(region, sd), C[shadow])
    b.set(rim(region, 1, ((1, 1), (0, 1))), C[dark])
    if hi:
        b.set(hi & region, C['h'])
    b.edge(region)


# far forelegs under the chest, mostly in shadow
for cx in (45, 53):
    part(E(cx, 53, 4, 9.5) | E(cx - 0.5, 60, 4.5, 2.5), mid='s', shadow='s', dark='o')
# backs of the ears, behind the head
for cx in (30.5, 52.5):
    part(E(cx, 15, 5.5, 6), mid='e', shadow='e', dark='d', sd=1)
# one body: shoulders under the head running down-left into the big rump nearest the camera
shoulders = E(41, 40, 16.5, 11.5)
rump = {p for p in E(25, 48, 17.5, 15) if p[1] <= 62}
bridge = {p for p in b.box(22, 36, 44, 52, inside=False)}
body = shoulders | rump | bridge
part(body, hi=E(18, 39, 5, 2.5) | E(37, 33, 4, 1.5))
# the near haunch: a soft inner line round the thigh
b.patch(37, 41, '''
    ...o
    ..o.
    .o..
    .o..
    o...
    o...
    o...
    o...
    .o..
    .o..
    ..o.
    ...o''', o=C['o'])
head = E(41.5, 23.5, 15, 11.5)
part(head, hi=E(34, 17, 6, 3.5))
# where the head sits on the shoulders, a soft shadow crease instead of a hard outline
b.set({p for p in rim(head, 1, ((0, 1),)) if p in body and 31 <= p[0] <= 52}, C['o'])
# cheek ruff poking out either side of the head
b.patch(25, 25, '''
    ..KK
    .KYY
    KYYY
    .KsY
    KssY
    .KKs''', **C)
b.patch(55, 25, '''
    KK..
    ssK.
    sssK
    ssK.
    soK.
    oK..''', **C)
for (x, y), c in tail.items():
    b.g[y][x] = c
# the tail root, rising from the top of the rump
b.patch(10, 31, '''
    ..K....
    ..dK...
    ..dsK..
    KssdsK.
    .KsddsK
    ..KsdsK
    ...KKK.''', **C)
# bold tiger stripes like the cub's: dark wedges from the crown and down from the spine
stripe = dict(K=C['d'], k=C['e'])
W1 = '''
    KKK..
    kKKK.
    .kKK.
    .kKKK
    ..kKK
    ...kK
    ....k'''
W2 = '''
    ..KKK
    .KKKk
    .KKk.
    KKKk.
    KKk..
    Kk...
    k....'''
b.patch(35, 13, '''
    KKK..KKK..KKK
    kKK..KKK..KKk
    kKK..kKk..KK.
    .kK..kKk.KKk.
    .k....k..Kk..
    .........k...''', **stripe)
b.patch(28, 34, W1, **stripe)
b.patch(53, 33, W2, **stripe)
for x, y, w in ((17, 35, W1), (24, 34, W1), (30, 37, W2), (8, 45, W1)):
    b.patch(x, y, w, **stripe)
# hind paws peeking out under the rump, toe lines on the far forepaws
for x in (11, 27):
    b.patch(x, 60, '''
        .KKKKKK.
        KYYKYYsK
        KYsKYsoK
        .KKKKKK.''', **C)
for x in (43, 51):
    b.patch(x, 60, '''
        .o.o.
        .o.o.''', **C)
b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/backs/tg.png')
b.check()
b.save()
