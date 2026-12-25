"""G19 route map: the whole of Mt. Batok, low at the bottom, the summit at the top. Each map is a small picture of its proposed layout.
Writes g19_1_route.png beside this file.

usage: .venv/bin/python -B dev_scripts/g19_batok/mockups/route.py
"""
from common import *
import caves, outside

TH = 0.5                   # thumbnail scale of a 1x map picture
BG = (24, 26, 32)
OLD_C, NEW_C, PLAIN_C = (150, 156, 170), COLOURS['main'], (110, 116, 130)

# name: (label, column x, row, kind)   kind: old / new / place (no picture)
NODES = {                      # name: (label, centre x, centre y, kind)
    'summit':     ('Summit', 1250, 430, 'new'),
    'white_rock': ('White Rock (fork)', 1980, 640, 'new'),
    'crevice':    ('Crevice: tunnels A and B', 600, 790, 'new'),
    'upper_face': ('Upper Face', 1250, 790, 'new'),
    'east_4f':    ('East 4F', 1250, 1190, 'new'),
    'lower_face': ('Lower Face', 1250, 1600, 'new'),
    'east_3f':    ('East 3F', 1250, 2010, 'new'),
    'east_2f':    ('East 2F', 1250, 2370, 'old'),
    'faber':      ('Faber Town', 760, 2370, 'place'),
    'r303':       ('Route 303 (north)', 760, 2070, 'place'),
    'west_3f':    ('3F', 260, 2370, 'old'),
    'east_1f':    ('East 1F', 1250, 2730, 'old'),
    'west_2f':    ('2F', 260, 2730, 'old'),
    'r307':       ('Route 307', 1900, 2730, 'place'),
    'west_1f':    ('1F', 260, 3090, 'old'),
    'r302':       ('Route 302', 260, 3360, 'place'),
}

# (a, b, label, new?)
EDGES = [
    ('r302', 'west_1f', 'cave door', 0), ('west_1f', 'west_2f', 'ladder', 0), ('west_2f', 'west_3f', 'ladder', 0), ('west_3f', 'faber', 'west mouth', 0),
    ('faber', 'r303', 'road north', 0),
    ('faber', 'east_2f', 'east mouth', 0), ('east_2f', 'east_1f', 'hole', 0), ('east_1f', 'r307', 'cave door', 0),
    ('east_2f', 'east_3f', 'ladder behind 2 boulders', 1), ('east_3f', 'lower_face', 'cave mouth', 1), ('lower_face', 'east_4f', 'mouth in the top cliff', 1),
    ('east_4f', 'upper_face', 'cave mouth', 1), ('upper_face', 'crevice', 'tunnel A, tunnel B', 1), ('upper_face', 'summit', 'map edge', 1),
    ('upper_face', 'white_rock', 'map edge, optional', 1),
]


def thumb(name):
    if name in caves.MAPS:
        im = caves.MAPS[name]().picture()
    else:
        im = outside.MAPS[name]().picture()
    return im.resize((int(im.width * TH), int(im.height * TH)), Image.LANCZOS)


def main():
    W, H = 2700, 3460
    im = Image.new('RGB', (W, H), BG)
    d = ImageDraw.Draw(im)
    f1, f2, f3, f4 = font(40, True), font(22), font(24, True), font(19)
    d.text((40, 30), 'Mt. Batok, all the way up (G19): the route', font=f1, fill=(255, 255, 255))
    paragraph(d, 40, 90, 'Low at the bottom, the summit at the top, each map a small picture of its proposed layout. Grey: the five maps there today, re-laid. Yellow: new maps. '
                         'Plan A, drawn here: 6 new maps (East 3F, Lower Face, East 4F, Upper Face, Crevice, Summit), plus the White Rock as a 7th, '
                         'or as a nook on the Upper Face (still 6). The main way never needs more than Strength (Badge 4, the hiker on East 1F): '
                         'Surf and Waterfall only open side rooms and shortcuts.', f2, 2560, (195, 200, 215))
    box = {}
    for n, (label, x, y, kind) in NODES.items():
        if kind == 'place':
            w, h = 200, 60
            r = (x - w // 2, y - h // 2, x + w // 2, y + h // 2)
            d.rounded_rectangle(r, 12, fill=(48, 70, 52), outline=PLAIN_C, width=3)
            tw = d.textlength(label, font=f3)
            d.text((x - tw / 2, y - 15), label, font=f3, fill=(225, 235, 225))
            box[n] = r
            continue
        t = thumb(n)
        r = (x - t.width // 2, y - t.height // 2, x + t.width // 2 + t.width % 2, y + t.height // 2 + t.height % 2)
        c = NEW_C if kind == 'new' else OLD_C
        im.paste(t, (r[0], r[1]))
        d.rectangle((r[0] - 4, r[1] - 4, r[2] + 3, r[3] + 3), outline=c, width=4)
        tag_ = ('NEW  ' if kind == 'new' else '') + label
        tw = d.textlength(tag_, font=f3)
        d.rectangle((r[0] - 4, r[1] - 36, r[0] + tw + 12, r[1] - 4), fill=c)
        d.text((r[0] + 4, r[1] - 34), tag_, font=f3, fill=(20, 20, 20))
        box[n] = r

    def anchor(r, other):
        cx, cy = (r[0] + r[2]) / 2, (r[1] + r[3]) / 2
        ox, oy = (other[0] + other[2]) / 2, (other[1] + other[3]) / 2
        if abs(ox - cx) > abs(oy - cy) * 1.2:
            return (r[2] + 4 if ox > cx else r[0] - 4, cy)
        return (cx, r[1] - 40 if oy < cy else r[3] + 4)

    for a, b, label, new in EDGES:
        p, q = anchor(box[a], box[b]), anchor(box[b], box[a])
        c = NEW_C if new else OLD_C
        d.line((p, q), fill=c, width=6 if new else 4)
        for pt, other in ((p, q), (q, p)):
            d.ellipse((pt[0] - 8, pt[1] - 8, pt[0] + 8, pt[1] + 8), fill=c)
        mx, my = (p[0] + q[0]) / 2, (p[1] + q[1]) / 2
        tw = d.textlength(label, font=f4)
        lx = mx + 14 if abs(p[0] - q[0]) < 30 else mx - tw / 2
        ly = my - 12 if abs(p[0] - q[0]) < 30 else my - 34
        d.rectangle((lx - 5, ly - 2, lx + tw + 5, ly + 25), fill=BG)
        d.text((lx, ly), label, font=f4, fill=c)

    # the climb, as a height bar
    d.line((60, 3300, 60, 330), fill=(90, 96, 110), width=4)
    d.polygon([(46, 340), (74, 340), (60, 310)], fill=(90, 96, 110))
    d.text((40, 276), 'higher', font=f4, fill=(140, 146, 160))

    # right-hand panel: the counts and plan B
    x0, y0 = 1700, 1000
    d.rounded_rectangle((x0, y0, W - 40, y0 + 560), 18, fill=(34, 37, 46), outline=(70, 76, 90), width=2)
    lines = [
        ('Plan A: 6 new maps (drawn)', f3, (255, 255, 255)),
        ('Above Faber Town the way goes into the rock four times and out four times: East 2F and 3F, out on the Lower Face, East 4F, '
         'out on the Upper Face, then tunnels A and B in the Crevice, each a shelf higher, and out to the Summit. The stretches get '
         'shorter as the climb goes on, but the whole is long: long routes stay long.', f2, (200, 205, 215)),
        ('', f2, None),
        ('Plan B: 4 new maps', f3, (255, 255, 255)),
        ('East 3F, Lower Face, Upper Face (no tunnels: stairs up all four shelves) and Summit; no East 4F, no Crevice. The Lower Face\'s top '
         'cliff is the Upper Face\'s bottom edge. Quicker to build, but one long climb outside and less in and out.', f2, (200, 205, 215)),
        ('', f2, None),
        ('The White Rock', f3, (255, 255, 255)),
        ('A: its own small map off the Upper Face\'s top shelf (drawn). B: a nook at the east end of that shelf, no new map. '
         'Either way it is off the main way and needs no move.', f2, (200, 205, 215)),
        ('', f2, None),
        ('Tilesets', f3, (255, 255, 255)),
        ('Every map, inside and out: gTileset_General + gTileset_Cave, as the five Batok maps use today. The only new art is the White Rock '
         '(9 metatiles in Cave\'s free palette 12).', f2, (200, 205, 215)),
    ]
    y = y0 + 26
    for text, f, c in lines:
        if not text:
            y += 14; continue
        y = paragraph(d, x0 + 28, y, text, f, W - x0 - 100, c) + 8 if c else y
    im.save(os.path.join(HERE, 'g19_1_route.png'))
    return im


if __name__ == '__main__':
    main()
