"""Headless helpers for the Town Map previews: boot a quickstart, give the Town Map, mark places visited.

Env: TM_RUNNER (a runner that listens on TM_PORT instead of 2345, e.g. through a bind() shim), TM_PORT.
"""
import os, sys, struct, subprocess, tempfile

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "mgba_headless"))
import gba  # noqa: E402
from gba import Emu  # noqa: E402

if os.environ.get("TM_RUNNER"):
    gba.RUNNER = os.environ["TM_RUNNER"]
PORT = int(os.environ.get("TM_PORT", "2345"))
SRC = os.environ.get("TM_SRC", ROOT)   # a built tree (generated headers) for constants()


def constants(exprs, root=None):
    """numbers the compiler works out (offsets, flags, items)"""
    src = '#include "global.h"\n#include "constants/maps.h"\n#include "constants/flags.h"\n#include "constants/vars.h"\n#include "constants/items.h"\n#include "constants/region_map_sections.h"\n#include "map_preview_screen.h"\n#include "constants/item.h"\n#include "item.h"\n'
    src += "".join("char a%d[(%s) + 1];\n" % (i, e) for i, e in enumerate(exprs))
    with tempfile.TemporaryDirectory() as d:
        open(d + "/c.c", "w").write(src)
        cmd = ("arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD "
               "-std=gnu17 -mthumb -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fcommon -S -o %s/c.s %s/c.c" % (d, d))
        r = subprocess.run(cmd.split(), cwd=root or SRC, capture_output=True, text=True)
        if r.returncode:
            raise SystemExit(r.stderr[-2000:])
        out = {}
        for l in open(d + "/c.s"):
            if ".comm" in l:
                n, size = l.split(".comm")[1].split(",")[:2]
                out[int(n.strip()[1:])] = int(size) - 1
    return [out[i] for i in range(len(exprs))]


class Game:
    def __init__(self, rom, shots, root=None):
        os.makedirs(shots, exist_ok=True)
        self.shots, self.n = shots, 0
        (self.flags_off, self.sb3_seen, self.town_map, self.key_pocket) = constants([
            "offsetof(struct SaveBlock1, flags)", "offsetof(struct SaveBlock3, mapPreviewsSeen)",
            "ITEM_TOWN_MAP", "POCKET_KEY_ITEMS"], root)
        self.pocket_size, self.slot_size, self.enc_off = constants([
            "sizeof(struct BagPocket)", "sizeof(struct ItemSlot)", "offsetof(struct SaveBlock2, encryptionKey)"], root)
        e = self.e = Emu(rom + ".gba", rom + ".elf", port=PORT)
        e.frames(400); e.press("START", after=120); e.press("SELECT", after=400)
        for _ in range(60):
            if self.overworld():
                break
            e.press("A", after=30)

    def overworld(self):
        return self.e.r32("gMain+4") & ~1 == self.e.sym("CB2_Overworld") & ~1

    def cb2(self):
        a = self.e.r32("gMain+4") & ~1
        for k, v in self.e.syms.items():
            if v & ~1 == a and not k.startswith("$"):
                return k
        return hex(a)

    def flag(self, f, value=None):
        a = self.e.r32("gSaveBlock1Ptr") + self.flags_off + f // 8
        b = self.e.r8(a)
        if value is not None:
            self.e.w8(a, b | 1 << f % 8 if value else b & ~(1 << f % 8))
        return b >> f % 8 & 1

    def seen(self, mps, value=True):
        a = self.e.r32("gSaveBlock3Ptr") + self.sb3_seen + mps // 8
        b = self.e.r8(a)
        self.e.w8(a, b | 1 << mps % 8 if value else b & ~(1 << mps % 8))

    def give_key_item(self, item):
        """into the first empty Key Items slot (key items keep an encrypted quantity like the rest)"""
        e = self.e
        base = e.sym("gBagPockets") + self.pocket_size * self.key_pocket
        slots, cap = e.r32(base), e.r16(base + 4) & 0x3FF
        key = e.r32(e.r32("gSaveBlock2Ptr") + self.enc_off)
        for i in range(cap):
            it, q = struct.unpack("<HH", e.read(slots + self.slot_size * i, 4))
            if it == item:
                return
            if it == 0:
                e.write(slots + self.slot_size * i, struct.pack("<HH", item, (1 ^ key) & 0xFFFF))
                return
        raise SystemExit("key items full")

    def shot(self, name):
        self.n += 1
        p = os.path.join(self.shots, "%02d_%s.png" % (self.n, name))
        self.e.shot(p, scale=1)
        return p

    def close(self):
        self.e.close()
