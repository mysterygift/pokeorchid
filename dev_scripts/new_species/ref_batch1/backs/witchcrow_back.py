import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/witchcrow'
b = Back(D)
# Mirrored, grown 1.15x and placed low as the guide (the gold feet are kept from it); the rest
# is redrawn by hand, as the front is mostly beak, eye and hat brim seen from the front.
b.mirror().grow(1.15).place(cx=32, bottom=61)
b.erase(b.box(0, 0, 63, 53))
# From behind, facing up-right: the witch hat from behind (navy crown leaning back with its
# tip curling down on the left, red band, wide brim seen from above with the crown's shadow
# on it), the navy back under the brim, the folded wing on the right, the jagged blue tail
# fan on the left with the red tuft at its base, and the gold feet. No beak or eye.
C = dict(K='#101010', n='#292941', N='#314162', r='#732939', o='#5a4a20', b='#41629c',
         R='#d54152', g='#b49c20', y='#eed583', w='#fcfcfc')
b.patch(11, 19, '''
    ...........KKKKKKKK
    ..........KbbbbbbNNK
    .........KbNKKKKKbNnK
    ........KbNK...KbbNNnK
    ........KbNK..KbbNNNNnK
    ........KbNK..KbbNNNNnK
    ........KbnK.KbbbNNNNNnK
    ........KNnK.KbbNNNNNNnK
    ........KNNK.KbbNNNNNNNnK
    .........KnNKKbbNNNNNNNnK
    ..........KK.KRRRRRRRRRRrK
    .............KRRRRRRRRRRRrK
    .............KRRRRRRRRRRRrrK
    .............KRrrrrrrrrrrrrrKKKKKK
    ..........KKKKbbnnnnnnnnnnnnnNNNNNnKK
    ...........KbbbbnnnnnnnnnnnnnnNNNNNNnnK
    ..........KbbbbNNNNNNNNNNNNNNNNNNNNnnnK
    .........KbbbNNNNNNNNNNNNNNNNNNNNNNnnnK
    .........KbNNNNNNNNNNNNNNNNNNNNNNNnnnnK
    ..........KNNNNNNNNNNNNNNNNNNNNNNnnnnK
    ..........KKnnnnnnnnnnnnnnnnnnnnnnnKK
    .....KK......KKKKKnnnnnnnnnnnnKKKKK
    ....KbbK.KK....KbbNNNNNNNNKbbbK
    ...KbbbNKbbK..KbbNNNNNNNNKbbbbNK
    ..KbbbNNKbbNKKbbNNNNNNNNNKbbbNNK
    .KbbbNNNbbNNNKbNNNNNNNNNKbbbNNnK
    KbbNNNNbNNNNnKNNNNNNNNNNKbbNNNnK
    KbNNNNnNNNNnnKNNNNNNNNNnKbNNNnnK
    .KNNNnnNNNnnKRRKNNNNNNNnKNNNnnnK
    ..KNnnnNNnnKrRRKNNNNNNnnKNNnnnK
    ...KnnKnnnnKKrrKnNNNNnnnKNnnnnK
    ....KK.KnnK..KKKnnnnnnnnKnnnKnK
    .......KK.......KnnnnnnnKnnKKnK
    .................KnnnnnnKKK.KK
    .................KKKnnnnKK..Kooo
    ....................KKKKKKK..KyyKK
    ......................ogK.ooKyooowK
    ......................ogo.KyygggKKo
    .....................ogoooKogooo
    ....................KogoggoKwK
    ....................KogoggoKwK
    ..................KKwgggoK..K
    ..................ooKKKKKK''', **C)
b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/bk_fpwb/witchcrow.png', zoom=8)
b.check()
if 'nosave' not in sys.argv:
    b.save()
