"""Haunted furniture for gTileset_AbandonedHouseInside: television, portrait, candelabra, bookcase, dust-sheeted armchair,
boarded window, eyes in the dark.

Drawn by hand below, one letter per pixel. House rules: the whole top face shows on anything that stands on the floor, light
from the top left, mid-tone outline on the lit side and ink on the dark side, flat shading, matte metal. Every colour is
already in the house's set or comes from the S.S. Cactus (colours.py).

Whatever moves (screen, flames, eyes) sits inside one row of 8 px tiles, so a frame changes at most two tiles.
"""

INK = {
    ".": None,
    # wood, light to dark; slate ink, dark to light
    "a": (213, 189, 131), "b": (180, 139, 90), "c": (148, 106, 57), "d": (123, 82, 49), "K": (65, 74, 106), "k": (98, 98, 131),
    # dust sheet, paper, skin
    "W": (238, 238, 189), "S": (205, 205, 197), "s": (189, 189, 189), "g": (156, 156, 156),
    # old brass
    "Y": (180, 164, 98), "z": (148, 131, 65),
    # reds and greens of the carpets
    "R": (205, 131, 123), "r": (164, 98, 90), "m": (131, 74, 65), "E": (98, 156, 139), "e": (82, 139, 123),
    # the haunting: ghost light, red eyes
    "L": (213, 222, 246), "B": (131, 180, 255), "X": (222, 57, 0),
}
# the two palettes the new art adds: wood, books, television / brass, candles, portrait
PALETTES = ("abcdKkRrmSsEeYX", "abdKksSWYzLBEeX")


def art(text):
    rows = [r for r in text.split("\n") if r]
    assert len(rows) % 8 == 0 and all(len(r) in (8, 16) for r in rows), [(i, len(r)) for i, r in enumerate(rows) if len(r) != 16]
    return [[INK[c] for c in r] for r in rows]


# ------------------------------------------------------------------ television: 16 x 24, screen in the middle 8 rows
TV_TOP = """
s............s..
ks..........sk..
.kks......skk...
.ddkksddskkdddK.
dbbbbkKKkbbbbbcK
dbbbbbKKbbbbbbcK
dbbbbbbbbbbbbbcK
daaaaaaaaaaaaabK
"""
TV_BOTTOM = """
dcKKKKKKKKKKccdK
dcccccccccccccdK
dcdcdcdcdcdcdcdK
dcdcdcdcdcdcdcdK
dcccccccccccccdK
KKKKKKKKKKKKKKKK
.dK..........dK.
.dK..........dK.
"""
# the glass is 10 x 7; everything round it is the cabinet
TV_FRONT = """
dcKKKKKKKKKKccdK
dK**********KcdK
dK**********KsdK
dK**********KkdK
dK**********KcdK
dK**********KsdK
dK**********KkdK
dK**********KcdK
"""
GLASS = {
    "off": """
KKKKKKKKKK
KkkkKKKKKK
KkkKKKKKKK
KkKKKKKKKK
KKKKKKKKKK
KKKKKKKKkK
KKKKKKKKKK
""",
    "static 1": """
kSkEkSSkEk
EkSSkEkSkS
SSkEkSkEkk
kEkSSkESkS
SkSkEkSkSE
EkESkSkEkS
kSkEkSkSEk
""",
    "static 2": """
SkEkSkEkSk
kSkSEkSkES
EkSkSkSSkk
SSkEkSkEkS
kEkSkESkSk
SkSkSkEkSE
EkSEkSkSkk
""",
    "eyes": """
eeeeeeeeee
eKeeeeeeKe
eKKeeeeKKe
eeXKeeKXee
eeeeeeeeee
EEEEEEEEEE
eeeeeeeeee
""",
    "face": """
EEEEEEEEEE
EKEEEEEEKE
EKKEEEEKKE
EEXKEEKXEE
EKEEEEEEKE
EKSKSKSKKE
EEKKKKKKEE
""",
}


def screen(name):
    glass = iter("".join(GLASS[name].split()))
    return art("".join(next(glass) if c == "*" else c for c in TV_FRONT))


# ------------------------------------------------------------------ portrait: 16 x 16, hangs across the two wall rows
PORTRAIT_TOP = """
.dddddddddddddd.
.daaaaaaaaaaaYd.
.daYzzzzzzzzYzd.
.dazKKKKKKKKYzd.
.dazKKddddKKYzd.
.dazKddddddKYzd.
.dazKdaaaadKYzd.
.dazKdKaaKdKYzd.
"""
PORTRAIT_EYES = """
.dddddddddddddd.
.daaaaaaaaaaaYd.
.daYzzzzzzzzYzd.
.dazKKKKKKKKYzd.
.dazKKddddKKYzd.
.dazKddddddKYzd.
.dazKdKaaKdKYzd.
.dazKdXaaXdKYzd.
"""
PORTRAIT_BOTTOM = """
.dazKaaaaabKYzd.
.dazKKaddbKKYzd.
.dazKKKabKKKYzd.
.dazKEeWSeEKYzd.
.dazEEEeSeEeYzd.
.daYYYYYYYYYYzd.
.dzzzzzzzzzzzzd.
.dddddddddddddd.
"""

# ------------------------------------------------------------------ candelabra: 16 x 24, ghost flames in the top 8 rows
FLAMES = ["""
.......B........
.B....BLB....B..
.L....BLB...BL..
BLB....L....BLB.
.L.....k.....L..
.Ws...Wsk....Ws.
.Ws...WSk....Ws.
.Ws...WSk....Ws.
""", """
......B.........
..B...BL.....B..
.BL...BLB....LB.
BLB....L....BLB.
.L.....k.....L..
.Ws...Wsk....Ws.
.Ws...WSk....Ws.
.Ws...WSk....Ws.
"""]
CANDLE_ARMS = """
zaYK..zaYK.zaYK.
.zK...zaYK..zK..
.zaK..zaYK.zaK..
.zaYKzaYYzKaYK..
..zaaaYYYYYYK...
...zzzYYzzzK....
......zaYK......
......zaYK......
"""
CANDLE_BASE = """
.....zaYYzK.....
......zaYK......
......zaYK......
......zaYK......
.....zaYYzK.....
...zaaYYYYzzK...
..zaYYYYYYzzzK..
...KKKKKKKKKK...
"""

# ------------------------------------------------------------------ bookcase: 16 x 32, stands against the wall
CASE_TOP = """
.cccccccccccccd.
cbbbbbbbbbbbbbcd
cbbbbbbbbbbbbbcd
cbbbbbbbbbbbbbcd
cbbbbbbbbbbbbbcd
aaaaaaaaaaaaaaad
cddddddddddddddd
cdKKKKKKKKKKKKdd
"""
CASE_BOOKS = """
cdrRmKKKSsKKKKdd
cdrRmEeKSskkKKdd
cdrRmEeKSskkrmdd
cdYYmEeKYYkkrmdd
cdrRmEeKSskkrmdd
cdrRmEeKSskkrmdd
cbaaaaaaaaaaaacd
cddddddddddddddd
"""
CASE_GAP = """
cdKKKKKKKKKKKKdd
cdkkKKKKKKKSsKdd
cdkkRmKKKKSsKKdd
cdkkRmKKKSsKKKdd
cdkkRmKKSsKKKEdd
cdkkRmKSsKKEEedd
cbaaaaaaaaaaaacd
cddddddddddddddd
"""
CASE_EYES = """
cdKKKKKKKKKKKKdd
cdKKKKKKKKKKSsdd
cdKXKKKKXKKSsKdd
cdKXXKKXXKSsKKdd
cdKKKKKKKSsKKKdd
cdKKKKKKSsKKEedd
cbaaaaaaaaaaaacd
cddddddddddddddd
"""
CASE_FOOT = """
cdKKKKKKKKKKKKdd
cdKKKKKKKKkkRmdd
cdKKEEEEeKkkRmdd
cdKKSSSSsKkkRmdd
cdKRRRRRRmkkRmdd
cbaaaaaaaaaaaacd
cbbbbbbbbbbbbbcd
dddddddddddddddd
"""

# ------------------------------------------------------------------ armchair under a dust sheet: 16 x 24
CHAIR_TOP = """
................
....kkkkkkkk....
..kkSSSSSSSSkK..
.kSSSSSSSSSSssK.
.kSSSSSSSSSSssK.
.kSSSSSSSSSSssK.
.kSSSSSSSSSSssK.
.kSSSSSSSSSSssK.
"""
CHAIR_FACE = """
................
....kkkkkkkk....
..kkSSSSSSSSkK..
.kSSSSSSSSSSssK.
.kSSggSSSggSssK.
.kSSgkSSSgkSssK.
.kSSSSSSSSSSssK.
.kSSSSggSSSSssK.
"""
CHAIR_SEAT = """
.kSSSSSSSSSSssK.
kkkSSSSSSSSskkkK
kSSkgggggggkSSsK
kSSkSSSSSSSkSSsK
kSSkSSSSSSSkSSsK
kSSkSSSSSSSkSSsK
kSSgkkkkkkkgSSsK
kSSsSSSSSsSsSSgK
"""
CHAIR_HEM = """
kSSsSSSSSsSsSSgK
kSSsSSsSSsSsSsgK
kSsgSSsSSgSgSsgK
kSsgSsgSSgSgSsgK
kSsgSsgSsgsgSsgK
.KgKKsgKKgKKKgK.
..K..KK..K...K..
................
"""

# ------------------------------------------------------------------ boarded window: 16 x 16, across the two wall rows
BOARDS_TOP = """
.dddddddddddddd.
.dbbbbbbbbbbbcd.
.dbKkKKKcKkKKcd.
.dbkKKKKckKKdddd
.dbKKKKKddddaaab
.dbKddddaaaadabd
ddddaaaaaaaabccc
bdaaaaaabbcccKcd
"""
BOARDS_BOTTOM = """
baaabbcccKKKKcd.
ccccKkKKcKkKKcd.
.dbKkKKKckKKKcd.
ddddddddddddddd.
bdaaaaaaaaaaadbd
cccccccccccccccd
.daaaaaaaaaaaad.
.KKKKKKKKKKKKKK.
"""

# ------------------------------------------------------------------ eyes in the dark: one 8 x 8 tile each
EYES = ["""
........
X......X
XX....XX
.XX..XX.
..X..X..
........
........
........
""", """
........
........
........
XXX..XXX
........
........
........
........
"""]


def stack(*parts):
    return sum((art(p) if isinstance(p, str) else p for p in parts), [])


def tall(*parts):
    """24 px piece: its top 8 rows hang over the lower half of the cell above"""
    return [[None] * 16 for _ in range(8)] + stack(*parts)


# name -> 16 px wide picture, two cells tall
PIECES = {
    "tv off": tall(TV_TOP, screen("off"), TV_BOTTOM),
    **{"tv " + n: tall(TV_TOP, screen(n), TV_BOTTOM) for n in GLASS if n != "off"},
    "portrait": tall(PORTRAIT_TOP, PORTRAIT_BOTTOM) + [[None] * 16] * 8,
    "portrait watching": tall(PORTRAIT_EYES, PORTRAIT_BOTTOM) + [[None] * 16] * 8,
    "candelabra": tall(FLAMES[0], CANDLE_ARMS, CANDLE_BASE),
    "candelabra 2": tall(FLAMES[1], CANDLE_ARMS, CANDLE_BASE),
    "bookcase": stack(CASE_TOP, CASE_BOOKS, CASE_GAP, CASE_FOOT),
    "bookcase watching": stack(CASE_TOP, CASE_BOOKS, CASE_EYES, CASE_FOOT),
    "armchair": tall(CHAIR_TOP, CHAIR_SEAT, CHAIR_HEM),
    "armchair watching": tall(CHAIR_FACE, CHAIR_SEAT, CHAIR_HEM),
    "boarded window": tall(BOARDS_TOP, BOARDS_BOTTOM) + [[None] * 16] * 8,
}
# animated frames live in ROM; only the first of each takes tileset room
EXTRA_FRAMES = {"tv static 2", "tv eyes", "tv face", "candelabra 2"}


def eyes(frame=0):
    return tuple(INK[c] for c in "".join(EYES[frame].split()))


def cells(name):
    """(upper, lower) cell, each four 64-colour tiles"""
    px = PIECES[name]
    assert len(px) == 32, (name, len(px))
    return [[tuple(px[c * 16 + q // 2 * 8 + y][q % 2 * 8 + x] for y in range(8) for x in range(8)) for q in range(4)] for c in (0, 1)]
