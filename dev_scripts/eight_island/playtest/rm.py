import json, os, struct, sys
WT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../..'))
sys.path.insert(0, WT + '/dev_scripts/voyages/sevii'); sys.path.insert(0, WT + '/dev_scripts/mgba_headless')
import emu_sevii as ES
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'shots') + '/'; os.makedirs(OUT, exist_ok=True)
G = json.load(open(WT + '/data/maps/map_groups.json'))
def group_of(f):
    for gi, gn in enumerate(G['group_order']):
        if f in G[gn]: return gi, G[gn].index(f)
g = ES.Game(sys.argv[1]); e = g.e
e.frames(400); e.press('START', after=120); e.press('SELECT', after=500); g.idle()
def setflag(fid):
    a = e.r32('gSaveBlock1Ptr') + 0x1270 + fid // 8; e.w8(a, e.r8(a) | 1 << (fid % 8))
setflag(0x860 + 0x3)
def cb2(): return e.r32(e.sym('gMain') + 4) & ~1
def warp(f, w=0):
    ES.GROUP, n = group_of(f); ES.NUM = {f: n}; return g.warp(f, w)
def open_map(shot):
    g.idle(); e.press('START', after=40)
    n = e.r8('sNumStartMenuActions'); acts = list(e.read(e.sym('sCurrentStartMenuActions'), n)); cur = e.r8('sStartMenuCursorPos')
    if 3 not in acts: print('no phone', acts); e.press('B', after=30); return None
    for _ in range((acts.index(3) - cur) % n): e.press('DOWN', after=8)
    e.write(e.sym('sLastCursor'), b'\x00'); e.press('A', after=90); e.frames(60); e.press('A', after=30)
    for _ in range(90):
        if cb2() == e.sym('MCB2_FieldUpdateRegionMap') & ~1: break
        e.frames(10)
    e.frames(90); e.shot(OUT + shot + '.png')
    rm = e.r32('sRegionMap'); sec = e.r16(rm); x, y = e.r16(rm + 0x54), e.r16(rm + 0x56)
    for _ in range(8):
        e.press('B', after=60)
        if cb2() == e.sym('CB2_Overworld') & ~1: break
    e.frames(60); g.idle()
    return sec, x, y
SEC = {}
for i, l in enumerate(open(WT + '/include/constants/region_map_sections.h')):
    pass
import re
names = re.findall(r'^\s+(MAPSEC_\w+)', open(WT + '/include/constants/region_map_sections.h').read(), re.M)
for f, w in [('EightIsland', 0), ('EightIsland_FossilLab', 0), ('Underwater_EightIsland', 0), ('AbyssalRuins_GateHall', 0), ('AbyssalRuins_Altar', 0), ('SixIsland', 0)]:
    p = warp(f, w); r = open_map('rm_' + f)
    print(f, p, '->', r and (names[r[0]] if r[0] < len(names) else r[0], r[1], r[2]))
sb1 = lambda: e.r32('gSaveBlock1Ptr')
for f in ['SeviiSeaRouteC', 'SeviiSeaRouteC2', 'SeviiSeaRouteD2', 'SeviiSeaRouteD']:
    p = warp(f, 0); m = json.load(open(WT + '/data/maps/%s/map.json' % f))
    L = [l for l in json.load(open(WT + '/data/layouts/layouts.json'))['layouts'] if l.get('id') == m['layout']][0]
    W, H = L['width'], L['height']; real = e.read(sb1(), 4); out = []
    for fx, fy in [(0.02, 0.02), (0.25, 0.25), (0.5, 0.5), (0.75, 0.75), (0.98, 0.98)]:
        e.write(sb1(), struct.pack('<hh', int(W * fx), int(H * fy)))
        r = open_map('rm_%s_%d' % (f, int(fx * 100))); out.append((int(W * fx), int(H * fy), r and (r[1], r[2])))
        e.write(sb1(), real)
    print(f, W, H, out)
e.close()
