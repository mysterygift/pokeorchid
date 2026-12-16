"""Leader Marina as a diver: three looks, each a battle sprite (64x64) and an overworld sheet (9 frames of 16x32).
Each is a vanilla body put into a wetsuit: the pose, face and proportions are vanilla, the gear is stamped on top.
  A Scuba        Psychic F          + Running Triathlete F
  B Freediver    Swimming Triathlete F + Swimmer M (land)
  C Night diver  Interviewer        + Reporter F (the microphone is now a dive torch)
Writes marina/<look>_{front,ow}.png (indexed, 15 colours) and mockups/08_marina.png. Nothing in graphics/ is touched."""
import os

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
G = os.path.join(HERE, "..", "..", "graphics")
F, O = os.path.join(G, "trainers/front_pics/"), os.path.join(G, "object_events/pics/people/")
OUT = os.path.join(HERE, "marina")

# roles: abcd skin, hHk hair, sSD suit, tT accent (fins, tank), w white, g grey, x black
SKIN = {"a": "ffdecd", "b": "eeb494", "c": "c58b6a", "d": "624139"}
SKIN_OW = {"a": "ffd5b4", "b": "f6bd94", "c": "de9473", "d": "7b4141"}
BASE = {"w": "ffffff", "g": "b4c5d5", "x": "000000"}
LOOK = {
    "A": {"h": "a4eed5", "H": "5abd9c", "k": "297b73", "s": "6a7b94", "S": "41526a", "D": "29314a", "t": "ffd54a", "T": "cd8b20"},
    "B": {"h": "ff9473", "H": "de5a41", "k": "8b3139", "s": "5a94d5", "S": "3162a4", "D": "203962", "t": "a4def6", "T": "62acd5"},
    "C": {"h": "7b83ac", "H": "4a4a73", "k": "292941", "s": "52aca4", "S": "297b7b", "D": "184a52", "t": "ff9473", "T": "cd4a41"},
}


def load(path, box=None):
    im = Image.open(path)
    im = im.crop(box) if box else im
    px = im.load()
    return [["%x" % px[x, y] if px[x, y] else "." for x in range(im.width)] for y in range(im.height)]


def stamp(c, x0, y0, rows, behind=False, flip=False):
    """. leaves the pixel, _ clears it; behind only fills empty pixels"""
    for j, r in enumerate(rows):
        for i, v in enumerate(r[::-1] if flip else r):
            x, y = x0 + i, y0 + j
            if v == "." or not (0 <= y < len(c) and 0 <= x < len(c[0])) or (behind and c[y][x] != "."):
                continue
            c[y][x] = "." if v == "_" else v


def remap(c, f):
    for y, r in enumerate(c):
        for x, v in enumerate(r):
            if v != ".":
                r[x] = f(x, y, v)


SUIT = {"1": "s", "2": "s", "3": "S", "4": "D"}                               # what skin becomes under neoprene
FLESH = {"1": "a", "2": "b", "3": "c", "4": "d"}


# ---------------------------------------------------------------- battle sprites
def front_a():
    c = load(F + "psychic_f.png", (0, 0, 64, 64))
    stamp(c, 13, 32, ["_" * 10] * 10)                                          # the floating ball and its glow

    def f(x, y, v):
        if v == "7":
            return "."                                                          # the psychic glow
        if v in FLESH:
            return (SUIT if y >= 48 else FLESH)[v]
        if v in "cd":
            return "c" if y <= 23 else "T"
        return {"5": "s", "6": "S", "8": "D", "9": "h", "a": "H", "b": "k", "e": "w", "f": "x"}[v]
    remap(c, f)
    stamp(c, 11, 24, ["....D..", "....Ds.", "....Ds.", "....Ss.", "..xSS.."])    # the sleeves run right up to the hands
    stamp(c, 43, 23, [".DD...", ".D....", ".sD...", ".sSD..", "..SSx."])
    stamp(c, 25, 11, [".xxxxxxxxxx.",                                          # the mask, pushed up
                      "xttttttttTTx",
                      "xtwggxxwgSTx",
                      "xtggSxxgSSTx",
                      "xTTTTxxTTTTx",
                      ".xxxx..xxxx."])
    stamp(c, 37, 13, ["xx..", "DDxx", "xxDD"])                                  # its strap
    stamp(c, 36, 17, ["....xggx", "....xgSx", "..xxxxxx", ".xttttTx", "xtwttTTx", "xtwttTTx", "xtwttTTx", "xtwttTTx"], behind=True)
    stamp(c, 34, 29, ["twtttTTx"] * 10 + ["ttttTTTx", "TTTTTTx.", ".xxxxx.."], behind=True)
    stamp(c, 27, 26, ["x....x", "x....x", ".x..x.", ".x..x.", ".x..x."])     # harness
    stamp(c, 33, 24, ["..xx", ".x..", "x..."])                                # hose to the regulator
    stamp(c, 29, 28, ["xxxx", "xtTx", ".xx."])
    stamp(c, 28, 34, ["DTwwTD"])
    stamp(c, 13, 56, ["........xttT", ".......xtttTx", ".....xxtttTTx", "...xxttTttTTx", ".xxtttTtttTx.", "xtttTtttTTx..", "xxxxxxxxxx..."])
    stamp(c, 35, 56, [".xttTx.......", ".xtttTx......", ".xtttTTxx....", ".xttTttTTxx..", "..xttTttTTTxx", "...xttTttTTTTx", "....xxxxxxxxxx"])
    for x, y, n in ((5, 11, 5), (13, 14, 3), (2, 31, 3), (54, 9, 5), (49, 13, 3), (58, 30, 3), (11, 6, 3), (56, 3, 3)):
        bubble(c, x, y, n)
    return c


def bubble(c, x, y, n):
    stamp(c, x, y, {3: [".g.", "gwg", ".g."], 5: [".ggg.", "gww.g", "gw..g", "g...g", ".ggg."]}[n], behind=True)


def front_b():
    c = load(F + "swimming_triathlete_f.png", (0, 0, 64, 64))
    stamp(c, 37, 50, ["_" * 16] * 9)                                          # the running shoes
    hand = lambda x, y: (y >= 32 and x <= 21) or (21 <= y <= 25 and x >= 39)

    def f(x, y, v):
        if v in FLESH:
            return (FLESH if y <= 20 or y >= 58 or hand(x, y) else SUIT)[v]
        if v in "abcd":
            return {"c": "h", "d": "H", "b": "k", "a": "k"}[v]
        if y <= 20:
            return {"9": "s", "5": "S", "6": "S", "7": "D", "8": "D", "e": "w", "f": "x"}[v]
        if y <= 31:
            return {"5": "t", "6": "t", "7": "T", "8": "D", "9": "w", "e": "s", "f": "x"}[v]
        return {"5": "S", "6": "S", "7": "D", "8": "D", "9": "t", "e": "w", "f": "x"}[v]
    remap(c, f)
    stamp(c, 26, 6, ["..ww", ".w.."])                                          # glint on the hood
    stamp(c, 23, 12, [".xxxxxxxxx.", "xTtttTtttTx", "xtwtSxwttSx", "xttSSxttSSx", "xxSSxTxSSxx", "..xx.x.xx.."])
    stamp(c, 34, 14, ["xx", "xx"])
    stamp(c, 33, 17, ["kHHk..", "kHhHk.", "kHhHHk", ".kHhHk", ".kHHhHk", "..kHhHk", "..kHhHk", "...kHHk", "...kHk.", "....k.."], behind=True)
    stamp(c, 42, 47, ["..................xxx.",
                      "...............xxxttTx",
                      "............xxxtttTTTx",
                      ".........xxxtttTTTxxx.",
                      "..xxxxxxxtttTTTxxx....",
                      ".xsSSxtttTTTxxx.......",
                      ".xSSDxTTTxxxxxxxxxxxx.",
                      "..xxxxxxxxtttttttttttx",
                      "..xsSSDxtttttttttttTTx",
                      "..xSSDDxTTTTTTTTTTTTTx",
                      "...xxxxxxxxxxxxxxxxxx."], behind=True)
    return c


def front_c():
    c = load(F + "interviewer.png", (0, 0, 36, 64))
    c = [r + ["."] * 28 for r in c]
    stamp(c, 2, 20, ["_" * 8] * 5), stamp(c, 2, 25, ["_" * 10] * 2), stamp(c, 4, 27, ["_" * 6] * 2), stamp(c, 12, 23, ["__"] * 3), stamp(c, 31, 0, ["_" * 5] * 22)
    hand = lambda x, y: (y >= 26 and x <= 17) or (y >= 28 and x >= 27)

    def f(x, y, v):
        if y <= 18 and v in "678ab":
            return {"a": "h", "b": "H", "6": "H", "7": "k", "8": "k"}[v]
        if v in FLESH:
            return (FLESH if y <= 19 or hand(x, y) else SUIT)[v]
        if v in "9cd" or (v == "e" and y >= 20):
            return {"9": "H" if y <= 19 else "S", "c": "T", "d": "c" if y <= 19 else "S", "e": "S"}[v]
        if 20 <= y <= 33:
            return {"a": "S", "b": "D", "6": "D", "7": "D", "8": "D", "f": "x", "5": "S"}[v]
        return {"a": "t", "b": "s", "6": "S", "7": "D", "8": "D", "e": "w", "f": "x", "5": "S"}[v]
    remap(c, f)
    keep = ["".join(r) for r in c[28:33]]
    stamp(c, 16, 6, ["...xxxxxxxx.",                                          # the mask, pushed up
                     "..xtttttttTx",
                     ".xtwggxxwgTx",
                     ".xtggsxxgsTx",
                     ".xTTTTxxTTTx",
                     "..xxxx..xxx."])
    stamp(c, 2, 19, ["...xxx.......",                                         # the torch
                     "..xwwwx......",
                     ".xwwttTx.....",
                     ".xwttTTxx....",
                     ".xwtTTxggx...",
                     "..xTTxgSSDx..",
                     "...xxxSSDDxx.",
                     ".....xgDDxgSx",
                     "......xxxSSDx",
                     ".........xxx."])
    stamp(c, 24, 14, ["...xggx", "...xgSx", "..xxxxx.", ".xwttTTx", ".xwttTTx", ".xwttTTx", ".xwttTTx", ".xwttTTx", ".xwttTTx", ".xwttTTx", "..xttTTx", "...xttTx"], behind=True)
    stamp(c, 21, 22, ["xT....Tx", ".xT..Tx.", ".xT..Tx.", ".xT..Tx."])       # harness
    stamp(c, 18, 33, ["xxxwgxxxxx"])                                          # weight belt
    for x0, y0 in ((32, 30), (28, 32)):                                        # the fins, hanging from the hand
        stamp(c, x0, y0, ["..xSSx..", "..xSSDx.", "..xSDDx.", "..xxxxx.", "..xtTTx.", "..xtTTx.", ".xttTTx.", ".xttTTTx", ".xtTtTTx", ".xtTtTTx", ".xtTtTTx", ".xtTtTTx",
                          "xttTtTTx", "xtTttTTx", "xtTttTTx", "xtTttTTx", "xtTttTTx", "xttttTTx", ".xxttTx.", "...xxx.."], behind=(x0 == 32))
    stamp(c, 27, 28, [r[27:36] for r in keep])                                 # the hand closes over them
    return c


# ---------------------------------------------------------------- overworld
def sheet(name, fn):
    c = load(O + name + ".png", (0, 0, 144, 32))
    out = [["."] * 144 for _ in range(32)]
    for k in range(9):
        f = [r[k * 16:k * 16 + 16] for r in c]
        face = "down" if k in (0, 3, 4) else "up" if k in (1, 5, 6) else "side"
        fn(f, face, 0 if k < 3 else 1)
        for y in range(32):
            out[y][k * 16:k * 16 + 16] = f[y]
    return out


def arms(x, y, face):
    """bare hands at the end of the sleeves"""
    return y in (25, 26) and (5 <= x <= 7 and y == 25 if face == "side" else x <= 2 or x >= 13)


def ow_a(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v in FLESH:
            return (FLESH if y <= 21 or arms(x, y, face) else SUIT)[v]
        if v in "bcd" and y <= 22:
            return "x" if v == "d" and 18 <= y <= 19 and (x in (6, 9) if face == "down" else face == "side" and x == 5) else {"b": "h", "c": "H", "d": "k"}[v]
        if y >= 28:
            return {"9": "t", "8": "t", "a": "T", "d": "x", "c": "T", "b": "T", "e": "w", "f": "x", "5": "S", "6": "D", "7": "D"}[v]
        return {"5": "S", "6": "D", "7": "D", "8": "s", "9": "S", "a": "D", "b": "S", "c": "D", "d": "D", "e": "w", "f": "x"}[v]
    remap(f, m)
    if face == "down":
        stamp(f, 3, 13 + dy, [".xxxxxxxx.", "xtwgxxwgTx", "xTTTxxTTTx"])
        stamp(f, 6, 23 + dy, ["x..x", "x..x", "xTTx"])
    elif face == "up":
        stamp(f, 3, 15 + dy, ["xxxxxxxxxx"])
        stamp(f, 5, 20 + dy, ["..gg..", ".xxxx.", "xttTTx", "xwtTTx", "xwtTTx", "xttTTx", ".xxxx."])
    else:
        stamp(f, 2, 14 + dy, ["xxxx", "xwgT", "xTTTxxxxxx"])
        stamp(f, 10, 21 + dy, [".gg.", "xttx", "xwtTx", "xwtTx", "xttTx", ".xxx"])


def ow_b(f, face, dy):
    def m(x, y, v):
        y -= dy
        if v in FLESH:
            return (FLESH if y <= 22 or arms(x, y, face) or y >= 29 else SUIT)[v]
        if v in "567":
            return {"5": "h", "6": "H", "7": "k"}[v]
        if y <= 17:
            return {"e": "s", "b": "S", "c": "S", "d": "D", "f": "x"}[v]
        if y <= 21:
            return {"e": "w", "b": "t", "c": "T", "d": "x", "f": "x"}[v]
        return {"d": "S", "b": "S", "c": "S", "e": "w", "f": "x"}[v]
    remap(f, m)
    if face == "down":
        stamp(f, 6, 24 + dy, ["tttt", "tTTt", "DTTD"])
        stamp(f, 6, 13 + dy, ["w"])
    elif face == "up":
        stamp(f, 6, 18 + dy, [".kk.", "kHHk", "khHk", "khHk", "kHHk", ".kHk", ".kk."])
    else:
        stamp(f, 11, 17 + dy, ["kkk.", "kHHk", "khHk", "kHHk", ".kHk", "..k."])


def ow_c(f, face, dy):
    def m(x, y, v):
        y -= dy
        if y <= 20 and v in "567":
            return {"5": "h", "6": "H", "7": "k"}[v]
        if v in FLESH:
            return (FLESH if y <= 21 or arms(x, y, face) else SUIT)[v]
        if v == "d":
            return "x" if x <= 5 and face == "side" else "S" if y > 20 else "c"
        if y >= 28:
            return {"7": "x", "c": "T", "e": "t", "5": "t", "6": "S", "b": "S", "a": "D", "8": "S", "9": "S", "f": "x"}[v]
        return {"9": "T", "8": "S", "b": "S", "c": "S", "a": "D", "e": "s", "f": "x", "7": "x", "6": "S", "5": "s"}[v]
    remap(f, m)
    if face == "down":
        stamp(f, 3, 13 + dy, [".xxxxxxxx.", "xtwgxxwgTx", "xTTTxxTTTx"])
    elif face == "up":
        stamp(f, 3, 15 + dy, ["xxxxxxxxxx"])
        stamp(f, 5, 20 + dy, ["..gg..", ".xxxx.", "xttTTx", "xwtTTx", "xwtTTx", "xttTTx", ".xxxx."])
    else:
        stamp(f, 2, 14 + dy, ["xxxx", "xwgT", "xTTTxxxxxx"])
        stamp(f, 10, 21 + dy, [".gg.", "xttx", "xwtTx", "xwtTx", "xttTx", ".xxx"])
        stamp(f, 0, 20 + dy, ["xxx..", "wtTx.", "wtTgx", "xxxSx", "...xx"])    # the torch


LOOKS = {"A": ("Scuba", front_a, ("running_triathlete_f", ow_a)), "B": ("Freediver", front_b, ("swimmer_m_land", ow_b)),
         "C": ("Night diver", front_c, ("reporter_f", ow_c))}


def image(c, pal, name):
    used = sorted({v for r in c for v in r if v != "."}, key="abcdhHksSDtTwgx".index)
    assert len(used) <= 15
    im = Image.new("P", (len(c[0]), len(c)))
    p = [0x73, 0xC5, 0xA4]
    for v in used:
        p += [int(pal[v][i:i + 2], 16) for i in (0, 2, 4)]
    im.putpalette(p + [0] * (768 - len(p)))
    im.putdata([0 if v == "." else used.index(v) + 1 for r in c for v in r])
    im.save(os.path.join(OUT, name + ".png"))
    print(name, len(used), "colours")
    return im


def rgba(im):
    r = im.convert("RGB").convert("RGBA")
    r.putalpha(im.point(lambda v: 255 if v else 0).convert("L") if im.mode != "P" else Image.frombytes("L", im.size, bytes(255 if v else 0 for v in im.tobytes())))
    return r


def build():
    res = {}
    for k, (title, fr, (base, fn)) in LOOKS.items():
        res[k] = title, image(fr(), {**SKIN, **BASE, **LOOK[k]}, k + "_front"), image(sheet(base, fn), {**SKIN_OW, **BASE, **LOOK[k]}, k + "_ow")
    return res


def put(dst, im, x, y, z=1):
    dst.alpha_composite(im.resize((im.width * z, im.height * z), 0), (x, y))


def without(shot, old, at):
    """the emulator screenshot with one sprite wiped: each of its pixels takes the nearest clean one on its row"""
    s, o = shot.load(), old.load()
    gone = {(at[0] + x, at[1] + y) for y in range(old.height) for x in range(old.width) if o[x, y][3]}
    for x, y in sorted(gone):
        d = next(d for d in range(1, 64) if (x - d, y) not in gone or (x + d, y) not in gone)
        shot.putpixel((x, y), s[x - d, y] if (x - d, y) not in gone else s[x + d, y])


def sheet_png(res, shots):
    from PIL import ImageFont
    big, small = ImageFont.load_default(34), ImageFont.load_default(21)
    Z, CW = 3, 3 * 160 + 30
    W = Image.new("RGBA", (3 * CW + 30, 1130), (236, 241, 240, 255))
    d = ImageDraw.Draw(W)
    battle = Image.open(os.path.join(shots, "marina_battle.png")).convert("RGBA").resize((240, 160), 0)
    old = rgba(Image.open(F + "swimmer_f.png"))
    px, o = battle.load(), old.load()
    solid = [(x, y) for y in range(64) for x in range(64) if o[x, y][3]]
    near = lambda a, b: sum(abs(i - j) for i, j in zip(a[:3], b[:3])) < 40
    at = max(((x, y) for x in range(100, 180) for y in range(0, 40)), key=lambda p: sum(p[0] + x < 240 and near(px[p[0] + x, p[1] + y], o[x, y]) for x, y in solid[::5]))
    without(battle, old, at)
    floor = Image.open(os.path.join(shots, "home.png")).convert("RGBA").resize((240, 160), 0)
    notes = {"A": "Black suit, yellow tank and fins,\nmask up, bubbles", "B": "Blue hooded suit, mask on, no tank,\nlong fins beside her", "C": "Teal suit, coral tank, dive torch,\nfins in hand"}
    for i, (k, (title, fr, ow)) in enumerate(res.items()):
        x, fr, ow = 30 + i * CW, rgba(fr), rgba(ow)
        d.text((x, 18), k + "  " + title, font=big, fill=(30, 50, 60))
        d.text((x, 62), notes[k], font=small, fill=(70, 90, 100))
        d.rectangle((x, 125, x + 479, 125 + 383), fill=(150, 190, 180))
        put(W, fr, x + 48, 125, 6)
        b = battle.copy()
        b.alpha_composite(fr, at)
        W.paste(b.crop((80, 0, 240, 112)).resize((480, 336), 0), (x, 520))
        s = floor.copy()
        s.alpha_composite(ow.crop((0, 0, 16, 32)), (88, 56))
        s.alpha_composite(ow.crop((32, 0, 48, 32)), (136, 56))
        s.alpha_composite(ow.crop((16, 0, 32, 32)), (56, 56))
        W.paste(s.crop((48, 54, 168, 90)).resize((480, 144), 0), (x, 868))
        d.rectangle((x, 1022, x + 479, 1022 + 86), fill=(150, 190, 180))
        walk = [0, 3, 0, 4, 1, 5, 2, 7, 8]
        for j, f in enumerate(walk):
            put(W, ow.crop((f * 16, 8, f * 16 + 16, 32)), x + 8 + j * 52, 1030, 3)
    W.convert("RGB").save(os.path.join(HERE, "mockups", "08_marina.png"))


if __name__ == "__main__":
    import sys
    os.makedirs(OUT, exist_ok=True)
    looks = build()
    if len(sys.argv) > 1:                                                      # a folder with the emulator's marina_battle.png and home.png
        sheet_png(looks, sys.argv[1])
