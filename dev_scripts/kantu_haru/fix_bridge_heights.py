"""The ends of Kantu's east bridges were stored at height 4 beside ground at 3, which the player cannot step across. Sets them to 3 in
every stage of the map. Safe to run again: only touches bridge squares at height 4. usage: python -B fix_bridge_heights.py [--write]"""
import glob, os, struct, subprocess, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../..')); W = 65
for p in sorted(glob.glob(ROOT + '/data/layouts/KantuFalls*/map.bin')):
    b = open(p, 'rb').read(); v = list(struct.unpack('<%dH' % (len(b) // 2), b)); o = subprocess.run(['git', 'show', 'bf57ddded9:' + os.path.relpath(p, ROOT)], cwd=ROOT, capture_output=True).stdout
    if len(b) != W * 84 * 2: print('skip', p, len(b)); continue
    u = struct.unpack('<%dH' % (len(o) // 2), o)
    hit = [i for i, c in enumerate(v) if c >> 12 == 4]
    print(os.path.basename(os.path.dirname(p)), [(i % W, i // W, '%03X' % (v[i] & 1023), 'was %d' % (u[i] >> 12)) for i in hit])
    if '--write' in sys.argv:
        for i in hit:
            if i % W >= 33 and i // W >= 55: v[i] = v[i] & 0xFFF | 3 << 12
        open(p, 'wb').write(struct.pack('<%dH' % len(v), *v))
