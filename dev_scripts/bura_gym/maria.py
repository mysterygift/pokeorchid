"""Maria's own look: the Pokéfan (F) sprites, recoloured only. Pink top, light blue jeans, brown hair.
The check at the end proves no outline moved: the silhouette and every outline pixel keep their place.
Writes maria/overworld.png and maria/front.png here; nothing in graphics/ is touched.  -> mockups/08_maria.png"""
import os

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
G = os.path.join(HERE, "..", "..", "graphics")
OW, FRONT = os.path.join(G, "object_events/pics/people/pokefan_f.png"), os.path.join(G, "trainers/front_pics/pokefan_f.png")

TOP = ((255, 205, 213), (238, 156, 172), (156, 74, 106))                 # light, main, its own dark edge
JEANS = ((205, 230, 255), (172, 205, 246), (123, 164, 222), (74, 106, 164))
HAIR = ((148, 98, 65), (98, 57, 41))


def recolour(path, pal, move):
    im = Image.open(path)
    p = im.getpalette()
    for i, c in pal.items():
        p[i * 3:i * 3 + 3] = c
    out = im.copy()
    out.putpalette(p)
    px = out.load()
    for y in range(im.height):
        for x in range(im.width):
            px[x, y] = move(x, y, px[x, y])
    return im, out


def overworld():
    # 8-10 the red top, 5-7 and 14 the skirt and apron: now jeans. The eyes shared the top's red, so they move to the hair's brown
    return recolour(OW, {8: TOP[0], 9: TOP[1], 10: TOP[2], 14: JEANS[0], 5: JEANS[1], 6: JEANS[2], 7: JEANS[3]},
                    lambda x, y, v: 12 if v == 9 and y < 21 and above_is_face(x, y) else v)


_src = Image.open(OW).load()


def above_is_face(x, y):
    return _src[x, y + 1] == 15                                              # the red sits right on top of the black pupil


def front():
    def move(x, y, v):
        if 43 <= y <= 54 and v in (12, 13) and 20 <= x <= 37 and not (y == 54 and x > 31):                # below the waist the dress becomes jeans (slots 7 and 6)
            return 7 if v == 12 else 6
        return v
    return recolour(FRONT, {12: TOP[1], 13: (205, 123, 131), 9: (230, 213, 197), 7: JEANS[1], 10: HAIR[0], 11: HAIR[1]}, move)


def main():
    res = []
    for name, (a, b), dark in (("overworld", overworld(), (13, 15)), ("front", front(), (4, 8, 15))):
        pa, pb = a.load(), b.load()
        for y in range(a.height):
            for x in range(a.width):
                assert (pa[x, y] == 0) == (pb[x, y] == 0) and (pa[x, y] in dark) == (pb[x, y] in dark), (name, x, y)
        b.save(os.path.join(HERE, "maria", name + ".png"))
        res.append((a, b))
    print("maria: silhouettes and outlines unchanged")
    S = 5
    W = Image.new("RGB", (40 + 144 * S, 40 + 2 * (32 * S + 12) + 64 * S), (115, 160, 140))

    def put(im, x, y):
        m = Image.frombytes("L", im.size, bytes(255 if v else 0 for v in im.tobytes()))
        z = (im.width * S, im.height * S)
        W.paste(im.convert("RGB").resize(z, 0), (x, y), m.resize(z, 0))
    put(res[0][0], 20, 14), put(res[0][1], 20, 26 + 32 * S)
    put(res[1][0], 20, 40 + 64 * S), put(res[1][1], 40 + 64 * S, 40 + 64 * S)
    W.save(os.path.join(HERE, "mockups", "08_maria.png"))


if __name__ == "__main__":
    main()
