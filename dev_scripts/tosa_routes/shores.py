"""Grass straight under pale water carries the shoreline (0x002), as in vanilla. --write to mend; safe to rerun."""
import struct, sys, json, os
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'); W = {l['name'][:-7]: l['width'] for l in json.load(open(R + '/data/layouts/layouts.json'))['layouts'] if l}
for n in ('TosaReserve_GrottoA', 'EastTosaReserve3', 'Route302', 'Route305', 'Route306', 'Route308', 'Route309', 'Route310', 'DampPath'):
    p = f'{R}/data/layouts/{n}/map.bin'; b = open(p, 'rb').read(); v = list(struct.unpack('<%dH' % (len(b) // 2), b)); w = W[n]
    q = [i + w for i in range(len(v) - w) if v[i] & 1023 in (0xA1, 0xB8, 0xBA) and v[i + w] & 1023 in (1, 4)]
    for i in q: v[i] = v[i] & ~1023 | 2
    wet = sorted({'%03X/%03X' % (v[i] & 1023, v[i + w] & 1023) for i in range(len(v) - w) if v[i] >> 12 == 1 and v[i + w] >> 12 != 1}); print(n, len(q), wet)
    if q and '--write' in sys.argv: open(p, 'wb').write(struct.pack('<%dH' % len(v), *v))
