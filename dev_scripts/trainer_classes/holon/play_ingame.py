"""See the four Holon people drawn by the game itself (headless mGBA).

    python holon/play_ingame.py <harness.gba> <harness.elf> <outdir>     (any Python with Pillow)

Needs a harness ROM (src/main.c's ReadKeys ORs in gHarnessKeys, see dev_scripts/mgba_headless).
Quickstarts a new game, finds the start map's object templates, then writes a COPY of the ROM where the
first four become HOLON_FARMER/MENTOR/FIELDWORKER/ADVENTURER, stood in a row above the player and
wandering (no flags, no trainer sight), boots that copy and takes screenshots over time.
HOLON_PORT / HOLON_RUNNER pick a private emulator port (another session may hold 2345).
"""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '../../..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts/mgba_headless'))
import gba  # noqa: E402

if os.environ.get('HOLON_RUNNER'):
    gba.RUNNER = os.environ['HOLON_RUNNER']
PORT = int(os.environ.get('HOLON_PORT', '2345'))
PEOPLE = ['FARMER', 'MENTOR', 'FIELDWORKER', 'ADVENTURER']


def gfx_ids():
    src = re.sub(r'//[^\n]*|/\*.*?\*/', '', open(os.path.join(ROOT, 'include/constants/event_objects.h')).read(), flags=re.S)
    start = src.index('OBJ_EVENT_GFX_BRENDAN_NORMAL,')
    names = [n.strip() for n in src[start:src.index('NUM_OBJ_EVENT_GFX', start)].split(',') if n.strip()]
    return {n: i for i, n in enumerate(names)}


def start(rom, elf):
    e = gba.Emu(rom, elf, port=PORT)
    e.frames(400)
    e.press('START', after=120)
    e.press('SELECT', after=600)                          # ENABLE_QUICKSTART: a new game, straight into the field
    e.frames(200)
    return e


def main(rom, elf, outdir):
    os.makedirs(outdir, exist_ok=True)
    ids = gfx_ids()
    e = start(rom, elf)
    sb1 = e.r32('gSaveBlock1Ptr')
    px, py = struct.unpack('<hh', e.read(sb1, 4))         # SaveBlock1.pos
    hdr = e.sym('gMapHeader')
    events = e.r32(hdr + 4)
    count, tmpl = e.r8(events), e.r32(events + 4)
    print(f'player at ({px},{py}), {count} object templates at 0x{tmpl:08X}')
    e.shot(os.path.join(outdir, 'before.png'), 2)
    e.close()

    data = bytearray(open(rom, 'rb').read())
    for i, who in enumerate(PEOPLE):
        off = tmpl - 0x08000000 + 0x18 * i
        gid = ids['OBJ_EVENT_GFX_HOLON_' + who]
        struct.pack_into('<H', data, off + 1, gid)
        struct.pack_into('<hh', data, off + 4, px - 3 + 2 * i, py - 2)
        data[off + 9] = 0x2                                # MOVEMENT_TYPE_WANDER_AROUND
        struct.pack_into('<H', data, off + 0x0A, 0x11)     # range 1 x 1
        struct.pack_into('<H', data, off + 0x0C, 0)        # no trainer sight
        struct.pack_into('<H', data, off + 0x14, 0)        # never hidden by a flag
    patched = os.path.join(outdir, 'holon_test.gba')
    open(patched, 'wb').write(data)

    e = start(patched, elf)
    for k in range(6):
        e.frames(90)
        e.shot(os.path.join(outdir, f'holon_{k}.png'), 2)
    e.close()


if __name__ == '__main__':
    main(*sys.argv[1:4])
