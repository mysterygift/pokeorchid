"""Billy Billions' house and the Pokémon Fossil Lab, inside (read only). Both are FireRed rooms Orchid deleted, cut and rearranged:
  * Billy's house: Pewter City Museum 1F (gTileset_BuildingFrlg + gTileset_Museum): its glass cases, display stands and shelves;
  * the Fossil Lab: Cinnabar Island Pokémon Lab's Experiment Room (gTileset_BuildingFrlg + gTileset_Lab_Frlg), which already has
    FireRed's fossil machine, with the lab's front room beside it.
No new tiles. Seven Island's house already uses gTileset_BuildingFrlg on Sevii, so the pairing is one the game already loads.

usage: .venv/bin/python -B dev_scripts/eight_island/interiors.py   -> dev_scripts/eight_island/mockups/inside_*.png
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
from frlg import FTiles                                               # noqa: E402
from sv import *                                                      # noqa: E402,F403
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, 'mockups')
K = 3
MUSEUM = old('data/layouts/PewterCity_Museum_1F_Frlg/map.bin', 28)
EXPERIMENT = old('data/layouts/CinnabarIsland_PokemonLab_ExperimentRoom_Frlg/map.bin', 15)
ENTRANCE = old('data/layouts/CinnabarIsland_PokemonLab_Entrance_Frlg/map.bin', 28)


def billys_house():
    """17 x 11: the museum's west half, two glass cases and the display stand, shelves along the back. Billy's counter is the
    museum's own desk, moved in front of the right-hand wall"""
    g = cut(MUSEUM, 0, 0, 16, 10)
    for y in range(3, 10): g[y][15] = 0x281; g[y][16] = 0x281      # take out the museum's divider: open floor on the right
    for y in range(0, 3): g[y][15] = MUSEUM[y][14]; g[y][16] = MUSEUM[y][14]
    stamp(g, 13, 4, cut(MUSEUM, 22, 3, 22, 4))                        # a stand from the museum's east half
    g[10] = [0x008] * 17; g[10][13:16] = [0x01A, 0x01B, 0x01C]          # the door mat
    for x, y in ((11, 5), (10, 6), (11, 6), (9, 7), (10, 7), (11, 7), (8, 8), (9, 8), (10, 8), (11, 8), (9, 9), (10, 9), (11, 9)):
        g[y][x] = 0x281                                                 # the owner: no upstairs, so the museum's stairs go
    for y in range(6, 10): g[y][12] = 0x281                             # and the rail they stood against
    return g


def fossil_lab():
    """24 x 11: the lab's front room (the left of Cinnabar's entrance hall) with a doorway through into the Experiment Room, machine
    and all. One door mat, in the front room"""
    front = cut(ENTRANCE, 0, 0, 8, 10); back = [r[:] for r in EXPERIMENT]
    back[9][6:9] = [0x081] * 3; back[10][6:9] = [0x008] * 3                # the Experiment Room's own way out goes
    for y in (6, 7, 8): back[y][0] = 0x081                                 # the doorway between the rooms
    return [a + b for a, b in zip(front, back)]


def sheet(name, title, sub, g, T, people, notes):
    im = draw(g, T)
    for p in people: person(im, p[0], p[1], p[2])
    im = im.convert('RGB').resize((im.width * K, im.height * K), 0)
    right = 900; o = Image.new('RGB', (im.width + right + 120, max(im.height + 200, 200 + 120 * len(notes))), BG); d = ImageDraw.Draw(o)
    d.text((40, 24), title, font=font(50, True), fill=INK); d.text((40, 90), sub, font=font(24), fill=SOFT)
    o.paste(im, (40, 150)); y = 150; x0 = im.width + 80
    for n, (head, body, (px, py)) in enumerate(notes, 1):
        pin(d, int(40 + px * 16 * K), int(150 + py * 16 * K), n, r=18)
        pin(d, x0 + 18, y + 16, n, r=18); d.text((x0 + 50, y), head, font=font(28, True), fill=GOLD)
        y = paragraph(d, x0 + 50, y + 38, body, font(22), right - 60, SOFT, 1.3) + 18
    o.save(os.path.join(OUT, name)); print(name, o.size)


if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True)
    sheet('inside_billys_house.png', "Billy Billions' house", 'Pewter Museum\'s cases and shelves (FireRed), at 3x, with no stairs: the house has no upstairs. Every case holds something he bought.',
          billys_house(), FTiles('museum_frlg'),
          (('gentleman', 14, 7), ('maid', 4, 9) if os.path.exists(os.path.join(ROOT, 'graphics/object_events/pics/people/maid.png')) else ('woman_5', 8, 9), ('brendan/walking', 14, 9)),
          (("Billy, by his stand", 'Talk to him to sell relics. He names his price for each, and you can say no.', (14, 5.6)),
           ('The two glass cases', 'Relics he has bought: they fill as you sell him more (a metatile swap once he has one of each).', (4.5, 2.6)),
           ('The shelves', 'Books on the ancient sea people, each with a line when read.', (2, 0.4)),
           ('His housekeeper', 'Placeholder: keeps the place tidy and has opinions about the vase.', (8, 8.6))))
    sheet('inside_fossil_lab.png', 'The Pokémon Fossil Lab', "Cinnabar Lab's front room and Experiment Room (FireRed), at 3x. The machine in the corner is FireRed's own fossil machine.",
          fossil_lab(), FTiles('lab_frlg'),
          (('scientist', 20, 4), ('scientist_1', 12, 7) if os.path.exists(os.path.join(ROOT, 'graphics/object_events/pics/people/scientist_1.png')) else ('scientist', 12, 7),
           ('scientist_2', 5, 5) if os.path.exists(os.path.join(ROOT, 'graphics/object_events/pics/people/scientist_2.png')) else ('scientist', 5, 5), ('woman_2', 3, 8), ('brendan/walking', 4, 9)),
          (('The fossil machine', 'The Director wakes the ten fossils Silph Co. in Ube City also wakes, by the same shared script.', (21, 2.6)),
           ('The restorer\'s bench', 'Puts two Galar fossil halves together: Dracozolt, Arctozolt, Dracovish and Arctovish. New to Orchid.', (14, 4.6)),
           ('The front desk', 'An aide who talks about the ruins, and the fossils on display.', (5, 3.6)),
           ('A visitor', 'Placeholder tourist, who came to see a Kabutops "in person".', (3, 7.6)),
           ('The door', 'Out to the island.', (5.5, 10.2))))
