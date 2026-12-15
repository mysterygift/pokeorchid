"""Own sprites for the Gym Leaders that still borrow a trainer class's: a battle sprite (64x64) and an overworld sheet
(9 frames of 16x32) each. Like Marina (dev_scripts/corral_gym/marina.py, whose helpers this uses): a vanilla body, recoloured,
with the gear drawn on top.   leaders.py [folder with the emulator's marina_battle.png and home.png]
Writes out/<name>_{front,ow}.png (indexed, at most 15 colours) and out/leaders.png. Nothing in graphics/ is touched."""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "corral_gym"))
sys.dont_write_bytecode = True
from marina import F, O, load, put, remap, rgba, stamp, without  # noqa: E402

OUT = os.path.join(HERE, "out")
SKIN = {"a": "ffdecd", "b": "eeb494", "c": "c58b6a", "d": "624139"}
TAN = {"a": "f6cd9c", "b": "d59c73", "c": "ac7352", "d": "523929"}
WX = {"w": "ffffff", "x": "000000"}
PAL = {
    "hana": {**SKIN, **WX, "Y": "ffe68b", "Z": "cda452", "G": "a4de73", "g": "62ac52", "n": "397341", "r": "cd6a52", "R": "7b3941", "s": "7bacde", "S": "41628b"},
    "meru": {**TAN, **WX, "h": "6a6a83", "H": "414152", "k": "292931", "t": "ff6252", "T": "c53141", "n": "7b2039", "y": "ffd54a", "Y": "cd8b29", "g": "bdc5d5"},
    "tork": {**TAN, **WX, "Y": "e6c57b", "Z": "b4945a", "z": "7b6239", "o": "ffa452", "O": "d56a31", "m": "6a835a", "M": "415239", "s": "b4c5d5", "S": "7b8ba4"},
    "mo": {**TAN, **WX, "Y": "ffe65a", "Z": "deac31", "z": "8b6a29", "s": "628bc5", "S": "41629c", "D": "293962", "g": "cdd5de", "G": "8b949c"},
    "larry": {**SKIN, **WX, "h": "5a5a6a", "k": "292931", "s": "949ca4", "S": "6a737b", "D": "414a52", "g": "cdd5de", "t": "5a8bbd", "T": "314a7b"},
    "frea": {**SKIN, **WX, "i": "cdeeff", "I": "83c5ee", "J": "4a83bd", "h": "ffe694", "H": "deac5a", "k": "8b5a39", "S": "5a5a83", "D": "31314a", "g": "bdcdde"},
}
FLESH = {"1": "a", "2": "b", "3": "c", "4": "d"}


def line(c, rows, x0, x1, what, into):
    """recolours a band of what is there"""
    for y in rows:
        for x in range(x0, x1 + 1):
            if c[y][x] in what:
                c[y][x] = into[what.index(c[y][x])] if len(into) == len(what) and len(into) > 1 else into


# ---------------------------------------------------------------- Hana: gardener (Pokémon Breeder F + Orchidist)
def hana():
    c = load(F + "pokemon_breeder_f.png")
    stamp(c, 40, 8, ["______"] * 5), stamp(c, 24, 3, ["_" * 22] * 5)

    def f(x, y, v):
        if v in FLESH:
            return "g" if 32 <= y <= 41 and v in "1" and 26 <= x <= 37 else "d" if y < 12 and v == "4" else FLESH[v]
        if 14 <= y <= 21 and v in "56a":
            return "c" if 28 <= x <= 35 else "R"
        if y <= 13 and v in "567a":
            return {"7": "Y", "5": "Y", "a": "Z", "6": "Z"}[v]
        if 32 <= y <= 41 and v in "e7":
            return "g"
        if v in "567a":
            return {"7": "G", "5": "g", "a": "n", "6": "n"}[v]
        if v in "8bcd":
            return ({"b": "r", "d": "r", "c": "R", "8": "R"} if y <= 22 else {"b": "s", "d": "S", "c": "S", "8": "x"})[v]
        return {"9": "w", "e": "w", "f": "x"}[v]
    remap(c, f)
    stamp(c, 27, 3, ["...dddddd...", ".ddYYYYZZdd.", ".dYYYYYYZZd.", "dYYYYYYYYZZd", "dYYYYYYYYZZd"])
    stamp(c, 21, 8, ["......dYYYYYYYYYYZd.......",                              # the straw hat's ribbon and brim
                     "...ddddGGggggggggnddddd...",
                     ".ddYYYYggggggggnnnYYYZZdd.",
                     "dYYYYYYYYYYYYYYYYYYZZZZZZd",
                     ".ddZZZZYYYYYYYYYZZZZZZdd..",
                     "...dddddZZZZZZZZZdddd....."])
    stamp(c, 28, 33, [".w.w.", "wwwww", ".wYw.", "wwwww", ".w.w."])            # the apron's flower
    stamp(c, 48, 26, ["...xx.......",                                          # the watering can
                      "..x..x......",
                      ".x....x...xx",
                      "xxxxxxxx.xsS",
                      "xswsssSxxsSx",
                      "xswsssSxSSx.",
                      "xsssssSSSx..",
                      "xssssSSxx...",
                      "xssSSSSx....",
                      "xxxxxxxx...."], behind=False)
    stamp(c, 52, 25, [["b", "b", "c"], ["b", "c", "d"]])
    stamp(c, 60, 31, ["s..", "..s", "...", ".s."])
    return c


def hana_ow(f, face, dy):
    def m(x, y, v):
        y -= dy
        if y <= 15:
            return {"7": "d", "5": "Y", "6": "Z", "d": "g", "b": "G", "c": "g", "1": "a"}.get(v, "x")
        if v in "1234":
            return FLESH[v]
        if y <= 21:
            return {"7": "R", "5": "r", "6": "R", "d": "R"}.get(v, "x")
        return {"8": "G", "9": "g", "a": "n", "5": "w", "6": "w", "7": "d", "d": "n"}.get(v, "x")
    remap(f, m)
    line(f, range(16 + dy, 21 + dy), 4, 11, "R", "r") if face == "up" else None
    for y in (26, 27, 28):                                                     # jeans below the apron
        line(f, [y + dy], 0, 15, "Ggn", "ssS")
    if face == "down":
        stamp(f, 6, 24 + dy, ["gwwg", "gYYg"])


# ---------------------------------------------------------------- Meru: muay thai (Brawly + Black Belt on the Swimmer's body)
def meru():
    c = load(F + "leader_brawly.png")

    def f(x, y, v):
        if y >= 53:
            if v in "1234" and y <= 55:
                return {"1": "w", "2": "w", "3": "g", "4": "x"}[v]               # ankle wraps
            return {"1": "a", "2": "b", "3": "c", "4": "d", "f": "x", "8": "a", "c": "b", "d": "b", "b": "b"}.get(v, "b")
        if v in "1234":
            return FLESH[v]
        if y >= 36 and v in "5678":
            if y >= 47:
                return {"5": "y", "6": "y", "7": "Y", "8": "Y"}[v]
            return {"5": "t", "6": "t", "7": "T", "8": "n"}[v]
        if v in "5678":
            return {"5": "h", "6": "H", "7": "k", "8": "k"}[v] if y <= 23 and 20 < x < 45 else "T"
        if v in "cd":
            return {"c": "a", "d": "b"}[v]
        if v in "9eb":
            return "a" if 22 <= x <= 42 else {"9": "T", "e": "t", "b": "T"}[v]
        if v == "f" and 20 <= y <= 23 and 28 <= x <= 36:
            return "c"                                                          # the neck, not a beard
        return {"f": "x", "a": "t"}[v]
    remap(c, f)
    stamp(c, 28, 20, ["dcc", "dcc"])                                           # a clean jaw
    stamp(c, 31, 26, ["....c......", "...cc......", "bbcccbbbbb.", "...c.......", "....c......", ".c..c..c...", "....c......", ".c..c..c...", "....c......"])
    stamp(c, 29, 35, ["yyyyyyyyyyyy", "YyyyyYyyyyYY"])
    stamp(c, 24, 9, ["xTtTTtTTtTx........", "xttyttyttyttyttyttx", ".xxTtTTtTTtTTtTTTx."])
    stamp(c, 42, 11, ["xxxx.", "xtTTx", ".xttTx", ".xxtTx", "..xtx.", "...x.."])
    return c


def meru_ow_sheet():
    head, body = load(O + "black_belt.png"), load(O + "swimmer_m_land.png")
    out = [["."] * 144 for _ in range(32)]
    for k in range(9):
        dy, face = 0 if k < 3 else 1, "down" if k in (0, 3, 4) else "up" if k in (1, 5, 6) else "side"
        h, b = [r[k * 16:k * 16 + 16] for r in head], [r[k * 16:k * 16 + 16] for r in body]
        remap(h, lambda x, y, v: ("H" if face == "up" and 4 <= x <= 11 and v in "1234" else FLESH.get(v)) or {"b": "h", "c": "h", "d": "H", "f": "x" if 18 <= y - dy <= 19 else "k", "6": "k"}.get(v, "x"))

        def m(x, y, v):
            y -= dy
            if v in "1234":
                return FLESH[v]
            if v == "d":
                return "y" if y <= 26 else "t"
            if v == "f" and y in (22, 23) and 4 <= x <= 11 and face == "down":
                return "c"
            return "k" if v in "567" else "n" if v == "f" and 26 <= y <= 28 else "x"
        remap(b, m)
        f = [h[y] if y <= 20 + dy else b[y] for y in range(32)]
        if face == "down":
            stamp(f, 3, 15 + dy, ["tytTtTtyt.", "Tx......xT"][:1])
        elif face == "up":
            stamp(f, 2, 15 + dy, ["TtttyytttT"]), stamp(f, 7, 16 + dy, ["tT", "tT", ".T"])
        else:
            stamp(f, 2, 15 + dy, ["tyttyttyttT"]), stamp(f, 12, 16 + dy, ["tT", ".t", ".T"])
        for y in range(32):
            out[y][k * 16:k * 16 + 16] = f[y]
    return out


# ---------------------------------------------------------------- Tork: fisherman (Hiker)
def tork():
    c = load(F + "hiker.png")
    stamp(c, 41, 1, ["_______"] * 2), stamp(c, 42, 3, ["______", "______", "_____", "____"])

    def f(x, y, v):
        if v in FLESH:
            return FLESH[v]
        if v in "56":
            return ({"5": "o", "6": "O"} if y <= 40 else {"5": "m", "6": "M"})[v]
        if v in "cd":
            return {"c": "w", "d": "s"}[v] if y >= 18 else "c"
        if v in "9a":
            return {"9": "s", "a": "S"}[v]
        if y >= 44 and x >= 21 and v in "78b":
            return {"7": "m", "8": "m", "b": "M"}[v]
        return {"7": "Y", "8": "Z", "b": "z", "e": "w", "f": "x"}[v]
    remap(c, f)
    stamp(c, 40, 4, ["Zzd.", "Zzzd", "zzd.", "zd.."])
    stamp(c, 33, 4, ["ow", "Oo"]), stamp(c, 37, 5, ["wo", "oO"])               # flies in the hat
    for y in range(40, 64):                                                    # the Hiker's stick
        for x in range(16, 21):
            if c[y][x] in "adYZz" and (y >= 44 or c[y][x] == "a"):
                c[y][x] = "."
        if 44 <= y <= 59 and c[y][21] != ".":
            c[y][20] = "x" if y >= 52 else "d"
    hold = [r[16:26] for r in c[31:38]]
    for k in range(47):                                                        # the rod, from the butt to the tip
        y, x = 47 - k, 23 - round(k * 19 / 46)
        stamp(c, x - 1, y, ["dYZd" if k < 12 else "dYd" if k < 30 else ".Yd" if k < 40 else ".Z"])
    stamp(c, 23, 38, [".xx.", "xwsx", "xsSx", ".xx."])                         # the reel
    stamp(c, 16, 31, ["".join(r) for r in hold])                               # the hand closes over it
    for y in range(2, 44):
        stamp(c, 3, y, ["s"], behind=True)
    stamp(c, 1, 44, [".ddd.", "dwwsd", "doooOd"[:5], "doOOd", ".ddd."])        # the float
    return c


def tork_ow(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v in FLESH:
            return FLESH[v]
        if y <= 17 and v in "567":
            return {"5": "Y", "6": "Z", "7": "z"}[v]
        if v in "89a":
            return {"8": "o", "9": "O", "a": "d"}[v]
        if v in "bcd":
            return ({"b": "m", "c": "m", "d": "M"} if y >= 25 else {"b": "z", "c": "z", "d": "d"})[v]
        return "x" if v == "f" else "w"
    remap(f, m)
    stamp(f, 3 if face != "side" else 8, 13 + dy, ["ow"])                       # the fly in the hat
    if face == "down":
        stamp(f, 5, 22 + dy, ["swwwws"])
        stamp(f, 14, 3 + dy, [".Z"] * 8 + ["Y."] * 12 + ["z."] * 6), stamp(f, 13, 26 + dy, ["ws"])
    elif face == "up":
        stamp(f, 4, 22 + dy, [".zzzzzz.", "zYYYYYYz", "zZYZYZYz", "zYZYZYZz", ".zzzzzz."])   # the creel
        stamp(f, 0, 3 + dy, ["Z."] * 8 + [".Y"] * 12 + [".z"] * 6)
    else:
        for k in range(20):
            stamp(f, 5 - round(k * 5 / 19), 24 + dy - k, ["z" if k < 4 else "Y" if k < 14 else "Z"])
        stamp(f, 0, 6 + dy, ["s"] * 15), stamp(f, 0, 21 + dy, ["w", "o", "O"])
        stamp(f, 4, 23 + dy, ["bb", "cc"])


# ---------------------------------------------------------------- Mo: grid engineer (Engineer + Construction Worker)
def mo():
    c = load(F + "engineer_frlg.png")

    def f(x, y, v):
        if v in "2345":
            return {"2": "a", "3": "b", "4": "c", "5": "d"}[v]
        if y <= 12 and 22 <= x <= 41 and v in "defa":
            return {"d": "Y", "e": "Z", "f": "z", "a": "z"}[v]
        if v in "defa":
            return {"d": "s", "e": "S", "f": "D", "a": "D"}[v]
        if v in "bc":
            return {"b": "Y", "c": "Z"}[v]
        return {"1": "x", "6": "D", "7": "w", "8": "g", "9": "G"}[v]
    remap(c, f)
    line(c, (27, 28), 25, 39, "sSD", "YYZ"), line(c, (47, 48), 16, 46, "sSD", "YYZ"), line(c, (21, 22), 13, 24, "sSD", "YYZ"), line(c, (21, 22), 40, 50, "sSD", "YYZ")
    stamp(c, 26, 16, ["gggg", "G..G"])                                         # the moustache
    stamp(c, 31, 19, ["YY", "YY", "Yz", "YY", "YY", "YY", "YY"])                # braces
    stamp(c, 44, 36, ["_" * 18] * 9)                                          # a battery instead of the toolbox
    stamp(c, 45, 34, ["....xx..xx....", "....x....x....", "....x....x....", "....x....x...."], behind=True)
    stamp(c, 45, 37, ["xxxxxxxxxxxxxx",
                      "xwYYYYYxYYYYZx",
                      "xYYYYYxxYYYZZx",
                      "xYYYYxxYYYYZZx",
                      "xYYYxxxxxYYZZx",
                      "xYYYYYxxYYYZZx",
                      "xYYYYxxYYYZZzx",
                      "xYYYYxYYYZZZzx",
                      "xZZZZZZZZZzzzx",
                      "xxxxxxxxxxxxxx"])
    for x, y in ((57, 27), (42, 30), (60, 36)):                                # sparks
        stamp(c, x, y, ["..Y", ".Y.", "YYY", ".Y.", "Y.."], behind=True)
    return c


def mo_ow(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v in "269c":
            return {"2": "a", "6": "b", "9": "c", "c": "d"}[v]
        if y <= 19 and v != "f":
            return {"1": "Y", "4": "Y", "5": "Z", "d": "Z", "7": "Z", "3": "Z", "e": "z", "b": "G"}.get(v, "x")
        return {"7": "s", "a": "S", "e": "D", "3": "Y", "8": "s", "4": "g", "1": "w", "b": "G", "d": "D", "5": "Y"}.get(v, "x")
    remap(f, m)
    stamp(f, 6, 11 + dy, ["ww"])
    if face == "down":
        stamp(f, 5, 21 + dy, ["gggggg"]), stamp(f, 5, 24 + dy, ["YssssY", "YYYYYY"])
    elif face == "side":
        stamp(f, 3, 21 + dy, ["gggG"])


# ---------------------------------------------------------------- Larry: office worker (Giovanni)
def larry():
    c = load(F + "leader_giovanni_frlg.png")
    stamp(c, 13, 12, ["_________"] * 7)

    def f(x, y, v):
        if v in FLESH:
            return FLESH[v]
        if y <= 8 and v in "bcf9":
            return {"b": "h", "c": "k", "f": "k", "9": "k"}[v]
        if v in "567":
            return "S"
        return {"b": "s", "c": "S", "9": "D", "d": "g", "a": "g", "8": "g", "e": "w", "f": "x"}[v]
    remap(c, f)
    line(c, range(22, 28), 33, 39, "g", "S")
    stamp(c, 30, 8, ["ccc", ]), stamp(c, 35, 8, ["ccc"])                        # level brows, tired eyes
    stamp(c, 31, 10, ["cc"]), stamp(c, 35, 10, ["cc"])
    stamp(c, 31, 16, ["wtTw", "wttw", ".tT.", ".tT.", ".tT.", ".tT.", ".tT.", ".tT.", "..T."])
    stamp(c, 12, 15, ["...xx...",                                              # lunch
                      "..xwwx..",
                      "..xwwgx.",
                      ".xwwwwx.",
                      ".xwwwwgx",
                      "xwxxxxgx",
                      "xwxxxxgx",
                      ".xxxxxx."])
    return c


def larry_ow(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v in FLESH:
            return FLESH[v]
        if y <= 20:
            return {"d": "k", "c": "h", "7": "k", "f": "x" if 18 <= y <= 20 and (4 < x < 11 if face == "down" else x == 5) else "k"}.get(v, "k")
        return {"c": "s", "d": "S", "b": "g", "e": "w", "7": "k"}.get(v, "x")
    remap(f, m)
    if face == "down":
        stamp(f, 7, 23 + dy, ["tT", "tT", "tT"])


# ---------------------------------------------------------------- Frea: cold store (Pokémon Ranger F)
def frea():
    c = load(F + "pokemon_ranger_f.png")
    for y in range(32, 42):                                                    # the Ranger's rope
        for x in range(18, 29 if y <= 35 else 27):
            c[y][x] = "."

    def f(x, y, v):
        legs = y >= 32 and not (y >= 45 and x <= 33)
        if v in "1234":
            if legs:
                return {"1": "S", "2": "S", "3": "D", "4": "D"}[v]
            if y >= 45:
                return "k"
            return "I" if y <= 8 else "k" if y >= 25 and x >= 44 else FLESH[v]
        if v in "bcd":
            if y >= 43:
                return "k" if y >= 45 else "D"
            return "c" if 13 <= y <= 17 and 29 <= x <= 36 else {"b": "i", "c": "I", "d": "J"}[v]
        if v == "5":
            return "D" if y >= 32 else "d"
        if v == "a":
            return "I"
        if v in "678":
            if 11 <= y <= 19 and x >= 38 or (y <= 18 and x <= 29):
                return {"6": "h", "7": "H", "8": "k"}[v]
            if y >= 45:
                return "k"
            return "k" if x >= 44 else {"6": "S", "7": "S", "8": "D"}[v]
        return {"9": "H" if y >= 45 else "g", "e": "w", "f": "x"}[v]
    remap(c, f)
    for y in range(33, 36):
        stamp(c, 28, y, ["x"])
    stamp(c, 32, 1, [".xxx.", "xwwgx", "xwwgx", "xwggx"])                      # bobble hat
    stamp(c, 26, 7, ["..gwwwwwwwwwgg..", ".gwwgwwwgwwwggg.", "gwwwwwgwwwwgwwgg", ".ggwggwwggwggg.."])
    stamp(c, 28, 18, ["..gwwgwwgg..", ".gwwwwwwwwgg.", "gwwgwwwgwwwgg", ".ggwwgwwggg.."])   # fur collar
    stamp(c, 25, 44, [".gwwgwwg.", "gwwwwwwgg", ".ggggggg."])                  # boot tops
    stamp(c, 24, 53, ["..gwwwg..", ".gwwwwgg."])
    stamp(c, 43, 26, ["gw", "wg", "ww", "gg"]), stamp(c, 20, 25, ["w", "g", "w", "g"])
    return c


def frea_ow(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v in "1234":
            return {"1": "S", "2": "S", "3": "D", "4": "D"}[v] if y >= 27 else FLESH[v]
        if y >= 28:
            return {"5": "H", "6": "k", "7": "k"}.get(v, "x")
        if v in "89" and 15 <= y <= 21:
            return {"8": "h", "9": "H"}[v]                                      # the hair by the ears
        if v in "89a":
            return {"8": "i", "9": "I", "a": "J"}[v]
        if v in "bcd":
            return ({"b": "S", "c": "S", "d": "D"} if y >= 26 else {"b": "h", "c": "h", "d": "H"} if y <= 21 else {"b": "i", "c": "I", "d": "J"})[v]
        return "w" if v == "e" else "k" if v == "f" and 15 <= y <= 21 and (x <= 3 or x >= 12 or face == "up" or face == "side" and x >= 7) else "x"
    remap(f, m)
    if face == "down":
        stamp(f, 4, 13 + dy, ["gwwwwwwg", "wwgwwgww"]), stamp(f, 4, 22 + dy, ["gwwwwwwg"])
    elif face == "up":
        stamp(f, 3, 13 + dy, ["gwwwwwwwwg", "wwgwwwgwwg"]), stamp(f, 4, 22 + dy, ["gwwwwwwg"])
    else:
        stamp(f, 2, 13 + dy, ["gwwwwwwwwg", "wwgwwgwwgg"]), stamp(f, 5, 22 + dy, ["gwwwwg"])
    stamp(f, 6, 9 + dy, [".gg.", "gwwg"])


def ow_sheet(name, fn):
    c = load(O + name + ".png", (0, 0, 144, 32))
    out = [["."] * 144 for _ in range(32)]
    for k in range(9):
        f = [r[k * 16:k * 16 + 16] for r in c]
        fn(f, "down" if k in (0, 3, 4) else "up" if k in (1, 5, 6) else "side", 0 if k < 3 else 1)
        for y in range(32):
            out[y][k * 16:k * 16 + 16] = f[y]
    return out


LEADERS = [("hana", "1 Hana", "Gardener, watering can", hana, lambda: ow_sheet("orchidist", hana_ow)),
           ("meru", "2 Meru", "Muay thai headband and shorts", meru, meru_ow_sheet),
           ("tork", "4 Tork", "Fisherman, rod, orange vest, waders", tork, lambda: ow_sheet("hiker", tork_ow)),
           ("mo", "5 Mo", "Grid engineer, hard hat, battery", mo, lambda: ow_sheet("construction_worker", mo_ow)),
           ("larry", "7 Larry", "Grey suit, tie, lunch in hand", larry, lambda: ow_sheet("giovanni", larry_ow)),
           ("frea", "8 Frea", "Cold-store parka, bobble hat", frea, lambda: ow_sheet("pokemon_ranger_f", frea_ow))]


def image(c, pal, name):
    used = [v for v in pal if any(v in r for r in c)]
    assert len(used) <= 15 and all(v == "." or v in pal for r in c for v in r), (name, len(used), {v for r in c for v in r} - set(pal))
    im = Image.new("P", (len(c[0]), len(c)))
    p = [0x73, 0xC5, 0xA4] + [int(pal[v][i:i + 2], 16) for v in used for i in (0, 2, 4)]
    im.putpalette(p + [0] * (768 - len(p)))
    im.putdata([0 if v == "." else used.index(v) + 1 for r in c for v in r])
    im.save(os.path.join(OUT, name + ".png"), bits=4)
    return im


def sheet(res, shots):
    big, small = ImageFont.load_default(34), ImageFont.load_default(21)
    CW, RH = 510, 715
    W = Image.new("RGBA", (3 * CW + 30, 2 * RH + 10), (236, 241, 240, 255))
    d = ImageDraw.Draw(W)
    battle = Image.open(os.path.join(shots, "marina_battle.png")).convert("RGBA").resize((240, 160), 0)
    at = (144, 8)
    without(battle, rgba(Image.open(F + "swimmer_f.png")), at)
    floor = Image.open(os.path.join(shots, "home.png")).convert("RGBA").resize((240, 160), 0)
    for i, (title, note, fr, ow) in enumerate(res):
        x, y = 30 + i % 3 * CW, 10 + i // 3 * RH
        fr, ow = rgba(fr), rgba(ow)
        d.text((x, y), title, font=big, fill=(30, 50, 60)), d.text((x, y + 42), note, font=small, fill=(70, 90, 100))
        d.rectangle((x, y + 78, x + 319, y + 78 + 319), fill=(150, 190, 180))
        put(W, fr, x, y + 78, 5)
        b = battle.copy()
        b.alpha_composite(fr, at)
        W.paste(b.crop((125, 4, 205, 84)).resize((152, 152), 0), (x + 328, y + 78)) if 0 else W.paste(b.crop((136, 0, 216, 80)).resize((160, 160), 0), (x + 320, y + 78))
        d.rectangle((x + 320, y + 238, x + 479, y + 397), fill=(150, 190, 180))
        put(W, ow.crop((0, 4, 16, 32)), x + 360, y + 250, 5)
        s = floor.copy()
        for f, px in ((1, 56), (0, 88), (2, 136)):
            s.alpha_composite(ow.crop((f * 16, 0, f * 16 + 16, 32)), (px, 56))
        W.paste(s.crop((48, 50, 168, 90)).resize((480, 160), 0), (x, y + 406))
        d.rectangle((x, y + 574, x + 479, y + 574 + 104), fill=(150, 190, 180))
        for j, f in enumerate((0, 3, 4, 1, 5, 6, 2, 7, 8)):
            put(W, ow.crop((f * 16, 3, f * 16 + 16, 32)), x + 6 + j * 52, y + 582, 3)
    W.convert("RGB").save(os.path.join(OUT, "leaders.png"))


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    res = [(t, n, image(fr(), PAL[k], k + "_front"), image(ow(), PAL[k], k + "_ow")) for k, t, n, fr, ow in LEADERS]
    print("6 Leaders, at most 15 colours each")
    if len(sys.argv) > 1:
        sheet(res, sys.argv[1])
