#!/usr/bin/env python3
"""Check the "// FREE" marks in include/constants/opponents.h (read only).

A FREE slot is a vanilla trainer that nothing uses, so it can be repurposed (see the note at the top of opponents.h).
This lists:
  * slots still marked FREE that something now references (the mark was not cleared when the slot was used);
  * how many FREE slots are left, and the lowest few.
Run from anywhere: python3 dev_scripts/trainer_slots/check_free.py
"""
import glob
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
os.chdir(ROOT)

src = open('include/constants/opponents.h').read()
slots, alias, free = {}, {}, {}
for m in re.finditer(r'^#define\s+(TRAINER_\w+)\s+(\S+)(.*)$', src, re.M):
    name, value, rest = m.groups()
    if value.isdigit():
        slots[name] = int(value)
        if '// FREE' in rest:
            free[name] = int(value)
    elif value.startswith('TRAINER_'):
        alias[name] = value


def resolve(name):
    for _ in range(10):
        if name not in alias:
            break
        name = alias[name]
    return name


# where a trainer counts as used: map and common scripts, C code and headers. The table itself, the generated
# trainers.h and the FRLG data don't count. trainers.party is where a repurposed slot's team goes, so it doesn't count either.
SKIP = {'include/constants/opponents.h', 'src/data/trainers.h', 'include/constants/opponents_frlg.h'}
files = []
for pattern in ('data/**/*.inc', 'data/**/*.pory', 'data/**/*.s', 'data/**/*.json', 'src/**/*.c', 'src/**/*.h',
                'include/**/*.h'):
    files += glob.glob(pattern, recursive=True)

used = {}
for path in files:
    if path in SKIP or 'frlg' in path.lower():
        continue
    text = open(path, errors='ignore').read()
    if 'TRAINER_' not in text:
        continue
    for token in set(re.findall(r'\bTRAINER_[A-Z0-9_]+\b', text)):
        used.setdefault(resolve(token), set()).add(path)

stale = sorted((free[n], n, sorted(used[n])) for n in free if n in used)
for num, name, paths in stale:
    print('MARKED FREE BUT USED: %d %s  <- %s' % (num, name, ', '.join(paths)))
print('%d FREE slots left; lowest: %s' % (len(free), ', '.join('%d %s' % (v, n) for n, v in
                                                            sorted(free.items(), key=lambda x: x[1])[:8])))
sys.exit(1 if stale else 0)
