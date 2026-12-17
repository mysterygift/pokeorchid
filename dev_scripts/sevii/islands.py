"""The eight Gyms in their towns. usage: .venv/bin/python -B dev_scripts/sevii/islands.py

site() holds what each town gives up for its Gym, square by square, so S1 can be checked against it.
"""
from sv import *
import nine_island as N9
T = Tiles('sevii_islands'); CW, CH, K = 24, 20, 2
PLAIN = 1


def fill(g, x0, y0, x1, y1, t=PLAIN):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1): g[y][x] = t


def site(m):
    g = grid(m)
    if m == 'OneIsland':                                              # the cliff goes back a column, and the lawn runs on to the Center
        fill(g, 6, 1, 11, 6); stamp(g, 5, 0, [[0x74, 0x7C, 0x7C, 0x7C, 0x7C, 0x7D]])
        for y in range(1, 7): g[y][5] = 0x75
        stamp(g, 4, 6, [[0x71]]); stamp(g, 4, 7, [[0x74, 0x7D, 0x79, 0x79, 0x79, 0x79, 0x79, 0x79]]); stamp(g, 5, 8, [[0x1CE, 0x1CF]]); at = 6, 1
    if m == 'TwoIsland':                                              # the trees beside the Game Corner
        fill(g, 42, 4, 47, 10); g[10][38] = g[10][40]; g[10][40] = g[10][41] = PLAIN; at = 42, 5                # the sign moves to the door's other side, or it'd shut the Gym off
    if m == 'ThreeIsland':                                            # part of the wood beside the road
        stamp(g, 0, 17, [[0x1DC, 0x1DD] * 3 + [0x16]]); fill(g, 0, 18, 6, 24); stamp(g, 0, 25, [[0x1CE, 0x1CF] * 3 + [0x0E]]); at = 1, 19
    if m == 'FourIsland':                                             # one tree; the sign moves
        fill(g, 13, 17, 15, 20); g[21][15] = 3; at = 9, 16
    if m == 'FiveIsland':                                             # the red house, and one column of sand
        fill(g, 10, 3, 15, 8)
        for y in range(3, 9): g[y][9] = 0x75
        g[2][9], g[2][10], g[9][9], g[9][10] = 0x73, 0xC6, 0x7B, 0x79; at = 10, 3
    if m == 'SixIsland': at = 18, 14                                  # open lawn
    if m == 'SevenIsland':                                            # a bite out of the rock; the sign moves
        fill(g, 17, 6, 20, 11); stamp(g, 17, 5, [[0x7B, 0x7C, 0x7C, 0x7C, 0x75]]); g[11][13] = 3; at = 15, 6                                # a lane stays open beside the house: it's the only way up to the Center
    stamp(g, *at, GYM); return g, at


# island, map, crop x y, Leader, Badge and type, what the town gives up, where the Leader is
SPOTS = (
    ('One Island', 'OneIsland', 0, 0, 'Celio', 'Alloy Badge, Steel', 'Four trees, and one column of the cliff', 'At the Gym. Nobody has to look for Celio'),
    ('Two Island', 'TwoIsland', 24, 0, 'Lostelle', 'Mirage Badge, Psychic', 'The trees beside the Game Corner', 'In Berry Forest, with a boy who walks in his sleep'),
    ('Three Island', 'ThreeIsland', 0, 12, 'Janine', 'Bramble Badge, Poison', 'Part of the wood beside the road', 'Among the bikers, in disguise'),
    ('Four Island', 'FourIsland', 4, 8, 'Lorelei', 'Tundra Badge, Ice', 'One tree. The sign moves', 'In Icefall Cave, stopping the ice being taken'),
    ('Five Island', 'FiveIsland', 0, 0, 'Morty', 'Wisp Badge, Ghost', 'One red house, and one column of sand', 'In Lost Cave, off Resort Gorgeous'),
    ('Six Island', 'SixIsland', 0, 8, 'Lucy', 'Chitin Badge, Bug', 'Nothing: the lawn is empty', 'At her house on the Water Path, bored'),
    ('Seven Island', 'SevenIsland', 0, 0, 'Crag', 'Monolith Badge, Rock', 'A bite out of the rock. The sign moves', 'In Sevault Canyon, where the digging is'),
)

if __name__ == '__main__':
    W, pad, txt, top = CW * 16 * K, 30, 190, 150; o = Image.new('RGB', ((W + pad) * 4 + pad, top + 2 * (CH * 16 * K + txt)), BG); d = ImageDraw.Draw(o)
    d.text((30, 22), 'The eight Gyms, in their towns', font=font(52, True), fill=INK)
    d.text((30, 90), "The game's own Gym building, at full size. Everything else on the maps stays where it is.", font=font(27), fill=SOFT)
    for n, s in enumerate(SPOTS + (('Nine Island', None, 22, 8, 'Lance', 'Apex Badge, Dragon', 'New: on the top square of the village', 'At the top of Navel Rock'),)):
        name, m, cx, cy, who, badge, cost, where = s
        if m: g, at = site(m)
        else: q, g = N9.terraces(); N9.dress_terraces(g); at = 34, 15
        cy = min(cy, len(g) - CH); cx = min(cx, len(g[0]) - CW)
        im = draw(g, T).convert('RGB').crop((cx * 16, cy * 16, (cx + CW) * 16, (cy + CH) * 16)).resize((W, CH * 16 * K), 0)
        x, y = pad + n % 4 * (W + pad), top + n // 4 * (CH * 16 * K + txt); o.paste(im, (x, y)); pin(d, int(x + (at[0] + 3.5 - cx) * 16 * K), int(y + (at[1] - .1 - cy) * 16 * K), '', GOLD, 13)
        y += CH * 16 * K + 10; d.text((x, y), f'{name}: {who}', font=font(30, True), fill=INK); d.text((x, y + 38), badge, font=font(23, True), fill=GOLD)
        d.text((x, y + 70), 'Makes room: ' + cost, font=font(21), fill=SOFT); d.text((x, y + 99), 'To find: ' + where, font=font(21), fill=SOFT)
    o.save(os.path.join(OUT, 'islands_and_gyms.png')); print(o.size)
