"""G8 headless proof: the Tycoons (docs/orchid/story_plan.md, section 5). Build a harness ROM in an APFS clone (the gHarnessKeys
patch in src/main.c, as dev_scripts/mgba_headless/harness_build.sh does), then with the Pillow venv:

    G8_RUNNER=<runner on a private port> G8_PORT=<port> G8_BUILT=<the clone> <venv python> dev_scripts/g8_tycoons/play.py <dir>/h [test ...]

G8_BUILT is a checkout that has been built (the clone), for the generated headers the constants are compiled with.

Quickstart drops a new game in Tosa Port. Flags, vars and the farm's state are written straight into the save blocks; battles are won
by setting the other side's HP to 1. One emulator runs every test in order, and the state carries over, as it would in a game with
no farm: the act stays ALLOTMENT_ACT_NONE throughout. Screenshots go to shots/ beside this file (ignored by git).

  crates    Tosa Port: the Vigoroth's crate with Meridian Lines' star jumps, once
  hawker    Bura's hawker centre: Lee and his mother, before the casino opens
  umbrella  Timah City: the man from Pak's bank lends an umbrella
  marlin    the Industrial Park: Marlin Co.'s loan from the Tosa Mercantile Bank, and Pak's name once the teller's told you
  dinner    City Hall 3F: three Tycoons at the dinner, and Pak brings the umbrella's bill
  nofarm    the casino with City Hall's card and no farm: Choi leaves the office, Lee doesn't know you, the airport, the day after
  market    Lee never comes to Pinestamp's market once he's flown out, if the farm's started afterwards
  c1        Choi's ship: Bakri and the crate in Telok, the guard, Choi in the hold; then Bakri afterwards
  p1        Pak, part one: Stern's call and the receipts as a key item
  c2        Choi in the sea cave, in Tiksi
  p2        Stern's papers, then Pak in the villa: the last battle starts and is won
"""
import atexit
import json
import os
import re
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "voyages", "sevii"))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "mgba_headless"))
import gba  # noqa: E402
import emu_sevii as ES  # noqa: E402

if os.environ.get("G8_RUNNER"):
    gba.RUNNER = os.environ["G8_RUNNER"]
if os.environ.get("G8_PORT"):
    gba.Emu.__init__.__defaults__ = (int(os.environ["G8_PORT"]), None)

ES.SHOTS = os.path.join(HERE, "shots")
G = json.load(open(os.path.join(WT, "data/maps/map_groups.json")))
WHERE = {f: (gi, G[g].index(f)) for gi, g in enumerate(G["group_order"]) for f in G[g]}


def constants(exprs):
    """compile-time values, from the headers"""
    src = "".join('#include "%s"\n' % h for h in (
        "global.h", "constants/flags.h", "constants/vars.h", "constants/opponents.h", "constants/items.h", "battle.h", "pokemon.h",
        "constants/tycoon_choi_tiksi.h", "constants/moves.h"))
    src += "".join("char a%d[(%s) + 1];\n" % (i, x) for i, x in enumerate(exprs))
    with tempfile.TemporaryDirectory() as d:
        open(d + "/c.c", "w").write(src)
        subprocess.run(("arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD -std=gnu17 "
                        "-mthumb -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fcommon -S -o %s/c.s %s/c.c" % (d, d)).split(),
                       cwd=os.environ.get("G8_BUILT", WT), check=True, capture_output=True)
        out = {}
        for line in open(d + "/c.s"):
            if ".comm" in line:
                n, size = line.split(".comm")[1].split(",")[:2]
                out[int(n.strip()[1:])] = int(size) - 1
    return [out[i] for i in range(len(exprs))]


def flags():
    src = open(os.path.join(WT, "include/constants/flags.h")).read()
    defs = dict(re.findall(r"#define\s+(\w+)\s+([^\n/]+)", src))
    defs["SYSTEM_FLAGS"] = "0x860"

    def ev(n):
        v = re.sub(r"\b([A-Z_][A-Z0-9_]+)\b", lambda m: str(ev(m.group(1))), defs[n].strip())
        return eval(v)
    return ev


FL = flags()
TRAINERS = ["PAK_LAST", "JURAN_CASINO_LEE", "MARLIN_FOREMAN", "TULLY", "TORRENT_COVE_3", "AMBROSE", "TYCOON_CHOI", "TYCOON_CHOI_TIKSI",
            "CHOI_STORY_BAKRI", "PAK_STORY_PRISCILLA", "CHOI_STORY_DINESH", "CHOI_STORY_OSMAN"]
VARS_ = ["VAR_CHOI_STORY", "VAR_PAK_STORY", "VAR_CHOI_TIKSI", "VAR_TIKSI_STORY", "VAR_REPEL_STEP_COUNT", "VAR_TOSA_PORT_STATE",
         "VAR_ORCHID_RESEARCH"]
C = constants(["offsetof(struct SaveBlock1, flags)", "offsetof(struct SaveBlock1, vars)", "offsetof(struct SaveBlock1, bag.keyItems)",
               "BAG_KEYITEMS_COUNT", "ITEM_RECEIPTS", "offsetof(struct SaveBlock3, allotment.state)",
               "offsetof(struct SaveBlock3, allotment.opinionsHeard)", "offsetof(struct SaveBlock3, allotment.lastMarket)",
               "sizeof(struct BattlePokemon)", "offsetof(struct BattlePokemon, hp)", "offsetof(struct BattlePokemon, maxHP)",
               "offsetof(struct BattlePokemon, status1)", "offsetof(struct BattlePokemon, pp)", "TRAINER_FLAGS_START", "CHOI_TIKSI_COVE",
               "offsetof(struct BattlePokemon, moves)", "MOVE_STRUGGLE"]
              + ["%s - VARS_START" % v for v in VARS_] + ["TRAINER_" + t for t in TRAINERS])
(FLAGS, VARS, KEYITEMS, KEYCOUNT, ITEM_RECEIPTS, A_STATE, A_OPINIONS, A_LASTMARKET, BMON, B_HP, B_MAXHP, B_STATUS, B_PP, TFLAGS,
 CHOI_TIKSI_COVE, B_MOVES, MOVE_STRUGGLE) = C[:17]
VAR = dict(zip(VARS_, C[17:17 + len(VARS_)]))
TR = dict(zip(TRAINERS, C[17 + len(VARS_):]))
A_BITS = (A_OPINIONS + 1 + 3) & ~3          # act, contract, ... casino: the u32 of bitfields after opinionsHeard
BITS = dict(act=(0, 3), contract=(3, 2), markets=(13, 3), casino=(25, 3))

log = ES.log
g = ES.Game(sys.argv[1])
e = g.e
atexit.register(lambda: e.close())      # never leave an emulator on the port, even after a crash
ONLY = set(sys.argv[2:])


def sb3():
    return e.r32("gSaveBlock3Ptr")


def setflag(name, on=True):
    fid = FL(name) if isinstance(name, str) else name
    a = g.sb1() + FLAGS + fid // 8
    v = e.r8(a)
    e.w8(a, v | 1 << (fid % 8) if on else v & ~(1 << (fid % 8)))


def flag(name):
    return g.flag(FL(name) if isinstance(name, str) else name)


def beaten(t, on=None):
    if on is not None:
        setflag(TFLAGS + TR[t], on)
    return g.flag(TFLAGS + TR[t])


def var(name, value=None):
    a = g.sb1() + VARS + 2 * VAR[name]
    if value is not None:
        e.w16(a, value)
    return e.r16(a)


def farm(field, value=None):
    a = sb3() + A_BITS
    w = e.r32(a)
    lo, n = BITS[field]
    if value is not None:
        w = (w & ~(((1 << n) - 1) << lo)) | (value << lo)
        e.write(a, struct.pack("<I", w))
    return (w >> lo) & ((1 << n) - 1)


def has_key_item(item):
    for i in range(KEYCOUNT):
        if e.r16(g.sb1() + KEYITEMS + 4 * i) == item:
            return True
    return False


def cb2():
    return e.r32(e.sym("gMain") + 4) & ~1


OVERWORLD = e.sym("CB2_Overworld") & ~1
BATTLE = e.sym("BattleMainCB2") & ~1
PARTY_MENU = e.sym("CB2_UpdatePartyMenu") & ~1


def go(folder, warp=0, scene=False):
    """the debug menu's warp. With scene, whatever starts on arrival is left running for the test to read; otherwise it's
    pressed through"""
    group, n = WHERE[folder]
    e.press("R", "START", after=60)
    e.press("A", after=30)
    e.press("DOWN")
    e.press("A", after=30)
    for _ in range(group):
        e.press("UP", after=4)
    e.press("A", after=20)
    for _ in range(n):
        e.press("UP", after=4)
    e.press("A", after=20)
    for _ in range(warp):
        e.press("UP", after=4)
    e.press("A", after=300)
    var("VAR_REPEL_STEP_COUNT", 999)
    if not scene:
        t, _ = play()
        if t:
            print("  (on arrival at %s: %r)" % (folder, t[:80]), flush=True)
    return g.pos()[2:] == WHERE[folder]


def drain(quiet=6):
    """let every phone call that's waiting ring out (Palm's quests, Stern, the Leaders), pacing to and fro in Tosa Port"""
    go("TosaPort", 0)
    calls, still = [], 0
    while still < quiet and len(calls) < 30:
        for d in ("LEFT", "RIGHT"):
            g.step(d)
        g.wait(90)
        if g.busy() or cb2() != OVERWORLD:
            t, _ = play()
            calls.append(t[:50])
            still = 0
        else:
            still += 1
    print("calls rung out:", calls, flush=True)
    return calls


def objects():
    """(localId, x, y) of every active object event"""
    base = e.sym("gObjectEvents")
    out = []
    for i in range(16):
        b = e.read(base + i * 0x24, 0x24)
        if b[0] & 1:
            x, y = struct.unpack("<hh", b[0x10:0x14])
            out.append((b[8], x - 7, y - 7))
    return out


def at(x, y):
    return any(o[1:] == (x, y) for o in objects())


def play(steps=300, no_on=(), shots=None):
    """press through whatever's running: text, yes/no (YES, or NO when the text holds one of no_on) and battles, which are won.
    Returns all the text seen, and the number of battles"""
    seen, battles, in_battle, turns = [], 0, False, 0
    for i in range(steps):
        c = cb2()
        if c != OVERWORLD:
            if c == BATTLE:
                if not in_battle:
                    battles += 1
                    turns = 0
                    for n in (30, 50, 80):         # the Trainer's picture slides in, before the first Pokémon is sent out
                        g.wait(n)
                        if shots:
                            g.shot("%s_battle%d_intro%d" % (shots, battles, n))
                    if shots:
                        g.shot("%s_battle%d" % (shots, battles))
                in_battle = True
                mons = e.sym("gBattleMons")
                if e.r16(mons + BMON + B_HP) > 1:
                    e.w16(mons + BMON + B_HP, 1)
                if e.r16(mons + B_MAXHP):         # ours can't lose and isn't asleep
                    e.w16(mons + B_HP, 999), e.w16(mons + B_MAXHP, 999)
                    e.write(mons + B_STATUS, bytes(4)), e.write(mons + B_PP, bytes([5] * 4))
                turns += 1
                if turns == 700:                # a foe the first move can't touch: call it won (B_OUTCOME_WON)
                    print("  (battle %d called won after %d presses)" % (battles, turns), flush=True)
                    e.w8(e.sym("gBattleOutcome"), 1)
            elif c == PARTY_MENU:               # "Will you switch?" said yes: back out of the party menu
                g.press("B", after=30)
                continue
            if i % 7 == 6:
                g.press("B", after=20)
            g.press("A", after=14)
            continue
        if in_battle:
            in_battle = False
            g.wait(60)
        t = g.text()
        if g.busy():
            seen.append(t)
        if not g.busy():
            g.wait(30)
            if not g.busy() and cb2() == OVERWORLD:
                break
            continue
        g.press("B" if any(m in t for m in no_on) else "A", after=30)
    return " | ".join(dict.fromkeys(s for s in seen if s)).replace("\n", " "), battles


def talk(d, steps=300, no_on=(), shots=None):
    e.press(d, hold=8, after=10)
    g.press("A", after=40)
    return play(steps, no_on, shots)


def walk(folder, goal):
    """walk there; a wild battle on the way (deep caves have wild ones above the party's level, so the Repel doesn't keep
    them off) is won and the walk goes on"""
    ES.NUM = {folder: WHERE[folder][1]}
    for _ in range(5):
        if ES.walk_to(g, folder, goal):
            return True
        if cb2() == OVERWORLD and not g.busy():
            return False
        play()
    return g.pos()[:2] == goal


def test(name):
    def deco(f):
        if ONLY and name not in ONLY:
            return f
        try:
            f()
        except Exception as x:          # one test going wrong mustn't stop the rest
            import traceback
            traceback.print_exc()
            log(False, "%s: stopped with %r" % (name, x))
            g.idle()
        return f
    return deco


e.frames(400)
e.press("START", after=120)
e.press("SELECT", after=500)
g.idle()
# a quickstart game has no Pokémon: the debug menu's Club party (as dev_scripts/g2_moves/play.py does), and the starter and Pass
# scenes in Tosa Port marked done so that they don't start under the tests
e.press("R", "START", after=60)
e.press("DOWN", after=6)
e.press("DOWN", after=6)
e.press("A", after=30)
for _ in range(10):
    e.press("DOWN", after=6)
e.press("A", after=120)
g.idle()
party = e.r8(e.r32(e.sym("gPlayerPartyCountPtr")))
var("VAR_TOSA_PORT_STATE", 2)
for f in ("FLAG_RECEIVED_TOSA_PASS", "FLAG_HIDE_PASS_AIDE", "FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG", "FLAG_SYS_POKEMON_GET"):
    setflag(f)
log(party >= 3, "the Club party: %d Pokémon" % party)
for b in range(1, 9):
    setflag("FLAG_BADGE0%d_GET" % b)      # so the party obeys; nothing below depends on a Badge but the dinner's
var("VAR_TIKSI_STORY", 3)               # Stern's been heard out about Tiksi, so he doesn't ring about it
var("VAR_ORCHID_RESEARCH", 2)           # Palm's first call is over (G7): his quests ring out now, before the tests, not over them
drain()
log(farm("act") == 0 and farm("casino") == 0, "a new game: no farm (act %d), the casino shut (%d)" % (farm("act"), farm("casino")))


def vigoroth():
    """the Vigoroth carrying a box paces left and right on row 27 below the trucks (18 to 22) without stopping: stand above
    (20, 27) facing down and press A as it steps under, as a player would"""
    if not walk("TosaPort", (20, 26)):
        print("  the walk to the Vigoroth stopped at", g.pos(), objects(), flush=True)
        return ""
    e.press("DOWN", hold=2, after=8)    # a tap turns without a step
    base = e.sym("gObjectEvents")
    for _ in range(600):
        for i in range(16):
            b = e.read(base + i * 0x24, 0x24)
            if b[0] & 1 and b[8] == 15 and struct.unpack("<hh", b[0x10:0x14]) == (27, 34):   # its local id; (20, 27) + 7
                g.press("A", after=40)
                if g.busy():
                    t, _ = play()
                    return t
        g.wait(2)
    print("  the Vigoroth never came by: at", g.pos(), objects(), flush=True)
    return ""


@test("crates")
def _():
    ok = go("TosaPort", 0)
    t = vigoroth()
    g.shot("crates_1")
    if not flag("FLAG_TOSA_PORT_CHOI_CRATES"):          # where it stuck
        base = e.sym("gObjectEvents")
        for i in range(16):
            b = e.read(base + i * 0x24, 0x24)
            if b[0] & 1:
                print("  obj local %d at %s flags %s mt %d action %d" % (b[8], struct.unpack("<hh", b[0x10:0x14]),
                      b[0:4].hex(), b[6], b[0x1C] if len(b) > 0x1C else -1), flush=True)
        print("  busy", g.busy(), "cb2", hex(cb2()), flush=True)
    log(ok and "gold star" in t and "Meridian Lines" in t and flag("FLAG_TOSA_PORT_CHOI_CRATES"),
        "Tosa Port: the crate jumps and the foreman hurries it off: %r" % (t[:200],))
    t = vigoroth()
    log("Urraw" in t and "gold star" not in t, "Tosa Port: the second time it's only the Vigoroth: %r" % (t[:60],))


@test("hawker")
def _():
    ok = go("BuraCity_HawkerCentre", 0)
    log(ok and not flag("FLAG_TEMP_2") and flag("FLAG_TEMP_1"), "Bura hawker centre, casino shut: Lee's at his mother's stall, two diners are not")
    ok = walk("BuraCity_HawkerCentre", (14, 4))
    t, _ = talk("RIGHT")
    g.shot("hawker_1")
    log(ok and "Ma, be reasonable" in t and "Not everything's for sale" in t and "A customer" in t and flag("FLAG_BURA_LEE_HAWKER_SCENE")
        and not at(15, 4), "Lee and Auntie: %r" % (t[:120] + " ... " + t[-140:],))
    go("BuraCity_HawkerCentre", 0)
    log(flag("FLAG_TEMP_2") and not flag("FLAG_TEMP_1"), "back in: Lee's gone and the diners are back")
    walk("BuraCity_HawkerCentre", (14, 4))
    g.step("RIGHT")                     # where Lee stood
    t, _ = talk("UP")                   # across the counter
    log("son" in t or "chicken" in t, "Auntie afterwards: %r" % (t[:120],))


@test("umbrella")
def _():
    ok = go("TimahCity", 4)
    log(ok and not flag("FLAG_TEMP_1"), "Timah City with Hana's Badge: the man from the bank is by the Gym")
    ok = walk("TimahCity", (35, 13))
    t, _ = talk("UP")
    g.shot("umbrella_1")
    log(ok and "Tosa Mercantile Bank" in t and "umbrella" in t and flag("FLAG_TIMAH_BANK_UMBRELLA") and not at(35, 12),
        "Timah City: the umbrella: %r" % (t[:100] + " ... " + t[-80:],))
    go("TimahCity", 4)
    log(flag("FLAG_TEMP_1"), "Timah City again: he's gone")


@test("marlin")
def _():
    beaten("MARLIN_FOREMAN", True)
    ok = go("IndustrialPark_Unit1_Office", 0)
    ok = walk("IndustrialPark_Unit1_Office", (2, 4)) and ok
    t, _ = talk("UP")
    g.shot("marlin_1")
    log(ok and "Tosa Mercantile Bank" in t and "abacus" in t and "Pak" not in t, "Marlin Co.'s files: %r" % (t[:150],))
    v = var("VAR_PAK_STORY")
    var("VAR_PAK_STORY", 3)             # PAK_STORY_STAMP: the teller's said whose stamp it is
    t, _ = talk("UP")
    var("VAR_PAK_STORY", v)
    log("Tycoon Pak lent Team Torrent" in t, "Marlin Co.'s files, once the teller's told you: %r" % (t[-90:],))


@test("dinner")
def _():
    ok = go("ChanguCity_CityHall_3F", 0)
    g.shot("dinner_1")
    there = [at(3, 6), at(2, 7), at(11, 6)]
    log(ok and all(there), "City Hall 3F with Larry's Badge: Lee, Pak and Choi are at the dinner %s" % (there,))
    walk("ChanguCity_CityHall_3F", (1, 7))
    t, _ = talk("RIGHT")
    g.shot("dinner_pak")
    log("Tosa Mercantile" in t and "umbrella" in t and "Interest" in t and flag("FLAG_TIMAH_BANK_UMBRELLA_BILL"),
        "Pak, with the umbrella's bill: %r" % (t[:80] + " ... " + t[-140:],))
    t, _ = talk("RIGHT")
    log("Interest" not in t, "Pak again: no second bill: %r" % (t[:80],))
    walk("ChanguCity_CityHall_3F", (3, 5))
    t, _ = talk("DOWN")
    log("my mother's stall" in t and "tanker" in t, "Lee remembers the hawker centre: %r" % (t[:120],))
    walk("ChanguCity_CityHall_3F", (11, 5))
    t, _ = talk("DOWN")
    log("At cost" in t and "carrot" not in t.lower(), "Choi at the dinner: %r" % (t[:140],))
    walk("ChanguCity_CityHall_3F", (12, 6))
    t, _ = talk("DOWN")
    log("Three Tycoons" in t, "the guest counts the Tycoons: %r" % (t[:60],))


@test("nofarm")
def _():
    setflag("FLAG_CITY_HALL_KEY_CARD")
    setflag("FLAG_CHANGU_TOWER_MATT_DEFEATED")
    go("JuranCity", 1)
    guards = [o for o in objects() if o[1:] in ((47, 19), (48, 19))]
    log(not guards, "Juran: the side door's open with City Hall's card and no farm")
    farm("casino", 4)                   # JURAN_CASINO_SHELLY: the back rooms, as T2 built them, are done
    ok = go("JuranCasino_Office", 0, scene=True)
    t, _ = play()
    g.shot("nofarm_choi")
    log(ok and "never here" in t and "Lee says a great many things" in t and flag("FLAG_JURAN_CASINO_CHOI_LEFT"),
        "the office: Choi leaves: %r" % (t[:200],))
    ok = walk("JuranCasino_Office", (7, 6))     # across the desk
    t, n = talk("UP", steps=1500, shots="nofarm_lee")
    g.wait(120)
    t2, _ = play(steps=1500)
    t = t + " | " + t2
    g.shot("nofarm_after")
    log(ok and "guest from City Hall" in t and "aren't in my little book" in t and n == 1 and beaten("JURAN_CASINO_LEE"),
        "Lee, who's never met you: %r" % (t[:260],))
    log("never wanted a thing from me" in t and "You never sold me a thing" in t and "Not one carrot" not in t,
        "the police and the airport: %r" % (t[t.find("Beaten by"):][:120] + " ... " + t[t.find("You never sold"):][:90],))
    log(farm("casino") == 5 and farm("act") == 0, "afterwards the casino's GONE (%d), the farm still never started (act %d)" % (
        farm("casino"), farm("act")))
    clock = sb3()
    day = e.r8(clock + 2)
    e.w8(clock + 2, day + 1)            # the next day
    go("JuranCity", 1)
    g.wait(60)
    go("JuranCity", 1)
    log(farm("casino") == 6, "the day after it's REOPENED (%d)" % farm("casino"))


@test("market")
def _():
    s = sb3()
    state = e.r8(s + A_STATE)
    e.w8(s + A_STATE, 2)                # ALLOTMENT_STATE_STARTED: the player takes on the allotments, after the casino

    def market_day():
        """the next day Pinestamp's market is open (Wednesdays and Saturdays, from 6): Allotment_ComeToMarket runs as you arrive"""
        for _ in range(8):
            e.w8(s + 2, e.r8(s + 2) % 27 + 1), e.w8(s + 3, (e.r8(s + 3) + 1) % 7), e.w8(s + 4, 10)
            go("PinestampTown", 0)
            if flag("FLAG_TEMP_PINESTAMP_MARKET_OPEN"):
                return True
        return False

    casino, m0 = farm("casino"), farm("markets")
    ok = market_day()
    log(ok and farm("act") == 0 and farm("markets") == m0, "Pinestamp's market, Lee flown out: he never comes (act %d, markets %d -> %d)" % (
        farm("act"), m0, farm("markets")))
    farm("casino", 4)                   # the control: before he's flown out, a market day counts towards his offer
    ok = market_day()
    log(ok and farm("markets") == m0 + 1, "the same, before he's flown out: the market counts (markets %d -> %d)" % (m0, farm("markets")))
    farm("casino", casino), farm("markets", m0)
    e.w8(s + A_STATE, state)


@test("c1")
def _():
    setflag("FLAG_SYS_GAME_CLEAR")
    farm("casino", 6)
    var("VAR_CHOI_STORY", 0)
    var("VAR_PAK_STORY", 2)             # past Stern's call about the freighter (test p1 hears it)
    drain()
    ok = go("TelokTown", 2)
    log(ok and not flag("FLAG_TEMP_2") and not flag("FLAG_TEMP_4"), "Telok, Champion, casino reopened: the sailor and the girl are out")
    ok = walk("TelokTown", (22, 11))
    g.step("LEFT")                      # onto the trigger beside them
    t, n = play(steps=1500, shots="c1_bakri")
    g.shot("c1_crate")
    log(ok and n == 1 and "Mr. Choi asked about you" in t and "MERIDIAN LINES" in t and "net" in t and var("VAR_CHOI_STORY") == 1,
        "Telok: Bakri and the crate: %r" % (t[:100] + " ... " + t[-200:],))
    beaten("CHOI_STORY_DINESH", True), beaten("CHOI_STORY_OSMAN", True)
    ok = go("TosaPort", 0)
    ok = walk("TosaPort", (15, 36)) and ok
    t, _ = talk("RIGHT", steps=200)
    g.wait(120)
    p = g.pos()
    log(ok and "That's got the star on" in t and var("VAR_CHOI_STORY") == 2 and p[2:] == WHERE["SSTidalCorridor"],
        "Tosa Port: the guard knows the star: %r, aboard at %s" % (t[:150], p))
    ok = go("SSTidalLowerDeck", 0)
    ok = walk("SSTidalLowerDeck", (8, 9)) and ok
    g.step("LEFT")
    t, n = play(steps=4000, shots="c1_choi")
    g.shot("c1_hold")
    log(ok and n == 1 and "You aren't Bakri" in t and "Lee's little problem" in t and "I remember everybody who costs me money" in t
        and var("VAR_CHOI_STORY") == 3 and "carrot" not in t.lower(), "the hold: Choi: %r" % (t[:120] + " ... " + t[-120:],))
    var("VAR_CHOI_STORY", 4)            # CHOI_STORY_EON: the captain's explained
    ok = go("TelokTown", 2)
    log(ok and not flag("FLAG_TEMP_2") and flag("FLAG_TEMP_4"), "Telok afterwards: only Bakri, the girl's gone")
    ok = walk("TelokTown", (21, 11))
    t, _ = talk("UP")
    g.shot("c1_bakri_after")
    log(ok and "mother's house" in t and "nine years" in t and flag("FLAG_CHOI_BAKRI_TALKED"), "Bakri afterwards: %r" % (t[:200],))


@test("p1")
def _():
    setflag("FLAG_SYS_GAME_CLEAR")      # as test c1 leaves them, so that p1 also runs alone: Stern only calls the Champion,
    farm("casino", 6)                   # once Lee's gone and the casino's reopened
    var("VAR_PAK_STORY", 0)
    go("JuranCity", 1, scene=True)
    t, _ = play()
    log(var("VAR_PAK_STORY") == 1 and "magnet" in t.lower(), "Juran City: Stern's call: %r" % (t[:200],))
    beaten("PAK_STORY_PRISCILLA", False)
    var("VAR_PAK_STORY", 2)             # PAK_STORY_ASKED
    ok = go("TosaPort", 0)
    log(ok and not flag("FLAG_TEMP_2"), "Tosa Port: Priscilla and her Sylveon are out")
    ok = walk("TosaPort", (27, 19))
    t, n = talk("UP", steps=1500, shots="p1_priscilla")
    g.shot("p1_receipt")
    log(ok and n == 1 and has_key_item(ITEM_RECEIPTS) and "Delta" not in t, "Priscilla: the receipts are a key item: %r" % (t[-200:],))


@test("c2")
def _():
    setflag("FLAG_TEAM_TORRENT_FINISHED")
    var("VAR_CHOI_TIKSI", CHOI_TIKSI_COVE)
    for t in ("TULLY", "TORRENT_COVE_3", "AMBROSE"):
        beaten(t, True)
    ok = go("QuietCove_SeaCave", 0)
    log(ok and not flag("FLAG_TEMP_11"), "the sea cave: Choi's counting")
    ok = walk("QuietCove_SeaCave", (20, 6))
    if not ok:
        print("  the walk to Choi stopped at", g.pos(), flush=True)
    t, n = talk("UP", steps=5000, shots="c2_choi")
    g.shot("c2_after")
    log(ok and n == 1 and "The books still balance" in t and "gold star" in t and "only today" in t and flag("FLAG_TYCOON_CHOI_FINISHED")
        and "carrot" not in t.lower(), "Choi in Tiksi: %r" % (t[:120] + " ... " + t[-160:],))


@test("p2")
def _():
    var("VAR_PAK_STORY", 5)             # PAK_STORY_HOLON
    setflag("FLAG_HOLON_FABA_DEFEATED")
    setflag("FLAG_SYS_GAME_CLEAR")      # already set by test c1, in a full run: Stern's only at the dock after the League
    setflag("FLAG_TYCOON_CHOI_FINISHED")  # and by test c2: Pak's last battle waits for Choi
    ok = go("WavebreakTown", 5)
    ok = walk("WavebreakTown", (6, 28)) and ok      # beside Captain Stern, at (5, 28)
    t, _ = talk("LEFT", no_on=("sail for Tiksi",))
    log(ok and "Faba left in a hurry" in t and flag("FLAG_PAK_LAST_PAPERS"), "Wavebreak: Stern's papers, with no farm: %r" % (t[:160],))
    ok = go("BattleResort_VillaTrophyRoom", 0)
    log(ok and at(6, 4), "the villa: Pak's counting")
    ok = walk("BattleResort_VillaTrophyRoom", (6, 5))
    t, n = talk("UP", steps=6000, shots="p2_pak")
    g.shot("p2_after")
    log(ok and n == 1 and beaten("PAK_LAST") and "settle the account" in t, "Pak's last battle, on a save that never had a farm: %r" % (
        t[:100] + " ... " + t[-100:],))
    log(farm("act") == 0, "and the farm never started (act %d)" % farm("act"))


print("\n%d of %d passed" % (sum(ok for ok, _ in ES.RESULTS), len(ES.RESULTS)))
