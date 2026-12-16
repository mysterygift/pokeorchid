"""Two pictures of the whole region: what is there today, and where the new pieces would go.

Places sit on the region map's own grid (cell x, y is at ((x + 1) * 8, (y + 2) * 8) in ref/tiksi_terrain.png).
usage: .venv/bin/python -B dev_scripts/tiksi/mock_region.py
"""
from tk import *

REF = os.path.join(ROOT, 'dev_scripts', 'orchid_ui', 'ref')
BG, INK, GOLD, RED, SOFT = (24, 26, 34), (255, 255, 255), (255, 210, 90), (255, 92, 80), (206, 212, 226)

# map -> region-map box (x, y, w, h)
BOX = {'Route401': (0, 11, 10, 2), 'Route402': (2, 9, 1, 2), 'Route403': (0, 2, 1, 3), 'Route404': (1, 1, 6, 2), 'Route405': (6, 2, 1, 5), 'Route406': (7, 1, 7, 1),
       'Route407': (7, 7, 2, 4), 'Route408': (14, 2, 5, 2), 'Route409': (19, 3, 3, 1), 'Route410': (8, 12, 1, 1), 'TanobyDelta': (8, 13, 1, 1), 'FurongVillage': (10, 11, 1, 1),
       'UbeCity': (6, 7, 1, 1), 'TanglynTown': (14, 1, 1, 1), 'DrakeBaseCamp': (2, 3, 1, 1), 'MtDrake_NorthFace': (2, 4, 1, 1), 'MtDrake_WestFace': (1, 5, 1, 1),
       'MtDrake_Peak': (2, 6, 1, 1), 'MtDrake_SouthFace': (2, 8, 1, 1), 'FrigoCave_Exterior': (22, 3, 1, 1), 'GavaniPath': (0, 13, 1, 1), 'FerrumShrine': (0, 5, 1, 1), 'RegolisShrine': (0, 1, 1, 1)}


def terrain(k, name='tiksi_terrain.png'):
    t = Image.open(os.path.join(REF, name)).convert('RGB')
    return t.resize((t.width * k // 8, t.height * k // 8), 0)


def pin(d, x, y, n, fill, r=19, ink=(24, 26, 34)):
    d.ellipse((x - r - 3, y - r - 3, x + r + 3, y + r + 3), fill=(24, 26, 34)); d.ellipse((x - r, y - r, x + r, y + r), fill=fill)
    f = font(24, True); d.text((x - d.textlength(str(n), font=f) / 2, y - 14), str(n), font=f, fill=ink)


def label(d, x, y, t, f, fill=INK):
    for a in (-2, 0, 2):
        for b in (-2, 0, 2): d.text((x + a, y + b), t, font=f, fill=BG)
    d.text((x, y), t, font=f, fill=fill)


def today():
    K, top, side = 64, 120, 660
    bg = terrain(K); bg = Image.blend(bg, Image.new('RGB', bg.size, BG), .62).crop((0, 0, 25 * K, 17 * K))
    o = Image.new('RGB', (bg.width + side, top + bg.height), BG); o.paste(bg, (0, top)); d = ImageDraw.Draw(o)
    at = lambda x, y: (int((x + 1) * K), int(top + (y + 2) * K))
    for m, (x, y, w, h) in BOX.items():
        l, c = layout(m); t = Tiles(l['secondary_tileset'].replace('gTileset_', '') and SNAKE[l['secondary_tileset']])
        im = Image.new('RGBA', (l['width'] * 16, l['height'] * 16))
        for i, v in enumerate(c): im.paste(t.img(v & 1023), (i % l['width'] * 16, i // l['width'] * 16))
        o.paste(im.convert('RGB').resize((w * K, h * K), Image.LANCZOS), at(x, y)); p = at(x, y)
        d.rectangle((*p, p[0] + w * K, p[1] + h * K), outline=(24, 26, 34), width=2)
    f = font(20, True)
    for t, x, y in (('Regolis Shrine', 1.1, .45), ('Route 403', 1.1, 4.3), ('Route 404', 3.4, 2.1), ('Drake Base Camp', 3.1, 3.3), ('Ferrum Shrine', -.95, 6.1), ('Mt. Drake', 3.1, 5.6), ('Route 402', 3.1, 9.7), ('Gavani Path', 1.1, 13.5),
                    ('Route 401', 4.2, 12.25), ('Route 410', 9.1, 12.5), ('Tanoby Delta', 9.1, 13.5), ('Furong Village', 11.1, 11.3), ('Route 407', 9.1, 8.5), ('Ube City', 4.6, 7.35), ('Route 405', 7.1, 4.3), ('Route 406', 9.6, .6),
                    ('Tanglyn Town', 14.3, .5), ('Route 408', 16, 2.2), ('Route 409', 19.5, 4.1), ('Frigo Cave', 22, 2.5)): label(d, *at(x, y), t, f)
    for n, x, y in ((1, 6.5, 7), (1, 7, 7.5), (2, 8.5, 13), (3, 1, 2.55), (4, 14.7, 1.8), (5, 11.3, 12), (6, 13.95, 1), (6, 10.1, 11.95)): pin(d, *at(x, y), n, RED, ink=INK)
    d.text((30, 26), 'Tiksi today', font=font(48, True), fill=INK)
    x, y = bg.width + 30, top + 4
    for n, t, b in ((1, 'Ube City is cut off', 'No road joins it to Route 405 or Route 407, though both paths run up to its edge.'),
                    (2, 'Tanoby Delta is cut off', 'Route 410 ends at a blank edge. The delta has no way in at all.'),
                    (3, 'Route 403 is a trap', 'The drop from Mt. Drake leads in, trees block the way on to Route 404, and the ledge is one-way. Only Fly or Teleport gets out.'),
                    (4, "Tanglyn's two houses don't open", 'The way in is set one tile above each door, so walking up to it does nothing.'),
                    (5, 'Nobody can get here', 'Nothing in Tosa leads to Furong Village yet. Only the debug menu does.'),
                    (6, 'Two leftover shortcuts', 'Doors in Furong and Tanglyn lead straight into Gavani Path and Frigo Cave, past the routes.')):
        pin(d, x + 20, y + 22, n, RED, ink=INK); d.text((x + 56, y + 6), t, font=font(27, True), fill=GOLD)
        y = paragraph(d, x + 56, y + 42, b, font(22), side - 110, SOFT, 1.25) + 20
    y += 10; d.text((x, y), 'And across the whole region', font=font(27, True), fill=GOLD); y += 40
    for b in ('No trainers, items or hidden items anywhere.', 'All ten routes are flat grass with one straight path. Route 403, the desert, and Route 409, the frozen one, are green too.',
              "Each Regi's dungeon is the Regi's own room. Mt. Drake's three floors are empty.", 'The Regis are all Lv. 40, among wild Pokémon of Lv. 57 to 65.',
              "The five Guardians have teams written, but only talk. Matt has no battle."):
        d.ellipse((x + 4, y + 9, x + 12, y + 17), fill=GOLD); y = paragraph(d, x + 26, y, b, font(22), side - 80, SOFT, 1.25) + 10
    o.save(os.path.join(OUT, 'region_today.png')); print(o.size)


NEW, DEEP, HOLD, COLD = (255, 210, 90), (120, 214, 255), (190, 160, 240), (236, 246, 255)


def plan():
    K, top, side = 64, 120, 760
    bg = terrain(K, 'tiksi_towns_routes.png').crop((0, 0, 25 * K, 17 * K))
    o = Image.new('RGB', (bg.width + side, top + bg.height + 24), BG); o.paste(bg, (0, top)); d = ImageDraw.Draw(o)
    at = lambda x, y: (int((x + 1) * K), int(top + (y + 2) * K))
    def dashed(pts, fill, width=6, step=20):
        import math
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            n = int(math.hypot(x1 - x0, y1 - y0) // step)
            for i in range(0, n, 2): d.line((x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n, x0 + (x1 - x0) * (i + 1) / n, y0 + (y1 - y0) * (i + 1) / n), fill=fill, width=width)
    # the one cold place (look A), and the old tunnels under the towns
    c = at(18.85, 2.2) + at(23.3, 4.35); d.rounded_rectangle(c, 14, outline=BG, width=12); d.rounded_rectangle([c[0] + 3, c[1] + 3, c[2] - 3, c[3] - 3], 12, outline=COLD, width=6)
    label(d, *at(19.0, 1.6), 'the only cold place', font(22, True), COLD)
    dashed([at(10.5, 11.2), at(8.2, 9.0), at(6.9, 7.9)], HOLD); dashed([at(6.3, 7.2), at(4.7, 5.2), at(2.9, 3.8)], HOLD); dashed([at(3, 3.2), at(8.5, 2.6), at(14.2, 1.9)], HOLD)
    f = font(21, True)
    for t, x, y in (('Furong Village', 11.1, 11.35), ('Ube City', 4.55, 7.65), ('Drake Base Camp', 2.95, 2.95), ('Tanglyn Town', 13.2, .4), ('401', 4.4, 11.05), ('402', 1.55, 9.6), ('403', -.9, 3.2), ('404', 4.2, .55), ('405', 5.35, 3.4),
                    ('406', 10.6, .55), ('407', 8.0, 8.3), ('408', 16.6, 2.5), ('409', 20.2, 2.5), ('410', 8.95, 12.2)): label(d, *at(x, y), t, f)
    P = ((1, 0.5, 13.5, DEEP), (2, 0.5, 5.5, DEEP), (3, 0.5, 1.5, DEEP), (4, 22.5, 3.5, DEEP), (5, 2.5, 5.6, DEEP), (6, 8.5, 13.5, DEEP),
         (7, 7.6, 4.6, NEW), (8, 4.2, 8.75, NEW), (8, 11.6, 2.15, NEW), (8, 18.0, 5.0, NEW), (9, 9.35, 10.2, HOLD), (10, 10.6, 12.6, HOLD))
    for n, x, y, c in P: pin(d, *at(x, y), n, c, 22)
    d.text((30, 26), 'Tiksi: where the new pieces go', font=font(48, True), fill=INK)
    x, y = bg.width + 30, top
    def head(t, c):
        nonlocal y
        d.text((x, y), t, font=font(28, True), fill=c); y += 42
    def item(n, t, b, c):
        nonlocal y
        pin(d, x + 22, y + 20, n, c, 18); d.text((x + 58, y + 4), t, font=font(24, True), fill=INK)
        y = paragraph(d, x + 58, y + 34, b, font(21), side - 120, SOFT, 1.22) + 11
    head('Already there, made into real dungeons', DEEP)
    item(1, 'Gavani Path', 'Charged crystals that open and shut the way. Regieleki.', DEEP)
    item(2, 'Ferrum Shrine', 'An old iron mine with lifts, like Iron Island. Registeel.', DEEP)
    item(3, 'Regolis Shrine', 'A buried desert temple in a sandstorm, like Route 228. Regirock.', DEEP)
    item(4, 'Frigo Cave', 'Sliding ice and thin floors, like Snowpoint Temple. The one frozen place in a dry land. Regice.', DEEP)
    item(5, 'Mt. Drake and the Tiksi Temple', 'The Mt. Coronet of Tiksi: up through the mist to a ruin on the summit. Regidrago and Matt.', DEEP)
    item(6, 'Tanoby Delta', 'The five sealed chambers open, each with an Unown puzzle, like the Solaceon Ruins.', DEEP)
    y += 8; head('New places (picked, names are drafts)', NEW)
    item(7, 'Rimba Wood', 'Dry thorn trees, dark inside, off Route 405. Walked with a partner, like Eterna Forest.', NEW)
    item(8, 'Three lakes', 'Lake Rasa, Lake Ingat and Lake Tekad, the only green for miles: Mesprit, Uxie and Azelf.', NEW)
    y += 8; head('Last, and left for the story', HOLD)
    item(9, 'The old tunnels', 'Smugglers\' ways under the four towns: shortcuts and digging, like the Underground.', HOLD)
    item(10, "Furong's sea caves", "Left empty for Tycoon Choi's quest.", HOLD)
    o.save(os.path.join(OUT, 'region_plan.png')); print(o.size, y)


SNAKE = {'gTileset_TosaPort': 'tosa_port', 'gTileset_Dewford': 'dewford', 'gTileset_Lavaridge': 'lavaridge', 'gTileset_UbeCity': 'ube_city', 'gTileset_Lilycove': 'lilycove',
         'gTileset_TanobyDelta': 'tanoby_delta', 'gTileset_Cave': 'cave', 'gTileset_MeteorFalls': 'meteor_falls'}

if __name__ == '__main__':
    today(); plan()
