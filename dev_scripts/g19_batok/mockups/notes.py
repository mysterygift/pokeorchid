"""G19 notes page: the summit, the Trainers, wild Pokemon, tilesets and budget, and what is left for the owner to settle.
The counts are read from the mockups themselves. Writes g19_4_notes.png beside this file.

usage: .venv/bin/python -B dev_scripts/g19_batok/mockups/notes.py
"""
from common import *
import caves, outside, whiterock

ORDER = ['west_1f', 'west_2f', 'west_3f', 'east_1f', 'east_2f', 'east_3f', 'lower_face', 'east_4f', 'upper_face', 'crevice', 'summit']
NAMES = dict(west_1f='1F', west_2f='2F', west_3f='3F', east_1f='East 1F', east_2f='East 2F', east_3f='NEW East 3F', lower_face='NEW Lower Face',
             east_4f='NEW East 4F', upper_face='NEW Upper Face', crevice='NEW Crevice', summit='NEW Summit')


def table():
    rows = []
    for n in ORDER:
        m = (caves.MAPS.get(n) or outside.MAPS[n])()
        mk = m.marks
        ids = len({v & 1023 for r in m.ids for v in r})
        rows.append((NAMES[n], '%d x %d' % (len(m.ids[0]), len(m.ids)), str(len(mk.get('t', []))), str(len(mk.get('o', []))),
                     str(len(mk.get('i', []))), str(ids)))
    return rows


def main():
    W = 2400
    im = Image.new('RGB', (W, 3000), (24, 26, 32))
    d = ImageDraw.Draw(im)
    f1, fh, f2, fb = font(40, True), font(28, True), font(22), font(22, True)
    d.text((40, 30), 'Mt. Batok (G19): notes', font=f1, fill=(255, 255, 255))
    d.text((40, 86), 'Mockups only: nothing is installed. Counts are read from the mockup maps.', font=f2, fill=(180, 186, 200))

    col_w = (W - 120) // 2
    def section(x, y, head, paras):
        d.text((x, y), head, font=fh, fill=COLOURS['main'])
        y += 44
        for p in paras:
            if p.startswith('- '):
                d.text((x + 6, y), '-', font=f2, fill=(210, 214, 224))
                y = paragraph(d, x + 28, y, p[2:], f2, col_w - 40, (210, 214, 224)) + 6
            else:
                y = paragraph(d, x, y, p, f2, col_w - 10, (210, 214, 224)) + 10
        return y + 26

    x, y = 40, 150
    y = section(x, y, 'At the summit', [
        'A last short cliff and stairs up from the Upper Face to a grassy crown, with a ring of four standing stones and the whole '
        'region in view. Meru, Faber\'s Leader, trains at the top (the owner\'s pick) and offers a one-off sparring battle with a mountain team, Lv 40-42; a hiker resting by the tall grass below the '
        'stairs who talks about the view, and one item in the west corner.',
        'The summit has no legendary of its own: Jirachi waits at the White Rock in its nook on the Upper Face (G17). The view could be a short '
        'scene, the camera panning out over Tosa, or just a line from the hiker.'])
    y = section(x, y, 'Trainers', [
        'Today the five caves have no Trainers at all: one talking NPC and a placeholder sign each. The mockups place 34 Trainer spots, '
        'and the owner wants all 34 (roster in plan_a/staged/TRAINERS.md):',
        '- West side (1F to 3F, before Meru\'s Gym): 10. Hikers, Campers, Picnickers, a Kindler, a Ruin Maniac, Black Belts, Lv 12-16.',
        '- East side (East 1F and 2F, open after the fifth Badge): 7. Lv 32-35.',
        '- The new climb: 17 (East 3F 5, Lower Face 4, East 4F 2, Upper Face 5, Summit 1). Lv 35 at the foot to 39 on the Upper Face. '
        'Experts, Rangers and Ace Trainers higher up; Meru at the Summit.',
        'All Emerald sprites (no FRLG-only ones: Ace Trainers use MAN_3 and WOMAN_5). No rematches. Slots come from the FREE marks in opponents.h. Today\'s talking NPCs stay on new squares, '
        'with the lines they have now. The placeholder signs go.'])
    y = section(x, y, 'Wild Pokemon', [
        'The plan keeps the species each cave has today: Zubat, Geodude, Roggenrola on the west side; Zubat, Geodude, Aron or Machop on '
        'the east.',
        'The levels are a problem on the east side: East 2F is Lv 16-20 and East 1F Lv 17-21, but nobody can get in before Mo\'s Badge '
        '(Mo\'s team is Lv 33-35). Suggest Lv 32-36 there, rising to about 38-42 on the new maps. The west side\'s Lv 12-18 is right '
        'where it is.',
        'None of the caves has water encounters yet: every pool and stream drawn here needs a Surf table (and a fishing one if wanted). '
        'The new outside maps need grass tables too.'])

    x, y = 40 + col_w + 40, 150
    d.text((x, y), 'Every map', font=fh, fill=COLOURS['main'])
    y += 48
    heads = ('Map', 'Size', 'Trainers', 'Items', 'Hidden', 'Metatiles')
    xs = [x, x + 300, x + 470, x + 610, x + 730, x + 860]
    for hx, h in zip(xs, heads):
        d.text((hx, y), h, font=fb, fill=(255, 255, 255))
    y += 34
    for r in table():
        for hx, v in zip(xs, r):
            d.text((hx, y), v, font=f2, fill=(255, 226, 120) if r[0].startswith('NEW') else (210, 214, 224))
        y += 30
    y += 20
    y = section(x, y, 'Tilesets and budget', [
        'Every map, the old five, the new floors and the outside alike: gTileset_General + gTileset_Cave, the pair Mt. Batok uses today. '
        'Caves use the brown cave walls, ledges, ladders and boulders, with Victory Road\'s water, edges and falls. Outside uses General\'s '
        'mountain cliffs, stairs, falls, grass and trees, as Faber Town, Route 302 and Kantu Falls do.',
        'New tiles: none, except the White Rock: Mossdeep\'s small white rock (gTileset_Mossdeep 0x300) copied into gTileset_Cave, '
        '1 metatile and 4 tiles (98 metatile ids and about 80 tiles free), recoloured into its free palette 12 (%d colours). V1 and V2 '
        'in whiterock.png.' % whiterock.colours(whiterock.v2()),
        'Meteor Falls\' and Mt. Chimney\'s tiles were looked at and not needed. Kantu Peak\'s snow is left out: Batok is warm.'])
    y = section(x, y, 'Rules kept', [
        '- The main way up needs Strength at most (Badge 4, the hiker on East 1F). Surf (Badge 5) and Waterfall (Larry\'s stamp) only '
        'open side rooms, items and shortcuts.',
        '- Every water room and dead end has a way back on foot: checked by walking each map with the game\'s rules (ledges one way, falls '
        'need Waterfall to climb). No map has a square you can get to and not leave.',
        '- G2\'s rock Pokemon (East 1F and 2F doors) and the Strength hiker are on their squares. Every old warp is on its old square.',
        '- Long routes stay long: above Faber Town the way goes into the rock and out again four times.'])
    y = section(x, y, 'Picked (25 Dec)', [
        '- Plan A: 6 new maps (East 3F, Lower Face, East 4F, Upper Face, Crevice, Summit).',
        '- The White Rock is small, like the white rock in Mossdeep City: that one metatile, recoloured (V2).',
        '- It stands in a nook at the east end of the Upper Face\'s top shelf: no map of its own.',
        '- The five caves there today re-laid as drawn.',
        '- All 34 Trainer spots filled.',
        '- Meru at the summit. Suggested, for the owner to change: Meru talks first, gives a Black Belt once after the win, then talks of Faber\'s pools.'])
    y = section(x, y, 'Still for the owner to pick', [
        '1. The east side\'s wild levels (suggested Lv 32-42) and which species live in the water.',
        '2. Weather and music outside: as Batok today (no weather, the Mt. Pyre tune), or wind and a route tune on the faces.'])
    im = im.crop((0, 0, W, max(y, 1800) + 20))
    im.save(os.path.join(HERE, 'g19_4_notes.png'))


if __name__ == '__main__':
    main()
