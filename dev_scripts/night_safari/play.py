"""Headless helpers for checking the redrawn Night Safari (dev_scripts/mgba_headless), on a harness ROM with a blank save.

    NS_ROM=<dir>/h NS_RUNNER=<wrapper script> NS_PORT=2517 .venv/bin/python -B -i dev_scripts/night_safari/play.py start
    ... then, from later shells, `play.py` without `start` attaches to the same emulator: e = attach()

start boots a new game by quickstart and sets the clock to 22:00. NS_RUNNER is a wrapper that runs the emulator on
NS_PORT (see mgba-headless-testing: a bind() shim), so other sessions' emulators are left alone.
"""
import os
import socket
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "mgba_headless"))
import gba  # noqa: E402

ROM = os.environ.get("NS_ROM", "")
gba.RUNNER = os.environ.get("NS_RUNNER", gba.RUNNER)
PORT = int(os.environ.get("NS_PORT", "2345"))
GROUP = 15
GATE, PLAZA, REST_HOUSE, RIVERBANK, RAINFOREST, GRASSLAND, RIDGE, GROVE = range(8)


class Attached(gba.Emu):
    """an Emu for an emulator that is already running"""

    def __init__(self, mapfile, port):
        self.syms = gba.load_syms(mapfile)
        self.proc = None
        self.s = socket.create_connection(("127.0.0.1", port))
        self.s.settimeout(10)
        self.buf = b""
        self.cmd("?")
        self.running = False

    def detach(self):
        self.s.close()


def attach():
    return Attached(ROM + ".elf", PORT)


def cb2(e):
    return e.r32(e.sym("gMain") + 4) & ~1


def at(e, name):
    return cb2(e) == e.sym(name) & ~1


def pos(e):
    sb1 = e.r32("gSaveBlock1Ptr")
    x, y = struct.unpack("<hh", e.read(sb1, 4))
    g, n = e.read(sb1 + 4, 2)
    return x, y, g, n


def free(e):
    return at(e, "CB2_Overworld") and e.r8("sLockFieldControls") == 0


def settle(e, key="B", limit=40):
    for _ in range(limit):
        if free(e):
            return True
        e.press(key, after=16)
    return free(e)


def set_clock(e, hour):
    sb3 = e.r32("gSaveBlock3Ptr")
    clock = bytearray(e.read(sb3, 7))
    clock[4], clock[5], clock[6] = hour, 0, 0
    e.write(sb3, bytes(clock))


def warp(e, num, warp_id=0):
    e.press("R", "START", after=60); e.press("A", after=30); e.press("DOWN"); e.press("A", after=30)
    for _ in range(GROUP):
        e.press("UP", after=6)
    e.press("A", after=20)
    for _ in range(num):
        e.press("UP", after=6)
    e.press("A", after=20)
    for _ in range(warp_id):
        e.press("UP", after=6)
    e.press("A", after=240)


def step(e, d, n=1):
    for _ in range(n):
        e.press(d, hold=16, after=8)


def var(e, v):
    """a save variable (0x4000 and up)"""
    vars_ = e.sym("gSaveBlock1Ptr")
    return None if vars_ is None else None


def start():
    e = gba.Emu(ROM + ".gba", ROM + ".elf", port=PORT)
    e.frames(400); e.press("START", after=120); e.press("SELECT", after=400)
    for _ in range(60):
        if at(e, "CB2_Overworld"):
            break
        e.press("A", after=30)
    set_clock(e, 22)
    e.frames(30)
    print("overworld:", at(e, "CB2_Overworld"), pos(e), "emulator pid", e.proc.pid, flush=True)
    e.s.close()   # the emulator keeps running; attach() from later shells
    return e


if __name__ == "__main__" and sys.argv[1:] == ["start"]:
    start()
