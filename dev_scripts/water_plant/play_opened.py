"""Kantu Cave's first room, opened (sheet 4 V2), played in the headless emulator.

At stage 4 the room is as it always was. From stage 5 it loads the Opened layout, square for square as install_cave.py wrote it; walking up into the
opening reaches the Galleries' mat, and stepping off the mat comes back out of the opening. Port 2345, one emulator at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_opened.py <rom, without .gba> <folder for pictures>"""
import os
import struct
import sys

ROOT = os.getcwd()
sys.path[:0] = [ROOT + "/dev_scripts/inka_gym", ROOT + "/dev_scripts/mgba_headless", ROOT + "/dev_scripts/voyages/polish_content/headless"]
os.environ.setdefault("YARD", "/bin/false")
import play  # noqa: E402
import boot  # noqa: E402

M = "MAP_KANTU_CAVE", "MAP_KANTU_CAVE_GALLERIES"
c = play.constants(list(M) + ["VAR_WATER_PLANT_STATE - VARS_START"])
MM, STATE = dict(zip(M, c)), c[2]
G = play.Game(sys.argv[1], sys.argv[2])
e = G.e
OPENING, MAT = (9, 1), (11, 27)
stored = lambda p: list(struct.unpack("<%dH" % (os.path.getsize(p) // 2), open(p, "rb").read()))


def here():
    g, n = e.read(e.r32("gSaveBlock1Ptr") + 4, 2)
    return n | g << 8


def stage(x):
    e.w16(e.r32("gSaveBlock1Ptr") + G.vars + 2 * STATE, x)


def check(layout):
    """the live squares against the layout's own file"""
    w, h, p = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    raw = struct.unpack("<%dH" % (w * h), e.read(p, w * h * 2))
    v = stored("data/layouts/%s/map.bin" % layout)
    bad = [(i % 19, i // 19) for i, b in enumerate(v) if raw[i % 19 + 7 + (i // 19 + 7) * w] != b]
    assert not bad, (layout, bad[:6], len(bad))


def warp(m):
    for _ in range(3):
        boot.warp(e, MM[m] >> 8, MM[m] & 255, 0)
        G.wait()
        if here() == MM[m]:
            return
    raise SystemExit("the debug warp missed " + m)


try:
    stage(4)
    warp("MAP_KANTU_CAVE"), G.shot("stage4")
    check("KantuCave")
    print("stage 4: the first room as it always was", flush=True)
    stage(5)
    warp("MAP_KANTU_CAVE"), G.shot("stage5")
    check("KantuCave_Opened")
    print("stage 5: the Opened layout, square for square", flush=True)
    for _ in range(30):                                             # up the middle, over the ice, to the foot of the opening
        if G.where()[1:] == (9, 2):
            break
        e.press("UP", hold=8, after=20)
        e.frames(30)
    assert G.where()[1:] == (9, 2), G.where()
    e.press("UP", hold=12, after=150), G.wait()
    assert here() == MM["MAP_KANTU_CAVE_GALLERIES"], G.where()
    assert G.where()[1:] == MAT, G.where()
    G.shot("galleries")
    print("into the opening: the Galleries' mat", flush=True)
    for _ in range(3):
        e.press("DOWN", hold=12, after=150)
        if here() != MM["MAP_KANTU_CAVE_GALLERIES"]:
            break
    G.wait(), e.frames(60)
    assert here() == MM["MAP_KANTU_CAVE"], G.where()
    assert G.where()[1:] in ((9, 2), OPENING), G.where()
    check("KantuCave_Opened"), G.shot("back")
    print("off the mat: out of the opening at", G.where()[1:], flush=True)
    print("PASSED")
except BaseException:
    G.shot("stopped")
    raise
finally:
    e.close()
