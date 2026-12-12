import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/sunblob'
OUT = '/private/tmp/claude-501/s/205438372216/scratchpad/backs/sunblob.png'
b = Back(D)
b.mirror().grow(1.12).place(cx=32, bottom=62)
C = dict(K='#101010', b='#7e5822', o='#c89c32', y='#e1c739', Y='#ffe869',
         G='#c9ec24', g='#7fa41c', D='#446d1b')
# the sunflower from behind: a ring of petals round a small green calyx with pointed sepals
FLOWER = '''
    ......bb...bbb...bb.......
    ....bbYYb.bYYyb.byyb......
    ..bbYYYybbYYDyybDyyobb....
    .bYYYyyybDGGgggggDbyyoob..
    bYYYyyybDGGggggggggDbyyoob
    bYYyyobDDgggggggggDDDboob.
    .bYyobbDDDgggggggDDbbboob.
    ..bbyybbbDDgDDDgDDbbyobb..
    ...byyybbbDDDDDDbbbyyob...
    ....bbyyb.bbbbbb.byyb.....
    ......bb..........bb......'''
assert all(len(r.strip()) == 26 for r in FLOWER.strip('\n').split('\n'))
petal = {b.colour(C[k]) for k in 'bKoyY'} | {b.colour('#ffce81')}
for y in range(28, 40):
    for x in range(17, 44):
        if b.g[y][x] in petal or (b.g[y][x] == b.colour('#101010') and y < 38):
            b.g[y][x] = None
b.patch(20, 29, FLOWER, **C)
# back of the head: plain green, no eyes or smile; light from the top-left, shade on the right
C['H'] = b.add_colour('#e4f78a')
b.patch(14, 38, '''
    .....DDGGGbbyybGbbbbbbGbyybGggGGGK.
    ..DDDGHHHHGGbbGGGGGGGGGGbbGGGGgGgK.
    .KgGGHHHGGGGGGGGGGGGGGGGGGGGGgDgK..
    .KgGHGGGGGGGGGGGGGGGGGGGGGGGggDgK..
    .KKKKKKDGGGGGGGGGGGGGGGGGGGGggDK...
    ..KKKKKKDGGGGGGGGGGGGGGGGGGGGggDK..
    .....KKgggggGGGGGGGGGGGGGGGGgggDK..
    .......KKKKgGGGGGGGGGGGGGGGGgggDK..
    ........KgggggGGGGGGGGGGGGggggDK...
    .........KKggggGGGGGGGGGGggggDK....
    ...........KgggggGGGGGGGggggDDK....''', **C)
b.preview(OUT)
b.check()
b.save()
