#!/usr/bin/env python3
"""Every trainer's and partner's Pokemon must have an ability its species really has, or the game stops with an error when
the battle starts. Run from the repository root; prints nothing but a count when all is well."""
import glob, re, sys

norm = lambda s: re.sub(r'[^A-Z0-9]', '', s.upper())
ab, macro = {}, {}
for f in sorted(glob.glob('src/data/pokemon/species_info/*.h')) + ['src/data/pokemon/species_info.h']:
    t = open(f).read()
    for m in re.finditer(r'#define (\w+_SPECIES_INFO|\w+_INFO\w*|\w+)(\([^)]*\))?[ \t]*\\\n((?:.*\\\n)*.*)', t):
        a = re.search(r'\.abilities = \{([^}]*)\}', m[3])
        if a: macro[m[1]] = a[1]
    parts = re.split(r'\n    \[(SPECIES_\w+)\] *=', t)
    for name, body in zip(parts[1::2], parts[2::2]):
        a = re.search(r'\.abilities = \{([^}]*)\}', body)
        if not a and (d := re.search(r'\.abilities = (\w+_ABILITIES)', body)): a = (None, ','.join(re.findall(r'#define %s +\{([^}]*)\}' % d[1], t)))
        if not a: a = next(((None, macro[w]) for w in re.findall(r'\b(\w+)\b', body[:200]) if w in macro), None)
        if a: ab[norm(name[8:])] = {norm(x.strip()[8:]) for x in a[1].split(',') if 'ABILITY_' in x} - {'NONE'}
bad = unknown = n = 0
for f in ('src/data/trainers.party', 'src/data/battle_partners.party'):
    who = mon = None; new = False
    for k, l in enumerate(open(f), 1):
        if l.startswith('==='): who, blank = l.strip('= \n'), 0; mon = None; continue
        if not l.strip(): mon = None; new = True; continue
        if new and ':' not in l and not l.startswith(('-', '/', '*')): mon = re.sub(r'\s*\([MF]\)', '', l.split('@')[0]).strip(); p = re.search(r'\(([^)]+)\)$', mon); mon = p[1] if p else mon
        new = False
        if l.startswith('Ability:') and mon:
            n += 1; a = norm(l.split(':', 1)[1]); s = ab.get(norm(mon)) or ab.get(norm(mon[8:] if mon.startswith('SPECIES_') else mon))
            if s is None:                                                          # forms: any form of that name will do
                key = norm(mon[8:] if mon.startswith('SPECIES_') else mon)
                s = set().union(*[v for q, v in ab.items() if q.startswith(key)], *[{norm(x.strip()[8:]) for x in v.split(',')} for q, v in macro.items() if norm(q).startswith(key)]) or None
            if s is None: unknown += 1; print('species not found:', f, k, who, mon)
            elif a not in s: bad += 1; print('%s:%d %s: %s cannot have %s, only %s' % (f, k, who, mon, l.split(':')[1].strip(), ', '.join(sorted(s))))
print('%d abilities checked, %d wrong, %d species not found' % (n, bad, unknown)); sys.exit(bool(bad))
