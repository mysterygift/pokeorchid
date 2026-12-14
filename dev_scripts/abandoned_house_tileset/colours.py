"""Sheet colour -> vanilla Emerald colour, one to one. Only the palette moves: every pixel keeps its place in the shading.

The house (HOUSE) follows the S.S. Cactus: cabin wood (gTileset_InsideShip) and the Captain's Office (gTileset_Facility). Everything
here is a colour found in a vanilla Emerald tileset palette; check() proves the map is one to one and that no two touching
pixels swapped light for dark.
"""

HOUSE = {
    # wood: cap and light plank, wall, wall shade, outline (the ship's cabin walls, with a quieter wall: the ship's own
    # 189,139,57 turned a whole room gold)
    (196, 186, 174): (213, 189, 131), (160, 144, 120): (180, 139, 90), (136, 120, 104): (148, 106, 57), (104, 96, 88): (123, 82, 49),
    # red carpet, stools, stains (the Captain's Office rose; the cabins' orange carpet was too hot)
    (184, 144, 136): (205, 131, 123), (152, 112, 112): (164, 98, 90), (128, 88, 88): (131, 74, 65), (104, 64, 64): (106, 57, 41),
    # green rug (the Captain's Office teal)
    (156, 178, 169): (139, 180, 172), (120, 150, 141): (98, 156, 139), (87, 128, 120): (82, 139, 123),
    # ink, cobweb and glass
    (64, 72, 104): (65, 74, 106), (96, 96, 120): (98, 98, 131),
    # sheets, rocks
    (192, 192, 192): (205, 205, 197), (176, 176, 176): (189, 189, 189), (152, 152, 152): (156, 156, 156),
    (128, 128, 136): (131, 131, 139), (120, 120, 120): (115, 115, 115),
    # yellow weeds
    (228, 228, 171): (238, 238, 189), (208, 208, 112): (213, 213, 115), (176, 160, 96): (180, 164, 98),
}

STONE = {
    # plaster and concrete: caps, trim, wall, wall shade
    (232, 232, 240): (222, 230, 238), (218, 222, 230): (213, 222, 230), (200, 216, 216): (197, 213, 213),
    (184, 192, 184): (172, 189, 172), (152, 164, 152): (131, 164, 148), (232, 232, 216): (238, 238, 213),
    # outlines
    (120, 120, 128): (123, 123, 131), (88, 88, 112): (90, 90, 123), (72, 72, 88): (74, 74, 98),
    # dirt: basement floor, stains, bare earth
    (187, 187, 163): (189, 189, 148), (168, 168, 136): (164, 164, 115), (144, 136, 112): (148, 139, 106),
    (120, 112, 88): (123, 115, 74), (102, 96, 76): (98, 90, 57), (81, 72, 47): (82, 82, 32),
    # cobbles
    (192, 200, 200): (189, 197, 205), (184, 200, 200): (189, 205, 197), (168, 176, 176): (172, 180, 189),
    # water and glass
    (112, 144, 144): (90, 148, 156), (106, 120, 147): (90, 115, 156), (88, 99, 120): (74, 98, 123),
    # pipes, bars, toolbox
    (212, 117, 80): (222, 123, 82), (137, 96, 71): (156, 90, 57), (178, 68, 81): (197, 65, 65), (144, 80, 72): (148, 74, 65),
    # spray paint
    (194, 112, 235): (213, 106, 255), (153, 124, 200): (164, 131, 205), (121, 80, 180): (115, 74, 205),
    # weeds (General's tree greens)
    (181, 199, 123): (131, 197, 98), (134, 157, 94): (90, 156, 57), (85, 121, 71): (57, 139, 49), (48, 81, 47): (57, 82, 0),
    (235, 213, 113): (238, 213, 106), (208, 185, 86): (205, 180, 82), (143, 113, 60): (148, 106, 57),
}


def lum(c):
    return sum(k * (v / 255) ** 2.2 for k, v in zip((.2126, .7152, .0722), c[:3])) ** (1 / 2.2) * 100


def recolour(im, table):
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            c = px[x, y]
            if c[3] and c[:3] in table:
                px[x, y] = table[c[:3]] + (255,)


def check(src, dst, table):
    """one to one, and every pair of touching pixels keeps its light/dark order"""
    assert len(set(table.values())) == len(table), [v for v in table.values() if list(table.values()).count(v) > 1]
    a, b, bad = src.load(), dst.load(), {}
    for y in range(src.height):
        for x in range(src.width):
            for u, v in ((x + 1, y), (x, y + 1)):
                if u < src.width and v < src.height and a[x, y][3] and a[u, v][3]:
                    p, q = a[x, y][:3], a[u, v][:3]
                    if abs(lum(p) - lum(q)) > 2 and (lum(p) - lum(q)) * (lum(b[x, y]) - lum(b[u, v])) <= 0:
                        bad[tuple(sorted((p, q)))] = bad.get(tuple(sorted((p, q))), 0) + 1
    return bad
