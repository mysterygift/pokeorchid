"""E8, the Abyssal Ruins playtest, headless (docs/orchid/eight_island.md, "E8").
Build a harness ROM in an APFS clone (the gHarnessKeys patch in dev_scripts/mgba_headless/harness_build.sh), then, with the Pillow venv:
  <venv python> dev_scripts/eight_island/playtest/e8.py <dir>/h     (air, the beach, Walk, Still Room, dark, Echo, Guardians, Oldest Door shut)
  <venv python> dev_scripts/eight_island/playtest/e8b.py <dir>/h    (Oldest Door with a Kabuto, Chinchou light, Rubble Hall, Altar, current)
  <venv python> dev_scripts/eight_island/playtest/rm.py <dir>/h     (the region map cursor: Eight, the Ruins, Routes C, C2, D2, D)
Screenshots go to shots/ beside them (ignored by git).
"""
import json, os, re, struct, sys
WT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../..'))
sys.path.insert(0, WT + '/dev_scripts/voyages/sevii'); sys.path.insert(0, WT + '/dev_scripts/mgba_headless')
import emu_sevii as ES
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'shots') + '/'; os.makedirs(OUT, exist_ok=True)
G = json.load(open(WT + '/data/maps/map_groups.json'))
ES.GROUP = G['group_order'].index('gMapGroup_SeviiLeague'); ES.NUM = {f: i for i, f in enumerate(G['gMapGroup_SeviiLeague'])}
FL = {m[1]: int(m[2], 0) for m in re.finditer(r'#define (FLAG_\w+)\s+(0x[0-9A-Fa-f]+)', open(WT + '/include/constants/flags.h').read())}
g = ES.Game(sys.argv[1]); e = g.e
def shot(n): e.shot(OUT + n + '.png')
def log(ok, what): ES.log(ok, what)
def where(): return g.pos()
def num(f): return (ES.GROUP, ES.NUM[f])

e.frames(400); e.press('START', after=120); e.press('SELECT', after=500); g.idle()
# ---- tests
sb3 = e.r32('gSaveBlock3Ptr'); before = e.read(sb3, 1624)
p = g.warp('Underwater_EightIsland', 0); shot('01_seafloor')
log(p[2:] == num('Underwater_EightIsland') and p[:2] == (32, 22), f'sea floor: at the hatch {p}')
after = e.read(sb3, 1624)
cand = [i for i in range(0, 1622, 2) if struct.unpack('<H', after[i:i+2])[0] == 300 and struct.unpack('<H', before[i:i+2])[0] != 300]
log(len(cand) >= 1, f'air var candidates {cand}'); AIR = sb3 + cand[0]
air = lambda: e.r16(AIR)
for _ in range(3): e.press('DOWN', hold=20, after=10)
e.frames(200); g.idle(); p = where(); shot('02_gatehall')
log(p[2:] == num('AbyssalRuins_GateHall') and p[:2] == (10, 13), f'hatch -> Gate Hall {p}, air {air()}, entered {g.flag(FL["FLAG_RUINS_ENTERED"])}')
g.face('LEFT'); a0 = air(); g.step('LEFT'); g.idle(); p = where(); log(p[:2] == (9, 13) and air() == a0 - 1, f'one step costs one breath: {a0} -> {air()} at {p}')
g.face('RIGHT'); g.face('UP'); g.idle(); log(air() == a0 - 1, f'turning costs nothing: {air()}')
e.w16(AIR, 2); g.step('LEFT'); g.step('LEFT'); e.frames(60); shot('03_outofair_msg'); g.idle(key='A')
e.frames(300); shot('04_beach'); txt = g.text()
p = where(); log(p[2:] == num('EightIsland') and p[:2] == (45, 27), f'out of air -> beach {p}')
for _ in range(10): e.press('A', after=30)
g.idle(); log(g.flag(FL['FLAG_RUINS_OUT_OF_AIR_ONCE']) and air() == 0, f'Billy line once: flag {g.flag(FL["FLAG_RUINS_OUT_OF_AIR_ONCE"])}, air {air()}, text {txt[:60]!r}')
e.w16(AIR, 300); p = g.warp('AbyssalRuins_Walk', 0); g.step('UP'); g.idle(); p1 = where()
g.step('LEFT'); e.frames(30); g.idle(); e.frames(200); g.idle(); p2 = where(); shot('05_walk')
log(p1[:2] == (9, 12) and p2[:2] == (9, 13), f'Walk: on the way {p1}, off it swept back {p2}')
p = g.warp('AbyssalRuins_StillRoom', 0)
for _ in range(8): g.step('RIGHT')
g.step('DOWN'); g.idle(); p = where(); log(p[:2] == (8, 8), f'Still Room: on the ring {p}')
e.frames(3700); shot('06_still_wake'); g.idle(key='A'); e.frames(60); shot('07_still_after')
log(g.flag(FL['FLAG_RUINS_LAMP_STILL']), f'Still Room lamp lit after a minute: {g.flag(FL["FLAG_RUINS_LAMP_STILL"])}')
p = g.warp('AbyssalRuins_DarkGallery', 0); e.frames(60); shot('08_dark')
fl = e.read(e.r32('gSaveBlock1Ptr') + 0x30, 1)[0]
log(p[2:] == num('AbyssalRuins_DarkGallery') and fl > 1, f'Dark Gallery {p}, dark without a Chinchou: flash level {fl}')
p = g.warp('AbyssalRuins_EchoHalls', 0); ECHO = AIR + 2
for _ in range(7): g.step('LEFT')
for _ in range(4): g.step('UP')
g.step('LEFT'); e.frames(250); g.idle(); p = where()
log(e.r16(ECHO) == 1 and p[:2] == (8, 11), f'Echo: west counts {e.r16(ECHO)}, back at {p}')
for _ in range(7): g.step('RIGHT')
for _ in range(4): g.step('UP')
g.step('RIGHT'); e.frames(250); g.idle(); p = where(); shot('09_echo')
log(e.r16(ECHO) == 0 and p[:2] == (8, 11), f'Echo: east (wrong) resets {e.r16(ECHO)}, back at {p}')
# the Guardians' Hall: Strength, both statues onto their stones
STR = 0x860 + 0x29
def setflag(fid):
    a = g.sb1() + 0x1270 + fid // 8; e.w8(a, e.r8(a) | 1 << (fid % 8))
p = g.warp('AbyssalRuins_GuardiansHall', 0); setflag(STR)
def go(d, n=1):
    for _ in range(n): g.step(d)
    g.idle()
go('LEFT'); go('UP', 2); go('LEFT', 4); go('DOWN'); go('LEFT', 2); go('UP')
log(where()[:2] == (3, 11), f'beside statue 1 {where()}')
base = e.sym('gObjectEvents')
def statue(lid):
    for i in range(16):
        b = e.read(base + i * 0x24, 0x24)
        if b[0] & 1 and b[8] == lid: x, y = struct.unpack('<hh', b[0x10:0x14]); return (x - 7, y - 7)
def push(lid, d, goal):
    for _ in range(12):
        if statue(lid) == goal: return True
        e.press(d, hold=8, after=30); g.idle()
    return statue(lid) == goal
ok1 = push(1, 'RIGHT', (6, 11)); x, y = where()[:2]
go('DOWN'); go('RIGHT', 6 - x); ok1 = push(1, 'UP', (6, 8)) and ok1
log(ok1, f'statue 1 on its stone: {statue(1)}')
x, y = where()[:2]; go('RIGHT', 17 - x); go('DOWN', 11 - where()[1]); log(where()[:2] == (17, 11), f'beside statue 2 {where()}')
ok2 = push(2, 'LEFT', (14, 11)); x, y = where()[:2]
go('DOWN'); go('LEFT', x - 14); ok2 = push(2, 'UP', (14, 8)) and ok2
log(ok2, f'statue 2 on its stone: {statue(2)}')
e.frames(60); shot('10_guardians_open'); g.idle(key='A')
log(g.flag(FL['FLAG_RUINS_GUARDIANS']), f"Guardians' door opens: {g.flag(FL['FLAG_RUINS_GUARDIANS'])}, you at {where()}")
# the Oldest Door with no fossil Pokémon
p = g.warp('AbyssalRuins_OldestDoor', 0); go('UP', 8); g.face('UP'); g.idle(); p = where()
e.press('A', after=40)
for _ in range(12):
    e.press('A', after=40)
    if 'move' in g.text(): break
log("doesn't move" in g.text().replace("?", "'") or 'move' in g.text(), f'Oldest Door without a fossil Pokémon at {p}: {g.text()!r}')
g.idle(); log(not g.flag(FL['FLAG_RUINS_OLDEST_DOOR']), 'and stays shut')
# every chamber renders: screenshots
for i, m in enumerate(['RubbleHall', 'GuardiansHall', 'OldestDoor', 'Altar']):
    g.warp('AbyssalRuins_' + m, 0); e.frames(30); shot(f'1{i}_{m}')
for ok, w in ES.RESULTS: pass
print(sum(ok for ok, _ in ES.RESULTS), 'of', len(ES.RESULTS), 'passed')
e.close()
