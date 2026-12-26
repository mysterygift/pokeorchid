"""G13 headless proof (docs/orchid/g13_unown.md): the call, Cynthia at the Battle Café, the seven chambers waking, the
Heart's ring and the Alph Key, and Tanoby Delta's five slabs.

Build a harness ROM in an APFS clone (patch src/main.c's ReadKeys with gHarnessKeys, as harness_build.sh does), then
with the Pillow venv, on a private port (a runner wrapped with the bind() shim, see dev_scripts/g3_city_hall/play.py):

    G13_RUNNER=<runner> G13_PORT=<port> <venv python> dev_scripts/g13_unown/play.py <dir>/h

Unown are written straight into the PC (decrypted, species and personality set, re-encrypted). Screenshots go to shots/
beside this file (ignored by git).
"""
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "g2_moves"))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "mgba_headless"))
import gba  # noqa: E402
gba.RUNNER = os.environ.get("G13_RUNNER", gba.RUNNER)
import play as G2  # noqa: E402   dev_scripts/g2_moves/play.py: Game, warpto, warp_at, talk, answer, pocket
import emu_sevii as ES  # noqa: E402

SHOTS = os.path.join(HERE, "shots")
os.makedirs(SHOTS, exist_ok=True)

src = open(os.path.join(WT, "include/constants/flags.h")).read()
DEFS = dict(re.findall(r"#define\s+(\w+)\s+([^\n/]+)", src))
DEFS["SYSTEM_FLAGS"] = "0x860"


def FL(n):
    v = re.sub(r"\b([A-Z_][A-Z0-9_]+)\b", lambda m: str(FL(m.group(1))), DEFS[n].strip())
    return eval(v)


SPECIES_UNOWN = 201
ITEM_ALPH_KEY = 739
SUBOFF = [
    [0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3],
    [1, 1, 2, 3, 2, 3, 0, 0, 0, 0, 0, 0, 2, 3, 1, 1, 3, 2, 2, 3, 1, 1, 3, 2],
    [2, 3, 1, 1, 3, 2, 2, 3, 1, 1, 3, 2, 0, 0, 0, 0, 0, 0, 3, 2, 3, 2, 1, 1],
    [3, 2, 3, 2, 1, 1, 3, 2, 3, 2, 1, 1, 3, 2, 3, 2, 1, 1, 0, 0, 0, 0, 0, 0],
]
L = {c: i for i, c in enumerate("ABCDEFGHIJKLMNOPQRSTUVWXYZ!?")}
CHAMBERS = [  # east to west, as the Ruins run; the order the test wakes them in
    ("Monean", "A?"), ("Liptoo", "CDHOU"), ("Weepth", "NSEI"), ("Dilford", "PLJRQ"),
    ("Scufib", "YTGFK"), ("Rixy", "VWXMB"), ("Viapois", "Z!"),
]
CONST = open(os.path.join(WT, "include/constants/tanoby_unown.h")).read()
MT = {n: int(v, 16) for n, v in re.findall(r"METATILE_TANOBY_(\w+)\s+(0x[0-9A-Fa-f]+)", CONST)}
_SRC = open(os.path.join(WT, "src/tanoby_delta.c")).read()
NICHE_X = [int(v) for v in re.search(r"sNicheX\[\] = \{([^}]*)\}", _SRC).group(1).split(",")]
TABLETS = [[tuple(map(int, p)) for p in re.findall(r"\{(\d+), (\d+)\}", l)] for l in
           re.search(r"sTabletCells\[NUM_SEVII_CHAMBERS\]\[5\]\[2\] =\s*\{(.*?)\n\};", _SRC, re.S).group(1).splitlines() if "//" in l]
TALKS = ["Alph", "Solaceon", "wish", "grandmother", "hum", "oldest", "west end", "middle slab"]
log = ES.log


def localid(folder, name):
    m = json.load(open(os.path.join(WT, "data/maps", folder, "map.json")))
    return 1 + [o.get("local_id") for o in m["object_events"]].index(name)


class Game(G2.Game):
    def flag(self, name):
        fid = FL(name)
        return (self.e.read(self.sb1() + G2.FLAGS + fid // 8, 1)[0] >> (fid % 8)) & 1

    def set(self, name, on=True):
        self.setflag(FL(name), on)

    def ids(self):
        """local ids of the active object events (not the player or follower)"""
        base = self.e.sym("gObjectEvents")
        out = []
        for i in range(16):
            b = self.e.read(base + i * 0x24, 0x24)
            if b[0] & 1 and b[8] not in (0xFE, 0xFF):
                out.append(b[8])
        return out

    def metatile(self, x, y):
        w, h, p = struct.unpack("<iiI", self.e.read(self.e.sym("gBackupMapLayout"), 12))
        return struct.unpack("<H", self.e.read(p + 2 * ((x + 7) + (y + 7) * w), 2))[0]

    def run_scene(self, presses=80, wait=40):
        """press A through whatever script is running, gathering the text it shows"""
        seen = []
        for _ in range(presses):
            t = self.text()
            if t and (not seen or seen[-1] != t):
                seen.append(t)
            if not self.busy():
                break
            self.press("A", after=wait)
        self.idle()
        return " / ".join(seen)

    def put_unown(self, letters, start=0):
        """an Unown of each letter into box 1 from slot `start`, made from party slot 0"""
        b0 = bytearray(self.e.read(self.e.sym("gParties"), 80))
        pid, ot = struct.unpack_from("<II", b0, 0)
        key = pid ^ ot
        raw = b"".join(struct.pack("<I", struct.unpack_from("<I", b0, 32 + 4 * i)[0] ^ key) for i in range(12))
        logical = [bytearray(raw[SUBOFF[t][pid % 24] * 12:SUBOFF[t][pid % 24] * 12 + 12]) for t in range(4)]
        v = struct.unpack_from("<H", logical[0], 0)[0]
        struct.pack_into("<H", logical[0], 0, (v & ~0x7FF) | SPECIES_UNOWN)
        store = self.e.r32("gPokemonStoragePtr") + 4
        for n, c in enumerate(letters):
            k = L[c]
            p = ((k >> 6) & 3) << 24 | ((k >> 4) & 3) << 16 | ((k >> 2) & 3) << 8 | (k & 3)
            place = [None] * 4
            for t in range(4):
                place[SUBOFF[t][p % 24]] = logical[t]
            words = [struct.unpack_from("<I", b"".join(place), 4 * i)[0] for i in range(12)]
            b = bytearray(b0)
            struct.pack_into("<I", b, 0, p)
            struct.pack_into("<H", b, 28, sum(w + (w >> 16) for w in words) & 0xFFFF)
            for i, w in enumerate(words):
                struct.pack_into("<I", b, 32 + 4 * i, w ^ (p ^ ot))
            self.e.write(store + (start + n) * 80, bytes(b))

    def warpto(self, folder, warp=0):
        """the debug warp, tried again if a scene on arrival kept the menu shut"""
        for _ in range(3):
            self.idle(80)
            r = G2.Game.warpto(self, folder, warp)
            if self.at(folder):
                return r
        log(False, "couldn't warp to %s (at %s)" % (folder, self.pos()))

    def warp_at(self, folder, at):
        for _ in range(3):
            self.idle(80)
            G2.Game.warp_at(self, folder, at)
            if self.at(folder) and self.pos()[:2] == at:
                return
        log(False, "couldn't warp to %s %s (at %s)" % (folder, at, self.pos()))

    def has_key(self):
        return any(i == ITEM_ALPH_KEY and q for i, q in self.pocket(G2.B_KEY, 30))

    def shot(self, name):
        self.e.shot(os.path.join(SHOTS, name + ".png"))


def chamber(name):
    return "SevenIsland_TanobyRuins_%sChamber" % name


def main(rom):
    g = Game(rom, int(os.environ.get("G13_PORT", "2345")))
    e = g.e
    e.frames(400)
    e.press("START", after=120)
    e.press("SELECT", after=500)
    g.idle()
    g.club_party()

    # ---- the call
    g.set("FLAG_CYNTHIA_BEATEN_AT_LAKE")
    g.set("FLAG_SEVII_TANOBY_OPEN")
    e.frames(600)
    log(not g.busy() and not g.flag("FLAG_UNOWN_CALL"), "no call before Faba is beaten")
    g.set("FLAG_HOLON_FABA_DEFEATED")
    for _ in range(40):
        e.frames(20)
        if g.busy():
            break
    e.frames(120)
    g.shot("01_call")
    t = g.run_scene()
    log(g.flag("FLAG_UNOWN_CALL") and "Tanoby" in t and "kshhh" in t and "dead" in t, "the call comes and cuts off: " + t[:160])
    e.frames(600)
    log(not g.busy(), "it rings only once")

    # ---- Tanoby Ruins before the café: the researcher, no Cynthia
    g.warpto("SevenIsland_TanobyRuins", 0)
    ids = g.ids()
    R, C = localid("SevenIsland_TanobyRuins", "LOCALID_TANOBY_RESEARCHER"), localid("SevenIsland_TanobyRuins", "LOCALID_TANOBY_CYNTHIA")
    log(R in ids and C not in ids, "outside the Ruins: the researcher, Cynthia not yet (%s)" % ids)
    g.warpto(chamber("Monean"), 0)
    log(localid(chamber("Monean"), "LOCALID_MONEAN_CYNTHIA") not in g.ids(), "Monean before the café: no Cynthia")

    # ---- the café
    g.warpto("ChanguCity_Cafe", 0)
    cid = localid("ChanguCity_Cafe", "LOCALID_CHANGU_CAFE_CYNTHIA")
    log(cid in g.ids(), "Cynthia is reading at the café")
    ok = g.go("ChanguCity_Cafe", (10, 8))
    g.face("UP")
    g.shot("02_cafe")
    t = g.talk(60)
    log(ok and g.flag("FLAG_UNOWN_CYNTHIA_JOINED") and "Tanoby Ruins" in t, "she comes with you: " + t[:200])
    log(cid not in g.ids(), "she's gone from the café")

    # ---- the Ruins after: Cynthia by Monean
    g.warpto("SevenIsland_TanobyRuins", 0)
    log(C in g.ids(), "Cynthia waits outside Monean Chamber")
    g.shot("03_ruins")

    # ---- the chambers, east to west
    slot = 0
    for n, (name, letters) in enumerate(CHAMBERS):
        f = chamber(name)
        cy = localid(f, "LOCALID_%s_CYNTHIA" % name.upper())
        g.put_unown(letters[:-1], slot)                         # all but one letter: nothing happens
        g.warpto(f, 0)
        g.e.frames(60)
        log(not g.busy() and not g.flag("FLAG_UNOWN_%s_AWAKE" % name.upper()) and cy in g.ids(),
            "%s with %d of %d letters: asleep, Cynthia here" % (name, len(letters) - 1, len(letters)))
        k = ((len(letters) - 1) * 6 + len(letters) // 2) // len(letters)
        lit = [g.metatile(x, 1) & 0x3FF == MT["NICHE_LIT_FIRST"] + n for x in NICHE_X]
        log(lit == [True] * k + [False] * (6 - k) and all(g.metatile(x, 0) & 0x3FF == MT["NICHE_LIT_TOP"] for x in NICHE_X[:k])
            and not any(g.metatile(x, y) & 0x3FF == MT["TABLET_FIRST"] + L[c] for (x, y), c in zip(TABLETS[n], letters)),
            "%s: %d of 6 niches lit, no tablets yet" % (name, k))
        g.put_unown(letters, slot)
        slot += len(letters)
        g.warpto(f, 0)
        for _ in range(30):
            if g.busy():
                break
            e.frames(10)
        t = g.run_scene(120)
        g.shot("04_%d_%s" % (n + 1, name))
        talk = TALKS[n] if name != "Viapois" else TALKS[7]
        log(g.flag("FLAG_UNOWN_%s_AWAKE" % name.upper()) and talk in t, "%s wakes, talk %d (%s): %s" % (name, n + 1, talk, t[-160:]))
        g.warpto(f, 0)
        e.frames(60)
        log(not g.busy(), "%s doesn't wake twice" % name)
        log(all(g.metatile(x, 1) & 0x3FF == MT["NICHE_LIT_FIRST"] + n for x in NICHE_X)
            and all(g.metatile(x, y) & 0x3FF == MT["TABLET_FIRST"] + L[c] for (x, y), c in zip(TABLETS[n], letters)),
            "%s awake: every niche lit, a tablet for each of %s" % (name, letters))
        if name == "Monean":
            g.warpto("SevenIsland_TanobyRuins", 0)
            log(C not in g.ids(), "Cynthia has left the Ruins' doorstep for the chambers")

    # ---- Viapois: the slab has sunk; walk down it
    f = chamber("Viapois")
    log(g.metatile(11, 7) & 0x3FF == MT["WAY_DOWN"], "Viapois's middle slab has sunk (%#x)" % g.metatile(11, 7))
    g.shot("05_viapois")
    g.warp_at(f, (11, 8))
    g.press("UP", hold=16, after=20)
    for _ in range(30):
        if g.at("SevenIsland_TanobyRuins_Heart"):
            break
        e.frames(20)
    log(g.at("SevenIsland_TanobyRuins_Heart"), "the steps lead down to the Heart")
    log(g.metatile(8, 6) & 0x3FF == MT["LIGHT"], "the light shines in the middle of the Heart (%#x)" % g.metatile(8, 6))

    # ---- the Heart: the ring
    for _ in range(20):
        if g.busy():
            break
        e.frames(10)
    e.frames(200)
    g.shot("06_ring")
    t = g.run_scene(160)
    g.shot("07_key")
    unown = [localid("SevenIsland_TanobyRuins_Heart", "LOCALID_HEART_UNOWN_%d" % i) for i in range(1, 9)]
    ids = g.ids()
    log(g.flag("FLAG_RECEIVED_ALPH_KEY") and g.has_key(), "the ring leaves the Alph Key: " + t[-200:])
    log(not any(u in ids for u in unown), "the Unown have gone (%s)" % ids)
    log(g.metatile(8, 6) & 0x3FF == 0x3C9, "and the light has gone out (%#x)" % g.metatile(8, 6))
    log(localid("SevenIsland_TanobyRuins_Heart", "LOCALID_HEART_CYNTHIA") not in ids, "Cynthia has gone back")
    log("Delta" in t, "Cynthia points at Tanoby Delta")
    g.warpto("SevenIsland_TanobyRuins_Heart", 0)
    e.frames(60)
    log(not g.busy() and not any(u in g.ids() for u in unown), "back in the Heart: quiet, no ring")
    ok = g.go("SevenIsland_TanobyRuins_Heart", (8, 9))
    g.press("DOWN", hold=16, after=20)
    for _ in range(20):
        if g.at(f):
            break
        e.frames(20)
    log(g.at(f), "the Heart's door leads back up to Viapois")
    log(localid(f, "LOCALID_VIAPOIS_CYNTHIA") not in g.ids(), "Cynthia has left the chambers")
    g.warpto("ChanguCity_Cafe", 0)
    log(cid in g.ids(), "Cynthia is back at the café")

    # ---- Tanoby Delta
    g.warp_at("TanobyDelta", (9, 18))
    doors = [(9, 17), (35, 16), (10, 29), (34, 29), (23, 22)]
    g.take(G2.B_KEY, ITEM_ALPH_KEY)
    g.set("FLAG_RECEIVED_ALPH_KEY", False)
    g.warp_at("TanobyDelta", (9, 18))
    log(all(g.metatile(x, y) & 0x3FF == 0x20C for x, y in doors), "without the Key the five doors are sealed (%s)" % [hex(g.metatile(x, y)) for x, y in doors])
    g.shot("08_delta_sealed")
    g.face("UP")
    t = g.talk(30)
    log("key" in t.lower() and not g.flag("FLAG_TANOBY_DELTA_UNSEALED"), "a sealed door: " + t[:140])
    g.press("UP", hold=16, after=40)
    log(g.at("TanobyDelta"), "and it won't let you in")
    g.give(G2.B_KEY, ITEM_ALPH_KEY)
    g.set("FLAG_RECEIVED_ALPH_KEY")
    g.face("UP")
    t = g.answer("?", "A", 60)
    g.shot("09_delta_open")
    log(g.flag("FLAG_TANOBY_DELTA_UNSEALED") and all(g.metatile(x, y) & 0x3FF == 0x20A for x, y in doors),
        "the Key sinks all five slabs: " + t[-140:])
    g.press("UP", hold=16, after=20)
    for _ in range(20):
        if g.at("TanobyDelta_TimeChamber"):
            break
        e.frames(20)
    log(g.at("TanobyDelta_TimeChamber"), "the Time Chamber's door is open")
    g.warp_at("TanobyDelta", (34, 30))
    log(g.metatile(34, 29) & 0x3FF == 0x20A, "and the doors stay open on the way back")

    e.close()
    bad = [w for ok, w in ES.RESULTS if not ok]
    print("\n%d passed, %d failed" % (len(ES.RESULTS) - len(bad), len(bad)))
    return not bad


if __name__ == "__main__":
    sys.exit(0 if main(sys.argv[1]) else 1)
