import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/giraffe'
b = Back(D)
b.mirror().grow(1.1).place(cx=32, bottom=63)
C = dict(K='#101010', d='#4a3939', N='#414a73', D='#625252', M='#9c395a', o='#8a5434', t='#947b6a',
         m='#cd6a94', y='#c5a439', a='#acb4d5', Y='#eede52', W='#fcfcfc')
# the yellow head from behind: no white face, eyes or pink muzzle; brown ears out to the sides,
# a spot, the ossicones (kept from the front), and the pink mane starting at the back of the head
b.patch(36, 9, '''
    ______KNaNKKKKNaNK____
    _KooKKYYYYYYYYYYyK____
    KoooKYYYYYYYYYYYYyyKK_
    _KKKKYYYYYYYYYYYYyyKoK
    ____KYYYYtDYYYYYYyyKK_
    ____KYYYtDDYYYYYYyyK__
    ____KYmMYtYYYYYYYyyK__
    ____KmmMYYYYYYYYYyyK__
    __MmmmMYYYYYYYYYyyK___
    ___KmMYYYYYYYYYyyK____
    ___KMYYYYYYyyyKKK_____
    _MmmMYYYYYyyK_________
    __KmMYYYYYyyK_________
    MmmMYYYYYYyyK_________
    __KMoYYYYYYyyK________
    __MMMoYYtDYYyK________
    MMmmoYYtDDYyyK________
    KKmmDYYYttYyyK________''', **C)
b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/backs/gf.png')
b.check()
b.save()
