"""See the Gen 4-5 pack's trainer classes drawn by the game itself (headless mGBA).

    python3 play_ingame.py <harness.gba> <harness.elf> <outdir> walk | <class name, e.g. ROAD_HOG>     (any Python with Pillow)

walk: a copy of the ROM whose start map has the seven new people wandering round the player.
a class: a copy whose debug Trainer has that class and picture; Party > Start Debug Battle, then screenshots of the intro.
Needs a harness ROM (src/main.c's ReadKeys ORs in gHarnessKeys, see dev_scripts/mgba_headless).
G45_PORT and G45_RUNNER pick a private emulator port (the runner must listen there), so several can run at once."""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "../../.."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts/mgba_headless"))
import gba  # noqa: E402

gba.RUNNER = os.environ.get("G45_RUNNER", gba.RUNNER)
PORT = int(os.environ.get("G45_PORT", "2345"))
PEOPLE = ["OFFICE_LADY", "ROAD_HOG", "ROCKER_DP", "BURGLAR", "CUTE_COUPLE_M", "CUTE_COUPLE_F", "MEDIUM"]


def enum(path, first, last):
    src = re.sub(r"//[^\n]*|/\*.*?\*/", "", open(os.path.join(ROOT, path)).read(), flags=re.S)
    a = src.index(first + ",")
    return {n.strip(): i for i, n in enumerate(src[a:src.index(last, a)].split(",")) if n.strip()}


def start(rom, elf):
    e = gba.Emu(rom, elf, port=PORT)
    e.frames(400)
    e.press("START", after=120)
    e.press("SELECT", after=600)      # ENABLE_QUICKSTART: a new game, straight into the field
    e.frames(200)
    return e


def walk(rom, elf, out):
    gfx = enum("include/constants/event_objects.h", "OBJ_EVENT_GFX_BRENDAN_NORMAL", "NUM_OBJ_EVENT_GFX")
    e = start(rom, elf)
    px, py = struct.unpack("<hh", e.read(e.r32("gSaveBlock1Ptr"), 4))
    events = e.r32(e.sym("gMapHeader") + 4)
    count, tmpl = e.r8(events), e.r32(events + 4)
    e.close()
    assert count >= len(PEOPLE), count
    data = bytearray(open(rom, "rb").read())
    for i in range(count):
        off = tmpl - 0x08000000 + 0x18 * i
        if i >= len(PEOPLE):
            struct.pack_into("<hh", data, off + 4, 0, 0)       # everyone else out of the way
            continue
        struct.pack_into("<H", data, off + 1, gfx["OBJ_EVENT_GFX_" + PEOPLE[i]])
        struct.pack_into("<hh", data, off + 4, px - 6 + 2 * i, py - 2 + 4 * (i % 2))
        data[off + 9] = 0x2                                    # MOVEMENT_TYPE_WANDER_AROUND
        struct.pack_into("<H", data, off + 0x0A, 0x11)
        struct.pack_into("<H", data, off + 0x0C, 0)
        struct.pack_into("<H", data, off + 0x14, 0)
    patched = os.path.join(out, "walk.gba")
    open(patched, "wb").write(data)
    e = start(patched, elf)
    for k in range(6):
        e.frames(47)
        e.shot(os.path.join(out, f"walk_{k}.png"), 2)
    e.close()


def battle(rom, elf, out, name):
    pics = enum("include/constants/trainers.h", "TRAINER_PIC_NONE", "TRAINER_PIC_COUNT")
    classes = enum("include/constants/trainers.h", "TRAINER_CLASS_PKMN_TRAINER_1", "TRAINER_CLASS_COUNT")
    data = bytearray(open(rom, "rb").read())
    base = gba.load_syms(elf)["sDebugTrainers"] - 0x08000000
    debugger = bytes([0xBB + 3] + [0xD5 + ord(c) - 97 for c in "ebugger"])
    at = data.index(debugger, base, base + 0x200)
    assert data[at - 1] == pics["TRAINER_PIC_STEVEN"]
    cls = data.rindex(bytes([classes["TRAINER_CLASS_RIVAL"]]), at - 8, at - 1)
    data[at - 1], data[cls] = pics["TRAINER_PIC_" + name], classes["TRAINER_CLASS_" + name]
    patched = os.path.join(out, name + ".gba")
    open(patched, "wb").write(data)
    e = start(patched, elf)
    e.press("R", "START", after=60)
    for _ in range(2):
        e.press("DOWN")
    e.press("A", after=30)
    for _ in range(11):
        e.press("DOWN")
    e.press("A", after=30)
    for k in range(9):
        e.frames(60)
        e.shot(os.path.join(out, f"{name}_{k}.png"), 1)
    e.close()


if __name__ == "__main__":
    rom, elf, out, what = sys.argv[1:5]
    os.makedirs(out, exist_ok=True)
    walk(rom, elf, out) if what == "walk" else battle(rom, elf, out, what)
