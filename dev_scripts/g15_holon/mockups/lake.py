"""G15 mockup: Holon Lake. Three states on today's map (72 x 52, gTileset_General_Holon + gTileset_Holon):
  dim     today: the three pillars dark, the sphere cold, both domes sealed
  tuned   the three pillars tuned in the right order: their bands light, the sphere glows (its glow palette is in the game
          already, Holon_SetSphereGlow), the west dome's slab is gone
  both    after the crystal cave: its beam crosses the lake (a cutscene, not tiles) and the east dome opens too

The puzzle: Surf to a pillar and press A to tune it. The Holon Transceiver says how hard each pillar hums (faint, steady,
strong). Tune them strongest first; tune one out of turn and all three go dark again, nothing else happens. The nudge
(the Researcher by the west dome): "The loudest one leads." Different from the borrowed puzzles: no switches in a row,
no light to carry; just listening and an order. Nobody is ever shut in: the lake's shores are walkable without Surf.

Run: python -B lake.py  -> scratchpad lake_*.png"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw
import hr, kit as K, pieces as PC

SCR = '/private/tmp/claude-501/s/020118220815/scratchpad'
PILLARS = {'strong': (16, 31), 'steady': (33, 31), 'faint': (24, 17)}       # the top square of each pillar's column
ORDER = ('strong', 'steady', 'faint')
GATE_AT = (21, 0)                                                            # its door: (25, 6)
DOMES = {'west': (7, 8), 'east': (61, 44)}                                  # the plaque's top square (0x36D over 0x36E)
GFX = {'OBJ_EVENT_GFX_HOLON_SPHERE': 'sphere', 'OBJ_EVENT_GFX_CYNTHIA': 'cynthia', 'OBJ_EVENT_GFX_EXPERT_M': 'expert_m',
       'OBJ_EVENT_GFX_HOLON_RESEARCHER': 'researcher', 'OBJ_EVENT_GFX_BREAKABLE_ROCK': 'rock'}


def sphere(lit):
    b = Image.open(os.path.join(K.PICS, 'misc/holon_sphere.png'))
    if lit:
        pal = [tuple(map(int, l.split())) for l in open(K.D('graphics', 'object_events', 'palettes', 'holon_sphere_glow.pal')).read().split('\n')[3:19]]
        b = b.copy(); b.putpalette([c for p in pal for c in p])
    z = Image.new('L', b.size); z.putdata([255 if v else 0 for v in b.get_flattened_data()]); a = b.convert('RGBA'); a.putalpha(z)
    return a.crop((0, 0, 32, 32))


def layout(state, v=2):
    S, P = PC.build(v)
    d, w, h, c = hr.load('HolonLake')
    ids = [[c[y * w + x] & 1023 for x in range(w)] for y in range(h)]
    if state in ('tuned', 'both'):
        for x, y in PILLARS.values():
            for k in range(3): ids[y + k][x] = P['pillar_lit'][k]
    open_ = {'tuned': ('west',), 'both': ('west', 'east')}.get(state, ())
    for k in open_:
        x, y = DOMES[k]; ids[y][x], ids[y + 1][x] = P['dome_door']
    people = []
    for o in d['object_events']:
        g = o['graphics_id']
        if g == 'OBJ_EVENT_GFX_HOLON_SPHERE': people.append((o['x'], o['y'], sphere(state != 'dim')))
        elif g in GFX: people.append((o['x'], o['y'], GFX[g]))
    # the gatehouse to the village on the north edge (South Tosa Reserve's), the old path up to the edge grown over
    gx, gy = GATE_AT
    for y in range(0, 8):
        for x in (30, 31): ids[y][x] = K.TREE if y < 3 else K.TREE_FOOT[x & 1] if y == 3 else K.GRASS
    ids[8][30], ids[8][31], ids[9][30], ids[9][31] = 0x11A, K.GRASS, 0x12A, K.GRASS
    for j, r in enumerate(P['gate_ns']):
        for i, m in enumerate(r):
            if m is not None: ids[gy + j][gx + i] = m
    ids[7][25] = ids[8][25] = 0x121
    people.append((22, 38, 'player'))
    return ids, people, S, P


def picture(state, s=2, v=2):
    ids, people, S, P = layout(state, v)
    im = K.scale(K.draw(ids, S.pair, people), s)
    dr = ImageDraw.Draw(im)
    tags = []
    for n, (x, y) in PILLARS.items():
        tags.append((x + 1, y, str(ORDER.index(n) + 1) if state != 'dim' else '?', (255, 214, 64)))
    tags += [(DOMES['west'][0], DOMES['west'][1] - 3, 'W', (120, 200, 255)), (DOMES['east'][0], DOMES['east'][1] - 3, 'E', (255, 150, 120)),
             (24, 23, 'S', (240, 240, 240)), (27, 6, 'G', (160, 255, 160))]
    if state == 'both':                                             # the crystal cave's beam: a cutscene line, drawn here as a dotted trail
        a = (DOMES['west'][0] * 16 * s + 8 * s, (DOMES['west'][1] - 1) * 16 * s)
        b = (DOMES['east'][0] * 16 * s + 8 * s, (DOMES['east'][1] - 1) * 16 * s)
        dr.line((a, b), fill=(72, 168, 232), width=14); dr.line((a, b), fill=(168, 240, 248), width=8); dr.line((a, b), fill=(240, 248, 248), width=3)
    K.marks(im, tags, s, r=10)
    return im


def pillars():
    """a pillar dark and tuned, V1 then V2, at 4x"""
    row = []
    for v in (1, 2):
        S, P = PC.build(v)
        tile = Image.new('RGBA', (16 * 2 + 8, 48), (0, 0, 0, 0))
        for k, m in enumerate((0x35E, 0x35F, 0x360)):
            tile.alpha_composite(S.img(0xA1), (0, k * 16)); tile.alpha_composite(S.img(m), (0, k * 16))
            tile.alpha_composite(S.img(0xA1), (24, k * 16)); tile.alpha_composite(S.img(P['pillar_lit'][k]), (24, k * 16))
        row.append(K.scale(tile, 4))
    zoom = Image.new('RGBA', (row[0].width * 2 + 40, row[0].height), (244, 243, 238, 255)); zoom.alpha_composite(row[0], (0, 0)); zoom.alpha_composite(row[1], (row[0].width + 40, 0))
    return zoom


if __name__ == '__main__':
    for st in ('dim', 'tuned', 'both'):
        picture(st).save(os.path.join(SCR, 'lake_%s.png' % st)); print(st)
    pillars().save(os.path.join(SCR, 'lake_pillars.png'))
    print(PC.build(2)[0].report())
