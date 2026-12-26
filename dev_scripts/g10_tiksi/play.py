"""G10 headless proof: Matt, Shelly and the giants (story_plan.md, section 6, Tiksi beats 1 to 16), in the order the
player meets them; then G14 (section 9, "How you find it"): Stern's invitation, his map, and his voyages to Holon and back; then Regigigas in the Temple hall (b21), with five party Pokemon turned into the
giants by hand and a Master Ball put in the bag; then each of the five giants beaten, met again, and caught (b22); then
Regolis Shrine room 1 and Frigo Cave room 2 played in the game as their checkers (dev_scripts/tiksi/regolis.py, frigo.py) answer them (b23, b24).
FROM=n starts at the n-th beat, ONLY=b3,b14 runs only those (the skipped beats' flags are set). Build a harness ROM in an APFS clone (see dev_scripts/g9_silph_office/play.py), then with the Pillow venv:

    G10_ROOT=<built clone> <venv python> dev_scripts/g10_tiksi/play.py <dir>/h

G3_RUNNER / G3_PORT as in dev_scripts/g3_city_hall/play.py, for a private port. Battles are fought with the enemy's HP set
to 1 and yours topped up: this tests the scripts, not the balance. The giants, Guardians and Trainers on the way are set
as faced or beaten by flag, since they're unchanged. Screenshots go to shots/ (ignored by git).
"""
import json
import os
import struct
import subprocess
import sys
import tempfile
import atexit

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "voyages", "sevii"))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "mgba_headless"))
import gba  # noqa: E402
import emu_sevii as ES  # noqa: E402

if os.environ.get("G3_RUNNER"):
    gba.RUNNER = os.environ["G3_RUNNER"]
if os.environ.get("G3_PORT"):
    gba.Emu.__init__.__defaults__ = (int(os.environ["G3_PORT"]), None)

ES.SHOTS = os.path.join(HERE, "shots")
G = json.load(open(os.path.join(WT, "data/maps/map_groups.json")))
ROOT = os.environ.get("G10_ROOT", WT)


def constants(exprs):
    """numbers the compiler works out, in a tree that has been built"""
    src = ('#include "global.h"\n#include "constants/flags.h"\n#include "constants/opponents.h"\n#include "constants/species.h"\n'
           '#include "constants/vars.h"\n#include "constants/items.h"\n#include "battle.h"\n#include "pokemon.h"\n')
    src += "".join("char a%d[(%s) + 1];\n" % (i, x) for i, x in enumerate(exprs))
    with tempfile.TemporaryDirectory() as d:
        open(d + "/c.c", "w").write(src)
        cmd = ("arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD "
               "-std=gnu17 -mthumb -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fcommon -S -o %s/c.s %s/c.c" % (d, d))
        subprocess.run(cmd.split(), cwd=ROOT, check=True, capture_output=True)
        out = {}
        for line in open(d + "/c.s"):
            if ".comm" in line:
                n, size = line.split(".comm")[1].split(",")[:2]
                out[int(n.strip()[1:])] = int(size) - 1
    return [out[i] for i in range(len(exprs))]


FLAGS = ["FLAG_HIDE_ROUTE401_CRATE_GRUNTS", "FLAG_TIKSI_INES_TOLD", "FLAG_TIKSI_HARU_CALLED", "FLAG_TIKSI_TORRENT_PASS",
         "FLAG_TIKSI_SHELLY_FERRUM", "FLAG_TIKSI_SHELLY_RIMBA", "FLAG_TIKSI_SHELLY_PEAK", "FLAG_HIDE_DRAKE_NORTH_GUARD",
         "FLAG_HIDE_MT_DRAKE_1F_GRUNTS", "FLAG_TEAM_TORRENT_FINISHED", "FLAG_SYS_TIKSI_STORY_CLEAR", "FLAG_CAUGHT_MERAPURA",
         "FLAG_DEFEATED_REGIELEKI", "FLAG_DEFEATED_REGISTEEL", "FLAG_DEFEATED_REGIROCK", "FLAG_DEFEATED_REGICE",
         "FLAG_DEFEATED_REGIDRAGO", "FLAG_TIKSI_LENT_SNEASLER", "FLAG_UBE_SILPH_IMPOSTOR_FLED", "FLAG_LODGE_PRESIDENT_FREED",
         "FLAG_TIKSI_SAW_MURALS", "FLAG_SYS_POKEDEX_GET", "FLAG_STERN_INVITED", "FLAG_VOYAGE_HOLON", "FLAG_SYS_GAME_CLEAR",
         "FLAG_CAUGHT_REGIGIGAS"] + ["FLAG_%s_REGI%s" % (k, n) for k in ("CAUGHT", "HIDE") for n in ("ROCK", "CE", "STEEL", "ELEKI", "DRAGO")]
TRAINERS = ["TRAINER_BODIL", "TRAINER_ROLF", "TRAINER_GUARDIAN_GAVANI", "TRAINER_GUARDIAN_FERRUM", "TRAINER_GUARDIAN_REGOLIS", "TRAINER_GUARDIAN_FRIGO",
            "TRAINER_GUARDIAN_DRAKE", "TRAINER_TORRENT_DRAKE_1", "TRAINER_TORRENT_DRAKE_2", "TRAINER_TORRENT_DRAKE_3",
            "TRAINER_TORRENT_DRAKE_4", "TRAINER_TORRENT_DRAKE_5", "TRAINER_TORRENT_DRAKE_9", "TRAINER_TORRENT_DRAKE_10",
            "TRAINER_BRINE", "TRAINER_SILPH_IMPOSTOR_UBE", "TRAINER_SILPH_IMPOSTOR_LODGE", "TRAINER_TORRENT_NORTH_1",
            "TRAINER_TORRENT_NORTH_2", "TRAINER_TORRENT_RIMBA", "TRAINER_MATT_TEMPLE", "TRAINER_GRIGOR"]
OTHER = ["sizeof(struct Pokemon)", "sizeof(struct BattlePokemon)", "offsetof(struct BattlePokemon, hp)", "offsetof(struct BattlePokemon, maxHP)",
         "offsetof(struct BattlePokemon, status1)", "offsetof(struct BattlePokemon, pp)", "offsetof(struct BattlePokemon, species)",
         "SPECIES_MERAPURA", "offsetof(struct SaveBlock1, vars)", "VAR_TIKSI_STORY - VARS_START", "VAR_REPEL_STEP_COUNT - VARS_START",
         "offsetof(struct SaveBlock1, bag.keyItems)", "BAG_KEYITEMS_COUNT", "offsetof(struct SaveBlock2, encryptionKey)",
         "ITEM_IMPORT_LICENSE", "SPECIES_REGIROCK", "SPECIES_REGICE", "SPECIES_REGISTEEL", "SPECIES_REGIELEKI",
         "SPECIES_REGIDRAGO", "SPECIES_REGIGIGAS", "ITEM_MASTER_BALL", "offsetof(struct SaveBlock1, bag.pokeBalls)",
         "BAG_POKEBALLS_COUNT", "B_OUTCOME_WON", "B_OUTCOME_RAN", "B_OUTCOME_CAUGHT"] + ["FLAG_BADGE0%d_GET" % i for i in range(1, 9)]
NAMES = FLAGS + ["TRAINER_FLAGS_START + " + t for t in TRAINERS] + OTHER
C = dict(zip(NAMES, constants(NAMES)))
F = lambda n: C[n]
T = lambda n: C["TRAINER_FLAGS_START + " + n]
MON, BMON, HP, MAXHP, STATUS, PP, SPECIES = (C[n] for n in OTHER[:7])

log = ES.log
g = ES.Game(sys.argv[1])
e = g.e
atexit.register(lambda: e.close())          # never leave the emulator on the port
ES.GROUP = G["group_order"].index("gMapGroup_Tiksi")


def _text():
    out = ""
    for c in e.read(e.sym("gStringVar4"), 1000):
        if c == 0xFF:
            break
        out += ES.CHARS.get(c, "?")
    return out


g.text = _text
ES.NUM = {f: i for i, f in enumerate(G["gMapGroup_Tiksi"])}


def setflag(fid, on=True):
    a = g.sb1() + 0x1270 + fid // 8
    v = e.r8(a)
    e.w8(a, v | 1 << (fid % 8) if on else v & ~(1 << (fid % 8)))


def overworld():
    return e.r32("gMain+4") & ~1 == e.sym("CB2_Overworld") & ~1


def locked():
    return e.r8("sLockFieldControls") or g.busy()


SEEN = []


def drive(name, until, limit=1500, quiet=25):
    """press through a scene, its battles (won at once) and its text until until() and the field is free. The text seen
    is kept in SEEN. Returns how many battles there were, or None if the field stays free for `quiet` rounds with until()
    still false (nothing is happening)."""
    mons, fights, inbattle, free = e.sym("gBattleMons"), 0, False, 0
    del SEEN[:]
    for i in range(limit):
        t = g.text()
        if t and (not SEEN or SEEN[-1] != t):
            SEEN.append(t)
        if overworld():
            inbattle = False
            if not locked():
                if until():
                    return fights
                free += 1
                if free >= quiet:
                    print("   (%s: nothing happening at %s)" % (name, g.pos()), flush=True)
                    g.shot("stuck_" + name)
                    return None
                e.frames(8)
                continue
            free = 0
        elif e.r32("gMain+4") & ~1 == e.sym("BattleMainCB2") & ~1:
            free = 0
            if not inbattle:
                fights += 1
                inbattle = True
                e.frames(160)
                g.shot("battle_%s_%d" % (name, fights))
                DRIVE_SPECIES.append(e.r16(mons + BMON + SPECIES))
            if os.environ.get("DEBUGB") and i % 40 == 0:
                print("   [%s] hp %s out %d party %d" % (name, [(e.r16(mons + b * BMON + SPECIES), e.r16(mons + b * BMON + HP),
                      e.r16(mons + b * BMON + MAXHP)) for b in range(4)], e.r8("gBattleOutcome"), e.r8("gPartiesCount")), flush=True)
            for b in (1, 3):
                if e.r16(mons + b * BMON + HP) > 1:
                    e.w16(mons + b * BMON + HP, 1)
            for b in (0, 2):
                if e.r16(mons + b * BMON + MAXHP):
                    e.w16(mons + b * BMON + HP, 999), e.w16(mons + b * BMON + MAXHP, 999)
                    e.write(mons + b * BMON + STATUS, bytes(4)), e.write(mons + b * BMON + PP, bytes([5] * 4))
        elif e.r32("gMain+4") & ~1 == e.sym("CB2_UpdatePartyMenu") & ~1 and name in CHOOSE3:
            # a multi battle's "choose three": Enter the first three (A, A), then the cursor jumps to Confirm
            CHOOSE3.discard(name)
            e.frames(60)
            for k in ("A", "A", "DOWN", "A", "A", "DOWN", "A", "A", "A"):
                e.press(k, after=25)
            e.frames(30)
            continue
        elif i % 7 == 6:
            e.press("B", after=20)
        e.press("A", after=14)
    print("   (%s never finished at %s)" % (name, g.pos()), flush=True)
    g.shot("never_" + name)
    g.shot("stuck_" + name)
    return None


DRIVE_SPECIES = []
CHOOSE3 = set()


def said(*words):
    s = " ".join(" ".join(SEEN).split())
    return all(w in s for w in words)


def talk(d):
    """face d, press A and read the text through"""
    e.press(d, hold=3, after=10)
    g.press("A", after=40)
    drive("talk", lambda: True)
    return " | ".join(dict.fromkeys(" ".join(t.split()) for t in SEEN))


def objects():
    """(localId, x, y) of the active object events"""
    base = e.sym("gObjectEvents")
    out = []
    for i in range(16):
        b = e.read(base + i * 0x24, 0x24)
        if b[0] & 1 and b[8] < 100:
            x, y = struct.unpack("<hh", b[0x10:0x14])
            out.append((b[8], x - 7, y - 7))
    return out


def obj_at(x, y):
    return any(o[1:] == (x, y) for o in objects())


def at():
    return g.pos()[:2]


ALL = {f: (gi, ni) for gi, gn in enumerate(G["group_order"]) for ni, f in enumerate(G[gn])}


def here(folder):
    return g.pos()[2:] == ALL[folder]


def where():
    return next((f for f, v in ALL.items() if v == g.pos()[2:]), None)


def metatile(x, y):
    """the metatile id now on the map (gBackupMapLayout: width, height, map)"""
    w, h, p = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    return e.r16(p + 2 * ((x + 7) + (y + 7) * w)) & 0x3FF


def warp(folder, n=0):
    """the debug menu's warp, into any map group"""
    old = ES.GROUP, ES.NUM
    gi = ALL[folder][0]
    ES.GROUP, ES.NUM = gi, {f: i for i, f in enumerate(G[G["group_order"][gi]])}
    idle = g.idle

    def idle_seen(maxpress=40, key="B"):         # an arrival scene is pressed through, but its text is kept in SEEN
        for _ in range(maxpress * 5):
            for _ in range(6):
                t = g.text()
                if t and (not SEEN or SEEN[-1] != t):
                    SEEN.append(t)
                e.frames(2)
            if not g.busy():
                return True
            g.press(key, after=4)
        return not g.busy()
    del SEEN[:]
    g.idle = idle_seen
    try:
        g.warp(folder, n)
    finally:
        ES.GROUP, ES.NUM = old
        g.idle = idle
    g.wait(60)
    g.idle()
    return here(folder)


def setvar(name, v):
    e.write(g.sb1() + C["offsetof(struct SaveBlock1, vars)"] + 2 * C[name + " - VARS_START"], struct.pack("<H", v))


def key_item(item, give=True):
    """puts item into (or takes it out of) the Key Items pocket"""
    k = struct.unpack("<H", e.read(e.r32("gSaveBlock2Ptr") + C["offsetof(struct SaveBlock2, encryptionKey)"], 2))[0]
    a = g.sb1() + C["offsetof(struct SaveBlock1, bag.keyItems)"]
    slots = [struct.unpack_from("<H", e.read(a + 4 * i, 2))[0] for i in range(C["BAG_KEYITEMS_COUNT"])]
    if give and item not in slots:
        e.write(a + 4 * slots.index(0), struct.pack("<HH", item, 1 ^ k))
    elif not give and item in slots:
        e.write(a + 4 * slots.index(item), struct.pack("<HH", 0, k))


def pocket_item(item, n, pocket="pokeBalls"):
    """n of item into a pocket"""
    k = struct.unpack("<H", e.read(e.r32("gSaveBlock2Ptr") + C["offsetof(struct SaveBlock2, encryptionKey)"], 2))[0]
    a = g.sb1() + C["offsetof(struct SaveBlock1, bag.%s)" % pocket]
    slots = [struct.unpack_from("<H", e.read(a + 4 * i, 2))[0] for i in range(C["BAG_POKEBALLS_COUNT"])]
    i = slots.index(item) if item in slots else slots.index(0)
    e.write(a + 4 * i, struct.pack("<HH", item, n ^ k))


# the order of a box Pokemon's four 12-byte blocks, by personality % 24 (block 0 holds the species)
SUBOFF0 = [0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3]
PARTY0 = []


def party(species):
    """the party as it was, then a copy of its first Pokemon as each of species (decrypted, species set, re-encrypted)"""
    base = e.sym("gParties")
    if not PARTY0:
        PARTY0.append(e.r8("gPartiesCount"))
        PARTY0.append(e.read(base, MON))
    b0 = bytearray(PARTY0[1])
    pid, ot = struct.unpack_from("<II", b0, 0)
    key = pid ^ ot
    words = [struct.unpack_from("<I", b0, 32 + 4 * i)[0] ^ key for i in range(12)]
    w0 = SUBOFF0[pid % 24] * 3
    for n, sp in enumerate(species):
        w = list(words)
        w[w0] = (w[w0] & ~0x7FF) | sp
        b = bytearray(b0)
        struct.pack_into("<H", b, 28, sum((x & 0xFFFF) + (x >> 16) for x in w) & 0xFFFF)
        for i, x in enumerate(w):
            struct.pack_into("<I", b, 32 + 4 * i, x ^ key)
        e.write(base + (1 + n) * MON, bytes(b))
    e.w8("gPartiesCount", 1 + len(species))


def in_battle():
    return e.r32("gMain+4") & ~1 == e.sym("BattleMainCB2") & ~1


def action_menu():
    """the player's action menu (as dev_scripts/g17_legends/play.py tells it)"""
    return e.r32("gBattlerControllerFuncs") & ~1 == e.sym("OrchidActionCursorMove") + 0x3C


def battle_menu(n=120):
    """A until the battle's action menu is up; the text on the way is kept in SEEN"""
    del SEEN[:]
    for _ in range(n):
        t = g.text()
        if t and (not SEEN or SEEN[-1] != t):
            SEEN.append(t)
        if in_battle() and action_menu():
            e.frames(10)
            return True
        e.press("A" if not in_battle() else "B", after=20)
    return False


def battle_out(n=300):
    """B through the end of a battle and what follows it, until the field is free; the text is kept in SEEN"""
    for _ in range(n):
        t = g.text()
        if t and (not SEEN or SEEN[-1] != t):
            SEEN.append(t)
        if overworld() and not locked():
            return True
        e.press("B", after=20)
    return False


def menu_up():
    return task("Task_HandleScrollingMultichoiceInput") or task("Task_HandleMultichoiceInput")


def choose(d, n, until):
    """talk towards d, read on to the menu, take option n (from 0) and drive the rest"""
    SEEN[:] = []
    talk_to(d)
    for _ in range(60):
        if menu_up():
            break
        t = " ".join(g.text().split())
        if t and t not in SEEN:
            SEEN.append(t)
        e.press("A", after=30)
    e.frames(30)
    up = menu_up()
    for _ in range(n):
        e.press("DOWN", after=10)
    e.press("A", after=30)
    keep = list(SEEN)
    r = drive("choose", until)
    SEEN[:0] = keep
    return up and r is not None


def live_path(folder, start, goal, surf=False, objs=None):
    """ES.path, but only the objects on the map now stand in the way, and handholds (MB_ROCK_CLIMB, 0xEF) can be climbed
    straight up or down: a step named CLIMB_UP or CLIMB_DOWN"""
    from collections import deque
    m = json.load(open(os.path.join(WT, "data", "maps", folder, "map.json")))
    L = ES.MA.Layout(m["layout"])
    objs = ({o[1:] for o in objects()} if objs is None else set(objs)) - {goal}
    prev = {start: None}
    q = deque([start])
    D = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}
    while q:
        c = q.popleft()
        if c == goal:
            break
        for (dx, dy), name in D.items():
            n = (c[0] + dx, c[1] + dy)
            if dx == 0 and L.inside(*n) and L.beh(*n) == 0xEF:
                while L.inside(*n) and L.beh(*n) == 0xEF:
                    n = (n[0], n[1] + dy)
                if n not in prev and L.inside(*n) and not L.coll(*n) and n not in objs:
                    prev[n] = (c, "CLIMB_" + name)
                    q.append(n)
                continue
            if n in prev or not L.inside(*n) or L.coll(*n) or n in objs:
                continue
            e1, e2 = L.elev(*c), L.elev(*n)
            w1, w2 = ES.C.is_water(L.beh(*c)) and e1 == 1, ES.C.is_water(L.beh(*n)) and e2 == 1   # Tiksi's dry weed is "seaweed" at 3
            if w2 and not surf:
                continue
            if not (e1 == e2 or e1 in (0, 15) or e2 in (0, 15) or w1 != w2):
                continue
            prev[n] = (c, name)
            q.append(n)
    if goal not in prev:
        return None
    out, c = [], goal
    while prev[c]:
        c, name = prev[c][0], prev[c][1]
        out.append(name)
    return out[::-1]


def task(name):
    f = e.sym(name) & ~1
    raw = e.read(e.sym("gTasks"), 16 * 40)
    return any(struct.unpack_from("<I?", raw, i * 40)[1] and struct.unpack_from("<I?", raw, i * 40)[0] & ~1 == f
               for i in range(16))


def climb(d):
    """take hold of the handholds facing d, say yes to Bram's Sneasler, and wait until the climb is over"""
    p0 = at()
    e.press(d, hold=2, after=8)
    e.press("A", after=30)
    for i in range(300):
        if at() != p0 and not task("Task_UseRockClimb") and not e.r8("sLockFieldControls"):
            # the Rock Climb field effect never wakes the script that waits on it (the expansion's own EventScript_UseRockClimb
            # is the same), so the script context stays WAITING with the controls free. Harmless in the game: the next
            # script resets it. The harness counts a waiting script as busy, so it's set back to idle here
            e.w8("sGlobalScriptContextStatus", 2)
            return True
        if not task("Task_UseRockClimb") and g.busy() and i % 10 == 0:
            e.press("A", after=10)
        e.frames(4)
    return False


ES.path = live_path


def layout_metatile(folder, x, y):
    m = json.load(open(os.path.join(WT, "data", "maps", folder, "map.json")))
    lay = next(l for l in json.load(open(os.path.join(WT, "data/layouts/layouts.json")))["layouts"] if l.get("id") == m["layout"])
    b = open(os.path.join(WT, lay["blockdata_filepath"]), "rb").read()
    return struct.unpack_from("<H", b, 2 * (x + y * lay["width"]))[0] & 0x3FF


def walk(folder, goal, tries=4):
    """walk (and climb) to goal; a Trainer who stops us is battled and the walk goes on. A Repel keeps wild Pokemon off"""
    setvar("VAR_REPEL_STEP_COUNT", 250)
    for _ in range(tries):
        if not here(folder):
            break
        p = live_path(folder, at(), goal)
        if p is None:
            break
        for d in p:
            if d.startswith("CLIMB_"):
                if not climb(d[6:]):
                    break
            else:
                p0 = at()
                g.step(d)
                if at() == p0 or g.busy():
                    if os.environ.get("DEBUGW"):
                        print("   [walk] stopped at %s: script status %d, lock %d, overworld %s, tasks %s" % (
                            g.pos(), e.r8("sGlobalScriptContextStatus"), e.r8("sLockFieldControls"), overworld(),
                            [hex(struct.unpack_from("<I", e.read(e.sym("gTasks") + i * 40, 4))[0]) for i in range(16)
                             if e.read(e.sym("gTasks") + i * 40 + 4, 1)[0]]), flush=True)
                    break
        g.wait(10)
        if at() == goal:
            return True
        if g.busy() or not overworld():
            drive("on_the_way", lambda: True)
    print("   (no walk on %s from %s to %s)" % (folder, g.pos(), goal), flush=True)
    return False


def cross(folder, edge, d, to):
    """walk to the edge cell `edge` of `folder`, step `d` over the join and check we're in `to`"""
    ok = walk(folder, edge)
    g.step(d)
    g.wait(60)
    g.idle()
    return ok and here(to)


# ---------------------------------------------------------------- start: a quickstart Champion with the Club Party
e.frames(400)
e.press("START", after=120)
e.press("SELECT", after=500)
g.idle()
for i in range(1, 9):
    setflag(C["FLAG_BADGE0%d_GET" % i])
e.press("R", "START", after=60)                 # debug menu: Party, Set Club Party
for k in (2, 10):
    for _ in range(k):
        e.press("DOWN", after=8)
    e.press("A", after=40)
g.idle()
log(e.r8("gPartiesCount") > 0, "a party to battle with: %d Pokemon" % e.r8("gPartiesCount"))
for t in ("TRAINER_GRIGOR", "TRAINER_TORRENT_DRAKE_3", "TRAINER_TORRENT_DRAKE_4", "TRAINER_TORRENT_DRAKE_5",
          "TRAINER_TORRENT_DRAKE_9", "TRAINER_TORRENT_DRAKE_10"):
    setflag(T(t))                               # unchanged Trainers on the way, so they don't stop the walks


def talk_to(d):
    e.press(d, hold=3, after=10)
    g.press("A", after=40)


def b1():
    """Furong Village: nine boats out, ten back"""
    log(warp("FurongVillage", 0), "Furong Village")
    d = json.load(open(os.path.join(WT, "data/maps/FurongVillage/map.json")))
    lk = next(o for o in d["object_events"] if o["script"] == "FurongVillage_EventScript_Lookout")
    ok = walk("FurongVillage", (lk["x"], lk["y"] + 1))
    t = talk("UP")
    log(ok and "Nine went out" in t, "beat 1, the lookout: %r" % t[:70])


def b2():
    """Route 401: the two grunts at the crates go north (from Furong, west along the shore)"""
    warp("FurongVillage", 0)
    ok = cross("FurongVillage", (0, 10), "LEFT", "Route401")
    log(ok, "west out of Furong onto Route 401 at %s" % (at(),))
    ok = walk("Route401", (116, 25))
    log(ok and obj_at(115, 25) and obj_at(118, 24), "beat 2: two grunts at the crates")
    t = talk("UP")
    log("steel cable" in t and "anchor chain" in t, "the crate: %r" % t[:90])
    talk_to("LEFT")
    drive("crate_grunts", lambda: g.flag(F("FLAG_HIDE_ROUTE401_CRATE_GRUNTS")))
    g.shot("02_crates")
    log(said("Cable. Cable. Chain", "Mt. Drake by dark") and not obj_at(115, 25) and not obj_at(118, 24),
        "the grunts count the cable, see you and leave north")


def b3():
    """Route 401: Ines, at Gavani Path's mouth, once the thunder giant has been faced"""
    setflag(T("TRAINER_GUARDIAN_GAVANI"))
    warp("Route401", 0)
    g.wait(60)
    log(not g.flag(F("FLAG_TIKSI_INES_TOLD")) and not g.busy(), "nothing from Ines before the giant")
    setflag(F("FLAG_DEFEATED_REGIELEKI"))
    warp("Route401", 0)
    drive("ines", lambda: g.flag(F("FLAG_TIKSI_INES_TOLD")))
    log(said("Something far greater made them", "While they sleep, it sleeps"),
        "beat 3: out of Gavani Path at %s, Ines tells her family's story" % (at(),))
    warp("Route401", 0)
    g.wait(60)
    log(not g.busy(), "and only once")


def b4():
    """Mt. Drake 1F: beaten, the grunts still won't move, and the ladder stays up"""
    setflag(T("TRAINER_TORRENT_DRAKE_1")); setflag(T("TRAINER_TORRENT_DRAKE_2"))
    for f in ("FLAG_DEFEATED_REGISTEEL", "FLAG_DEFEATED_REGIROCK", "FLAG_DEFEATED_REGICE"):
        setflag(F(f))                           # all four giants: the old rule would have opened the ladder
    warp("MtDrake_1F", 2)
    log(obj_at(19, 17) and obj_at(22, 17), "beat 4: with four giants faced the grunts are still there %s" % objects())
    ok = walk("MtDrake_1F", (19, 16))
    t = talk("DOWN")
    log(ok and "Nobody goes up this way" in t, "the grunt: %r" % t[:90])
    for f in ("FLAG_DEFEATED_REGISTEEL", "FLAG_DEFEATED_REGIROCK", "FLAG_DEFEATED_REGICE"):
        setflag(F(f), False)


def b5():
    """Ube City: Haru rings once the impostor has gone out of the window"""
    warp("UbeCity", 0)
    g.wait(60)
    log(not g.flag(F("FLAG_TIKSI_HARU_CALLED")), "no call before the impostor has fled")
    setflag(T("TRAINER_SILPH_IMPOSTOR_UBE")); setflag(F("FLAG_UBE_SILPH_IMPOSTOR_FLED"))
    warp("UbeCity", 0)
    drive("haru_call", lambda: g.flag(F("FLAG_TIKSI_HARU_CALLED")))
    log(g.flag(F("FLAG_TIKSI_HARU_CALLED")) and said("next boat", "Drake Base Camp"), "beat 5: Haru rings")
    warp("UbeCity", 0)
    g.wait(60)
    log(not g.busy(), "he rings only once")


def b6():
    """the West Face: Shelly above Ferrum Shrine, once Bram has lent the Sneasler"""
    setflag(T("TRAINER_GUARDIAN_FERRUM"))
    warp("MtDrake_WestFace", 0)
    log(not obj_at(21, 22), "no Shelly before the Sneasler")
    setflag(F("FLAG_TIKSI_LENT_SNEASLER")); setflag(F("FLAG_DEFEATED_REGISTEEL"))
    warp("MtDrake_WestFace", 0)
    log(obj_at(21, 22), "beat 6: Shelly on the hillside")
    ok = walk("MtDrake_WestFace", (21, 23))
    talk_to("UP")
    drive("shelly_ferrum", lambda: g.flag(F("FLAG_TIKSI_SHELLY_FERRUM")) and not obj_at(21, 22))
    g.shot("06_shelly_ferrum")
    log(ok and said("books from Hisui", "all five of them are awake at once") and not obj_at(21, 22),
        "she asks what happens when all five wake, and goes")


def b7():
    """Route 403: two grunts arguing in the sand, up from the West Face"""
    warp("MtDrake_WestFace", 0)
    ok = cross("MtDrake_WestFace", (14, 0), "UP", "Route403")
    log(ok, "up onto Route 403 at %s" % (at(),))
    ok = walk("Route403", (13, 73))
    talk_to("UP")
    drive("arguing", lambda: True)
    log(ok and said("protect the sea", "a hole in the sand", "private argument"), "beat 7: the grunts argue")
    setflag(F("FLAG_DEFEATED_REGIROCK")); setflag(T("TRAINER_GUARDIAN_REGOLIS"))


def b8():
    """Drake Base Camp: Haru"""
    log(warp("DrakeBaseCamp", 0) and obj_at(11, 17), "beat 8: Haru at Drake Base Camp")
    ok = walk("DrakeBaseCamp", (10, 17))
    t = talk("RIGHT")
    g.shot("08_haru_camp")
    log(ok and "first boat" in t and "into the snow" in t, "Haru: %r" % t[-80:])


def b9():
    """the Mural Hall: the king of the giants"""
    warp("TanglynTown_MuralHall", 0)
    ok = walk("TanglynTown_MuralHall", (3, 11))
    t = talk("UP")
    log(ok and "king of the giants" in t and "the land moves again" in t, "beat 9, Maren tells of the king")
    ok = walk("TanglynTown_MuralHall", (7, 2))
    t = talk("UP")
    log(ok and "far bigger than any of the five" in t, "the sixth mural: %r" % t[:80])


def b10():
    """Rimba Wood: Shelly and the grunts who walked out (Ube City, up Route 405, east into the wood)"""
    warp("UbeCity", 0)
    ok = cross("UbeCity", (16, 0), "UP", "Route405") and cross("Route405", (29, 94), "RIGHT", "RimbaWood")
    log(ok, "into Rimba Wood at %s" % (at(),))
    ok = walk("RimbaWood", (12, 12))
    log(obj_at(12, 11) and obj_at(11, 13) and obj_at(13, 13) and obj_at(10, 10), "Shelly, two grunts and the crates")
    talk_to("UP")
    n = drive("rimba", lambda: g.flag(F("FLAG_TIKSI_SHELLY_RIMBA")) and not obj_at(12, 11))
    g.shot("10_rimba")
    log(ok and n == 1 and g.flag(T("TRAINER_TORRENT_RIMBA")) and said("This isn't what he wanted") and not obj_at(10, 10),
        "beat 10: the loyal grunt battled (%s), the crates opened, Shelly's line" % n)


def b11():
    """the Snowbound Lodge: the impostor again, and his Torrent pass; the North Face with Haru"""
    setflag(F("FLAG_DEFEATED_REGICE")); setflag(T("TRAINER_GUARDIAN_FRIGO"))
    warp("SnowboundLodge", 0)
    ok = walk("SnowboundLodge", (6, 4))
    talk_to("UP")
    n = drive("impostor", lambda: g.flag(F("FLAG_TIKSI_TORRENT_PASS")))
    log(ok and n == 1 and said("Let this one up. M."), "beat 11: the impostor battles, runs and drops the pass")
    log(warp("DrakeBaseCamp", 0) and not obj_at(11, 17), "with the pass, Haru has left the camp")
    warp("MtDrake_NorthFace", 0)
    ok = walk("MtDrake_NorthFace", (8, 26))
    log(ok and obj_at(8, 25) and obj_at(9, 25) and obj_at(10, 26), "the North Face: two guards, and Haru beside them")
    talk_to("UP")
    CHOOSE3.add("north_face")
    n = drive("north_face", lambda: g.flag(F("FLAG_HIDE_DRAKE_NORTH_GUARD")) and not obj_at(10, 26))
    g.shot("11_north_face")
    # (a multi battle sets no trainer flags: FLAG_HIDE_DRAKE_NORTH_GUARD keeps the guards away, as at Ferrum Shrine)
    log(n == 1 and g.flag(F("FLAG_HIDE_DRAKE_NORTH_GUARD")) and not obj_at(8, 25) and not obj_at(10, 26),
        "beside Haru, two against two; the guards run inside, Haru takes the north side (%s battle)" % n)
    walk("MtDrake_NorthFace", (8, 25))
    g.step("UP")
    g.wait(120)
    g.idle()
    log(here("MtDrake_2F") and at() == (34, 28), "through the cave to 2F at %s" % (at(),))


def b12():
    """2F and 4F: the ladder down stays up, and Torrent coming apart"""
    warp("MtDrake_2F", 0)
    log(metatile(7, 26) != MT_LADDER_2F, "2F's ladder down to 1F's grunts is gone (%s)" % hex(metatile(7, 26)))
    ok = walk("MtDrake_2F", (36, 17))
    t = talk("UP")
    log(ok and t, "a grunt who has sat down on 2F: %r" % t[:70])
    setflag(T("TRAINER_BRINE"))
    warp("MtDrake_4F", 0)
    ok = walk("MtDrake_4F", (6, 4))
    t = talk("UP")
    log(ok and "Shelly went up" in t, "beat 13, and on 4F: %r" % t[:70])


def b14():
    """the Peak: Shelly, without her Pokemon"""
    warp("MtDrake_Peak", 0)
    keep = list(SEEN)
    drive("shelly_peak", lambda: g.flag(F("FLAG_TIKSI_SHELLY_PEAK")))
    SEEN[:0] = keep
    g.shot("14_shelly_peak")
    log(said("Take her Pok", "Pull that cable out of the box"), "beat 14: she tells how the machine works")
    t = talk("RIGHT")
    log("Pull it out of the box" in t, "and again in short: %r" % t[:60])


def b15():
    """the Temple: Matt, the machine, the arrest, Shelly, Haru"""
    setflag(T("TRAINER_GUARDIAN_DRAKE")); setflag(F("FLAG_DEFEATED_REGIDRAGO"))
    warp("TiksiTemple_Hall", 0)
    ok = walk("TiksiTemple_Hall", (12, 15))
    g.shot("15_temple_machine")
    log(ok and obj_at(12, 12) and obj_at(14, 12), "Matt and his machine at the pool")
    g.step("UP")
    n = drive("matt", lambda: g.flag(F("FLAG_TEAM_TORRENT_FINISHED")) and not obj_at(11, 13), limit=4000, quiet=60)
    g.shot("15_after")
    log(ok and n == 1 and g.flag(T("TRAINER_MATT_TEMPLE")) and g.flag(F("FLAG_SYS_TIKSI_STORY_CLEAR")),
        "beat 15: Matt battled; Torrent finished, Tiksi's story clear")
    log(said("Five notes", "the king wakes", "Archie wanted"), "Matt says what he believes")
    log(said("the sea came rushing back", "turned over once"), "the cable pulled; the machine dies; the sea comes back")
    log(said("under arrest", "not going down this mountain as one of his", "Battle Park"),
        "beat 16: the arrest, Shelly's statement, Haru opens the Battle Park")


def b17():
    """afterwards: Merapura in the pool on the next visit; 1F and 2F open again"""
    warp("TiksiTemple_Hall", 0)
    ok = walk("TiksiTemple_Hall", (12, 12))
    g.shot("17_dead_machine")
    log(ok and obj_at(14, 12), "next visit: no Matt, the dead machine")
    DRIVE_SPECIES[:] = []
    talk_to("UP")
    n = drive("merapura", lambda: True)
    log(ok and n == 1 and DRIVE_SPECIES[:1] == [C["SPECIES_MERAPURA"]],
        "Merapura rises from the pool (%s)" % DRIVE_SPECIES)
    warp("MtDrake_1F", 2)
    log(not obj_at(19, 17) and not obj_at(22, 17), "1F after Matt: the grunts are gone")
    warp("MtDrake_2F", 0)
    log(metatile(7, 26) == MT_LADDER_2F, "2F after Matt: the ladder down to 1F is back")


# ---------------------------------------------------------------- G14: Holon, finding it (story_plan.md, section 9)
def b18():
    """G14: Furong after Matt: Stern sees your Pokemon, and takes you home to Corral City; his map of Holon"""
    setvar("VAR_TIKSI_STORY", 3)
    warp("FurongVillage", 0)
    ok = walk("FurongVillage", (23, 11))
    log(ok and not g.flag(F("FLAG_STERN_INVITED")), "Stern on the beach at Furong")
    talk_to("RIGHT")
    drive("invite", lambda: g.flag(F("FLAG_VOYAGE_HOLON")), limit=2500, quiet=60)
    g.shot("18_stern_house")
    log(said("wrong colours", "the type it ought"), "on the way home, Stern sees your Pokemon and remembers one in the wrong colours")
    log(said("a house in Corral City"), "he invites you home")
    log(here("CorralCity_House2") and g.flag(F("FLAG_STERN_INVITED")), "and you're in his house in Corral City (%s %s)" % (where(), at()))
    log(said("Holon", "Wavebreak") and g.flag(F("FLAG_VOYAGE_HOLON")), "he shows you the map, names Holon and leaves for his ship")
    log(len([o for o in objects() if o[0] != 0xFF]) <= 2 and not obj_at(4, 4) and not obj_at(5, 7), "Stern has gone (%s)" % objects())
    warp("CorralCity_House2", 0)
    drive("house2_again", lambda: True)
    log(not obj_at(4, 4) and not said("Holon"), "the house again: no Stern, no scene")


def b19():
    """G14: Wavebreak: Stern sails to Holon, once you have an Import License"""
    setflag(F("FLAG_SYS_GAME_CLEAR"))
    key_item(C["ITEM_IMPORT_LICENSE"], False)
    warp("WavebreakTown", 0)
    ok = walk("WavebreakTown", (5, 29))
    log(ok and obj_at(5, 28), "Stern on the dock at Wavebreak")
    r = choose("UP", 1, lambda: True)
    log(r and said("Import License", "City Hall") and here("WavebreakTown"), "Holon, without an Import License: he sends you to City Hall")
    key_item(C["ITEM_IMPORT_LICENSE"])
    r = choose("UP", 1, lambda: here("HolonMirageForest"))
    g.shot("19_holon_jetty")
    log(r and here("HolonMirageForest") and at() == (5, 36), "with one, Stern sails you to Holon: %s %s" % (where(), at()))
    log(obj_at(3, 36) and obj_at(1, 36), "Stern and his ship at the jetty")


def b20():
    """G14: home again from Holon with Stern; and Tiksi still on his list"""
    ok = walk("HolonMirageForest", (4, 36))
    talk_to("LEFT")
    drive("jetty", lambda: here("WavebreakTown"))
    log(ok and said("tower") and here("WavebreakTown") and at() == (5, 29), "Stern sails you home to Wavebreak: %s %s" % (where(), at()))
    r = choose("UP", 0, lambda: here("FurongVillage"))
    log(r and here("FurongVillage") and at() == (22, 11), "and Tiksi is still on his list: %s %s" % (where(), at()))
    ok = walk("FurongVillage", (23, 11))
    talk_to("RIGHT")
    drive("furong_again", lambda: here("WavebreakTown"))
    log(ok and here("WavebreakTown") and not said("a house in Corral City"), "from Furong again, straight to Wavebreak: no second invitation")


# ---------------------------------------------------------------- Regigigas (the owner's go-ahead, 26 Dec 2026)
GIANTS = ["SPECIES_REGIROCK", "SPECIES_REGICE", "SPECIES_REGISTEEL", "SPECIES_REGIELEKI", "SPECIES_REGIDRAGO"]
KING = (12, 4)


def king():
    """Regigigas is out this visit (FLAG_TEMP_16 clear)"""
    return not g.flag(0x16)


def rings():
    """read the five rings from the south (the follower behind), already facing them: A only, as a step would walk on"""
    ok = walk("TiksiTemple_Hall", (12, 23))
    g.step("UP")
    ok = ok and at() == (12, 22)
    g.press("A", after=40)
    drive("rings", lambda: True)
    return ok, " | ".join(dict.fromkeys(" ".join(t.split()) for t in SEEN))


def b21():
    """Regigigas at the back of the hall, after Matt, only with all five giants in the party"""
    warp("TiksiTemple_Hall", 0)
    ok, t = rings()
    log(ok and "If all five wake together, the king wakes" in t, "the five rings in the floor: %r" % t[:90])
    log(not king() and not said("Balls began to shake"), "your own party: no king")
    party([C[s] for s in GIANTS[:4]])
    warp("TiksiTemple_Hall", 0)
    log(not king() and not said("Balls began to shake"), "four of the five giants: still no king (party %d)" % e.r8("gPartiesCount"))
    party([C[s] for s in GIANTS])
    setflag(F("FLAG_SYS_TIKSI_STORY_CLEAR"), False)
    warp("TiksiTemple_Hall", 0)
    log(not king() and not said("Balls began to shake"), "all five, but Matt not yet beaten: no king")
    setflag(F("FLAG_SYS_TIKSI_STORY_CLEAR"))
    warp("TiksiTemple_Hall", 0)
    log(king() and said("Balls began to shake", "beyond the pool"), "all five: your Poke Balls shake, and the king is there (%s)" % SEEN)
    ok = walk("TiksiTemple_Hall", (12, 5))
    log(ok and obj_at(*KING), "Regigigas beyond the pool")
    g.shot("21_regigigas")
    DRIVE_SPECIES[:] = []
    talk_to("UP")
    n = drive("regigigas", lambda: True, limit=3000, quiet=60)
    log(ok and n == 1 and DRIVE_SPECIES[:1] == [C["SPECIES_REGIGIGAS"]] and e.r8("gBattleOutcome") == C["B_OUTCOME_WON"],
        "it can be battled: Regigigas, Lv 78 (%s, outcome %d)" % (DRIVE_SPECIES, e.r8("gBattleOutcome")))
    log(said("sank back down under the hall") and not obj_at(*KING) and not g.flag(F("FLAG_CAUGHT_REGIGIGAS")),
        "beaten: it sinks away, not caught")
    warp("TiksiTemple_Hall", 0)
    log(king() and walk("TiksiTemple_Hall", (12, 5)) and obj_at(*KING), "and it's back on the next visit")
    talk_to("UP")
    up = battle_menu()
    g.shot("21_regigigas_battle")
    for _ in range(300):                          # Run, again if it fails, until the field is back
        t = g.text()
        if t and (not SEEN or SEEN[-1] != t):
            SEEN.append(t)
        if overworld() and not locked():
            break
        if in_battle() and action_menu():
            e.w8("gActionSelectionCursor", 3)
            e.frames(4)
            e.press("A", after=60)
        else:
            e.press("B", after=20)
    log(up and e.r8("gBattleOutcome") == C["B_OUTCOME_RAN"] and said("sank back down") and not obj_at(*KING)
        and not g.flag(F("FLAG_CAUGHT_REGIGIGAS")), "run from: it sinks away (outcome %d)" % e.r8("gBattleOutcome"))
    warp("TiksiTemple_Hall", 0)
    log(king() and walk("TiksiTemple_Hall", (12, 5)) and obj_at(*KING), "and it's back again on the next visit")
    pocket_item(C["ITEM_MASTER_BALL"], 1)
    talk_to("UP")
    up = battle_menu()
    e.w16("gLastUsedBall", C["ITEM_MASTER_BALL"])
    e.press("R", after=60)
    battle_out(600)
    log(up and e.r8("gBattleOutcome") == C["B_OUTCOME_CAUGHT"] and g.flag(F("FLAG_CAUGHT_REGIGIGAS")) and not obj_at(*KING),
        "a Master Ball catches it (outcome %d)" % e.r8("gBattleOutcome"))
    warp("TiksiTemple_Hall", 0)
    quiet = not king() and not said("Balls began to shake")
    ok, t = rings()
    log(quiet and ok and "cold and quiet" in t,
        "caught: never again, and the rings are quiet: %r" % t[:70])
    if PARTY0:
        e.w8("gPartiesCount", PARTY0[0])


# ---------------------------------------------------------------- the giants come back (the owner, 26 Dec 2026)
CHAMBERS = [("RegolisShrine", "ROCK"), ("FrigoCave", "CE"), ("FerrumShrine", "STEEL"), ("GavaniPath", "ELEKI"),
            ("MtDrakeSummit", "DRAGO")]


def regi_square(folder):
    m = json.load(open(os.path.join(WT, "data", "maps", folder, "map.json")))
    o = next(o for o in m["object_events"] if "REGI" in o["graphics_id"])
    return o["x"], o["y"]


def face_regi(folder):
    x, y = regi_square(folder)
    ok = walk(folder, (x, y + 1))
    talk_to("UP")
    return ok


def b22():
    """the five giants: beaten or run from, back next visit; caught, gone for good (Regidrago's way opens once)"""
    for folder, n in CHAMBERS:
        sp = "SPECIES_REGI" + n
        setflag(F("FLAG_DEFEATED_REGI" + n), False)
        setflag(F("FLAG_CAUGHT_REGI" + n), False)
        warp(folder, 0)
        there = lambda: not g.flag(F("FLAG_HIDE_REGI" + n)) and obj_at(*regi_square(folder))
        ok = walk(folder, (regi_square(folder)[0], regi_square(folder)[1] + 1))
        log(ok and there(), "%s: Regi%s is there" % (folder, n.lower()))
        DRIVE_SPECIES[:] = []
        talk_to("UP")
        f = drive("regi_" + n, lambda: True, limit=3000, quiet=60)
        log(f == 1 and DRIVE_SPECIES[:1] == [C[sp]] and e.r8("gBattleOutcome") == C["B_OUTCOME_WON"]
            and g.flag(F("FLAG_DEFEATED_REGI" + n)) and not g.flag(F("FLAG_CAUGHT_REGI" + n)) and not there(),
            "beaten: gone for now, faced but not caught (outcome %d)" % e.r8("gBattleOutcome"))
        if n == "DRAGO":
            log(said("slid open") and metatile(8, 4) == 0x24E, "the first time, the way to the Temple opens")
        warp(folder, 0)
        log(face_regi(folder) and obj_at(*regi_square(folder)), "come back: it's there again")
        if n in ("ROCK", "DRAGO"):
            up = battle_menu()
            for _ in range(300):                      # Run, again if it fails, until the field is back
                t = g.text()
                if t and (not SEEN or SEEN[-1] != t):
                    SEEN.append(t)
                if overworld() and not locked():
                    break
                if in_battle() and action_menu():
                    e.w8("gActionSelectionCursor", 3)
                    e.frames(4)
                    e.press("A", after=60)
                else:
                    e.press("B", after=20)
            log(up and e.r8("gBattleOutcome") == C["B_OUTCOME_RAN"] and not there() and not g.flag(F("FLAG_CAUGHT_REGI" + n)),
                "run from: gone for now (outcome %d)" % e.r8("gBattleOutcome"))
            warp(folder, 0)
            log(face_regi(folder) and obj_at(*regi_square(folder)), "come back: there again")
        pocket_item(C["ITEM_MASTER_BALL"], 1)
        up = battle_menu()
        e.w16("gLastUsedBall", C["ITEM_MASTER_BALL"])
        e.press("R", after=60)
        battle_out(600)
        log(up and e.r8("gBattleOutcome") == C["B_OUTCOME_CAUGHT"] and g.flag(F("FLAG_CAUGHT_REGI" + n)) and not there()
            and (n != "DRAGO" or not said("slid open")), "a Master Ball catches it (outcome %d)%s" %
            (e.r8("gBattleOutcome"), ", and the way doesn't open twice" if n == "DRAGO" else ""))
        warp(folder, 0)
        walk(folder, (regi_square(folder)[0], regi_square(folder)[1] + 2))
        log(not there() and g.flag(F("FLAG_DEFEATED_REGI" + n)) and (n != "DRAGO" or metatile(8, 4) == 0x24E),
            "caught: never comes back%s" % (" and the way stays open" if n == "DRAGO" else ""))


# ---------------------------------------------------------------- the puzzle rooms, as their checkers answer them (26 Dec 2026)
DIR = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}


def settle(n=40):
    """wait for the player to stop: sliding, pushing, the sand moving"""
    last, same = None, 0
    for _ in range(n * 4):
        e.frames(6)
        p = at()
        same = same + 1 if p == last and not locked() else 0
        last = p
        if same >= 4:
            return p
    return last


def bfs(ground, a, b):
    """the steps from a to b over ground"""
    prev, q = {a: None}, [a]
    while q:
        c = q.pop(0)
        if c == b:
            break
        for d in DIR:
            n = (c[0] + d[0], c[1] + d[1])
            if n in ground and n not in prev:
                prev[n] = (c, d)
                q.append(n)
    if b not in prev:
        return None
    out = []
    while prev[b]:
        b, d = prev[b]
        out.append(d)
    return out[::-1]


def b23():
    """Regolis Shrine room 1, walked in the game: the checker's answer, push by push, then out by the far door"""
    sys.path.insert(0, os.path.join(WT, "dev_scripts", "tiksi"))
    import regolis
    floor, still, balls, cracks, dunes, b, out, goal, soft = regolis.installed_room(1)
    z = regolis.Maze(floor, still, cracks, dunes, b, out, goal, soft)
    pushes, answer, states, safe = z.solve(200000)
    setvar("VAR_REPEL_STEP_COUNT", 250)
    setflag(T("TRAINER_BODIL"))                       # beaten, so he doesn't walk over
    ok = warp("RegolisShrine_Room1", 0) and at() == out
    stones = set(b)
    for p, to, turned in answer:
        d = (to[0] - p[0], to[1] - p[1])
        me = (p[0] - d[0], p[1] - d[1])
        way = bfs(z.walls(frozenset(stones))[1] - stones, at(), me)
        for step in way or []:
            g.step(DIR[step])
            settle()
        g.step(DIR[d])
        settle()
        stones = stones - {p} | {to}
        ok = ok and way is not None and obj_at(*to) and at() == me       # the game leaves you where you pushed from
        if not ok:
            log(False, "push %s -> %s: at %s, boulder there %s" % (p, to, at(), obj_at(*to)))
            g.shot("23_regolis_stuck")
            break
    way = bfs(z.walls(frozenset(stones))[1] - stones, at(), goal) if ok else None
    for step in way or []:
        g.step(DIR[step])
        settle()
    g.shot("23_regolis_door")
    drive("regolis_door", lambda: True)                # the room's last square: the sand runs out for good
    ran_out = said("last of the sand runs out")
    g.step("UP")
    settle()
    e.frames(120)
    g.idle()
    log(ok and way is not None and ran_out and here("RegolisShrine_Room2"),
        "Regolis room 1: the checker's %d pushes work in the game, the sand runs out, and the far door opens on room 2 (%s)" % (pushes, where()))


def b24():
    """Frigo Cave room 2, walked in the game: each pool cracked as its checker answers it, then out by the far door"""
    sys.path.insert(0, os.path.join(WT, "dev_scripts", "tiksi"))
    import frigo
    floor, ice, thin, still, balls, start, goal, gates = frigo.installed_room(2)
    setvar("VAR_REPEL_STEP_COUNT", 250)
    setflag(T("TRAINER_ROLF"))
    ok = warp("FrigoCave_Room2", 0) and at() == start
    f = set(floor) - set(still) - set(balls)
    hard = set()

    def go(z, moves):
        good = True
        for m in moves:
            d = {"U": (0, -1), "D": (0, 1), "L": (-1, 0), "R": (1, 0)}[m]
            here0 = settle()
            want = z.move(here0, d, frozenset())[0]
            g.step(DIR[d])
            got = settle()
            if got == here0 != want:                  # a press lost while something on the map finished (a gate sinking): once more
                g.step(DIR[d])
                got = settle()
            if got != want:
                log(False, "Frigo: %s from a slide should stop at %s, stopped at %s (%s)" % (m, want, got, where()))
                g.shot("24_frigo_stuck")
                return False
        return good
    for k in sorted(set(thin.values())):
        pool = {p for p, q in thin.items() if q == k}
        other = {p for p, q in thin.items() if q < k} | {p for p, q in gates.items() if q < k}
        z = frigo.Slide(f | other, ice, pool)
        back = frigo.Slide(f | other, ice).solve(at(), start)       # to the room's start, over what has set
        ok = ok and back is not None and go(frigo.Slide(f | other, ice), back[1])
        moves = z.solve(start, goal)[1]
        ok = ok and go(z, moves)
        hard |= pool
        log(ok and here("FrigoCave_Room2"), "pool %d: %d moves, every square cracked without falling through" % (k, len(moves)))
        e.frames(60)
    z = frigo.Slide(f | set(thin) | set(gates), ice)
    moves = z.solve(at(), goal)[1] if ok else ""
    ok = ok and go(z, moves)
    g.step("UP")
    settle()
    e.frames(120)
    g.idle()
    log(ok and here("FrigoCave_Room3"), "Frigo room 2: through both pools and out by the far door (%s)" % where())


BEATS = [b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b14, b15, b17, b18, b19, b20, b21, b22, b23, b24]
# what a skipped beat leaves behind
SKIP = {b2: ["FLAG_HIDE_ROUTE401_CRATE_GRUNTS"], b3: ["FLAG_DEFEATED_REGIELEKI", "FLAG_TIKSI_INES_TOLD"],
        b5: ["FLAG_UBE_SILPH_IMPOSTOR_FLED", "FLAG_TIKSI_HARU_CALLED"],
        b6: ["FLAG_TIKSI_LENT_SNEASLER", "FLAG_DEFEATED_REGISTEEL", "FLAG_TIKSI_SHELLY_FERRUM"],
        b7: ["FLAG_DEFEATED_REGIROCK"], b10: ["FLAG_TIKSI_SHELLY_RIMBA"],
        b11: ["FLAG_DEFEATED_REGICE", "FLAG_TIKSI_TORRENT_PASS", "FLAG_HIDE_DRAKE_NORTH_GUARD"],
        b14: ["FLAG_TIKSI_SHELLY_PEAK"], b15: ["FLAG_TEAM_TORRENT_FINISHED", "FLAG_SYS_TIKSI_STORY_CLEAR"]}
SKIPT = {b3: ["TRAINER_GUARDIAN_GAVANI"], b4: ["TRAINER_TORRENT_DRAKE_1", "TRAINER_TORRENT_DRAKE_2"],
         b5: ["TRAINER_SILPH_IMPOSTOR_UBE"], b6: ["TRAINER_GUARDIAN_FERRUM"], b7: ["TRAINER_GUARDIAN_REGOLIS"],
         b10: ["TRAINER_TORRENT_RIMBA"], b11: ["TRAINER_GUARDIAN_FRIGO", "TRAINER_SILPH_IMPOSTOR_LODGE",
                                               "TRAINER_TORRENT_NORTH_1", "TRAINER_TORRENT_NORTH_2"],
         b12: ["TRAINER_BRINE"]}
MT_LADDER_2F = layout_metatile("MtDrake_2F", 7, 26)     # the ladder down, as the layout has it
FROM, ONLY = int(os.environ.get("FROM", 0)), os.environ.get("ONLY")
for i, b in enumerate(BEATS):
    if i < FROM or (ONLY and b.__name__ not in ONLY.split(",")):
        for f in SKIP.get(b, []):
            setflag(F(f))
        for t in SKIPT.get(b, []):
            setflag(T(t))
        continue
    print("--", b.__name__, b.__doc__.splitlines()[0], flush=True)
    b()

print("\n%d of %d passed" % (sum(ok for ok, _ in ES.RESULTS), len(ES.RESULTS)))
