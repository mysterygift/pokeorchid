"""G16: the var and trainer slot it claims, by renaming marked vanilla ones. Run again, it changes nothing."""
import os, re
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
P = lambda *a: os.path.join(ROOT, *a)                                            # noqa: E731

PARTY = '''Name: Ines
Class: Holon Researcher
Pic: Holon Researcher
Gender: Female
Music: Holon
Double Battle: No
AI: Basic Trainer

SPECIES_AMPHAROS_DELTA
Level: 66

SPECIES_GARDEVOIR_DELTA
Level: 66

SPECIES_KINGDRA_DELTA
Level: 67
'''


def var(old, new, note):
    rel = 'include/constants/vars.h'; s = open(P(rel)).read()
    if re.search(r'#define %s\s' % new, s): return
    m = re.search(r'#define %s(\s+)(0x[0-9A-Fa-f]+)[^\n]*' % old, s); assert m, old
    s = s[:m.start()] + '#define %s%s%s // Orchid G16: %s (was %s)' % (new, ' ' * max(1, len(old) + len(m.group(1)) - len(new)), m.group(2), note, old) + s[m.end():]
    open(P(rel), 'w').write(s)
    e = open(P('src/event_data.c')).read().replace('    VarSet(%s, 0);\n' % old, ''); open(P('src/event_data.c'), 'w').write(e)


def trainer(old, new, note, party):
    rel = 'include/constants/opponents.h'; s = open(P(rel)).read()
    if not re.search(r'#define %s\s' % new, s):
        m = re.search(r'#define %s(\s+)(\d+)\s*// FREE\n' % old, s); assert m, ('not a free trainer', old)
        s = s[:m.start()] + '#define %s%s%s // Orchid G16: %s (was %s)\n' % (new, ' ' * max(1, len(old) + len(m.group(1)) - len(new)), m.group(2), note, old) + s[m.end():]
        open(P(rel), 'w').write(s)
    tp = 'src/data/trainers.party'; t = open(P(tp)).read()
    for name in (old, new):
        m = re.search(r'=== %s ===\n.*?(?=\n=== |\Z)' % name, t, re.S)
        if m:
            t = t[:m.start()] + '=== %s ===\n%s' % (new, party.strip('\n') + '\n') + t[m.end():]; break
    else: raise SystemExit('no party for ' + old)
    open(P(tp), 'w').write(t)


if __name__ == '__main__':
    var('VAR_GIFT_UNUSED_4', 'VAR_HOLON_TOWER', "Holon Research Tower: 0 the stairs shut, 1 open, 2-4 the machines off (B, A, C)")
    trainer('TRAINER_BROOKE_5', 'TRAINER_HOLON_IVO', 'Holon Research Tower 2F, by machine B', PARTY)
