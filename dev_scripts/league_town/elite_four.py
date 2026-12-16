"""The League's five on one sheet: battle sprite, overworld sprite and team, read from the game's own files.  elite_four.py [out.png]"""
import os
import re
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
FG, DIM, HEAD, BG, CARD = (238, 238, 244), (160, 160, 176), (255, 214, 120), (32, 33, 44), (46, 48, 62)
WHO = [("SIYA", "Ghost", "sage_leader", "sage_leader"), ("FUE", "Fire", "leader_flannery", "gym_leaders/flannery"),
       ("STERN", "Steel", "elite_four_drake", "elite_four/drake"), ("MAWRAY", "Dragon", "elite_four_glacia", "elite_four/glacia"),
       ("HARU_CHAMPION", "Mixed", "wally", "wally")]


def font(n):
    return ImageFont.truetype("/System/Library/Fonts/Helvetica.ttc", n)


def keyed(im):
    """colour 0 clear"""
    p = im.getpalette()
    out = Image.new("RGBA", im.size)
    out.putdata([(*p[v * 3:v * 3 + 3], 255) if v else (0, 0, 0, 0) for v in im.getdata()])
    return out


def mon(species):
    n = species.lower().replace("species_", "").replace(" ", "_")
    delta = n.endswith("_delta")
    d = ROOT + "/graphics/pokemon/" + n.replace("_delta", "") + "/"
    old = "_gba" if not delta and os.path.exists(d + "anim_front_gba.png") and os.path.exists(d + "normal_gba.pal") else ""      # P_GBA_STYLE_SPECIES_GFX
    f = d + ("anim_front%s.png" % old if os.path.exists(d + "anim_front%s.png" % old) else "front.png")
    im = Image.open(f).convert("P") if Image.open(f).mode != "P" else Image.open(f)
    im = im.crop((0, 0, 64, 64))
    pal = [int(v) for r in open(d + ("delta.pal" if delta else "normal%s.pal" % old)).read().split("\n")[3:19] for v in r.split()]
    im.putpalette(pal + [0] * (768 - len(pal)))
    return keyed(im), ("Delta " if delta else "") + n.replace("_delta", "").title()


def team(t):
    s = open(ROOT + "/src/data/trainers.party").read()
    b = re.search(r"=== TRAINER_%s ===\n(.*?)(?=\n=== )" % t, s, re.S)[1].strip().split("\n\n")
    out = []
    for m in b[1:]:
        r = m.strip().split("\n")
        sp, _, item = r[0].replace(" (M)", "").partition(" @ ")
        out.append((sp, item, next(x[7:] for x in r if x.startswith("Level")), [x[2:] for x in r if x.startswith("- ")]))
    return out


def main(out):
    W, R = 1640, 262
    im = Image.new("RGB", (W, 70 + R * len(WHO)), BG); d = ImageDraw.Draw(im)
    d.text((20, 18), "The League: sprites and teams", fill=FG, font=font(30))
    for i, (t, ty, pic, ow) in enumerate(WHO):
        y = 70 + i * R
        d.rectangle((14, y, W - 14, y + R - 12), fill=CARD)
        d.text((28, y + 10), t.split("_")[0].title(), fill=HEAD, font=font(26))
        d.text((28, y + 40), ("Champion, mixed" if i == 4 else "Room %d, %s" % (i + 1, ty)), fill=DIM, font=font(16))
        p = keyed(Image.open(ROOT + "/graphics/trainers/front_pics/%s.png" % pic)).crop((0, 0, 64, 64)).resize((192, 192), 0)
        im.paste(p, (20, y + 56), p)
        o = keyed(Image.open(ROOT + "/graphics/object_events/pics/people/%s.png" % ow))
        for k in range(3):                                      # facing you, away, left
            q = o.crop((k * 16, 0, k * 16 + 16, 32)).resize((48, 96), 0)
            im.paste(q, (222 + k * 52, y + 130), q)
        tm = team(t); w = (W - 420) // 6
        for k, (sp, item, lv, moves) in enumerate(tm):
            a, name = mon(sp); x = 400 + k * w; a = a.resize((128, 128), 0)
            im.paste(a, (x + 10, y + 4), a)
            d.text((x, y + 132), "%s  Lv %s" % (name, lv), fill=FG, font=font(16))
            for j, mv in enumerate(moves):
                d.text((x, y + 154 + j * 17), mv, fill=DIM, font=font(14))
            if item:
                d.text((x, y + 154 + 68), "holds " + item, fill=HEAD, font=font(13))
    im.save(out)


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else HERE + "/mockups/8_elite_four.png")
