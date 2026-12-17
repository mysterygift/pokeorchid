"""Balancing sprites for the narrow beams, both protagonists, 32 x 32 frames like the surfing sheets (arms out don't fit in 16).
Cut from the player's own frames: heads, arms and torso from surfing.png's arms-out frames, legs from walking.png. Same 16 colours.
Frames, for each of down, up, side: still, step, step, lean left, lean right. Then one for the fall.
usage: teeter.py OUT_DIR -> brendan_balancing.png, may_balancing.png (indexed), teeter_sheet.png, teeter.gif"""
import math, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "senoko_gym"), os.path.join(HERE, "..", "tile_depth")]
from PIL import Image, ImageDraw
import ppkit as K
import art
PICS = os.path.join(K.ROOT, "graphics/object_events/pics/people")
PALS = os.path.join(K.ROOT, "graphics/object_events/palettes")
INK = 15
WHO = {                                   # arms: rows of the arms-out frame that belong to the arms; inner: first column of the torso, left and right
    "brendan": {"down": dict(surf=1, rows=(20, 24), inner=(11, 21), cut=24, leg=25), "up": dict(surf=3, rows=(20, 24), inner=(12, 20), cut=24, leg=25),
                "sleeve": (8, 7), "hand": (2, 3), "fix": {26: "....faa87888f...", 25: "....faa87888f..."}},
    "may": {"down": dict(surf=1, rows=(20, 23), inner=(12, 20), cut=24, leg=25), "up": dict(surf=3, rows=(20, 23), inner=(12, 20), cut=24, leg=25),
            "sleeve": (2, 3), "hand": (1, 2), "fix": {26: "....ff7222ff....", 25: "....f97997f....."}},
}


# sideways arms. A line across the beam runs up the screen away from you and down towards you. So the near arm comes straight down over the
# hip, short, with its hand drawn larger, and the far one is behind the head and only shows when a wobble throws it up.
# (x, y, rows); S s = sleeve, lit and dark. Nothing may stick out ahead of the player: the owner's note, 17 December 2026
# The hands are two pixels across, the size of the walking sprite's (owner's note)
NEAR = {0: (15, 22, [".fff.", "fSSsf", "fSssf", ".f12f", ".f23f", "..ff."]), 1: (15, 23, [".fff.", "fSSsf", "fSSsf", ".fssf", ".f12f", ".f23f", "..ff."]),
        -1: (15, 20, ["..ff.", ".f12f", ".f23f", "fSssf", "fSSsf", ".fff."])}
FAR = {1: (20, 14, [".ff.", "f12f", "f23f", "fSf.", "ff.."])}


def frames(who):
    walk = Image.open("%s/%s/walking.png" % (PICS, who)); surf = Image.open("%s/%s/surfing.png" % (PICS, who)); cfg = WHO[who]
    def grid(im, f, w):
        off = (32 - w) // 2
        return {(x + off, y): v for x in range(w) for y in range(32) for v in [im.getpixel((f * w + x, y)) & 15] if v}
    out = []
    for face, (stand, a, b) in (("down", (0, 3, 4)), ("up", (1, 5, 6))):
        c = cfg[face]; up = grid(surf, c["surf"], 32); r0, r1 = c["rows"]; li, ri = c["inner"]
        left = {k: v for k, v in up.items() if k[0] < li and r0 <= k[1] <= r1}; right = {k: v for k, v in up.items() if k[0] > ri and r0 <= k[1] <= r1}
        body = {k: v for k, v in up.items() if k[1] <= c["cut"] and k not in left and k not in right}
        # one more pixel of sleeve: the arms have to read past the head
        def longer(arm, sx, edge): return {**{(x + sx, y): v for (x, y), v in arm.items()}, **{(edge, y): v for (x, y), v in arm.items() if x == edge}}
        left, right = longer(left, -1, li - 1), longer(right, 1, ri + 1)
        def legs(f, down):
            g = grid(walk, f, 16); q = {}
            for (x, y), v in g.items():
                if y < c["leg"] + down: continue
                if y < 28 + down and not 12 <= x <= 19: v = INK if x in (11, 20) else 0
                if v: q[x, y] = v
            return q
        def pose(f, down, lean=0, arms=0):
            q = dict(legs(f, down))
            sh = lambda y: 0 if not lean else lean * (2 if y < 24 else 1)
            for (x, y), v in body.items(): q[x + sh(y), y + down] = v
            for arm, inner, s in ((left, li, -1), (right, ri, 1)):
                for (x, y), v in sorted(arm.items(), key=lambda k: -abs(k[0][0] - inner)):
                    d = abs(x - inner); dy = round(d * (-.62 if s == -lean else .55)) if lean else round(-d * arms)
                    q[x + (lean if lean else 0), y + down + dy] = v
            return q
        out += [pose(stand, 0), pose(a, 1, arms=.12), pose(b, 1, arms=.12), pose(stand, 0, -1), pose(stand, 0, 1)]
    # sideways: the arms go across the beam, so one comes towards the camera and one goes away from it. The near one is foreshortened to a
    # sleeve end with the hand in front of it, a little below the shoulder; the far one is behind the head, and only shows when it's thrown up
    def side(f, down, tilt):
        g = grid(walk, f, 16); q = {}
        for (x, y), v in g.items():
            if not down and y in cfg["fix"]: continue
            q[x, y] = v
        if not down:
            for y, r in cfg["fix"].items():
                for x, ch in enumerate(r):
                    if ch != ".": q[x + 8, y] = int(ch, 16)
        # the beam runs across the screen, so a wobble goes towards the camera (+1) or away from it (-1): the head moves most
        if tilt: q = {(x, y + (tilt if y < 23 else 0)): v for (x, y), v in sorted(q.items(), key=lambda k: k[0][1], reverse=tilt < 0)}
        code = lambda ch: cfg["sleeve"][0] if ch == "S" else cfg["sleeve"][1] if ch == "s" else int(ch, 16)
        for (x0, y0, rows), over in ((FAR.get(tilt, (0, 0, [])), False), (NEAR[tilt], True)):
            for j, r in enumerate(rows):
                for i, ch in enumerate(r):
                    k = x0 + i, y0 + j + down
                    if ch != "." and (over or k not in q): q[k] = code(ch)
        return q
    s0, sa, sb = 2, 7, 8
    out += [side(s0, 0, 0), side(sa, 1, 0), side(sb, 1, 0), side(s0, 0, -1), side(s0, 0, 1)]
    # falling: the arms-out frame with both arms thrown up and the legs of the running jump
    c = cfg["down"]; up = grid(surf, c["surf"], 32); li, ri = c["inner"]; q = {}
    for (x, y), v in up.items():
        arm = (x < li or x > ri) and c["rows"][0] <= y <= c["rows"][1]
        q[x, y - ((li - x if x < li else x - ri) if arm else 0)] = v
    out.append(q)
    return out


def image(q, pal):
    im = Image.new("RGBA", (32, 32), (0, 0, 0, 0))
    for (x, y), v in q.items():
        if 0 <= x < 32 and 0 <= y < 32 and v: im.putpixel((x, y), tuple(pal[v]) + (255,))
    return im


def load_pal(who): return K.Tileset.__init__ and __import__("tsio").load_pal("%s/%s.pal" % (PALS, who))


if __name__ == "__main__":
    out = sys.argv[1]; sets = {}
    for who in WHO:
        fr = frames(who); pal = load_pal(who); sets[who] = [image(q, pal) for q in fr]
        im = Image.new("P", (32 * len(fr), 32), 0); im.putpalette([v for c in pal for v in c] + [0] * 720)
        for i, q in enumerate(fr):
            for (x, y), v in q.items():
                if 0 <= x < 32 and 0 <= y < 32: im.putpixel((i * 32 + x, y), v)
        im.save("%s/%s_balancing.png" % (out, who), bits=4)
    sea, deck = K.tile_img("TosaPort", 368), None
    sh = Image.new("RGB", (16 * 36, 2 * 46 + 4), (34, 38, 46))
    for j, who in enumerate(sets):
        for i, im in enumerate(sets[who]):
            cell = Image.new("RGB", (34, 44))
            for y in range(0, 48, 16):
                for x in range(0, 48, 16): cell.paste(sea, (x, y))
            v = i < 10 or i == 15
            if i < 15:
                for k in range(-1, 3):
                    art.lay(cell, art.beam_v2("v" if i < 10 else "h"), 9 if i < 10 else k * 16 + 1, k * 16 - 4 if i < 10 else 24)
            cell.paste(im.convert("RGB"), (1, 4), im.getchannel("A")); sh.paste(cell, (i * 36 + 2, 2 + j * 46))
    sh.resize((sh.width * 3, sh.height * 3), 0).save(out + "/teeter_sheet.png")
    # the mechanic as you'd see it: out along a beam, a stop, the wobble growing, the save, then too long and over
    W, H = 15, 10; scene = Image.new("RGB", (W * 16, H * 16)); import exterior as E
    full = E.render(people=False, f=1); bx, by = 25, 50
    def steps(first, second):                  # (x in pixels along the beam, frame, hop)
        q, x = [], 0
        for s in range(first): q.append((x + 8, (11, 10, 12, 10)[s % 4], 0)); x += 8
        q += [(x, 10, 0)] * 3 + [(x, 13, 0)] * 2 + [(x, 14, 0)] * 2 + [(x, 13, 0)] * 2 + [(x, 10, 0)] * 2
        for s in range(second): q.append((x + 8, (11, 10, 12, 10)[s % 4], 0)); x += 8
        return q + [(x, 10, 0)] * 2 + [(x, 13, 0), (x, 14, 0)] * 4 + [(x, 15, -6), (x, 15, -4), (x, 15, 6), (x, 15, 18)]
    sp = Image.open(os.path.join(K.ROOT, "graphics/field_effects/pics/jump_big_splash.png")); BIG = sp.convert("RGBA"); BIG.putalpha(Image.frombytes("L", sp.size, bytes(255 if v else 0 for v in sp.tobytes())))
    gym = E.gym; black = Image.new("RGB", (240, 160)); fade = lambda im: [Image.blend(im, black, a) for a in (.3, .6, .85, 1, 1, 1)]
    def movie(who, full, at, sx, sy, land, script):
        """walk, wobble, save, walk, wobble, over. at: the screen's top left cell; (sx, sy): where the beam starts; land(view, x): the frames after the fall"""
        out, view = [], lambda im: im.crop((at[0] * 16, at[1] * 16, (at[0] + W) * 16, (at[1] + H) * 16))
        for x, f, hop in script:
            im = view(full); s = sets[who][f]
            if 10 <= f < 15: s = s.transpose(0)
            im.paste(s.convert("RGB"), ((sx - at[0]) * 16 - 8 + x, (sy - at[1]) * 16 + 8 - 32 + hop), s.getchannel("A")); out.append(im)
        return out + land(view, (sx - at[0]) * 16 + x, (sy - at[1]) * 16)
    def washed(who):
        def land(view, px, py):
            out = []
            for r in range(BIG.width // 16):
                im = view(full); c = BIG.crop((r * 16, 0, r * 16 + 16, 16)); im.paste(c.convert("RGB"), (px, py + 18), c.getchannel("A")); out.append(im)
            out += fade(view(full)); back = view(full); p = gym.person(who + "/walking", "down")           # on the quay, one step before the beam
            back.paste(p.convert("RGB"), ((29 - bx) * 16, (57 - by) * 16 - 32), p.getchannel("A")); return out + fade(back)[::-1][2:] + [back] * 8
        return land
    movies = [f for who in sets for f in movie(who, full, (bx, by), 30, 56, washed(who), steps(8, 3))]
    import interior as I
    up, downstairs = I.main2(bridges=("North bridge",)).im, I.main1(shut=("Workshop barrier", "Store barrier", "Cooling barrier")).im
    def dropped(who):
        def land(view, px, py):
            lo = view(downstairs); out = fade(view(up))[1:4]; p = sets[who][15]
            for hop in (-70, -44, -20, 0):                            # same square, one floor down
                im = lo.copy(); im.paste(p.convert("RGB"), (px - 8, py + 16 - 32 + hop), p.getchannel("A")); out.append(im)
            q = gym.person(who + "/walking", "down")
            for s in (3, -3, 2, -2, 0): im = Image.new("RGB", (240, 160)); t = lo.copy(); t.paste(q.convert("RGB"), (px, py + 16 - 32), q.getchannel("A")); im.paste(t, (0, s)); out.append(im)
            return out + [out[-1]] * 8
        return land
    inside = [f for who in sets for f in movie(who, up, (8, 12), 14, 17, dropped(who), steps(2, 3))]
    for name, fr in (("teeter", movies), ("teeter_inside", inside)):
        fr = [f.resize((480, 320), 0).quantize(96, dither=0) for f in fr]; fr[0].save("%s/%s.gif" % (out, name), save_all=True, append_images=fr[1:], duration=130, loop=0)
