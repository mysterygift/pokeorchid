import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/fawn'
b = Back(D)
C = dict(K='#101010', R='#7a443d', r='#b77057', P='#de8e83', g='#898370', c='#c8c4b5', W='#f1ede1')
# The fawn sits, so from behind it is a pear-shaped brown back under the round back of the head.
# Mirrored layout like the other backs (head up-right, the curly tail on the near lower-left).
# Hand-drawn over a cleared box, since the face, chest and front legs don't show from behind.
b.erase(b.box(0, 0, 63, 63))
# head: the two cream curls of the mane over the crown and a curly strip down the back of the
# neck, backs of both ears; body: brown back lit from the top-left, shadow down the right
# flank, the near haunch's thigh line, and the hind hooves peeking out below
b.patch(14, 22, '''
    ________________________________________
    ______________________gg___gg___________
    _____________________gWWK_gWWK__________
    ____________________gWgWKgWgWK__________
    ___________________gWWWgWWWWgWK_________
    ___________________gWWgWWWWgWWcK________
    __________________gWWWgWWWWgWWWcK_______
    _______________K__gWWWWgWWWWgWWcK___K___
    _______________KPKgWWWWWgWWWWgWccKKrK___
    _______________KPPPcWWWWgWWWWgWcKrrrK___
    ________________KrPKccWWWgWWWccKrrrK____
    _________________KrKPgcWWgWWcgPrrrK_____
    ___________________KPPPgWWgWgPPrrK______
    ___________________KPPPgcWWcgPPrrK______
    ___________________KPPPgWWgWgPPrrK______
    ____________________KPPgcWWcgPrrK_______
    _____________________KPPgWgWgrrK________
    ______________________KPgcWcgrK_________
    _____________________KPPgWgWgrrK________
    _____________________KPPPgcgrrrK________
    ____________________KPPPPgWgPrrrK_______
    ____________________KPPPPPgPPPrrrK______
    ___________________KPPPPPPPPPPPrrrK_____
    ___________________KPPPPPPPPPPPrrrK_____
    __________________KPPPPPPPPPPPPrrrrK____
    __________________KPPPPPPPPPPPPrrrrK____
    _________________KPPPPPPPPPPPPPRrrrrK___
    _________________KPPPPPPPPPPPPRPPrrrRK__
    _________________KPPPPPPPPPPPPRPPrrrRK__
    _________________KPPPPPPPPPPPPRPPrrrRK__
    _________________KPPPPPPPPPPPPRPPrrrRK__
    _________________KPPPPPPPPPPPPRPPrrrRK__
    _________________KPPPPPPPPPPPPPRPrrrRK__
    _________________KPPPPPPPPPPPPPPRrrrRK__
    __________________KPPPPPPPPPPPPPPrrrRK__
    __________________KrrrrrrrrrrrrrrrrRK___
    ___________________KKKKKKKKKKKKKKKKK____
    ____________________KRRKKKKKKKRRRK______
    ____________________KRrK_____KRrRK______
    _____________________KK_______KKK_______
    ________________________________________''', **C)
# the big curly cream tail, in front of the rump on the near side ('.' keeps the body)
b.patch(17, 36, '''
    .......gggg.........
    .....ggWWWWg.ggg....
    ....gWWWWWWWgWWWg...
    ...gWWWWWWWWWWWWWK..
    ..gWWWWgggWWWWWWWWK.
    ..gWWWgWWWgWWWWgWcK.
    .gWWWgWWgWgWWWWWgcK.
    .gWWWgWgWWgWWWWWWcgK
    gWWWWWgWWgWWWWWWcccK
    gWWWWWWggWWWWWWcccgK
    gWWWWWWWWWWWWWWccccK
    KcWWWWWWWWWWWWccccK.
    gKcWWWWWWWWWWcccccgK
    gWKccWWWWWWWccgccccK
    gWWKcccWWWWccgccccK.
    gWWWccccccccgcccccK.
    KcWWcccccgggccccccK.
    KccWccccgcccccgcccK.
    .KcccccccccccgccccK.
    .KcccccgccccgcccgK..
    ..KccccgggggcccgK...
    ...KKcccccccgggK....
    .....KKKKKKKKKK.....''', **C)
b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/backs/fw.png')
b.check()
b.save()
