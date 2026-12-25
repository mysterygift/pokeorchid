"""Walk onto Route 403 in the headless emulator: stand in front of the tall saguaro at (17, 8), then behind it on its top (17, 7),
and bump into the cacti to show they're solid. Screenshots go next to the ROM.

usage: python3 emu_check.py <harness.gba> <harness.elf> [port] [runner]     (a harness ROM from dev_scripts/mgba_headless/harness_build.sh)
"""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'mgba_headless'))
import gba
from gba import Emu

rom, elf = sys.argv[1], sys.argv[2]
port = int(sys.argv[3]) if len(sys.argv) > 3 else 2345
if len(sys.argv) > 4:
    gba.RUNNER = sys.argv[4]
OUT = os.path.dirname(os.path.abspath(rom))
GROUP, NUM = 9, 25                       # MAP_ROUTE403
FOOT = (17, 8)                           # the tall saguaro (its top is 17, 7)

e = Emu(rom, elf, port=port)


def pos():
    sb1 = e.r32('gSaveBlock1Ptr')
    x, y = struct.unpack('<hh', e.read(sb1, 4))
    g, n = e.read(sb1 + 4, 2)
    return x, y, g, n


def cell(x, y):
    w, h, p = struct.unpack('<iiI', e.read(e.syms['gBackupMapLayout'], 12))
    return struct.unpack('<H', e.read(p + 2 * ((x + 7) + (y + 7) * w), 2))[0]


def step(d, n=1):
    for _ in range(n):
        e.press(d, hold=16, after=10)


def shot(name):
    p = os.path.join(OUT, name)
    e.shot(p, scale=3)
    print('shot', p, pos())


try:
    e.frames(400); e.press('START', after=120); e.press('SELECT', after=400)          # quickstart: a new game in Tosa Port
    e.press('R', 'START', after=60); e.press('A', after=30); e.press('DOWN'); e.press('A', after=30)   # debug menu > warp
    for _ in range(GROUP): e.press('UP', after=6)
    e.press('A', after=20)
    for _ in range(NUM): e.press('UP', after=6)
    e.press('A', after=20)
    e.press('A', hold=4, after=0)                                                       # warp 0 ... then land below the saguaro instead
    a = e.syms['sWarpDestination']
    e.write(a, struct.pack('<bbbxhh', GROUP, NUM, -1, FOOT[0], FOOT[1] + 2))
    e.frames(300)
    print('arrived', pos())
    v = [cell(x, y) for x, y in ((17, 7), (17, 8), (19, 9))]
    print('live cells top/foot/barrel', ['%#x col %d' % (c & 1023, c >> 10 & 3) for c in v])
    while pos()[1] > FOOT[1] + 1:                                                       # (17, 9): in front of the foot (the first press may only turn)
        step('UP')
    shot('emu_1_in_front.png')
    step('UP')                                                                          # into the foot: blocked
    print('UP into the foot ->', pos())
    step('RIGHT')                                                                       # (18, 9), then into the barrel at (19, 9)
    step('RIGHT')
    print('RIGHT into the barrel ->', pos())
    step('LEFT', 2); step('UP', 2); step('RIGHT')                                       # round by (16, 9), (16, 7) onto the top (17, 7)
    shot('emu_2_behind.png')
    step('DOWN')                                                                        # into the foot from above: blocked
    print('DOWN into the foot ->', pos())
    shot('emu_3_behind_facing_down.png')
finally:
    e.close()
