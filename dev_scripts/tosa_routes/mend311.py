"""Wavebreak Town's road to Route 311 stopped at the map's edge against two shut squares, with a stub going north to nothing. It now runs
straight across on rows 18 and 19, where Route 311 takes it up. mend311.py [--write]; safe to run again"""
import json, os, struct, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')); p = ROOT + '/data/layouts/WavebreakTown/map.bin'; W = 36
raw = list(struct.unpack('<%dH' % (W * 34), open(p, 'rb').read())); n = list(raw)
for x in (34, 35):
    for y in (14, 15, 16, 17): n[y * W + x] = 0x3001
    n[18 * W + x] = 0x3119; n[19 * W + x] = 0x3129
print('changes', sum(a != b for a, b in zip(raw, n)))
if '--write' in sys.argv: open(p, 'wb').write(struct.pack('<%dH' % len(n), *n))
