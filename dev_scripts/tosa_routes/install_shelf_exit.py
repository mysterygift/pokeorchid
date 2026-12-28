"""Mt. Batok 1F's way out to Route 302's upper shelf, in the top-left chamber across the upper lake (Surf). usage: install_shelf_exit.py [--write]     once"""
import json, os, struct, sys
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')); W = 56
B, MB, R2 = (os.path.join(R, p) for p in ('data/layouts/MtBatok_1F/map.bin', 'data/maps/MtBatok_1F/map.json', 'data/maps/Route302/map.json'))
v = list(struct.unpack('<%dH' % (W * 56), open(B, 'rb').read())); was = v[:]
for x, y, t, solid in [(13, 14, 0x20A, 1), (13, 15, 0x223, 1), (14, 14, 0x211, 0), (15, 14, 0x23C, 0), (16, 14, 0x211, 0), (15, 13, 0x211, 0), (14, 15, 0x258, 1), (15, 15, 0x259, 1), (16, 15, 0x25A, 1)]:
    v[y * W + x] = t | solid << 10 | (0 if solid else 3) << 12
j, k = json.load(open(MB)), json.load(open(R2)); assert len(j['warp_events']) == 2, 'already installed'
j['warp_events'].append({'x': 15, 'y': 14, 'elevation': 3, 'dest_map': 'MAP_ROUTE302', 'dest_warp_id': '2'})
w = k['warp_events'][2]; assert (w['x'], w['y'], w['dest_map']) == (84, 8, 'MAP_ROUTE302'); w.update(dest_map='MAP_MT_BATOK_1F', dest_warp_id='2')
print(sum(a != b for a, b in zip(v, was)), 'squares')
if '--write' in sys.argv:
    open(B, 'wb').write(struct.pack('<%dH' % len(v), *v))
    for p, d in ((MB, j), (R2, k)): open(p, 'w').write(json.dumps(d, indent=2, ensure_ascii=False) + '\n')
