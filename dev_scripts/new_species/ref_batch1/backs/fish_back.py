import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/fish'
b = Back(D)
# Mirrored, grown 1.15x and placed low as the guide; then redrawn by hand over it, as the
# front's open mouth, eye and teal belly leave too little to repaint.
b.mirror().grow(1.15).place(cx=32, bottom=61)
b.erase(b.box(0, 0, 63, 63))
# From behind, facing up-right: round pale tail fin (upper left, nearest), the blue stripes at
# its base, the tall pale dorsal fin with blue ribs, the back of the pale head with its crest
# and a gill line (no eye or mouth), the lower lobe ending in the ringed tail-ball, and the
# small ventral fin. Lit top edges take the mid blue outline, as on the front.
C = dict(K='#101010', d='#295a83', m='#628ba4', g='#8bacbd', t='#83c5b4', p='#b4ded5',
         P='#d5f6f6')
b.patch(13, 29, '''
    ................................mK
    ...............................mPK
    .................mmmK..........mPpK
    ................mPPppK.........mPpK
    ...............mPPpmppK....mmmmPpgK
    ...mmmm.......mPPpmppmgK.mmPPPPPppgK
    ..mPPPpK......KPppmppmgKmPPPPPPpppggK
    .mPPPppgK.....KPppmpppmgKPPPPppppppggK
    .KPPpppggK....KppmppppmtKPPPppppppppggK
    .KPpppmgggK...KppmppppmtKPPpppppppppgmK
    .KpppmgggdmmmmKpgmpppppmKPppppppppgggmK
    .KppgmggddppppKggmppppptKpppppppppgggmK
    .KpgggmdddddpgKggmgpppttKppppppppgggmmK
    .KggmmmdgggggpmmmmmmmmmmgmppppppgggmmK
    ..KmmmdgddddgpppppppggggggmppppgggmmK
    ...KKKKKgggggggpppggggggggggggggggmmK
    ......KgddddggggggggggggggggmmmmmmmK
    .....KggggggggggggggggggggmmmKKKKKK
    ....mpggggggggggggmmmmdddddKK
    ...mppggggggggggmmKpgmmmKKK
    ...KppgggggggggmmmKpggmK
    ..KpppgggggggmmmKKKpggmK
    ..KpppggggggmmK...KpgmK
    .mppmmmmgggmmK.....KpgmK
    .KpmdddmmgggmK.....KpgmK
    .KmdPPpdmggmmK......KgmK
    .KmdPppgdgggmK......KmK
    .KgdppggdgggmK.......K
    .KgdpgggdggmmK
    .KggddddggmmmK
    ..KggggggmmmmK
    ...KmmmmmmmmK
    ....KKKKKKKK''', **C)
b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/bk_fpwb/fish.png', zoom=8)
b.check()
b.save()
