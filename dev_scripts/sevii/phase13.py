"""S13: Cassia, Pike Mistress, stands in the Battle Pike where Lucy used to (docs/orchid/sevii.md). Run again whenever: each step
puts its piece in once.

Lucy's battles, teams and rules stay exactly as they are (TRAINER_CASSIA keeps Lucy's number, 810, and sFrontierBrainsMons is not
touched). In Orchid that slot is the Battle Garden on Pokétopia, whose Brain is called the Head Gardener: Cassia is the one who
steps onto its court. The Battle Pike's own rooms aren't reached any more, but their lines are hers too. Lucy herself is Six Island's Gym Leader now, with her own Trainer slot and her own sprite, which stay. What changes:
- the battle picture and walking sprite, drawn by cassia.py (run it with `install` first)
- her name and class, "Pike Mistress", in place of the Pike Queen's
- every line at the Pike that was Lucy's, in Cassia's voice: a fortune-teller who deals the curtains like cards, soft-spoken and
  teasing, who never says which one is lucky
- the lobby and the Lounge, where people talk about her, and her line on the Garden's court

    .venv/bin/python -B dev_scripts/sevii/cassia.py install
    .venv/bin/python -B dev_scripts/sevii/phase13.py
"""
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kit as K     # noqa: E402


def sub(f, a, b, count=1):
    t = K.rd(f)
    if b in t and a not in t: return
    assert t.count(a) == count, (f, a, t.count(a))
    K.wr(f, t.replace(a, b))


def graphics():
    K.front_pic('cassia')
    K.gfx('cassia', 'Cassia, the Pike Mistress (dev_scripts/sevii/cassia.py)')


def trainer():
    sub('include/constants/opponents.h', '#define TRAINER_LUCY                        810',
        '#define TRAINER_CASSIA                      810 // Orchid: was TRAINER_LUCY. Same battles; Lucy is Six Island\'s Leader')
    f = 'src/data/trainers.party'; t = K.rd(f)
    if '=== TRAINER_CASSIA ===' not in t:
        a = '=== TRAINER_LUCY ===\nName: Lucy\nClass: Pike Queen\nPic: Pike Queen Lucy\n'
        assert t.count(a) == 1
        K.wr(f, t.replace(a, '=== TRAINER_CASSIA ===\nName: Cassia\nClass: Pike Mistress\nPic: Cassia\n'))
    for f in ('include/constants/trainers.h', 'src/battle_main.c', 'src/pokemon.c'):
        t = K.rd(f)
        if 'TRAINER_CLASS_PIKE_QUEEN' in t: K.wr(f, t.replace('TRAINER_CLASS_PIKE_QUEEN', 'TRAINER_CLASS_PIKE_MISTRESS'))
    sub('src/battle_main.c', '[TRAINER_CLASS_PIKE_MISTRESS] = { _("Pike Queen") },', '[TRAINER_CLASS_PIKE_MISTRESS] = { _("Pike Mistress") },')


def brain():
    # Cassia's sprite id is past 255
    sub('include/frontier_util.h', '    u8 objEventGfx;\n', '    u16 objEventGfx; // Orchid: was u8; OBJ_EVENT_GFX_CASSIA is past 255\n')
    f = 'src/frontier_util.c'
    sub(f, '''        .trainerId = TRAINER_LUCY,
        .objEventGfx = OBJ_EVENT_GFX_LUCY,
        .isFemale = TRUE,
        .lostTexts = {
            COMPOUND_STRING("Urk…"), //Silver
            COMPOUND_STRING("Darn!") //Gold
        },
        .wonTexts = {
            COMPOUND_STRING("Humph…"), //Silver
            COMPOUND_STRING("Hah!")    //Gold
        },''', '''        .trainerId = TRAINER_CASSIA, // Orchid: Cassia, the Pike Mistress (dev_scripts/sevii/phase13.py)
        .objEventGfx = OBJ_EVENT_GFX_CASSIA,
        .isFemale = TRUE,
        .lostTexts = {
            COMPOUND_STRING("Oh… I didn't see that one coming."), //Silver
            COMPOUND_STRING("The cards were yours all along.")    //Gold
        },
        .wonTexts = {
            COMPOUND_STRING("Not your curtain, I'm afraid."), //Silver
            COMPOUND_STRING("The deck was kind to me today.") //Gold
        },''')


# Lucy's lines in the Pike's rooms, label: new text
LINES = {
    'ImThePikeQueen': [
        "Welcome… I'm CASSIA.\\n",
        "I'm the PIKE MISTRESS here.\\p",
        "Every room, I deal three curtains,\\n",
        "and you pick one. You've picked well…\\p",
        "But luck is a card you only hold\\n",
        "for a little while.\\p",
        "Shall we turn it over, and see\\n",
        "what you have left?$"],
    'HopeYouDidntUseUpLuck': [
        "Don't look so worried.\\n",
        "I never say which one is lucky…$"],
    'LucyShowMeFrontierPass': [
        "CASSIA: Well, well. I didn't see\\n",
        "that in the cards. May I have your\\l",
        "FRONTIER PASS?$"],
    'AllThereIsDisappear': [
        "Keep it close. Luck likes to be\\n",
        "kept close… Off you go, now.$"],
    'LucyYouAgain': [
        "CASSIA: You again! I had a feeling.\\p",
        "I shuffled the deck all morning\\n",
        "and you kept turning up.\\p",
        "No more tricks, then. No more\\n",
        "curtains. Just you and me…$"],
    'NowComeOn': [
        "Choose your card.$"],
    'LucyFrontierPass': [
        "CASSIA: Oh, my… Every card,\\n",
        "and every one of them yours.\\p",
        "Your FRONTIER PASS, please.$"],
    'IWontForget': [
        "I'll be reading your fortune for a\\n",
        "long time yet. Do come back…$"],
}


def rooms():
    f = 'data/maps/BattleFrontier_BattlePikeRoomNormal/scripts.pory'; t = K.rd(f)
    for k, rows in LINES.items():
        m = re.search(r'(BattleFrontier_BattlePikeRoomNormal_Text_(?:%s|%s):\n)((?:\t\.string "[^\n]*\n)+)' % (k, k.replace('Lucy', 'Cassia')), t)
        assert m, k
        t = t[:m.start(2)] + ''.join('\t.string "%s"\n' % r for r in rows) + t[m.end(2):]
    # her labels, and the comment over her movements
    for a, b in (('LucyEnter', 'CassiaEnter'), ('ExitForLucy', 'ExitForCassia'), ('IntroLucyGold', 'IntroCassiaGold'), ('BattleLucy', 'BattleCassia'),
                 ('DefeatedLucy', 'DefeatedCassia'), ('LucyMoveAside', 'CassiaMoveAside'), ('Text_LucyShowMeFrontierPass', 'Text_CassiaShowMeFrontierPass'),
                 ('Text_LucyYouAgain', 'Text_CassiaYouAgain'), ('Text_LucyFrontierPass', 'Text_CassiaFrontierPass'),
                 ('@ For approaching Lucy and exiting room after defeating Lucy', '@ For approaching Cassia and exiting room after defeating Cassia')):
        t = t.replace(a, b)
    assert 'Lucy' not in t and 'LUCY' not in t and 'PIKE QUEEN' not in t, 'Lucy is still in the room'
    K.wr(f, t)


def talk():
    # In Orchid the Pike's slot is the Battle Garden on Pokétopia, and its Brain is the Head Gardener: that's where Cassia stands
    sub('data/scripts/battle_garden.pory',
        'msgbox(format("Head Gardener: Wild-caught and still standing? Then let me show you a team that was grown with care!"))',
        'msgbox(format("Cassia: Wild-caught, and still standing? The cards said you\'d come this far.\\pThey didn\'t say how it ends, though. Shall we find out?"))')
    sub('data/maps/BattleFrontier_BattlePikeLobby/scripts.pory', '''	.string "Congratulations…\\p"
	.string "You have snatched victory from the\\n"
	.string "PIKE QUEEN and cleared the event…$"''', '''	.string "Congratulations…\\p"
	.string "You have snatched victory from the\\n"
	.string "PIKE MISTRESS and cleared the\\l"
	.string "event…$"''')
    f = 'data/maps/BattleFrontier_Lounge2/scripts.pory'
    sub(f, '''	.string "It's this scary TRAINER called\\n"
	.string "the PIKE QUEEN that runs the place.$"''', '''	.string "It's a fortune-teller called the\\n"
	.string "PIKE MISTRESS that runs the place.$"''')
    sub(f, '	.string "Have you battled the PIKE QUEEN\\n"', '	.string "Have you battled the PIKE MISTRESS\\n"', count=2)


if __name__ == '__main__':
    graphics(); trainer(); brain(); rooms(); talk()
    print('S13 in')
