"""Shared helpers for Eight Island's install scripts (install_e*.py): claiming FREE vanilla flags and trainer slots, old layouts
from git, and small writers. Each helper does its thing once: asked again, it finds what it did before.
"""
import json, os, re, struct, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
import kit as K                                                       # noqa: E402

FLAGS = 'include/constants/flags.h'
HOENN = '1d1d50b3a2^'                                                 # the last commit with Emerald's own Hoenn maps


def claim(name, kind='story', note='', old=None, start=None):
    """renames a vanilla flag marked FREE to name, and drops the mark. Kind: story, hide, item. It takes old if that's still FREE,
    else the first FREE one from start, else one from the middle of its kind's list"""
    t = K.rd(FLAGS)
    if re.search(r'#define %s\s' % name, t): return name
    free = [m for m in re.finditer(r'^#define (FLAG_\w+)(\s+)(0x[0-9A-Fa-f]+|\d+)\s*// FREE\b.*$', t, re.M)
            if (m[1].startswith('FLAG_HIDE')) == (kind == 'hide') and (m[1].startswith('FLAG_ITEM')) == (kind == 'item')]
    assert free, 'no FREE %s flag left' % kind
    pick = [m for m in free if m[1] == old] or [m for m in free if start is not None and int(m[3], 0) >= start]
    m = pick[0] if pick else free[len(free) // 2]
    line = f'#define {name}'.ljust(len(m[1]) + len(m[2]) + 8) + f' {m[3]} // Eight Island{": " + note if note else ""} (was {m[1]})'
    K.wr(FLAGS, t[:m.start()] + line + t[m.end():]); return name


def trainer_slot(old, new, note):
    """TRAINER_<old> (marked FREE) becomes TRAINER_<new>; returns True the first time"""
    f = 'include/constants/opponents.h'; t = K.rd(f)
    if re.search(r'#define TRAINER_%s\s' % new, t): return False
    m = re.search(r'#define TRAINER_%s(\s+)(\d+)\s*// FREE.*' % old, t); assert m, ('not FREE', old)
    K.wr(f, t[:m.start()] + f'#define TRAINER_{new}'.ljust(44) + m[2] + f' // {note} (was TRAINER_{old})' + t[m.end():])
    p = 'src/data/trainers.party'; q = K.rd(p); assert f'=== TRAINER_{old} ===' in q; K.wr(p, q.replace(f'=== TRAINER_{old} ===', f'=== TRAINER_{new} ===', 1))
    return True


def party(name, body):
    """replaces the body of TRAINER_<name>'s entry in trainers.party"""
    p = 'src/data/trainers.party'; q = K.rd(p); i = q.index(f'=== TRAINER_{name} ==='); j = q.index('\n', i) + 1
    k = q.find('\n=== ', j); k = len(q) if k < 0 else k + 1
    K.wr(p, q[:j] + body.strip('\n') + '\n\n' + q[k:])


def git_bin(path, commit=HOENN):
    raw = subprocess.run(['git', 'show', f'{commit}:{path}'], capture_output=True, cwd=K.ROOT).stdout; assert raw, path
    return list(struct.unpack('<%dH' % (len(raw) // 2), raw))


def sub(f, a, b, count=1):
    """replaces a with b in f, once; does nothing if b is there already"""
    t = K.rd(f)
    if b and b in t: return
    assert t.count(a) == count, (f, t.count(a), a[:80]); K.wr(f, t.replace(a, b))


def mapjson(name):
    return json.loads(K.rd(f'data/maps/{name}/map.json'))


def save_map(name, d):
    K.wr(f'data/maps/{name}/map.json', json.dumps(d, indent=2, ensure_ascii=False) + '\n')
