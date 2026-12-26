"""G15: claims free flags, vars, trainer slots and key-item ids by renaming the marked vanilla ones. Each claim is made once: run
again, it finds its new name and does nothing."""
import re
import common as C

FLAGS = 'include/constants/flags.h'


def flag(old, new, note):
    """rename a `// FREE` flag; -> the new name"""
    s = open(C.P(FLAGS)).read()
    if re.search(r'#define %s\s' % new, s): return new
    m = re.search(r'#define %s(\s+)(0x[0-9A-Fa-f]+)\s*// FREE[^\n]*' % old, s)
    assert m, ('not a free flag', old)
    s = s[:m.start()] + '#define %s%s%s // Orchid G15: %s (was %s)' % (new, ' ' * max(1, len(old) + len(m.group(1)) - len(new)), m.group(2), note, old) + s[m.end():]
    open(C.P(FLAGS), 'w').write(s); return new


def var(old, new, note):
    rel = 'include/constants/vars.h'; s = open(C.P(rel)).read()
    if re.search(r'#define %s\s' % new, s): return new
    m = re.search(r'#define %s(\s+)(0x[0-9A-Fa-f]+)[^\n]*' % old, s); assert m, old
    s = s[:m.start()] + '#define %s%s%s // Orchid G15: %s (was %s)' % (new, ' ' * max(1, len(old) + len(m.group(1)) - len(new)), m.group(2), note, old) + s[m.end():]
    open(C.P(rel), 'w').write(s)
    ev = 'src/event_data.c'; e = open(C.P(ev)).read(); e = e.replace('    VarSet(%s, 0);\n' % old, ''); open(C.P(ev), 'w').write(e)
    return new


def trainer(old, new, note, party):
    """a `// FREE` trainer slot, renamed, its trainers.party entry replaced by `party` (the text after the === line)"""
    rel = 'include/constants/opponents.h'; s = open(C.P(rel)).read()
    if not re.search(r'#define %s\s' % new, s):
        m = re.search(r'#define %s(\s+)(\d+)\s*// FREE\n' % old, s); assert m, ('not a free trainer', old)
        s = s[:m.start()] + '#define %s%s%s // Orchid G15: %s (was %s)\n' % (new, ' ' * max(1, len(old) + len(m.group(1)) - len(new)), m.group(2), note, old) + s[m.end():]
        open(C.P(rel), 'w').write(s)
    tp = 'src/data/trainers.party'; t = open(C.P(tp)).read()
    for name in (old, new):
        m = re.search(r'=== %s ===\n.*?(?=\n=== |\Z)' % name, t, re.S)
        if m:
            t = t[:m.start()] + '=== %s ===\n%s' % (new, party.strip('\n') + '\n') + t[m.end():]; break
    else: raise AssertionError(('no party for', old))
    open(C.P(tp), 'w').write(t)
    return new
