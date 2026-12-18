#!/usr/bin/env python3
"""Check the "// FREE" marks in include/constants/flags.h (read only).

A FREE flag is a vanilla flag that nothing in Orchid uses, so it can be claimed for a new story flag (see the note at
the top of the Emerald block in flags.h). This lists:
  * flags still marked FREE that something now references (the mark was not cleared when the flag was claimed);
  * how many FREE flags are left, by kind, and the lowest few of each.
Run from anywhere: python3 dev_scripts/flag_slots/check_free.py
"""
import glob
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
os.chdir(ROOT)

free = {}
for m in re.finditer(r'^#define\s+(FLAG_\w+)\s+(0x[0-9A-Fa-f]+|\d+)\s*//\s*FREE\b', open('include/constants/flags.h').read(), re.M):
    free[m.group(1)] = int(m.group(2), 0)

# where a flag counts as used: map and common scripts, C code and headers, and the dev scripts (tests set flags by
# name). flags.h itself doesn't count, nor does the FRLG header, which defines the vanilla names as 0 for FRLG builds.
SKIP = {'include/constants/flags.h', 'include/constants/flags_frlg.h'}
files = []
for pattern in ('data/**/*.inc', 'data/**/*.pory', 'data/**/*.s', 'data/**/*.json', 'src/**/*.c', 'src/**/*.h',
                'include/**/*.h', 'test/**/*.c', 'dev_scripts/**/*.py'):
    files += glob.glob(pattern, recursive=True)

used = {}
for path in files:
    if path in SKIP:
        continue
    text = open(path, errors='ignore').read()
    if 'FLAG_' not in text:
        continue
    for token in set(re.findall(r'\bFLAG_[A-Z0-9_]+\b', text)):
        if token in free:
            used.setdefault(token, set()).add(path)

stale = sorted((free[n], n, sorted(p)) for n, p in used.items())
for num, name, paths in stale:
    print('MARKED FREE BUT USED: 0x%03X %s  <- %s' % (num, name, ', '.join(paths[:4])))


def kind(name):
    return 'hide' if name.startswith('FLAG_HIDE') else 'item ball' if name.startswith('FLAG_ITEM') else 'story'


for k in ('story', 'hide', 'item ball'):
    names = sorted((v, n) for n, v in free.items() if kind(n) == k)
    print('%d FREE %s flags; lowest: %s' % (len(names), k, ', '.join('0x%03X %s' % x for x in names[:4])))
sys.exit(1 if stale else 0)
