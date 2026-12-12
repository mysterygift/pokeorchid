import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/bellcat'
OUT = '/private/tmp/claude-501/s/205438372216/scratchpad/backs/bellcat.png'
b = Back(D)
b.mirror().grow(1.1).place(cx=32, bottom=62)
hi = b.add_colour('#5c6782')        # a light navy, for the highlight on the back of the head
C = dict(K='#101010', d='#201f2c', s='#2f3146', m='#444d62', h=hi,
         b='#834723', o='#db8c22', g='#eec139')
# back of the round head: navy fur, ear cuffs kept, no cream face or gold eyes
b.patch(13, 36, '''
    sssmmbgbmmmmmmmmbobd..
    ssssbbgbmhhhhmmmmobb..
    Kssbggmhhhhhmmmmmmogb.
    .Kbbbbmhhhmmmmmmmsdb..
    .bobmhhmmmmmmmmmmssK..
    ..bmhmmmmmmmmmmmmssdK.
    ..KmmmmmmmmmmmmmmmssK.
    ..KmmmmmmmmmmmmmmmssK.
    KKKmmmmmmmmmmmmmmsssKK
    ..KmmmmmmmmmmmmmmssdK_
    ..KmmmmmmmmmmmmmsssdK_
    ..KmmmmmmmmmmmmsssdK_.
    KKKKmmmmmmmmmmsssdK__.
    .___KmmmmmmmmsssdK___.
    .....KsmmmmmsssdK_....
    ......KsssssssddK.....
    .......KKKKKKKKK......''', **C)
# the back: shadow under the head, light on the left; the tail now crosses the rump
b.patch(15, 53, '''
    ...mmssssssssdK........
    ...mhmmmmmssssdK.......
    KsmhhmmmmmmmmsdK.......
    KsmhmmKKKKKmmssdK......
    KsmmmKmhhmmKKKKKKKKKK..
    KssssKsssssmmmmmmmmmm..
    ....._KKKKKssssssssss..
    .....______KKKKKKKKKK__
    ...____________________
    .._____________________''', **C)
# back of the left ear, now on the lit side
b.patch(11, 33, '''
    KK______
    KhdKK___
    KmhmmKKd
    Kmmhmmmd
    Ksmmss..
    _KK.....''', **C)
# the hind leg tucked at the left side, then the left hind foot
b.patch(10, 51, '''
    ___KKK___.
    _KKmmsKKKK
    KmhhmsKs..
    KmhmmsKm..
    KmmmssKm..
    KmmmsdKm..
    KsmssdKmmm
    KKssdKssss
    __KKKKssdd
    .....KssKK
    ......KK..''', **C)
b.preview(OUT)
b.check()
b.save()
