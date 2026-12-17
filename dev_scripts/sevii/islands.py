"""Where each Gym would go, on the maps as they are today. usage: .venv/bin/python -B dev_scripts/sevii/islands.py"""
from sv import *
import nine_island as N9
T = Tiles('sevii_islands'); CW, CH, K = 24, 20, 2

# island, map, crop x y, Leader, Badge and type, Gym pin, scene pin, Gym, scene
SPOTS = (
    ('One Island', 'OneIsland', 0, 0, 'Celio', 'Ferrum Badge, Steel', (14, 2), (14.5, 6.5), 'Upstairs in the Net Center', 'The network machine, with the Ruby and the Sapphire in it'),
    ('Two Island', 'TwoIsland', 24, 0, 'Lostelle', 'Mirage Badge, Psychic', (39, 6.6), (39, 9.6), 'A hall behind the Game Corner, through a door inside it', "Her father's Game Corner, then Berry Forest on Three Island"),
    ('Three Island', 'ThreeIsland', 0, 0, 'Janine', 'Bramble Badge, Poison', (4.5, 4.6), (8, 7.5), 'A walled garden, out of the back door of this house', 'The road, with the old biker gang'),
    ('Four Island', 'FourIsland', 24, 8, 'Lorelei', 'Tundra Badge, Ice', (38.5, 11), (33.5, 24.3), 'A side door just inside Icefall Cave', 'Her house, already there with all the dolls'),
    ('Five Island', 'FiveIsland_MemorialPillar', 0, 37, 'Morty', 'Wisp Badge, Ghost', (10, 47), (9, 41), "A vault under the Memorial Pillar: one new doorway", 'The pillar itself, at night'),
    ('Six Island', 'SixIsland_WaterPath', 0, 0, 'Lucy', 'Chitin Badge, Bug', (.7, 9.5), (6, 13.6), "Pattern Bush, west along the old Green Path. Both come back", "A house on the Water Path that's there already"),
    ('Seven Island', 'SevenIsland_SevaultCanyon', 0, 6, 'Crag', 'Monolith Badge, Rock (to confirm)', None, (16, 22), 'The old key chamber in Sevault Canyon', 'Tanoby Ruins, whose seven doors are shut'),
)

if __name__ == '__main__':
    W, pad, txt, top = CW * 16 * K, 30, 236, 150; o = Image.new('RGB', ((W + pad) * 4 + pad, top + 2 * (CH * 16 * K + txt)), BG); d = ImageDraw.Draw(o)
    d.text((30, 22), 'The eight Gyms, on the islands as they are today', font=font(52, True), fill=INK)
    d.text((30, 90), "Yellow: the Gym's door. Blue: where the Leader's scene starts. The original islands keep their layouts. The only change out of doors is one doorway on Five Island. Nine Island is new.", font=font(27), fill=SOFT)
    warp = next(w for w in maps('SevenIsland_SevaultCanyon')['warp_events'] if 'TANOBY_KEY' in w['dest_map'])
    for n, s in enumerate(SPOTS + (('Nine Island', None, 13, 8, 'Lance', 'Apex Badge, Dragon', (25.5, 13), (25.5, 9.5), 'Inside Navel Rock', 'The two empty nests, at the top and the bottom of the Rock'),)):
        name, m, cx, cy, who, badge, gym, scene, gt, st = s
        if m:
            g = grid(m)
        else:
            q, g = N9.terraces(); N9.dress_terraces(g)
        gym = gym or (warp['x'] + .5, warp['y'])
        im = draw(g, T).convert('RGB').crop((cx * 16, cy * 16, (cx + CW) * 16, (cy + CH) * 16)).resize((W, CH * 16 * K), 0)
        x, y = pad + n % 4 * (W + pad), top + n // 4 * (CH * 16 * K + txt); o.paste(im, (x, y))
        for (a, b), c in ((gym, GOLD), (scene, BLUE)): pin(d, int(x + (a - cx) * 16 * K), int(y + (b - cy) * 16 * K), '', c, 17)
        y += CH * 16 * K + 10; d.text((x, y), f'{name}: {who}', font=font(30, True), fill=INK); d.text((x, y + 38), badge, font=font(23, True), fill=SOFT)
        pin(d, x + 14, y + 86, '', GOLD, 9); yy = paragraph(d, x + 34, y + 73, gt, font(22), W - 40, SOFT, 1.2); pin(d, x + 14, yy + 19, '', BLUE, 9); paragraph(d, x + 34, yy + 6, st, font(22), W - 40, SOFT, 1.2)
    o.save(os.path.join(OUT, 'islands_and_gyms.png')); print(o.size)
