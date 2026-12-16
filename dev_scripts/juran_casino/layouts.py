"""The casino's real rooms: what stands where, what's solid, who fights and how far they see. The mockups and the maps both come
from here. python layouts.py <folder> checks the rooms and draws the layout sheets"""
import os
import sys
from collections import deque

from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scene  # noqa: E402
import art_depth  # noqa: E402
from scene import Room, font  # noqa: E402

scene.ART[0] = art_depth
P = "people/"
GRUNT_M, GRUNT_F = P + "team_aqua/aqua_member_m", P + "team_aqua/aqua_member_f"
SHELLY = GRUNT_F                                              # as in the Night Safari: the game has no overworld sprite of her own
SUIT, PUNTER, YOU, LEE, PAK = P + "executive", P + "gentleman", P + "brendan/walking", P + "hotelier", P + "banker"
# Who works here once it's honest. The game's worker_m and worker_f are FireRed's, and a map with either in it crashes
PORTER, CLERK, COOK, OFFICE, TELLER, MANAGER = (P + n for n in ("port_worker", "clerk", "cook", "devon_employee", "woman_4", "woman_5"))
FACE = {"down": (0, False), "up": (1, False), "left": (2, False), "right": (2, True)}
STEP = {"down": (0, 1), "up": (0, -1), "left": (-1, 0), "right": (1, 0)}

# The rows of a piece nobody can stand on. The others are drawn over whoever walks behind it
SOLID_ROWS = dict(crate=(1,), crate_plain=(1,), meowth=(1,), safe=(1,))
BANK = [[0, 0x224, 0x225, 0]] + [[0x226, 0x22C, 0x22D, 0x227]] * 3 + [[0x226, 0x234, 0x235, 0x227]]
SEATS = {0x226, 0x227}                                         # of the bank of machines. They're for sitting on
ROULETTE = [[0x222, 0x223], [0x22A, 0x22B], [0x232, 0x233]]


class Plan:
    def __init__(self, name, w, h, steel=False):
        self.name, self.w, self.h, self.steel = name, w, h, steel
        self.pieces, self.rugs, self.vanilla, self.people, self.doors, self.marks = [], [], [], [], [], []
        self.open = set()                                        # cells of a wall piece that lead somewhere

    def add(self, name, x, y, **k):
        self.pieces.append((name, x, y, k))

    def rug(self, x, y, w, h):
        self.rugs.append((x, y, w, h))

    def rope(self, x, y, n):
        for i in range(n):
            self.add("rope", x + i, y, to="r" if i == 0 else "l" if i == n - 1 else "-")

    def who(self, gfx, x, y, face="down", fight=None, sees=0, label=None):
        self.people.append(dict(gfx=gfx, x=x, y=y, face=face, fight=fight, sees=sees, label=label))

    def door(self, cells, text):
        """where a warp is"""
        self.doors.append((cells, text))
        self.open |= set(cells)

    def solid(self):
        s = {(x, y) for x in range(self.w) for y in (0, 1)}
        for name, x, y, k in self.pieces:
            a = art_depth.PIECES[name](**k)
            for j in SOLID_ROWS.get(name, range(a.h // 16)):
                s |= {(x + i, y + j) for i in range(a.w // 16)}
        for rows, x, y in self.vanilla:
            s |= {(x + i, y + j) for j, r in enumerate(rows) for i, n in enumerate(r) if n and n not in SEATS}
        return s - self.open

    def reach(self, start, shut=()):
        s = self.solid() | {(p["x"], p["y"]) for p in self.people} | set(shut)
        seen, q = {start: None}, deque([start])
        while q:
            c = q.popleft()
            for i, j in STEP.values():
                n = c[0] + i, c[1] + j
                if 0 <= n[0] < self.w and 0 <= n[1] < self.h and n not in s and n not in seen:
                    seen[n] = c
                    q.append(n)
        return seen

    def sight(self, p):
        s, out = self.solid() | {(q["x"], q["y"]) for q in self.people if q is not p}, []
        i, j = STEP[p["face"]]
        for k in range(1, p["sees"] + 1):
            c = p["x"] + i * k, p["y"] + j * k
            if c in s or not (0 <= c[0] < self.w and 0 <= c[1] < self.h):
                break
            out.append(c)
        return out

    def room(self, people=True):
        r = Room(self.w, self.h, "night", steel=self.steel)
        for x, y, w, h in self.rugs:
            r.lay("rug", x, y, w=w, h=h)
        for rows, x, y in self.vanilla:
            r.vanilla(rows, x, y)
        for name, x, y, k in self.pieces:
            r.add(name, x, y, **k)
        for p in self.people if people else ():
            f, flip = FACE[p["face"]]
            r.person(p["gfx"], f, p["x"], p["y"], flip)
        return r


# ------------------------------------------------------------------ 1. the secret floor
def floor(after=False):
    """28 x 18. In by the side door at the bottom left, out by the curtain at the top right. The rug is the hotel's front doors, which
    are bolted until it reopens"""
    p = Plan("The secret floor", 28, 18)
    p.rug(12, 12, 4, 6), p.rug(2, 15, 3, 3)
    p.add("bar_shelf", 1, 0), p.add("bar_shelf", 4, 0), p.add("bar", 1, 3, right=False), p.add("bar", 4, 3, left=False)
    for x in (1, 3, 5):
        p.add("stool", x, 4)
    p.add("spade", 8, 0), p.add("heart", 9, 0), p.add("jackpot", 10, 0), p.add("club", 14, 0), p.add("diamond", 15, 0)
    for i, x in enumerate(range(9, 15)):
        p.add("slot_win" if i == 4 else "slot_on", x, 1)
    for x in (10, 12, 13):
        p.add("stool", x, 3)
    p.add("cashier_back", 17, 0), p.add("cashier", 17, 0), p.add("meowth", 16, 2), p.add("meowth", 22, 2)
    p.add("curtain", 24, 0)
    p.vanilla += [(BANK, 2, 7), (ROULETTE, 8, 7)]
    p.add("wheel", 13, 6), p.add("liars" if after else "dice", 17, 7), p.add("poker", 22, 10), p.add("blackjack", 17, 12), p.add("blackjack", 22, 14)
    p.rope(8, 14, 4), p.rope(16, 16, 4), p.rope(23, 4, 2), p.rope(26, 4, 2)
    if not after:
        p.rope(12, 11, 4)
        for y in range(14, 18):                                  # fences off the side door
            p.add("rope", 6, y, to="d" if y == 14 else "u" if y == 17 else "|")
    p.door([(2, 17), (3, 17), (4, 17)], "IN: side door"), p.door([(13, 17), (14, 17)], "Front doors: bolted" if not after else "IN: front doors")
    p.door([(25, 1)], "Curtain")
    p.who(PUNTER, 2, 2), p.who(PUNTER, 18, 2), p.who(PUNTER, 20, 2)
    if after:                                                    # phase T3 fills these in: docs/orchid/juran_casino_games.md
        p.who(P + "expert_m", 14, 11)
        p.marks += [(18, 5, "coins | prizes"), (17, 9, "liar's dice"), (17, 14, "blackjack"), (22, 16, "blackjack"), (13, 9, "wheel"), (15, 11, "old man")]
        p.who(PUNTER, 21, 11, "right"), p.who(PUNTER, 2, 9, "right"), p.who(COOK, 7, 4)
        # Who runs the games stands behind them and looks down at the player. No more than fifteen can be on this floor at once: these
        # four, the barman, two cashiers, two guests, the old man, the kitchen's buyer, the player and whoever follows them make 13
        p.who(P + "contest_judge", 18, 6), p.who(PUNTER, 15, 8), p.who(PUNTER, 18, 11), p.who(PUNTER, 23, 13)
        return p
    p.who(PUNTER, 13, 3, "up"), p.who(PUNTER, 2, 9, "right"), p.who(PUNTER, 18, 9, "up"), p.who(PUNTER, 23, 12, "up"), p.who(PUNTER, 18, 14, "up")
    if not after:
        p.who(GRUNT_M, 6, 13, "left", 1, 6), p.who(SUIT, 23, 2, "right", 2, 4)
    return p


# ------------------------------------------------------------------ 2. the rigged machines
MACHINES = [(x, y) for y in (3, 8) for x in (3, 4, 5, 6, 8, 9, 10, 11)]
OFF = {(5, 8), (10, 8)}


def rigged(after=False, win=(2, 6, 9)):
    """17 x 14. All sixteen machines are on the screen from the middle aisle"""
    p = Plan("The rigged machines", 17, 14)
    p.rug(2, 11, 3, 3)
    p.add("diamond", 4, 0), p.add("spade", 5, 0), p.add("jackpot", 6, 0), p.add("heart", 10, 0), p.add("club", 11, 0), p.add("doors", 13, 0)
    for i, (x, y) in enumerate(MACHINES):
        p.add("slot_off" if (x, y) in OFF else "slot_win" if i in win else "slot_on", x, y)
    p.door([(2, 13), (3, 13), (4, 13)], "IN"), p.door([(13, 1), (14, 1)], "Locked doors" if not after else "Doors")
    if not after:
        p.who(GRUNT_F, 9, 12, "left", 3, 6), p.who(SUIT, 2, 6, "right", 4, 5), p.who(GRUNT_M, 16, 2, "left", 5, 4)
    else:
        p.who(PORTER, 10, 10, "up"), p.who(OFFICE, 7, 6)          # one's mending a machine
        return p
    p.marks.append((MACHINES[6][0], MACHINES[6][1], "wired to the lock"))
    return p


# ------------------------------------------------------------------ 3. the stores
MAZE = """
........................
........................
....#....#....#....#....
....#....#....#....#....
.........#.........#....
.........#..............
##..#######..###########
....#....#....#.........
....#....#....#.........
.........#....#.........
..............#.........
#####..#############..##
....#....#....#.........
....#....#....#....#....
...................#....
...................#....
"""
CAGED = ((0, 1, "glimmet"), (5, 1, "komala"), (15, 1, "sinistea"), (20, 6, "tadbulb"))
LEDGER = (16, 7)


def stores(after=False):
    """24 x 16. The way through is up the left of the middle. The ledger is at the end of the other way, and has the doors' number on it"""
    p = Plan("The stores", 24, 16, steel=True)
    rows = MAZE.split()
    hidden = {(x + i, y + j) for x, y, _ in CAGED for i in range(3) for j in range(3)}
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c == "#" and (x, y) not in hidden:
                p.add("crate" if (x * 3 + y * 5) % 4 else "crate_plain", x, y - 1)
    for x, y, n in CAGED:
        p.add("cage_back", x, y), p.add("cage", x, y), () if after else p.who(f"graphics/pokemon/{n}/overworld", x + 1, y + 2)
    p.add("cage_empty", 1, 12), p.add("doors", 21, 0)
    p.add("crate_plain", LEDGER[0], LEDGER[1] - 1)
    p.door([(11, 15), (12, 15)], "IN"), p.door([(21, 1), (22, 1)], "Doors: need a number" if not after else "Doors")
    if not after:
        p.who(GRUNT_M, 7, 7, "down", 6, 4), p.who(GRUNT_F, 23, 12, "left", 7, 3), p.who(SUIT, 23, 5, "left", 8, 3)  # any farther and they'd come and stand in the only gap
    else:
        p.who(PORTER, 10, 13), p.who(CLERK, 22, 4), p.who(COOK, 16, 8, "up")
        return p
    p.marks.append((LEDGER[0], LEDGER[1], "the ledger"))
    return p


# ------------------------------------------------------------------ 4. the counting room
def counting(after=False):
    """17 x 12. The vault door is the way to the office"""
    p = Plan("The counting room", 17, 12, steel=True)
    p.add("monitors", 1, 0), p.add("vault", 7, 0), p.add("plans", 11, 0)
    for x in (12, 13, 14):
        p.add("safe", x, 1)
    p.add("money", 1, 4), p.add("money", 13, 4), p.add("money", 1, 8), p.add("money", 13, 8)
    for x, y in ((0, 8), (0, 9), (16, 8), (16, 9)):
        p.add("crate_plain" if y == 8 else "crate", x, y - 1)
    p.door([(7, 11), (8, 11), (9, 11)], "IN"), p.door([(8, 2)], "Vault door" if not after else "Vault door: open")
    if not after:
        p.who(PAK, 4, 8, "right", 9, 8), p.who(SHELLY, 8, 4, "down", 10, 0)
    else:
        p.who(OFFICE, 4, 5, "left"), p.who(TELLER, 12, 9, "right")
    return p


# ------------------------------------------------------------------ 5. the office
def office(after=False):
    p = Plan("The office", 15, 12)
    p.rug(4, 4, 7, 8)
    p.add("aquarium", 1, 1), p.add("portrait", 5, 0), p.add("plans", 6, 0), p.add("portrait", 9, 0), p.add("monitors", 11, 0)  # he can see every room from here
    p.add("meowth", 4, 1), p.add("meowth", 10, 1), p.add("chair", 7, 2), p.add("desk", 5, 4)
    p.add("safe", 13, 4), p.add("chair", 1, 6), p.add("stool", 2, 8)
    p.door([(6, 11), (7, 11), (8, 11)], "IN")
    if not after:
        p.who(LEE, 7, 3, "down", 11, 0)
    else:
        p.who(MANAGER, 7, 3)
    return p


ROOMS = (floor, rigged, stores, counting, office)


# ------------------------------------------------------------------ the sheets
BG, INK, SOFT, FIGHT, WAY = (30, 28, 44), (255, 255, 255), (190, 186, 214), (222, 57, 57), (66, 197, 123)


def marked(p, sc=3):
    """the room with the fights, what they see and the doors drawn over it"""
    im = p.room().done(sc).convert("RGBA")
    over = Image.new("RGBA", im.size)
    d = ImageDraw.Draw(over)
    c = 16 * sc
    for q in p.people:
        for x, y in p.sight(q):
            d.rectangle((x * c + 4, y * c + 4, x * c + c - 5, y * c + c - 5), fill=FIGHT + (95,))
    for cells, _ in p.doors:
        xs, ys = [x for x, _ in cells], [y for _, y in cells]
        d.rectangle((min(xs) * c, min(ys) * c, max(xs) * c + c - 1, max(ys) * c + c - 1), outline=WAY + (255,), width=4)
    im.alpha_composite(over)
    d = ImageDraw.Draw(im)

    def tag(x, y, text, fill):
        w = d.textlength(text, font=font(16, True))
        x = min(max(4, x), im.width - w - 12)
        d.rounded_rectangle((x, y, x + w + 10, y + 22), 5, fill=fill), d.text((x + 5, y + 2), text, INK, font(16, True))
    for cells, text in p.doors:
        x, y = cells[0]
        tag(x * c if y != 2 else (x + 2) * c, y * c - 24 if y > 3 else y * c + c + 2 if y == 1 else y * c, text, (24, 110, 66))
    for x, y, text in p.marks if p.name != "The secret floor" else ():
        d.rectangle((x * c, (y - (p.name == "The stores")) * c, x * c + c - 1, (y + 1) * c + (0 if p.name == "The stores" else c) - 1), outline=(255, 214, 66), width=4)
        tag(x * c, (y + (2 if p.name != "The stores" else 1)) * c + 2, text, (150, 100, 0))
    for x, y, text in p.marks if p.name == "The secret floor" else ():
        tag(x * c, y * c + 4, text, (150, 100, 0))
    for q in p.people:
        if q["fight"]:
            x, y = min(q["x"] * c + c - 10, im.width - 30), q["y"] * c - 22
            d.ellipse((x, y, x + 28, y + 28), fill=FIGHT, outline=INK, width=2)
            t = str(q["fight"])
            d.text((x + 14 - d.textlength(t, font=font(17, True)) / 2, y + 4), t, INK, font(17, True))
    return im.convert("RGB")


def check():
    """every fight, cage and door can be got to, and what can't be skipped"""
    for p in [f(after) for after in (False, True) for f in ROOMS]:
        start = (p.doors[0][0][1 if len(p.doors[0][0]) > 2 else 0])
        got = p.reach(start)
        s = p.solid()
        for q in p.people:
            at = {(q["x"] + i, q["y"] + j) for i, j in STEP.values()} | ({(q["x"], q["y"] + 2)} if "people" in q["gfx"] else set())
            if not at & set(got):
                print("  nobody can get to", p.name, q["gfx"], q["x"], q["y"])
            assert (q["x"], q["y"]) not in s or "people" not in q["gfx"] or p.name in ("The secret floor", "The office"), (p.name, q)
        for cells, text in p.doors:
            if not set(cells) & set(got):
                print("  shut off:", p.name, text)
        if p.name == "The stores" and not {(LEDGER[0] + i, LEDGER[1] + j) for i, j in STEP.values()} & set(got):
            print("  shut off:", p.name, "the ledger")
        out = p.doors[-1][0][0]
        for q in p.people:                                       # can a fight be walked round?
            if q["fight"] and q["sees"] and out in got:
                print(" ", p.name, q["fight"], "must fight" if out not in p.reach(start, p.sight(q)) else "can be dodged")
    for name, rooms in (("casino set", [floor(), floor(True), rigged()]), ("back room set", [stores(), counting(), office()])):
        print(name, scene.room_cost([r.room(False) for r in rooms]))


FIGHTS = ("Torrent grunt, side door", "Man in a suit, curtain", "Torrent grunt, way in", "Man in a suit, middle aisle", "Torrent grunt, locked doors", "Torrent grunt, main way", "Torrent grunt, ledger's way",
          "Man in a suit, doors", "Tycoon Pak", "Shelly, then she walks out", "Tycoon Lee")


def all_rooms(out, after=False):
    ims = {f.__name__: marked(f(after), 2) for f in ROOMS}
    where = dict(floor=(24, 130), stores=(944, 130), rigged=(24, 770), counting=(592, 770), office=(1160, 770))
    im = Image.new("RGB", (1736, 1290), BG)
    d = ImageDraw.Draw(im)
    d.text((24, 16), "The back rooms: " + ("after it reopens" if after else "the real layouts"), INK, font(32, True))
    d.text((24, 56), "The same rooms, open to anybody, with ordinary staff in them. The cages are empty, and every door is open" if after else "Red numbers are battles, and the red squares are what they can see. Green boxes are ways in and out. The rooms run in order, 1 to 5", SOFT, font(18))
    for n, f in enumerate(ROOMS):
        x, y = where[f.__name__]
        p = f(after)
        d.text((x, y - 28), f"{n + 1}. {p.name}", INK, font(20, True))
        im.paste(ims[f.__name__], (x, y))
    for i, t in enumerate(() if after else FIGHTS):
        x, y = 1160 + 290 * (i // 6), 1170 + i % 6 * 19
        d.text((x, y), f"{i + 1}  {t}", SOFT, font(15))
    im.save(out)


if __name__ == "__main__":
    check()
    all_rooms(os.path.join(sys.argv[1], "1_layouts.png"))
    all_rooms(os.path.join(sys.argv[1], "3_reopened_back_rooms.png"), True)
    import mockups
    mockups.sheet("The same floor, reopened", "The gold labels are the games being made in phase T3. The ropes and the goons are gone, and the curtain is open to anybody", [("", marked(floor(True), 3))], os.path.join(sys.argv[1], "2_reopened.png"), 1)
