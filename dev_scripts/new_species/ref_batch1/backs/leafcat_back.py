import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/leafcat'
OUT = '/private/tmp/claude-501/s/205438372216/scratchpad/backs/leafcat.png'
b = Back(D)
b.mirror().grow(1.12).place(cx=32, bottom=62)
orig = [r[:] for r in b.g]
leaf = {b.colour(c) for c in ('#528339', '#62bd5a', '#9cde5a')}
K = b.colour('#101010')
C = dict(K='#101010', d='#202b22', s='#304138', m='#455f57', h='#57776c')
# clear the old body, face, ears and tail; the leaves above the head stay
for y in range(44, 64):
    for x in range(10, 46):
        c = b.g[y][x]
        if c is None or c in leaf:
            continue
        if y >= 48 or (x <= 25 and c != K) or x <= 24:
            b.g[y][x] = None
# the round dark-green back, light from the top-left: no eyes, no grin
body = '''
    .........dddddddddd.......
    ......dddmmmmmmmmmmddd....
    ...dddmmmhhhhhmmmmmmmsKK..
    ..KmmmhhhhmmmmmmmmmmmmssK.
    .KmmhhhmmmmmmmmmmmmmmmssK.
    .KmhhmmmmmmmmmmmmmmmmmmssK
    .KmhmmmmmmmmmmmmmmmmmmssdK
    .KmmmmmmmmmmmmmmmmmmmmssdK
    .KmmmmmmmmmmmmmmmmmmmsssdK
    .KsmmmmmmmmmmmmmmmmmsssdK.
    ..KsmmmmmmmmmmmmmmmsssddK.
    ..KssmmmmmmmmmmmmssssddK..
    ...KKssmmmmmmmmsssssdKK...
    .....KKsssssssssdddKK.....
    .......KKKKKKKKKKKK.......'''
assert all(len(r.strip()) == 26 for r in body.strip('\n').split('\n'))
b.patch(18, 48, body, **C)
# backs of the ears: the left one tall, the right one small and tipped outwards
b.patch(18, 44, '''
    ...KK.....
    ..KhsK....
    ..KhmsK...
    ..KhmmsK..
    ..KmhmmsK.
    ..Kmhmmmmd
    ..Kmmm....
    .Kmm......''', **C)
b.patch(37, 47, '''
    ....KK
    ..KKmK
    ..mmsK
    ...ssK''', **C)
# the thin tail now lies in front: out of the rump and round the bottom, tip curled up
b.patch(13, 56, '''
    .KK................
    KhsK...............
    KmmsKKKKKKKKKKKKKK.
    Kmhhhmmmmmmmmmmmmmm
    .KKsssssssssssssss.
    ...KKKKKKKKKKKKKKK.''', **C)
# the stems of the leaves sprout from the top of the head
for y in range(64):
    for x in range(64):
        if orig[y][x] in leaf:
            b.g[y][x] = orig[y][x]
b.preview(OUT)
b.check()
b.save()
