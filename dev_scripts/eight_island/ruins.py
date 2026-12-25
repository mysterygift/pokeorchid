"""The Abyssal Ruins, mocked up (read only: nothing here writes to a map, a script or a tileset).

The owner's two pointers, 25 Dec 2026: put the ruins on gTileset_Underwater if there's room, and take inspiration from FireRed's
Tanoby chambers. So every chamber here is cut from pieces that exist:
  * walls, back wall and the carved slabs: FireRed's Tanoby chamber (gTileset_TanobyRuins, data/tilesets/secondary/tanoby_ruins_frlg),
    the Monean Chamber's pieces;
  * the doorway: Orchid's Tanoby Delta door (gTileset_TanobyChamber 0x3A2-0x3A9), with the dark opening 0x3B4 when it's open;
  * the hatch from the sea floor and the Braille plaque: Emerald's Underwater_SealedChamber (gTileset_Underwater);
  * statues, cracked rocks, boulders and item balls: the game's own object sprites.
They're recoloured into one underwater palette. V1 is a straight 1:1 remap onto gTileset_Underwater's own colours; V2 is the
colour and shading pass. The pieces were already drawn in three-quarter view, so the perspective comes with them.

usage: .venv/bin/python -B dev_scripts/eight_island/ruins.py      -> dev_scripts/eight_island/mockups/ruins_*.png
"""
import colorsys, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
from frlg import FTiles                                               # noqa: E402
from sv import *                                                      # noqa: E402,F403
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, 'mockups')
K = 3
MISC = os.path.join(ROOT, 'graphics', 'object_events', 'pics', 'misc')
SRC = {'f': FTiles('tanoby_ruins_frlg', 'general_frlg'), 'd': Tiles('tanoby_chamber'), 'u': Tiles('underwater')}

# ------------------------------------------------------------------------------------------------ the kit
FLOOR = ('f', 0x288)
DOOR_SHUT = [[('d', 0x3A2), ('d', 0x3A8), ('d', 0x3A4)], [('d', 0x3A5), ('d', 0x3A9), ('d', 0x3A7)]]
DOOR_OPEN = [[('d', 0x3A2), ('d', 0x3B4), ('d', 0x3A4)], [('d', 0x3A5), ('d', 0x3B4), ('d', 0x3A7)]]
PLAQUE = ('u', 0x270)                                                 # Emerald's "GO UP HERE" plaque


def room(w, h, exit_x=None):
    """a Tanoby chamber w by h: back wall three rows deep with pillars every third square, two-square left wall, one-square right"""
    g = [[FLOOR] * w for _ in range(h)]
    for x in range(2, w - 2):
        pillar = (x - 3) % 3 == 0 and 3 <= x <= w - 4
        g[0][x] = ('f', 0x286 if pillar else 0x284); g[1][x] = ('f', 0x28C if pillar else 0x287)
        g[2][x] = ('f', 0x28E if pillar else 0x2DD if (x - 4) % 3 == 0 else 0x2DC)
    g[0][0], g[0][1], g[0][w - 2], g[0][w - 1] = ('f', 0x2C0), ('f', 0x294), ('f', 0x29C), ('f', 0x28F)
    g[1][0], g[1][1], g[1][w - 2], g[1][w - 1] = ('f', 0x2AC), ('f', 0x296), ('f', 0x297), ('f', 0x2AF)
    g[2][0], g[2][1], g[2][w - 2], g[2][w - 1] = ('f', 0x2AC), ('f', 0x29E), ('f', 0x29F), ('f', 0x2AF)
    for y in range(3, h - 1): g[y][0], g[y][1], g[y][w - 1] = ('f', 0x2AC), ('f', 0x290), ('f', 0x2AF)
    g[h - 1] = [('f', 0x2B4), ('f', 0x298)] + [('f', 0x2B5)] * (w - 3) + [('f', 0x2B7)]
    if exit_x is not None: g[h - 1][exit_x] = ('f', 0x2B6); g[h - 2][exit_x] = ('f', 0x2C1)
    return g


def slab(g, x, y, n, carved=()):
    """a free-standing carved slab n long: top, the dotted front, and its shadow below and to the right"""
    top = [('f', 0x2A5)] + [('f', 0x2C3 if i in carved else 0x2A1) for i in range(1, n - 1)] + [('f', 0x2A6)]
    front = [('f', 0x2AD)] + [('f', 0x2D6 if i in carved else 0x2B9) for i in range(1, n - 1)] + [('f', 0x2AE), ('f', 0x2BF)]
    shadow = [('f', 0x2BC)] * n + [('f', 0x2BE)]
    stamp(g, x, y, [top, front, shadow])


def door(g, x, shut=True):
    """a doorway in the back wall, centred on x"""
    stamp(g, x - 1, 1, DOOR_SHUT if shut else DOOR_OPEN)


def side_gap(g, y, left=False):
    """an opening in a side wall, two squares tall, to the next chamber"""
    for j in (y, y + 1):
        if left: g[j][0] = ('d', 0x3B4); g[j][1] = FLOOR
        else: g[j][len(g[0]) - 1] = ('d', 0x3B4)


# ------------------------------------------------------------------------------------------------ colour passes
def _cls(c):
    r, gg, b = c[:3]; h, l, s = colorsys.rgb_to_hls(r / 255, gg / 255, b / 255)
    if s < .06 or l < .1: return 'dark' if l < .35 else 'grey'
    if .38 < h < .6: return 'stone'                                   # the slabs: teal
    if h < .34 or h > .9: return 'sand'                               # floor, its olive shadows, the bricks and the door's gold: one ramp, so shadows stay darker than floor
    return 'other'


RAMPS = {
    'V1': {'sand': [(82, 74, 156), (82, 74, 156), (65, 24, 164), (57, 41, 139), (49, 8, 156), (24, 0, 131), (16, 8, 115), (8, 8, 82)],      # the sea floor's own (palettes 9, 10)
           'stone': [(213, 213, 255), (197, 164, 255), (156, 156, 255), (131, 131, 255), (106, 106, 246), (74, 74, 222), (57, 16, 164)],
           'grey': [(197, 164, 255), (148, 115, 222), (115, 74, 205)], 'dark': [(24, 0, 123), (8, 8, 65)],
           'other': [(180, 148, 255), (148, 115, 222), (115, 74, 205), (90, 49, 180)]},
    # V2: worked stone is greyer and colder than the purple rock round it, so the ruins read as built; the floor is the sea floor's
    # blue; shadows go one step deeper, and the tops of the slabs catch the light from the surface (the lightest step is cyan)
    'V2': {'sand': [(96, 112, 192), (80, 96, 176), (72, 88, 168), (56, 72, 152), (48, 56, 136), (32, 40, 112), (24, 24, 88), (16, 16, 64)],
           'stone': [(200, 240, 248), (160, 208, 232), (128, 176, 216), (104, 144, 200), (80, 112, 176), (56, 80, 144), (32, 48, 104)],
           'grey': [(176, 200, 232), (128, 152, 200), (88, 104, 160)], 'dark': [(24, 24, 72), (8, 8, 40)],
           'other': [(176, 192, 232), (136, 152, 208), (104, 112, 184), (72, 80, 152)]},
}


def recolour(im, ramp):
    """each kind of colour goes onto its ramp by brightness, lightest to darkest, as a palette swap would"""
    px = im.load(); w, h = im.size; seen = {}
    for y in range(h):
        for x in range(w):
            c = px[x, y]
            if c[3]: seen.setdefault(_cls(c), set()).add(c[:3])
    lut = {}
    for k, cs in seen.items():
        cs = sorted(cs, key=lambda c: -(c[0] * 3 + c[1] * 6 + c[2]))
        r = RAMPS[ramp][k]
        for i, c in enumerate(cs): lut[c] = r[min(len(r) - 1, i * len(r) // max(1, len(cs)))]
    for y in range(h):
        for x in range(w):
            c = px[x, y]
            if c[3]: px[x, y] = lut[c[:3]] + (255,)
    return im


def render(g, ramp='V2'):
    im = Image.new('RGBA', (len(g[0]) * 16, len(g) * 16), (0, 0, 0, 255))
    for y, r in enumerate(g):
        for x, (s, v) in enumerate(r):
            a = SRC[s].img(v); im.paste(a, (x * 16, y * 16), a)
    return recolour(im, ramp) if ramp else im


def sprite(im, f, x, y, frame=0, w=16, h=None):
    s = Image.open(f); h = h or s.height; s = s.crop((frame * w, 0, frame * w + w, h))
    a = s.convert('RGBA'); z = Image.new('L', s.size); z.putdata([255 if v else 0 for v in s.getdata()]); a.putalpha(z)
    im.paste(a, (x * 16 + 8 - w // 2, y * 16 + 16 - h), a)


def obj(im, kind, x, y):
    f = {'boulder': 'pushable_boulder.png', 'rock': 'breakable_rock.png', 'statue': 'statue.png', 'ball': 'ball_poke.png'}[kind]
    sprite(im, os.path.join(MISC, f), x, y, w=16, h=16 if kind in ('ball', 'rock', 'boulder') else 32)


def diver(im, x, y, frame=0):
    sprite(im, os.path.join(ROOT, 'graphics', 'object_events', 'pics', 'people', 'brendan', 'underwater.png'), x, y, frame, w=32, h=32)


# ------------------------------------------------------------------------------------------------ Braille
DOTS = {'A': '1', 'B': '12', 'C': '14', 'D': '145', 'E': '15', 'F': '124', 'G': '1245', 'H': '125', 'I': '24', 'J': '245', 'K': '13', 'L': '123',
        'M': '134', 'N': '1345', 'O': '135', 'P': '1234', 'Q': '12345', 'R': '1235', 'S': '234', 'T': '2345', 'U': '136', 'V': '1236', 'W': '2456',
        'X': '1346', 'Y': '13456', 'Z': '1356', '.': '256', ',': '2', '?': '236', '!': '235', ':': '25', ' ': ''}
for _d, _l in zip('1234567890', 'ABCDEFGHIJ'): DOTS[_d] = DOTS[_l]   # the game's font has no number sign: 1 is written as A


def braille(lines, dot=5, gap=4, cellgap=8, ink=(56, 56, 72), paper=(248, 248, 248)):
    """the message box the game shows for a Braille plaque: six-dot cells, one per letter, the lines as the script breaks them"""
    cw = dot * 2 + gap; ch = dot * 3 + gap * 2; n = max(len(l) for l in lines)
    W = n * (cw + cellgap) + 40; H = len(lines) * (ch + 14) + 30
    im = Image.new('RGB', (W, H), paper); d = ImageDraw.Draw(im)
    d.rectangle((2, 2, W - 3, H - 3), outline=(112, 200, 248), width=4)
    for j, line in enumerate(lines):
        for i, c in enumerate(line):
            for k in DOTS.get(c, ''):
                k = int(k) - 1; cx = 20 + i * (cw + cellgap) + (k // 3) * (dot + gap); cy = 16 + j * (ch + 14) + (k % 3) * (dot + gap)
                d.ellipse((cx, cy, cx + dot, cy + dot), fill=ink)
    return im


# ------------------------------------------------------------------------------------------------ the chambers
# Each: (file name, title, the room, things in it, the Braille plaques, notes). A plaque is (x, y, lines, meaning, what it asks for).
def gate_hall():
    g = room(21, 15, exit_x=10)
    door(g, 10, shut=True)                                            # the Deep Door
    slab(g, 3, 4, 5, carved=(2,)); slab(g, 13, 4, 5, carved=(2,))     # the two plaques either side of the Deep Door
    slab(g, 3, 9, 4); slab(g, 14, 9, 4)
    side_gap(g, 7, left=True); side_gap(g, 7)
    g[12][10] = PLAQUE
    things = [('diver', 13, 13), ('ball', 18, 12)]
    plaques = [((10, 12), ['THE SEA LENDS', 'YOU BREATH.', 'IT WILL ASK', 'FOR IT BACK.'], 'The sea lends you breath. It will ask for it back.', 'Nothing: a warning. Every step down here counts.'),
               ((5, 5), ['THREE LAMPS', 'WAKE THE', 'DEEP DOOR.'], 'Three lamps wake the Deep Door.', 'Light the lamps in the three side chambers.'),
               ((15, 5), ['WEST: STONE.', 'EAST: STILL.', 'BEYOND: DARK.'], 'West: stone. East: still. Beyond: dark.', 'Says where the three lamps are.')]
    notes = ['The hatch from the sea floor comes down in the middle of the bottom wall: the way in, and the only way up.',
             'The Deep Door (shut): it opens when the three lamps are lit, and stays open.',
             'West and east: openings to the Rubble Hall and the Still Room.', 'A Comet Shard, hidden.']
    return 'ruins_1_gate_hall.png', '1. The Gate Hall', g, things, plaques, notes


def rubble_hall():
    g = room(19, 13); side_gap(g, 7)
    slab(g, 3, 4, 13, carved=(6,))
    stamp(g, 8, 8, [[('f', 0x2C3)]]) if False else None
    things = [('rock', 15, 8), ('rock', 13, 8), ('rock', 11, 8), ('rock', 9, 8), ('rock', 7, 8), ('rock', 5, 8), ('ball', 3, 10), ('ball', 11, 10), ('diver', 17, 7)]
    plaques = [((9, 5), ['BREAK THE', 'THIRD STONE', 'FROM THE', 'DOOR.'], 'Break the third stone from the door.', 'Rock Smash, on the third cracked stone from the opening. Behind it, the lamp.')]
    notes = ['Six cracked stones in a row from the door. The third hides the lamp; the others hold nothing.',
             'The lamp lights when it\'s uncovered. The Fist Plate sits beside it.', 'A Helix Fossil in the wall. Each day, a few things lie about at random.']
    return 'ruins_2_rubble_hall.png', '2. The Rubble Hall (west)', g, things, plaques, notes


def still_room():
    g = room(19, 13); side_gap(g, 7, left=True); door(g, 9, shut=False)
    slab(g, 4, 5, 4); slab(g, 11, 5, 4)
    things = [('diver', 9, 8), ('ball', 16, 10)]
    plaques = [((6, 6), ['BE STILL.', 'THE ROOM', 'IS LISTENING.'], 'Be still. The room is listening.', 'Stay on the ring in the middle without moving for a minute. Standing still uses no steps.')]
    notes = ['The ring in the floor, where you wait. (Drawn as the player; in the game a ring of carved squares, the same floor as the rest.)',
             'After a minute the lamp in the far wall lights, and the Spooky Plate comes up out of the floor.', 'The doorway north, to the Dark Gallery.']
    return 'ruins_3_still_room.png', '3. The Still Room (east)', g, things, plaques, notes


def dark_gallery():
    g = room(23, 15, exit_x=11)
    for y, xs in ((4, (3, 13)), (8, (6, 15)), (11, (3, 12))): [slab(g, x, y, 7) for x in xs]
    things = [('diver', 14, 13), ('ball', 20, 4), ('ball', 3, 13)]
    plaques = [((11, 13), ['NO SUN', 'REACHES HERE.', 'BRING A LIGHT', 'THAT SWIMS.'], 'No sun reaches here. Bring a light that swims.', 'A Chinchou or a Lanturn in the party. Without one the room is dark (the same darkness as a cave without Flash), but you can still feel your way.')]
    notes = ['Pitch dark: drawn lit here, as it looks with a Chinchou or Lanturn along.', 'The third lamp is at the far end, past the slabs.', 'The Toxic Plate, and a Relic Statue.']
    return 'ruins_4_dark_gallery.png', '4. The Dark Gallery (past the Still Room)', g, things, plaques, notes


def tile_walk():
    g = room(19, 15, exit_x=9); door(g, 9, shut=False)
    things = [('diver', 8, 13)]
    path = [(9, 12), (9, 11), (9, 10), (8, 10), (7, 10), (7, 9), (7, 8), (7, 7), (7, 6), (8, 6), (9, 6), (10, 6), (11, 6), (12, 6), (12, 5), (12, 4), (11, 4), (10, 4), (9, 4), (9, 3)]
    plaques = [((10, 13), ['UP 3. LEFT 2.', 'UP 4. RIGHT 5.', 'UP 2. LEFT 3.', 'UP 1.'], 'Up 3. Left 2. Up 4. Right 5. Up 2. Left 3. Up 1.', 'Swim exactly that way across the open floor. Off the way, a current sweeps you back to the start.')]
    notes = ['The floor looks the same everywhere: the way is only in the Braille. (Marked here in gold; in the game it isn\'t marked.)',
             'A current, not a fall: you\'re carried back to the plaque, and it costs steps, nothing else.', 'A Relic Vase at the far door.']
    return 'ruins_5_tile_walk.png', '5. The Walk (below the Deep Door)', g, things, plaques, notes, path


def guardians():
    g = room(21, 15, exit_x=10); door(g, 10, shut=True)
    slab(g, 3, 4, 5); slab(g, 13, 4, 5)
    things = [('statue', 6, 10), ('statue', 14, 10), ('diver', 12, 13), ('ball', 18, 12)]
    plaques = [((10, 12), ['THE GUARDIANS', 'SIT ON THEIR', 'STONES. THEN', 'WE OPEN.'], 'The guardians sit on their stones. Then we open.', 'Strength: push the two statues onto the two square stones beside the door.')]
    notes = ['Two guardian statues (the game\'s own statue sprite) on loose sand.', 'Their stones: the plain squares in front of the slabs, one each side of the door.',
             'A Relic Band and a Dome Fossil.']
    return 'ruins_6_guardians.png', "6. The Guardians' Hall", g, things, plaques, notes


def echo_halls():
    g = room(17, 13, exit_x=8); door(g, 8, shut=False); side_gap(g, 6, left=True); side_gap(g, 6)
    slab(g, 3, 4, 4); slab(g, 10, 4, 4)
    things = [('diver', 10, 11)]
    plaques = [((8, 10), ['LEFT. AHEAD.', 'RIGHT. AHEAD.'], 'Left. Ahead. Right. Ahead.', 'Four halls that look the same, each with three ways out. Take the ways in that order; a wrong one brings you back to the first hall.')]
    notes = ['One of four identical halls: west, north and east openings.', 'Hall by hall: west, north, east, north. Then the Oldest Door.', 'A Relic Gold in the last hall, and an Old Amber.']
    return 'ruins_7_echo_halls.png', '7. The Echo Halls', g, things, plaques, notes


def oldest_door():
    g = room(17, 13, exit_x=8); door(g, 8, shut=True)
    slab(g, 3, 6, 4); slab(g, 10, 6, 4)
    things = [('diver', 8, 10), ('ball', 3, 10)]
    plaques = [((8, 4), ['ONLY ONE', 'OLDER THAN', 'THE CITY', 'MAY PASS.'], 'Only one older than the city may pass.', 'A Pokémon woken from a fossil in the party (Omanyte, Kabuto, Aerodactyl or their evolutions). Read the plaque with one along and the door opens.')]
    notes = ['The plaque is on the door itself.', 'A Big Nugget.']
    return 'ruins_8_oldest_door.png', '8. The Oldest Door', g, things, plaques, notes


def altar():
    g = room(23, 17, exit_x=11); door(g, 11, shut=True)
    slab(g, 3, 4, 6, carved=(2, 3)); slab(g, 14, 4, 6, carved=(2, 3))
    slab(g, 3, 9, 5); slab(g, 15, 9, 5)
    g[7][11] = PLAQUE
    things = [('diver', 11, 13), ('ball', 5, 13), ('ball', 17, 13)]
    plaques = [((11, 7), ['GIVE THE SEA', 'A PEARL.', 'THE SEA GIVES', 'BACK.'], 'Give the sea a Pearl. The sea gives back.', 'A Pearl from the Bag (one is used up). The treasury door opens.'),
               ((5, 5), ['WE GAVE OUR', 'CITY TO THE', 'SEA, SO THE', 'SEA WOULD', 'KEEP IT.'], 'We gave our city to the sea, so the sea would keep it.', 'Nothing: the last words of the people who built it.')]
    notes = ['The altar, with the plaque on it.', 'The treasury, behind the north door: the Pixie Plate and the Relic Crown.',
             'Afterwards a current by the treasury carries you straight back up to the Gate Hall, one way, so the climb back costs nothing.']
    return 'ruins_9_altar.png', '9. The Altar and the Treasury (deepest)', g, things, plaques, notes


CHAMBERS = (gate_hall, rubble_hall, still_room, dark_gallery, tile_walk, guardians, echo_halls, oldest_door, altar)


def chamber_sheet(spec):
    name, title, g, things, plaques, notes = spec[:6]; path = spec[6] if len(spec) > 6 else ()
    im = render(g, 'V2')
    for t, x, y in things:
        if t == 'diver': diver(im, x, y)
        else: obj(im, t, x, y)
    d0 = ImageDraw.Draw(im)
    for x, y in path: d0.rectangle((x * 16 + 5, y * 16 + 5, x * 16 + 10, y * 16 + 10), fill=GOLD)
    im = im.convert('RGB').resize((im.width * K, im.height * K), 0)
    boxes = [braille(p[1]) for p in plaques]
    right = 980; o = Image.new('RGB', (im.width + right + 90, max(im.height + 200, 170 + sum(b.height + 190 for b in boxes) + 60 * len(notes) + 80)), BG)
    d = ImageDraw.Draw(o); d.text((40, 24), title, font=font(50, True), fill=INK)
    d.text((40, 90), 'At 3x. Swum, not walked: the ruins are underwater maps. V2 colours (see ruins_kit.png for V1 beside V2).', font=font(24), fill=SOFT)
    o.paste(im, (40, 150)); x0 = im.width + 80; y = 150
    for i, ((px, py), lines, meaning, needs) in enumerate(plaques):
        letter = 'ABCDEFG'[i]
        cx, cy = int(40 + (px + .5) * 16 * K), int(150 + (py + .5) * 16 * K)
        d.rectangle((cx - 24, cy - 24, cx + 24, cy + 24), outline=GOLD, width=4); pin(d, cx + 30, cy - 30, letter, fill=GOLD, r=17)
        pin(d, x0 + 17, y + 17, letter, r=17); d.text((x0 + 48, y), 'Braille plaque ' + letter, font=font(28, True), fill=GOLD)
        b = boxes[i]; o.paste(b, (x0, y + 44)); y += 44 + b.height + 10
        d.text((x0, y), '"' + meaning + '"', font=font(24, True), fill=INK); y += 34
        y = paragraph(d, x0, y, 'Needs: ' + needs, font(22), right - 20, SOFT, 1.3) + 22
    for n, t in enumerate(notes, 1):
        pin(d, x0 + 14, y + 14, n, fill=BLUE, r=14)
        y = paragraph(d, x0 + 40, y, t, font(22), right - 60, SOFT, 1.3) + 12
    o = o.crop((0, 0, o.width, max(im.height + 190, y + 30)))
    o.save(os.path.join(OUT, name)); print(name, o.size)


def kit_sheet():
    """V1 beside V2, with the vanilla pieces they come from, and the sea floor and rock they sit beside"""
    g = room(17, 9, exit_x=8); door(g, 8, shut=True); slab(g, 3, 4, 5, carved=(2,)); slab(g, 10, 4, 4); g[7][4] = PLAQUE
    open_ = [r[:] for r in g]; door(open_, 8, shut=False)
    rows = [('As they are: FireRed\'s Tanoby chamber, Orchid\'s Tanoby door, Emerald\'s Braille plaque', render(g, None)),
            ('V1: a straight 1:1 swap onto gTileset_Underwater\'s own colours (its purple rock and dark sea floor)', render(g, 'V1')),
            ('V2: worked stone, greyer and colder than the rock round it; slab tops catch the light from above; deeper shadows; the sea floor\'s blue', render(g, 'V2')),
            ('V2, the door open (the middle column becomes the dark opening 0x3B4)', render(open_, 'V2'))]
    sea = [[0x213] * 6 + [0x2D3] * 5, [0x213] * 5 + [0x210] + [0x2D3] * 5, [0x2BC, 0x2D3, 0x2D3, 0x2D3, 0x2D3, 0x2D3, 0x2D3, 0x2D3, 0x2D3, 0x2D3, 0x2D3]]
    ref = draw(sea, SRC['u'])
    o = Image.new('RGB', (17 * 16 * K + 1100, 160 + 4 * (9 * 16 * K + 80)), BG); d = ImageDraw.Draw(o)
    d.text((40, 24), 'Abyssal Ruins: the kit, V1 and V2', font=font(50, True), fill=INK)
    d.text((40, 90), 'No piece is drawn from scratch. Every piece is recoloured into one palette (gTileset_Underwater\'s free palette 12) and copied into the Underwater tileset.', font=font(24), fill=SOFT)
    y = 150
    for label, im in rows:
        d.text((40, y), label, font=font(26, True), fill=GOLD); y += 40
        im = im.convert('RGB').resize((im.width * K, im.height * K), 0); o.paste(im, (40, y)); y += im.height + 40
    r = ref.convert('RGB').resize((ref.width * K, ref.height * K), 0); xr = 17 * 16 * K + 90
    yr = 150 + 40 + 9 * 16 * K + 40
    d.text((xr, yr), 'Beside them: the Underwater tileset as it is', font=font(26, True), fill=GOLD); o.paste(r, (xr, yr + 40))
    paragraph(d, xr, yr + 60 + r.height, 'Its rock (0x213), edge (0x210) and sea floor (0x2D3), as on Sevii\'s four sea floors. V1 uses exactly these colours, so the ruins disappear into the rock; V2 keeps the floor and makes the stone its own.', font(22), 980, SOFT)
    o.save(os.path.join(OUT, 'ruins_kit.png')); print('ruins_kit.png', o.size)


def overview():
    """how the chambers join: a plan, not a map"""
    W, H = 2400, 1500; o = Image.new('RGB', (W, H), BG); d = ImageDraw.Draw(o)
    d.text((40, 24), 'The Abyssal Ruins: how the chambers join', font=font(50, True), fill=INK)
    d.text((40, 90), 'Every room is an underwater map in gTileset_Underwater. Puzzles stay solved once solved, and items stay taken, so each dive gets you further.', font=font(24), fill=SOFT)
    box = {}
    def node(k, x, y, title, sub, fill=(52, 64, 110)):
        d.rounded_rectangle((x, y, x + 400, y + 150), 18, fill=fill, outline=GOLD, width=3); d.text((x + 20, y + 14), title, font=font(28, True), fill=INK)
        paragraph(d, x + 20, y + 56, sub, font(21), 360, SOFT, 1.25); box[k] = (x, y)
    def link(a, b, label='', side=('b', 't')):
        (ax, ay), (bx, by) = box[a], box[b]
        p = {'b': (200, 150), 't': (200, 0), 'l': (0, 75), 'r': (400, 75)}
        x1, y1 = ax + p[side[0]][0], ay + p[side[0]][1]; x2, y2 = bx + p[side[1]][0], by + p[side[1]][1]
        d.line((x1, y1, x2, y2), fill=BLUE, width=5)
        if label: d.text(((x1 + x2) / 2 + 10, (y1 + y2) / 2 - 30), label, font=font(21, True), fill=BLUE)
    node('sea', 1000, 170, 'Sea floor under Eight Island', 'Dive at the dark water. The ruins\' roof, with a hatch.', (40, 70, 90))
    node('1', 1000, 420, '1. Gate Hall', 'Plaques A-C. The Deep Door (three lamps).')
    node('2', 380, 420, '2. Rubble Hall', 'Rock Smash. Lamp 1. Fist Plate.')
    node('3', 1620, 420, '3. Still Room', 'Stand still. Lamp 2. Spooky Plate.')
    node('4', 1620, 680, '4. Dark Gallery', 'Chinchou or Lanturn. Lamp 3. Toxic Plate.')
    node('5', 1000, 680, '5. The Walk', 'Directions in Braille. Relic Vase.')
    node('6', 1000, 920, "6. Guardians' Hall", 'Strength: two statues. Relic Band.')
    node('7', 380, 920, '7. Echo Halls', 'Left, ahead, right, ahead. Relic Gold.')
    node('8', 380, 1170, '8. The Oldest Door', 'A fossil Pokémon in the party. Big Nugget.')
    node('9', 1000, 1170, '9. Altar and Treasury', 'A Pearl. Pixie Plate, Relic Crown.', (90, 60, 40))
    link('sea', '1', 'the hatch'); link('1', '2', 'west', ('l', 'r')); link('1', '3', 'east', ('r', 'l')); link('3', '4', 'north')
    link('1', '5', 'the Deep Door'); link('5', '6'); link('6', '7', '', ('l', 'r')); link('7', '8'); link('8', '9', '', ('r', 'l'))
    d.line((1400, 1245, 1500, 1245, 1500, 560, 1400, 560), fill=GOLD, width=4); d.text((1515, 880), 'one-way current back\nup to the Gate Hall,\nonce the altar is done', font=font(21, True), fill=GOLD)
    y = 170
    for t in ('Air: a step count, like the Safari Zone\'s. 300 steps from the hatch (to be tuned). Standing still and turning on the spot cost nothing.',
              'Warnings at 100 and 30 left: your diving Pokémon tugs at you.',
              'At 0: the screen fades, your Pokémon carries you up, and you come to on Billy\'s beach. Nothing is lost: every item and every solved puzzle stays.',
              'You can also swim back to the hatch and surface whenever you like. Wild Pokémon only in the weed patches.'):
        pin(d, 1650, y + 934, '•', r=10); y = paragraph(d, 1670, y + 920, t, font(22), 680, SOFT, 1.3) - 880
    o.save(os.path.join(OUT, 'ruins_0_overview.png')); print('ruins_0_overview.png', o.size)


if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True)
    kit_sheet(); overview()
    for c in CHAMBERS: chamber_sheet(c())
