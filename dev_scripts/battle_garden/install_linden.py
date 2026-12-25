"""Linden, head of the Tosa Reserve's Pokémon Rangers, takes the Battle Garden's Brain slot from Cassia (docs/orchid/battle_garden_and_cassia.md).
Run again whenever: each step puts its piece in once.

The slot is the Battle Pike's, 810, which S13 gave to Cassia (dev_scripts/sevii/phase13.py). Now:
- TRAINER 810 is TRAINER_LINDEN, class Head Gardener (was the Pike Mistress), with her picture and walking sprite (linden.py)
- her two teams in sFrontierBrainsMons: a Ranger's partners from all over the reserve, in place of Lucy's Seviper set
- her lines on the Garden's court, in the Pike's old rooms (no longer reached), the lobby and the Lounge
Cassia gets a slot of her own at the casino (dev_scripts/cassia_table/install.py), and a new class, Tarot Queen.

    .venv/bin/python -B dev_scripts/battle_garden/linden.py install
    .venv/bin/python -B dev_scripts/battle_garden/install_linden.py
"""
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'sevii'))
import kit as K     # noqa: E402


def sub(f, a, b, count=1):
    t = K.rd(f)
    if b in t and a not in t: return
    assert t.count(a) == count, (f, a[:80], t.count(a))
    K.wr(f, t.replace(a, b))


def graphics():
    K.front_pic('linden')
    K.gfx('linden', 'Linden, the Head Gardener (dev_scripts/battle_garden/linden.py)')


def trainer():
    sub('include/constants/opponents.h',
        "#define TRAINER_CASSIA                      810 // Orchid: was TRAINER_LUCY. Same battles; Lucy is Six Island's Leader",
        "#define TRAINER_LINDEN                      810 // Orchid: was TRAINER_LUCY, then Cassia. The Battle Garden's Head Gardener; Lucy is Six Island's Leader")
    sub('src/data/trainers.party', '=== TRAINER_CASSIA ===\nName: Cassia\nClass: Pike Mistress\nPic: Cassia\n',
        '=== TRAINER_LINDEN ===\nName: Linden\nClass: Head Gardener\nPic: Linden\n')
    for f in ('include/constants/trainers.h', 'src/battle_main.c', 'src/pokemon.c'):
        t = K.rd(f)
        if 'TRAINER_CLASS_PIKE_MISTRESS' in t: K.wr(f, t.replace('TRAINER_CLASS_PIKE_MISTRESS', 'TRAINER_CLASS_HEAD_GARDENER'))
    sub('src/battle_main.c', '[TRAINER_CLASS_HEAD_GARDENER] = { _("Pike Mistress") },', '[TRAINER_CLASS_HEAD_GARDENER] = { _("Head Gardener") },')


SILVER = [('STARAPTOR', 'SHARP_BEAK', 'JOLLY', '{6, 252, 0, 252, 0, 0}', 'AERIAL_ACE, CLOSE_COMBAT, QUICK_ATTACK, ENDEAVOR'),
          ('TORTERRA', 'LEFTOVERS', 'IMPISH', '{252, 6, 252, 0, 0, 0}', 'WOOD_HAMMER, EARTHQUAKE, SYNTHESIS, LEECH_SEED'),
          ('ROSERADE', 'MIRACLE_SEED', 'TIMID', '{6, 0, 0, 252, 252, 0}', 'GIGA_DRAIN, SLUDGE_BOMB, SLEEP_POWDER, SHADOW_BALL')]
GOLD = [('STARAPTOR', 'CHOICE_BAND', 'JOLLY', '{6, 252, 0, 252, 0, 0}', 'BRAVE_BIRD, CLOSE_COMBAT, U_TURN, QUICK_ATTACK'),
        ('TORTERRA', 'LEFTOVERS', 'IMPISH', '{252, 6, 252, 0, 0, 0}', 'WOOD_HAMMER, EARTHQUAKE, STONE_EDGE, SYNTHESIS'),
        ('LUCARIO', 'LIFE_ORB', 'TIMID', '{6, 0, 0, 252, 252, 0}', 'AURA_SPHERE, FLASH_CANNON, NASTY_PLOT, EXTREME_SPEED')]


def team(rows, iv):
    out = ''
    for sp, item, nat, evs, moves in rows:
        mv = ', '.join('MOVE_' + m.strip() for m in moves.split(','))
        out += (f'            {{\n                .species = SPECIES_{sp},\n                .heldItem = ITEM_{item},\n                .fixedIV = {iv},\n'
                f'                .nature = NATURE_{nat},\n                .evs = {evs},\n                .moves = {{{mv}}},\n            }},\n')
    return out


def brain():
    f = 'src/frontier_util.c'
    sub(f, '''        .trainerId = TRAINER_CASSIA, // Orchid: Cassia, the Pike Mistress (dev_scripts/sevii/phase13.py)
        .objEventGfx = OBJ_EVENT_GFX_CASSIA,
        .isFemale = TRUE,
        .lostTexts = {
            COMPOUND_STRING("Oh… I didn't see that one coming."), //Silver
            COMPOUND_STRING("The cards were yours all along.")    //Gold
        },
        .wonTexts = {
            COMPOUND_STRING("Not your curtain, I'm afraid."), //Silver
            COMPOUND_STRING("The deck was kind to me today.") //Gold
        },''', '''        .trainerId = TRAINER_LINDEN, // Orchid: Linden, the Head Gardener (dev_scripts/battle_garden/install_linden.py)
        .objEventGfx = OBJ_EVENT_GFX_LINDEN,
        .isFemale = TRUE,
        .lostTexts = {
            COMPOUND_STRING("You've a real feel for wild Pokémon."), //Silver
            COMPOUND_STRING("Hastings would've liked to meet you.")  //Gold
        },
        .wonTexts = {
            COMPOUND_STRING("Raised with care. It shows, doesn't it?"), //Silver
            COMPOUND_STRING("The garden was on my side today.")        //Gold
        },''')
    t = K.rd(f)
    if 'SPECIES_ROSERADE,\n                .heldItem = ITEM_MIRACLE_SEED' in t: return
    i = t.index('static const struct FrontierBrainMon sFrontierBrainsMons'); i = t.index('    [FRONTIER_FACILITY_PIKE] =\n', i)
    j = t.index('    [FRONTIER_FACILITY_PYRAMID] =\n', i)
    new = ('    [FRONTIER_FACILITY_PIKE] = // Orchid: the Battle Garden. Linden\'s partners from the Tosa Reserve (dev_scripts/battle_garden/install_linden.py)\n    {\n'
           '        // Silver Symbol.\n        {\n' + team(SILVER, 16) + '        },\n        // Gold Symbol.\n        {\n' + team(GOLD, 'MAX_PER_STAT_IVS') + '        },\n    },\n')
    K.wr(f, t[:i] + new + t[j:])


# The Pike's own rooms aren't reached any more, but what was said there is hers now
LINES = {
    'ImThePikeQueen': ["Welcome! I'm LINDEN.\\n", "I look after the gardens here.\\p", "I run the TOSA RESERVE's RANGERS,\\n",
                       "too. PROFESSOR HASTINGS sent me\\l", "over from ALMIA to do it.\\p", "So let's see what a TRAINER can\\n",
                       "do with Pokémon raised in the wild!$"],
    'HopeYouDidntUseUpLuck': ["Don't hold back. My partners\\n", "certainly won't!$"],
    'CassiaShowMeFrontierPass': ["LINDEN: Well done! Your Pokémon\\n", "trust you. That's the whole trick.\\p", "May I see your FRONTIER PASS?$"],
    'AllThereIsDisappear': ["Look after them out there.\\n", "That's a RANGER's orders.$"],
    'CassiaYouAgain': ["LINDEN: Back again? Good.\\p", "I've been training with my\\n", "partners every morning since.\\p",
                       "No holding back this time.\\n", "Ready?$"],
    'NowComeOn': ["Here we go!$"],
    'CassiaFrontierPass': ["LINDEN: Beaten fair and square.\\n", "I'll tell HASTINGS all about it.\\p", "Your FRONTIER PASS, please.$"],
    'IWontForget': ["The gardens are always open\\n", "to you. Come back soon!$"],
}


def rooms():
    f = 'data/maps/BattleFrontier_BattlePikeRoomNormal/scripts.pory'; t = K.rd(f)
    for k, rows in LINES.items():
        m = re.search(r'(BattleFrontier_BattlePikeRoomNormal_Text_(?:%s|%s):\n)((?:\t\.string "[^\n]*\n)+)' % (k, k.replace('Cassia', 'Linden')), t)
        assert m, k
        t = t[:m.start(2)] + ''.join('\t.string "%s"\n' % r for r in rows) + t[m.end(2):]
    t = t.replace('Cassia', 'Linden')
    assert 'CASSIA' not in t and 'PIKE MISTRESS' not in t, 'Cassia is still in the room'
    K.wr(f, t)


def talk():
    sub('data/scripts/battle_garden.pory',
        'msgbox(format("Cassia: Wild-caught, and still standing? The cards said you\'d come this far.\\pThey didn\'t say how it ends, though. Shall we find out?"))',
        'msgbox(format("Linden: Wild-caught and still standing? I\'ve led Rangers in two regions, and that\'s rare.\\pLet\'s see how they do against partners I\'ve raised myself!"))')
    sub('data/maps/BattleFrontier_BattlePikeLobby/scripts.pory', '''	.string "PIKE MISTRESS and cleared the\\l"''', '''	.string "HEAD GARDENER and cleared the\\l"''')
    f = 'data/maps/BattleFrontier_Lounge2/scripts.pory'
    sub(f, '''	.string "It's a fortune-teller called the\\n"
	.string "PIKE MISTRESS that runs the place.$"''', '''	.string "It's a RANGER from ALMIA, the HEAD\\n"
	.string "GARDENER, who runs the place.$"''')
    sub(f, '	.string "Have you battled the PIKE MISTRESS\\n"', '	.string "Have you battled the HEAD GARDENER\\n"', count=2)


if __name__ == '__main__':
    graphics(); trainer(); brain(); rooms(); talk()
