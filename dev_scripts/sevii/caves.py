"""Soval Trench and Magma Pass, where Kyogre and Groudon sleep. Hoenn's own caves, back out of git; no new tiles.

usage: .venv/bin/python -B dev_scripts/sevii/caves.py
"""
from sea import *
H = 'data/layouts/%s/map.bin'
# squares of Lavaridge's set that have been reused since, and the same pictures where they are now
MOVED = {0x27B: 0x3C1, 0x27C: 0x3C2, 0x27E: 0x3C4, 0x27F: 0x3C5, 0x289: 0x3CD}
FLOOR, WALL = 0x3A2, 0x274


def magma(name, w):
    """a Magma Hideout map with Team Magma's machines taken out"""
    g = old(H % name, w); kit = set(range(0x358, 0x3A0)) | {0x3A8, 0x3A9} - {0x35F}; gone = {(x, y) for y, r in enumerate(g) for x, v in enumerate(r) if v in kit}
    for x, y in gone: g[y][x] = FLOOR
    return [[MOVED.get(v, v) for v in r] for r in g], gone


def groudon():
    g, gone = magma('MagmaHideout_4F', 59)
    for x0, x1, y in ((7, 8, 2), (7, 10, 3), (12, 15, 2), (3, 4, 4), (3, 4, 5), (41, 44, 13), (41, 44, 14), (47, 48, 14), (27, 30, 9)):
        for x in range(x0, x1 + 1): g[y][x] = WALL
    g[18][13], g[19][13], g[19][14] = 0x2BD, 0x215, 0x2BD
    return g


def trench():
    g = cut(old(H % 'Underwater_Route127', 80), 20, 12, 59, 59); g[0][4] = 0x22E
    return g


if __name__ == '__main__':
    L = Tiles('lavaridge')
    a = draw(trench(), Tiles('underwater')).convert('RGB').crop((0, 0, 400, 480))
    b = draw(old(H % 'MarineCave_End', 27), Tiles('cave')).convert('RGB'); mon(b, 'kyogre', 9, 21); person(b, 'brendan/walking', 10, 27, 1)
    g1, _ = magma('MagmaHideout_2F_1R', 33); c = draw(g1, L).convert('RGB'); person(c, 'team_magma/maxie', 13, 17, 1); person(c, 'brendan/walking', 13, 20, 1); c = c.crop((0, 11 * 16, 33 * 16, 37 * 16))
    e = draw(groudon(), L).convert('RGB'); mon(e, 'groudon', 16, 15); person(e, 'brendan/walking', 16, 22, 1); e = e.crop((0, 0, 59 * 16, 27 * 16))
    K = 2; o = Image.new('RGB', (2060, 2400), BG); d = ImageDraw.Draw(o); big = lambda i, k=K: i.resize((i.width * k, i.height * k), 0)
    d.text((30, 22), 'Soval Trench and Magma Pass', font=font(46, True), fill=INK)
    d.text((30, 84), "Both open once the story is over and Lugia and Ho-Oh are caught. They're Hoenn's own sea floor and caves, and need no new tiles.", font=font(24), fill=SOFT)
    y = 140; o.paste(big(a), (30, y)); pin(d, 30 + int(4.5 * 32), y + 60, 1); o.paste(big(b), (860, y)); pin(d, 860 + 9 * 32 + 70, y + 20 * 32, 2)
    X = 1750; w = 285
    d.text((X, y), 'Soval Trench', font=font(30, True), fill=GOLD); yy = paragraph(d, X, y + 44, 'Under the water between Six and Seven Island.', font(20), w, SOFT, 1.25) + 16
    for n, t in ((1, 'The cave mouth. Until the end a fall of rock blocks it, and you can swim past.'), (2, "Kyogre, as it is. No Red or Blue Orb, and no Primal form.")): pin(d, X + 14, yy + 14, n); yy = paragraph(d, X + 40, yy, t, font(20), w - 40, SOFT, 1.25) + 14
    y += a.height * K + 40; o.paste(big(c, 2), (30, y)); pin(d, 30 + int(15.2 * 32), y + int(7 * 32), 3)
    x2 = 30 + c.width * 2 + 30; ek = e.resize((int(e.width * 1), e.height), 0); o.paste(ek, (x2, y)); pin(d, x2 + 16 * 16 + 45, y + 14 * 16, 4)
    yy = y + e.height + 24; w = e.width
    d.text((x2, yy), 'Magma Pass', font=font(30, True), fill=GOLD); yy = paragraph(d, x2, yy + 44, "Under Mt. Ember. The back wall of the Ruby's chamber has cracked open.", font(22), w, SOFT, 1.25) + 16
    for n, t in ((3, "Maxie, alone, talking about the kid who is Hoenn's Champion now, and wondering where Archie is. He sees you, says excuse me, and leaves. That's the last of him."), (4, 'Groudon, at the far end, past the stairs and round the lava. It stands on the lava and waits for you at the shore.')):
        pin(d, x2 + 14, yy + 14, n); yy = paragraph(d, x2 + 42, yy, t, font(22), w - 44, SOFT, 1.25) + 14
    o = o.crop((0, 0, o.width, y + c.height * 2 + 30)); o.save(os.path.join(OUT, 'two_caves.png')); print(o.size)
