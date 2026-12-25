"""Matt's own walking sprite (16 x 32, nine frames in the vanilla order). Mockup only: writes 02_overworld_v1_v2.png and 02_overworld_walk.gif here.

Built the way Courtney's was, from vanilla people sprites: the head is the Aqua grunt's (aqua_member_m.png) with its bandana in Matt's
battle-picture blues and his hair brown; the body follows Archie's broad silhouette (archie.png), frame for frame, but drawn as Matt
dresses: an open sleeveless vest over a bare chest, bare arms, dark gloves, baggy trousers. Walk frames are the standing frame one row
lower with new legs, exactly as Archie's are.

V1 is the first pass. V2 is the shading, colour and shape pass: stubble, a plaster, a frayed vest hem, deeper trouser folds."""
import sys

from PIL import Image

import common as cm

# Matt's own palette (16). 1-4: the NPC skin ramp every people palette shares. 5-7: the blues of his battle picture. 8: navy outline.
PAL = [cm.BG,
       (255, 213, 180), (255, 197, 148), (222, 148, 115), (123, 65, 65),
       (139, 172, 213), (90, 131, 189), (65, 90, 139), (24, 32, 57),
       (172, 123, 106),                       # 9 stubble
       (65, 65, 82), (205, 213, 222),         # 10 glove grey, 11 pale grey (logo side, glove shine, plaster shade)
       (82, 57, 49),                          # 12 hair, dark brown
       (189, 156, 90),                        # 13 spare (vanilla Matt's unused tan)
       (255, 255, 255), (0, 0, 0)]
KEY = {".": 0, "a": 10, "b": 11, "c": 12, "d": 13, "e": 14, "f": 15, **{str(i): i for i in range(1, 10)}}

# heads, rows 11 to 21, from the grunt (5 6 7 B E F D -> 5 6 8 b e f/c c)
HEAD = {
    "down": ["......8888......",
             "....88555588....",
             "...8555555558.88",
             "..86555ee5556858",
             "..8665e55e566868",
             "..86666bb666688.",
             ".41c66b66b66c14.",
             ".42c34111143c24.",
             "..4332f11f2334..",
             "...4332222334...",
             "..468433334864.."],
    "up": ["......8888......",
           "....88555588....",
           "88.8555555558...",
           "85885555555568..",
           "86586555555668..",
           ".8668666666668..",
           "..8886666668834.",
           ".8668888888cc34.",
           "..88ccccccccf4..",
           "...fffccccfff...",
           "..468433334864.."],
    "left": ["......88888.....",
             "....88555568....",
             "...8655555568.88",
             "..8b665555666858",
             "..86b66666668568",
             "..8b66666666868.",
             "..86b666666888..",
             "..411243888ccc..",
             "..411f23f23ccc..",
             "...422233234cc..",
             "....443333cc8..."],
}
# bodies, rows 22 to 30, on Archie's silhouette
BODY = {
    "down": [".42856344367824.",
             "4218562112678124",
             "4328562222678234",
             "fbaf66322367fbaf",
             ".faf87777778faf.",
             "..f8656666568f..",
             "...8666776678...",
             "...8778ff8778...",
             "....fff..fff...."],
    "up": [".42855555567824.",
           "4218566666678124",
           "4328666776678234",
           "fbaf66677667fbaf",
           ".faf87777778faf.",
           "..f8656666568f..",
           "...8666776678...",
           "...8778ff8778...",
           "....fff..fff...."],
    "left": [".....43842248...",
             "....42184212468.",
             "....43284223468.",
             "....4338fbaaf78.",
             ".....877faaaf8..",
             ".....86566ff68..",
             "......8666678...",
             ".....8777778....",
             "......fffff....."],
}
# walking: rows replaced in the frame after it drops a row (row number -> text)
STEP = {
    "down1": {29: "....86677668....", 30: "....87778.......", 31: ".....fff........"},
    "down2": {29: "....86677668....", 30: ".......87778....", 31: "........fff....."},
    "left1": {28: "....865666ff68..", 29: "...86678.86778..", 30: "..ffff...8778...", 31: ".........fff...."},
    "left2": {28: "...8656666ff68..", 29: "..86678..8678...", 30: "..8778...fff....", 31: "..fff..........."},
}


def rows(facing, v2):
    head, body = [r for r in HEAD[facing]], [r for r in BODY[facing]]
    g = [[0] * 16 for _ in range(32)]
    for j, r in enumerate(head + body):
        assert len(r) == 16, (facing, j, r)
        g[11 + j] = [KEY[c] for c in r]
    if v2:
        polish(g, facing)
    return g


# V2: rows redrawn (row number -> text). All: the vest a step darker than the trousers so the two read apart, and the dark grey
# waistband of his battle picture. Front: a scowl (brows down onto the eyes), stubble on the jaw and chin, a plaster on his left
# cheek as in the battle picture. Back: the vest's back shaded as one piece instead of a seam down the middle. Side: the vest shows in
# front of and behind the arm instead of the arm filling the body, stubble on the jaw, the plaster on the cheek he turns to us.
V2 = {
    "down": {18: ".42c34411443c24.",
             20: "...4932222eb4...",
             21: "..468493394864..",
             22: ".42866344367824.",
             23: "4218662112778124",
             24: "4328672222778234",
             25: "fbaf77322377fbaf",
             26: ".faf8aaaaaa8faf."},
    "up": {22: ".42866666667824.",
           23: "4218666666778124",
           24: "4328666667778234",
           25: "fbaf66777777fbaf",
           26: ".faf8aaaaaa8faf."},
    "left": {18: "..411443888ccc..",
             20: "...422eb3234cc..",
             21: "....449933cc8...",
             22: ".....427422478..",
             23: "....42674212478.",
             24: "....43674223478.",
             25: "....4377fbaaf78.",
             26: ".....8aafaaaf8.."},
}


def polish(g, facing):
    """V2: shading, colour and shape"""
    for y, r in V2[facing].items():
        assert len(r) == 16, (facing, y, r)
        g[y] = [KEY[c] for c in r]


def frame(i, v2=True):
    facing = ("down", "up", "left", "down", "down", "up", "up", "left", "left")[i]
    g = rows(facing, v2)
    if i >= 3:
        g = [[0] * 16] + g[:31]
        step = {3: "down1", 4: "down2", 5: "down1", 6: "down2", 7: "left1", 8: "left2"}[i]
        for y, r in STEP[step].items():
            assert len(r) == 16, (step, y, r)
            g[y] = [KEY[c] for c in r]
    return g


def strip(v2=True):
    g = [[0] * 144 for _ in range(32)]
    for i in range(9):
        f = frame(i, v2)
        for y in range(32):
            g[y][i * 16:i * 16 + 16] = f[y]
    return g


# the same picture in the grunts' palette (NPC_4), to show what sharing it would cost: nearest roles, no new tag
TO_NPC4 = {5: 5, 6: 6, 7: 6, 8: 7, 9: 12, 10: 13, 11: 11, 12: 13}


def in_npc4(g):
    return [[TO_NPC4.get(v, v) for v in r] for r in g]


def others():
    """standing down, up, left of the player, a grunt and Courtney, as the game paints them"""
    out = {}
    for name, png, pal in (("Player", "brendan/walking.png", "brendan.pal"), ("Grunt", "team_aqua/aqua_member_m.png", "npc_4.pal"),
                           ("Courtney", "courtney.png", "courtney.pal")):
        im = Image.open(cm.PEOPLE + png)
        out[name] = cm.paint(cm.grid(im), cm.load_pal(cm.PALS + pal))
    return out


def lineup(matt):
    """down, up and left frames of each, side by side, 8 px apart"""
    o = others()
    seq = [("Player", o["Player"]), ("Grunt", o["Grunt"]), ("Matt", matt), ("Courtney", o["Courtney"])]
    out = Image.new("RGBA", (len(seq) * 56 - 8, 32), (0, 0, 0, 0))
    for k, (_, im) in enumerate(seq):
        out.alpha_composite(im.crop((0, 0, 48, 32)), (k * 56, 0))
    return out


def gif(path):
    """each walk direction as the game plays it: step, stand, other step, stand, 8 frames of 60 a second each"""
    s = cm.paint(strip(True), PAL)
    fr = [s.crop((i * 16, 0, i * 16 + 16, 32)) for i in range(9)]
    seqs = {"down": (3, 0, 4, 0), "up": (5, 1, 6, 1), "left": (7, 2, 8, 2)}
    flip = lambda im: im.transpose(Image.FLIP_LEFT_RIGHT)
    z, pics = 4, []
    for t in range(4):
        canvas = Image.new("RGBA", (4 * 24 + 8, 40), cm.BG + (255,))
        for k, d in enumerate(("down", "up", "left", "right")):
            f = fr[seqs["left" if d == "right" else d][t]]
            canvas.alpha_composite(flip(f) if d == "right" else f, (4 + k * 24, 4))
        pics.append(canvas.resize((canvas.width * z, canvas.height * z), Image.NEAREST).convert("RGB"))
    pics[0].save(path, save_all=True, append_images=pics[1:], duration=133, loop=0)


def main():
    v1, v2 = strip(False), strip(True)
    for g in (v1, v2):
        assert len(cm.used(g)) <= 16 and max(cm.used(g)) <= 15
    m = cm.paint(v2, PAL)
    n4 = cm.load_pal(cm.PALS + "npc_4.pal")
    blocks = [("V1: grunt's head on Archie's build, dressed as Matt (4x)", cm.paint(v1, PAL), 4),
              ("V2: scowl, stubble, plaster, darker vest, grey waistband, vest round the arm, side legs redrawn (4x)", m, 4),
              ("V2 forced into the grunts' palette NPC_4 (no new tag): duller blues, grey stubble (4x)", cm.paint(in_npc4(v2), n4), 4),
              ("Beside the player, a grunt and Courtney: down, up, left (4x)", lineup(m), 4),
              ("The same at 1x", lineup(m), 1)]
    cm.stack("02_overworld_v1_v2.png", "Matt, walking sprite (16 x 32, nine frames: down, up, left, then two steps each)", blocks, notes=(
        "Own palette: 15 colours in use counting transparent (slot 13 free), so a new tag like Courtney's. Battle-picture blues, stubble, glove grey, brown hair.",))
    gif(cm.HERE + "/02_overworld_walk.gif")


if __name__ == "__main__":
    sys.exit(main())
