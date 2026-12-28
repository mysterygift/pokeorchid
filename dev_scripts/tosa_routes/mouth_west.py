"""The Galangal Forest's mouth as seen from its east side (Route 305): three squares for gTileset_TosaRoutes, copies of the pieces Route 304's
mouth uses with the way in on the west. usage: mouth_west.py [--write], once"""
import sys, json, os
from make_tileset import tslib, HERE
P = os.path.join(HERE, 'pieces.json'); ids = json.load(open(P)); s = tslib.Set('secondary/tosa_routes'); port = tslib.Set('secondary/tosa_port'); way = port.meta(0x3EC)[1] & 0xFF
print('way in', [k for k, v in tslib.MB.items() if v == way], 'east', [k for k, v in tslib.MB.items() if v == s.meta(ids['mouth:234'])[1] & 0xFF])
if 'mouthw:plain' in ids: raise SystemExit('already there')
free = [i for i in range(0x200, 0x400) if not any(s.mt[i - 512]) and i not in ids.values()]
for name, old, b in (('plain', '233', way), ('tipL', '23B', way), ('tipR', '23C', s.meta(ids['mouth:23B'])[1] & 0xFF)):
    e, a = s.meta(ids['mouth:' + old]); i = free.pop(0); s.mt[i - 512] = list(e); s.at[i - 512] = a & 0xFF00 | b; ids['mouthw:' + name] = i; print(name, hex(i))
if '--write' in sys.argv: s.save(); json.dump(ids, open(P, 'w'), indent=0)
