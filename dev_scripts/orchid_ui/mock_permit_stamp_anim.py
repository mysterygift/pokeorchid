"""
Phase G2: the moment a Gym Leader certifies you. The Permit opens on its stamp page (look A, the owner's pick), the
new stamp is pressed on, the page thumps, the ink settles, and it closes. Mockup only, not installed.

Timeline in GBA frames (60 fps), 96 frames = 1.6 s. A or B jumps to the end (stamp on, page closes).
     0-11   the field fades out and the stamp page fades in (BLDY, as the Permit opens today)
    12-19   the stamp waits above its square, its shadow faint
    20-27   it comes down, faster as it falls, the shadow sharpening
    28      thump: SE_BANG (a short existing thud); the page drops 2 px and springs back over 6 frames
    28-33   the stamp squashes, then (V2) the stamper lifts away up and to the right
    28-45   the ink settles: wet and spread (all dark, a little bleed) -> wet -> from 46 the stamp's usual speckle
    40      the "???" under the square becomes the Leader's name
    56-83   hold
    84-95   the page fades back to the field

  V1  no new art: the stamp mark itself drops in, larger as it starts, like a sticker slapped down
  V2  new art: a wooden rubber stamper, slate rubber on a pale wooden block and a turned handle, in 3/4 view, matte

usage: mock_permit_stamp_anim.py OUT_DIR [FIELD_PNG]
"""
import os
import sys
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_card as M
import mock_permit_stamps as PS

OUT = sys.argv[1]; os.makedirs(OUT, exist_ok=True)
FIELD = sys.argv[2] if len(sys.argv) > 2 else None
EARNED = {"cut", "strength", "surf"}; NEW = "dive"; SX, SY = 56 + 1, 89 + 1; SW, SH = 52, 38   # Dive's square on page A
NAME_BOX = (56, 89 + 38, 56 + 52, 89 + 48)

base = PS.page(M.HERO, "A", EARNED).convert("RGB")
final = PS.page(M.HERO, "A", EARNED | {NEW}).convert("RGB")
INK_RGB = (40, 40, 64)

# the new stamp as a sprite: whatever differs between the two pages inside its square
mark = Image.new("RGBA", (SW, SH), (0, 0, 0, 0)); bp, fp, mp = base.load(), final.load(), mark.load()
for y in range(SH):
    for x in range(SW):
        if bp[SX + x, SY + y] != fp[SX + x, SY + y]: mp[x, y] = fp[SX + x, SY + y] + (255,)


def wet(spread):
    """every inked pixel dark; spread=1 bleeds the ink 1 px here and there"""
    w = Image.new("RGBA", (SW + 2, SH + 2), (0, 0, 0, 0)); wp = w.load()
    for y in range(SH):
        for x in range(SW):
            if mp[x, y][3]:
                wp[x + 1, y + 1] = INK_RGB + (255,)
                if spread and (x * 7 + y * 13) % 5 == 0:
                    dx, dy = [(1, 0), (0, 1), (-1, 0), (0, -1)][(x + y) % 4]
                    wp[x + 1 + dx, y + 1 + dy] = INK_RGB + (255,)
    return w


def solid():
    """the stamp's whole footprint (everything the outside can't reach), for its shadow"""
    out = set(); todo = [(x, y) for x in range(SW) for y in (0, SH - 1)] + [(x, y) for y in range(SH) for x in (0, SW - 1)]
    while todo:
        x, y = todo.pop()
        if (x, y) in out or not (0 <= x < SW and 0 <= y < SH) or mp[x, y][3]: continue
        out.add((x, y)); todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    m = Image.new("L", (SW, SH), 0); m.putdata([0 if (i % SW, i // SW) in out else 255 for i in range(SW * SH)])
    return m


WET1, WET0 = wet(1), wet(0); SOLID = solid()
if FIELD:
    field = Image.open(FIELD).convert("RGB").resize((240, 160), Image.NEAREST)
else:
    field = Image.new("RGB", (240, 160), (120, 168, 120))


def fade(im, k):            # BLDY towards black, k 0..16
    return Image.blend(im, Image.new("RGB", im.size, (0, 0, 0)), k / 16)


def shadow(img, sx, sy, alpha, grow=0):
    m = SOLID if not grow else SOLID.resize((SW + grow * 2, SH + grow), Image.NEAREST)
    sh = Image.new("RGBA", m.size, (40, 40, 64, 0)); sh.putalpha(m.point(lambda v: alpha if v else 0))
    img.alpha_composite(sh, (sx - grow, sy))


# ---- the V2 stamper, drawn in 3/4: rubber, block (top face seen), turned handle and knob ----------------------
WOOD = [(74, 49, 24), (148, 98, 49), (197, 139, 74), (222, 180, 115)]     # outline, shade, face, light (vanilla browns)
SLATE = [(40, 40, 64), (66, 74, 90), (98, 106, 123)]
def stamper(squash=0):
    """the block's footprint is the stamp's (52 x 38), extruded: top face 28 deep, front 8, rubber 4"""
    w, h = SW + 4, 92; im = Image.new("RGBA", (w, h), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    rb = h - 1; rt = rb - 3                                                                       # rubber at the foot
    d.rectangle([1, rt, w - 2, rb], fill=SLATE[1], outline=SLATE[0]); d.line([2, rt + 1, w - 3, rt + 1], fill=SLATE[2])
    bt = rt - 8 + squash                                                                          # block front
    d.rectangle([0, bt, w - 1, rt], fill=WOOD[2], outline=WOOD[0])
    d.line([1, rt - 1, w - 2, rt - 1], fill=WOOD[1]); d.line([w - 2, bt + 1, w - 2, rt - 1], fill=WOOD[1])
    tt = bt - 28 + squash                                                                         # block top, seen from above
    d.polygon([(3, tt), (w - 4, tt), (w - 1, bt), (0, bt)], fill=WOOD[3], outline=WOOD[0])
    d.line([4, tt + 1, w - 5, tt + 1], fill=(240, 212, 156))                                      # the far edge catches light
    d.line([w - 3, tt + 2, w - 2, bt - 1], fill=WOOD[2])
    cx = w // 2; cy = (tt + bt) // 2 + 2
    d.ellipse([cx - 10, cy - 4, cx + 10, cy + 4], fill=WOOD[2], outline=WOOD[0])                  # collar, sat on the top
    nt = cy - 22 + squash
    d.rectangle([cx - 5, nt, cx + 5, cy], fill=WOOD[2], outline=WOOD[0])                          # neck
    d.line([cx + 3, nt + 1, cx + 3, cy - 1], fill=WOOD[1]); d.line([cx - 3, nt + 1, cx - 3, cy - 1], fill=WOOD[3])
    d.ellipse([cx - 10, nt - 11, cx + 10, nt + 2], fill=WOOD[2], outline=WOOD[0])                 # knob
    d.arc([cx - 8, nt - 9, cx + 8, nt], 200, 320, fill=WOOD[3]); d.arc([cx - 8, nt - 9, cx + 8, nt], 20, 140, fill=WOOD[1])
    return im.crop((0, max(0, nt - 12), w, h))


def ease_in(t): return t * t


def frame(f, ver):
    page = base.copy()
    if f >= 40: page.paste(final.crop(NAME_BOX), NAME_BOX[:2])                                       # name appears
    lay = page.convert("RGBA")
    if f < 20:  pos = 0.0
    elif f < 28: pos = ease_in((f - 19) / 8)
    else: pos = 1.0
    if f >= 28:                                                                                    # ink on the page
        ink = WET1 if f < 36 else (WET0 if f < 46 else None)
        if ink is not None: lay.alpha_composite(ink, (SX - 1, SY - 1))
        else: lay.alpha_composite(mark, (SX, SY))
    lift = (f - 30) if (ver == "V2" and 30 <= f < 40) else (99 if ver == "V2" and f >= 40 else 0)
    if 12 <= f < 28 or (ver == "V2" and 28 <= f < 40):
        if f < 28: shadow(lay, SX, SY, int(30 + 60 * pos), grow=int(4 * (1 - pos)))
        else: shadow(lay, SX, SY, max(0, 90 - 12 * max(0, f - 30)))
        if ver == "V1" and f < 28:
            s = 1.6 - 0.6 * pos; dy = int(26 * (1 - pos))
            m = mark.resize((int(SW * s), int(SH * s)), Image.NEAREST)
            lay.alpha_composite(m, (SX + SW // 2 - m.width // 2, SY + SH // 2 - m.height // 2 - dy))
        if ver == "V2" and lift < 99:
            sq = 2 if f in (28, 29) else (1 if f in (30, 31) else 0)
            st = stamper(sq); dy = int(40 * (1 - pos)) + (lift * lift * 2 if f >= 30 else 0); dx = lift * lift if f >= 30 else 0
            lay.alpha_composite(st, (SX - 2 + dx, SY + SH - st.height - dy + 1 + sq))
    if ver == "V1" and f in (28, 29):                                                              # squash on impact
        m = mark.resize((SW + 4, SH - 3), Image.NEAREST); lay.alpha_composite(m, (SX - 2, SY + 3))
    shake = {28: 2, 29: 2, 30: 1, 31: -1, 32: 1, 33: 0}.get(f, 0)
    out = Image.new("RGB", (240, 160), (0, 0, 0)); out.paste(lay.convert("RGB"), (0, shake))
    if f < 6: return fade(field, f * 16 // 6)                      # open
    if f < 12: return fade(out, 16 - (f - 6) * 16 // 6)
    if f >= 90: return fade(field, 16 - (f - 90) * 16 // 6)        # close
    if f >= 84: return fade(out, (f - 84) * 16 // 6)
    return out


KEYS = [(3, "open"), (14, "stamp waits"), (24, "coming down"), (28, "THUMP (SE_BANG)"), (31, "page springs back"),
        (33, "ink wet, spread"), (40, "ink wet, name shown"), (60, "settled"), (87, "close")]
for ver in ("V1", "V2"):
    frames = [frame(f, ver) for f in range(96)]
    k = 2; g = [im.resize((480, 320), Image.NEAREST) for im in frames[::2]]
    g[0].save(os.path.join(OUT, f"stamp_anim_{ver}.gif"), save_all=True, append_images=g[1:], duration=33, loop=0)
    cols = 5; rows = (len(KEYS) + cols - 1) // cols; W, H = 240 * k, 160 * k
    S = Image.new("RGB", (cols * (W + 12) + 12, rows * (H + 30) + 44), (250, 250, 246)); d = ImageDraw.Draw(S)
    d.text((12, 12), f"{ver}: Marina certifies Dive. 96 frames = 1.6 s; A or B skips to the end.", fill=(30, 30, 30))
    for i, (f, cap) in enumerate(KEYS):
        x, y = 12 + (i % cols) * (W + 12), 40 + (i // cols) * (H + 30)
        S.paste(frames[f].resize((W, H), Image.NEAREST), (x, y)); d.text((x, y + H + 6), f"frame {f} ({f / 60:.2f} s): {cap}", fill=(40, 40, 40))
    S.save(os.path.join(OUT, f"stamp_anim_{ver}_strip.png"))
# the new art alone, big, for the owner to judge
st = stamper(0); Z = Image.new("RGBA", (st.width * 6 + 40, st.height * 6 + 40), (250, 250, 246, 255))
Z.alpha_composite(st.resize((st.width * 6, st.height * 6), Image.NEAREST), (20, 20)); Z.convert("RGB").save(os.path.join(OUT, "stamp_anim_V2_stamper.png"))
print("ok")
