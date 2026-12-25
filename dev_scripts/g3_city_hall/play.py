"""G3 headless proof: Changu City Hall, outside and in. Build a harness ROM in an APFS clone (dev_scripts/mgba_headless/
harness_build.sh, or the gHarnessKeys patch on its own), then with the Pillow venv:

    <venv python> dev_scripts/g3_city_hall/play.py <dir>/h

Quickstart drops a new game in Tosa Port; flags are set by writing the save block. Screenshots go to shots/ beside this
file (ignored by git).
  1  Changu City: City Hall's front, its door into 1F
  2  the Permit desk before the Champion: the Permit opens and the field comes back
  3  the Permit desk as Champion: the Import License
  4  the stairs, 1F -> 2F -> 3F
  5  3F before Larry's Badge: nobody there; after it: the dinner, and the key card in the washroom
  6  3F again: the dinner is over
  7  the casino's side door: no guards with the City Hall card and Matt beaten, though the farm isn't done
  8  the Sailor won't sail to Sevii without the Import License (step 0), and sets sail with it
"""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "voyages", "sevii"))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "mgba_headless"))
import gba  # noqa: E402
import emu_sevii as ES  # noqa: E402

# another session's emulator may hold port 2345: G3_RUNNER names a runner that listens elsewhere, G3_PORT that port
if os.environ.get("G3_RUNNER"):
    gba.RUNNER = os.environ["G3_RUNNER"]
if os.environ.get("G3_PORT"):
    gba.Emu.__init__.__defaults__ = (int(os.environ["G3_PORT"]), None)

ES.SHOTS = os.path.join(HERE, "shots")
G = json.load(open(os.path.join(WT, "data/maps/map_groups.json")))


def use_group(name):
    ES.GROUP = G["group_order"].index(name)
    ES.NUM = {f: i for i, f in enumerate(G[name])}


def flags():
    src = open(os.path.join(WT, "include/constants/flags.h")).read()
    defs = dict(re.findall(r"#define\s+(\w+)\s+([^\n/]+)", src))
    defs["SYSTEM_FLAGS"] = "0x860"      # (TRAINER_FLAGS_END + 1), as flags.h's comment says

    def ev(n, depth=0):
        v = defs[n].strip()
        v = re.sub(r"\b([A-Z_][A-Z0-9_]+)\b", lambda m: str(ev(m.group(1), depth + 1)), v)
        return eval(v)
    return lambda n: ev(n)


FL = flags()
log = ES.log
g = ES.Game(sys.argv[1])
e = g.e


def setflag(name, on=True):
    fid = FL(name)
    a = g.sb1() + 0x1270 + fid // 8
    v = e.r8(a)
    e.w8(a, v | 1 << (fid % 8) if on else v & ~(1 << (fid % 8)))


def talk(d="UP", presses=12):
    e.press(d, hold=8, after=10)        # turn to face them (they block the step)
    g.press("A", after=40)
    if not g.busy():
        g.press("A", after=40)
    seen = []
    for _ in range(presses):
        seen.append(g.text())
        if not g.busy():
            break
        g.press("A", after=40)
    return " | ".join(dict.fromkeys(s for s in seen if s))


def objects_visible(folder):
    """local ids of the active object events on the current map"""
    import struct
    base = e.sym("gObjectEvents")
    out = []
    for i in range(16):
        b = e.read(base + i * 0x24, 0x24)
        if b[0] & 1:
            x, y = struct.unpack("<hh", b[0x10:0x14])
            out.append((b[8], x - 7, y - 7))
    return out


MENU_TASKS = {e.sym(n) & ~1 for n in ("Task_HandleScrollingMultichoiceInput", "Task_HandleMultichoiceInput")}


def menu_open():
    import struct
    base = e.sym("gTasks")
    for i in range(16):
        func, active = struct.unpack("<IB", e.read(base + i * 40, 5))
        if active and func & ~1 in MENU_TASKS:
            return True
    return False


def sailor(tag):
    """the Wavebreak Sailor as Champion, Sevii unlocked: choose the Sevii Islands and read what he says (with the
    License he sets sail: Yes, so this is the last step)"""
    use_group("gMapGroup_TosaRoutesAndInteriors")
    g.warp("WavebreakTown", 5)
    ok = ES.walk_to(g, "WavebreakTown", (5, 29))      # beside him: Captain Stern stands at (5, 28)
    g.idle()
    e.press("LEFT", hold=8, after=10)
    g.press("A", after=60)
    seen = []
    for _ in range(40):
        seen.append(g.text())
        if menu_open():
            break
        g.press("A", after=40)
    g.wait(20)
    g.shot("11_sailor_menu_" + tag)
    g.press("A", after=80)          # the first destination: the Sevii Islands
    for _ in range(20):
        seen.append(g.text())
        if "Set sail" in g.text():
            g.shot("12_sailor_" + tag)
        if not g.busy():
            break
        g.press("A", after=40)
    g.idle()
    return ok, " | ".join(dict.fromkeys(x for x in seen if x))


e.frames(400)
e.press("START", after=120)
e.press("SELECT", after=500)
g.idle()

# 0  the Sailor won't take a Champion to Sevii without the License
setflag("FLAG_SYS_GAME_CLEAR")
setflag("FLAG_VOYAGE_SEVII")
ok, t = sailor("no_license")
log(ok and "Import License" in t and "Set sail" not in t, "Sailor, no License: %r" % (t[-110:],))
setflag("FLAG_SYS_GAME_CLEAR", False)

# 1  outside
use_group("gMapGroup_TosaCities")
p = g.warp("ChanguCity", 11)
g.wait(60)
g.shot("01_changu_city_hall")
log(p[2:] == (ES.GROUP, ES.NUM["ChanguCity"]), "warped to Changu City's warp 11 (City Hall's door): %s" % (p,))
g.step("UP")
g.wait(120)
g.idle()
p = g.pos()
log(p[2:] == (ES.GROUP, ES.NUM["ChanguCity_CityHall_1F"]) and p[:2] in ((10, 13), (10, 12)),
    "walked in through the door: 1F at %s" % (p[:2],))
g.shot("02_hall_1f")

# 2  the Permit desk, before the Champion
def cb2():
    return e.r32(e.sym("gMain") + 4) & ~1


OVERWORLD = e.sym("CB2_Overworld") & ~1


def to_menu(seen=None):
    """talk to the clerk and press A until her menu is up"""
    e.press("UP", hold=8, after=10)
    g.press("A", after=60)
    for _ in range(80):
        if seen is not None:
            seen.append(g.text())
        if menu_open():
            break
        g.press("A", after=40)
    g.wait(20)
    return menu_open()


ok = ES.walk_to(g, "ChanguCity_CityHall_1F", (18, 10))
print("card flag at the desk:", g.flag(FL("FLAG_CITY_HALL_KEY_CARD")))
ok = to_menu() and ok
g.shot("03_permit_menu")
g.press("A", after=60)          # Permit, the first choice
for _ in range(10):
    if cb2() != OVERWORLD:
        break
    g.wait(30)
g.wait(120)
on_card = cb2() != OVERWORLD
g.shot("04_permit_card")
for _ in range(10):
    g.press("B", after=60)
    if cb2() == OVERWORLD:
        break
g.wait(120)
back = cb2() == OVERWORLD
t = g.text()
g.idle(key="A")
p = g.pos()
log(ok and on_card and back and "order" in t and p[:2] == (18, 10),
    "Permit desk: the Permit opened %s, the field came back %s, then %r" % (on_card, back, t[:50]))

# 3  as Champion: the Import License, then "No, thanks"
setflag("FLAG_SYS_GAME_CLEAR")
seen = []
m = to_menu(seen)
log(m, "the desk's menu came up after the License")
g.press("DOWN", after=20)
g.press("A", after=60)
for _ in range(10):
    seen.append(g.text())
    if not g.busy():
        break
    g.press("A", after=40)
t = " | ".join(dict.fromkeys(x for x in seen if x))
g.shot("05_import_license")
log("Import License" in t and "Wavebreak" in t and "Come back any time" in t and not g.busy(),
    "Champion at the Permit desk: %r" % (t[-160:],))

# 4  stairs
ok1 = ES.walk_to(g, "ChanguCity_CityHall_1F", (2, 2))
log(ok1, "walked across the hall to the stairs")
g.step("UP")
g.wait(120)
g.idle()
p = g.pos()
log(p[2:] == (ES.GROUP, ES.NUM["ChanguCity_CityHall_2F"]), "1F stairs -> 2F at %s" % (p[:2],))
g.shot("06_chamber_2f")
ES.walk_to(g, "ChanguCity_CityHall_2F", (17, 2))
g.step("UP")
g.wait(120)
g.idle()
p = g.pos()
log(p[2:] == (ES.GROUP, ES.NUM["ChanguCity_CityHall_3F"]), "2F stairs -> 3F at %s (no dinner yet)" % (p[:2],))
n0 = g.flag(1)      # FLAG_TEMP_1 hides the guests
g.shot("07_function_room_empty")
log(n0 == 1, "3F before Larry's Badge: the guests are hidden (FLAG_TEMP_1 = %d)" % n0)

# 5  the dinner
print("card flag before the dinner:", g.flag(FL("FLAG_CITY_HALL_KEY_CARD")), "badge 7 id", hex(FL("FLAG_BADGE07_GET")))
setflag("FLAG_BADGE07_GET")
p = g.warp("ChanguCity_CityHall_3F", 0)
g.wait(60)
n1 = g.flag(1)
g.shot("08_dinner")
log(n1 == 0 and g.flag(2) == 0, "after Larry's Badge the dinner is on and the card is out (FLAG_TEMP_1 %d, FLAG_TEMP_2 %d)" % (
    n1, g.flag(2)))
ok = ES.walk_to(g, "ChanguCity_CityHall_3F", (17, 4))
t = talk("UP", presses=10)
g.shot("09_key_card")
g.idle(key="B")
log(ok and g.flag(FL("FLAG_CITY_HALL_KEY_CARD")), "the key card by the basins: walked %s, flag %d, %r" % (
    ok, g.flag(FL("FLAG_CITY_HALL_KEY_CARD")), t[:80]))
ok = ES.walk_to(g, "ChanguCity_CityHall_3F", (16, 6))
g.idle()
print("at the patron:", g.pos(), objects_visible("ChanguCity_CityHall_3F"))
t = talk("UP")
g.shot("09b_patron")
g.idle(key="B")
log(ok and "washing" in t, "the patron by the basins: %r" % (t[:60],))

# 6  the dinner's over
p = g.warp("ChanguCity_CityHall_3F", 0)
g.wait(60)
n2 = g.flag(1)
log(n2 == 1 and g.flag(2) == 1, "after the card, the room is empty again (FLAG_TEMP_1 %d, FLAG_TEMP_2 %d)" % (n2, g.flag(2)))

# 7  the casino's side door
setflag("FLAG_CHANGU_TOWER_MATT_DEFEATED")
use_group([k for k in G["group_order"] if "JuranCity" in G[k]][0])
p = g.warp("JuranCity", 1)
g.wait(60)
objs = objects_visible("JuranCity")
guards = [o for o in objs if o[1:] in ((47, 19), (48, 19))]
g.shot("10_juran_side_door")
log(not guards, "Juran: the side door's guards are gone with the City Hall card and Matt beaten: %s" % (guards,))

# 8  the Sailor, with the License
ok, t = sailor("license")
g.wait(600)
p = g.pos()
use_group("gMapGroup_Sevii")
log(ok and "Set sail for Sevii" in t and "Import License" not in t and p[2:] == (ES.GROUP, ES.NUM["OneIsland_Harbor"]),
    "Sailor, with the License: %r, landed at %s" % (t[-60:], p))

print("\n%d of %d passed" % (sum(ok for ok, _ in ES.RESULTS), len(ES.RESULTS)))
g.e.close()
