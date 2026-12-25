import os, sys
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "e8.py")).read().split("# ---- tests")[0])
P = e.sym('gParties'); OFFS = e.read(e.sym('sSubstructOffsets'), 0x60)
def mon(i):
    b = bytearray(e.read(P + 100 * i, 80)); pers, ot = struct.unpack('<II', b[:8]); key = pers ^ ot
    sec = [struct.unpack('<I', b[32 + 4*k:36 + 4*k])[0] ^ key for k in range(12)]
    return b, pers, key, sec
def chk(sec): return sum((w + (w >> 16)) for w in sec) & 0xFFFF
def set_species(i, sp):
    b, pers, key, sec = mon(i); assert chk(sec) == struct.unpack('<H', b[28:30])[0], 'checksum mismatch'
    blk = OFFS[pers % 24]; w = sec[blk * 3]; old = w & 0x7FF; sec[blk * 3] = (w & ~0x7FF) | sp
    b[28:30] = struct.pack('<H', chk(sec))
    for k in range(12): b[32 + 4*k:36 + 4*k] = struct.pack('<I', sec[k] ^ key)
    e.write(P + 100 * i, bytes(b)); return old
def setflag(fid):
    a = g.sb1() + 0x1270 + fid // 8; e.w8(a, e.r8(a) | 1 << (fid % 8))
def to(x=None, y=None):
    for _ in range(40):
        cx, cy = where()[:2]
        if x is not None and cx != x: g.step1('LEFT' if cx > x else 'RIGHT')
        elif y is not None and cy != y: g.step1('UP' if cy > y else 'DOWN')
        else: break
    g.idle()
def go(d, n=1):
    for _ in range(n): g.step1(d)
    g.idle()
print('party count', e.r8('gPartiesCount'))
old = set_species(0, 140)   # Kabuto
log(True, f'slot 0 was species {old}, now Kabuto (checksum ok)')
p = g.warp('AbyssalRuins_OldestDoor', 0); go('UP', 8); g.face('UP'); g.idle()
e.press('A', after=40)
seen = ''
for _ in range(20):
    seen += g.text() + ' | '; e.press('A', after=40)
    if g.flag(FL['FLAG_RUINS_OLDEST_DOOR']): break
g.idle(); shot('20_oldest_open'); log(g.flag(FL['FLAG_RUINS_OLDEST_DOOR']), f'Oldest Door opens for a Kabuto: {seen[:160]!r}')
go('UP'); e.press('UP', hold=20, after=10); e.press('UP', hold=20, after=10); e.frames(150); g.idle(); p = where(); shot('22_altar_in'); log(p[2:] == num('AbyssalRuins_Altar'), f'through the Oldest Door to the Altar {p}')
set_species(0, 170)         # Chinchou
p = g.warp('AbyssalRuins_DarkGallery', 0); e.frames(60); shot('21_dark_chinchou')
fl = e.r8('gSaveBlock1Ptr') if False else e.read(e.r32('gSaveBlock1Ptr') + 0x30, 1)[0]
log(fl == 1, f'Dark Gallery lit with a Chinchou: flash level {fl}')
def set_move1(i, mv):
    b, pers, key, sec = mon(i); blk = OFFS[24 + pers % 24]; w = sec[blk * 3]; sec[blk * 3] = (w & ~0x7FF) | mv
    b[28:30] = struct.pack('<H', chk(sec))
    for k in range(12): b[32 + 4*k:36 + 4*k] = struct.pack('<I', sec[k] ^ key)
    e.write(P + 100 * i, bytes(b))
set_species(0, 140); set_move1(0, 249)
setflag(0x860 + 0x9)
# the Rubble Hall: the third stone from the door (x 11; the door is on the east)
p = g.warp('AbyssalRuins_RubbleHall', 0); print('rubble start', p)
to(x=11); g.face('DOWN'); g.idle(); p = where()
e.press('A', after=60)
for _ in range(14):
    t_ = g.text()
    if 'Would you like' in t_: e.press('A', after=60)   # YES
    else: e.press('A', after=50)
    if g.flag(FL['FLAG_RUINS_LAMP_RUBBLE']): break
e.frames(60); shot('23_rubble_lit'); g.idle()
log(g.flag(FL['FLAG_RUINS_LAMP_RUBBLE']), f'Rubble Hall: smash the third stone from {p}, lamp lit: {g.flag(FL["FLAG_RUINS_LAMP_RUBBLE"])}')
# the Altar: into the Treasury, then the current takes you home
setflag(FL['FLAG_RUINS_ALTAR']); p = g.warp('AbyssalRuins_Altar', 0); go('UP', 7); go('LEFT'); go('UP', 5); go('RIGHT'); go('UP'); e.press('UP', hold=20, after=10); e.press('UP', hold=20, after=10); e.frames(150); g.idle(); p = where()
shot('24_treasury'); log(p[:2] == (36, 7), f'Altar arrow -> the Treasury {p}')
to(y=3); e.frames(200); g.idle(key='A'); e.frames(200); g.idle(key='A'); p = where(); shot('25_current_home')
log(p[2:] == num('AbyssalRuins_GateHall') and p[:2] == (9, 12), f'the current carries you back to the Gate Hall {p}')
set_species(0, old)
# the Rubble Hall: the third stone from the door
p = g.warp('AbyssalRuins_RubbleHall', 0); print('rubble start', p)
x, y = where()[:2]
log(True, f'Rubble Hall entry {p}')
e.close()
