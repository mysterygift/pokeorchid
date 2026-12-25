"""Installs the longer Sevii sea routes drawn in routes.py (plan: docs/orchid/sevii_sea_routes.md).

What it writes:
  - six sea maps and the six sea floors under them (C2 and D2 are new), from routes.build and routes.floor;
  - gTileset_SeviiSea, a small secondary set holding the owner's pieces at half size, drawn over the ground they stand on;
    the sea maps switch to it (they use no Sevii Islands squares). The kelp and rocks go at the end of the Underwater set;
  - the joins, on both sides, and the dive and emerge joins;
  - 36 new Trainers, 18 new items and their flags, and the map scripts' new part;
  - the wild Pokemon, and the region map's cursor for the two straits that are now two maps each.

It can run again: it replaces what it put in. S7's maps are read from git (land.s7), never from what this wrote.
usage: .venv/bin/python -B dev_scripts/sevii_sea_routes/install.py [--check]   (--check: build and prove, write nothing)
"""
import collections, functools, json, os, random, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
from routes import *                                                 # noqa: F403,E402
import supplied                                                      # noqa: E402
import kit as K                                                      # noqa: E402
import sea_maps as SM                                                # noqa: E402
from kit import obj, NORMAL, COVERED                                 # noqa: E402
from phase2 import PLAIN, mon                                        # noqa: E402
from phase5 import ball                                              # noqa: E402

ORDER = ('A', 'B', 'C', 'C2', 'D2', 'D')
MAP = {k: 'SeviiSeaRoute' + k for k in ORDER}; UNDER_MAP = {k: 'Underwater_SeviiSeaRoute' + k for k in ORDER}
SHIFT = {'D': 80}                                                    # S7's map moved this far east (people, items, the floor's objects)

# ---------------------------------------------------------------- what stands where
# (class, x, y, name, [(species, level, moves)], intro, defeat, after). Lv. 58 to 65, Kanto and Johto Pokemon only
SEA = 'Sevii: the sea between '
PEOPLE = {
    'A': [('picnicker', 20, 20, 'June', [('Bellossom', 58, 'Petal Blizzard, Moonblast, Sleep Powder, Quiver Dance'), ('Jumpluff', 58, 'Acrobatics, Leech Seed, Sleep Powder, U-turn')],
           "You made it to Driftwood Key! Hardly anybody stops here. Let's have a battle, then you can share my lunch.", "Fair enough! There's still lunch.",
           "The beach faces north, so the sun's never in your eyes. It's my favourite spot in Sevii."),
          ('bug_catcher', 82, 16, 'Rowan', [('Scyther', 58, 'X-Scissor, Aerial Ace, Swords Dance, Quick Attack'), ('Ariados', 58, 'Poison Jab, X-Scissor, Sucker Punch, Sticky Web')],
           "Gull Isle's grass is full of Bug Pokémon. Mine came from right here!", "They're tired out after all that buzzing.",
           "There's only one way through the wood here. Stay in the grass and you'll find it."),
          ('swimmer_f', 55, 15, 'Marisa', [('Starmie', 59, 'Surf, Psychic, Thunderbolt, Recover'), ('Seaking', 58, 'Waterfall, Megahorn, Drill Run, Agility')],
           "The tide's out, so half of this is wading. I'd rather swim!", "You're quicker than the tide.",
           "When you can't swim, walk. When you can't walk, swim. That's the flats."),
          ('tuber_f', 128, 22, 'Tilly', [('Azumarill', 58, 'Aqua Tail, Play Rough, Aqua Jet, Belly Drum'), ('Quagsire', 58, 'Earthquake, Waterfall, Recover, Toxic')],
           "I swam all the way to the sandbar by myself! Well, my ring did.", "My ring's going flat.",
           "Two Island's just over there. You can see the houses from here."),
          ('swimmer_m', 102, 13, 'Dorian', [('Kingdra', 59, 'Surf, Dragon Pulse, Ice Beam, Agility'), ('Dewgong', 59, 'Surf, Ice Beam, Aqua Ring, Encore')],
           "The reefs make a ring here, and the water in the middle's dead calm. Good spot for a battle.", "Good battle, calm water. Can't ask for more.",
           "That dark patch in the middle goes down a long way. Have a look, if you can dive."),
          ('fisherman', 68, 16, 'Hal', [('Gyarados', 59, 'Waterfall, Crunch, Dragon Dance, Ice Fang'), ('Lanturn', 58, 'Surf, Thunderbolt, Ice Beam, Confuse Ray'), ('Octillery', 58, 'Octazooka, Ice Beam, Fire Blast, Rock Blast')],
           "Nothing's biting. You'll do instead!", "Still nothing biting, and now this.",
           "The gulls know where the fish are. I just follow the gulls.")],
    'B': [('hiker', 26, 38, 'Bryn', [('Golem', 60, 'Earthquake, Stone Edge, Explosion, Rock Polish'), ('Rhydon', 60, 'Earthquake, Stone Edge, Megahorn, Hammer Arm')],
           "I've walked every bit of Kin Isle. Took all morning! Let's battle while I get my breath back.", "Right, that's me out of breath again.",
           "The steps down the south cliff take you to the water, if you're off to Three Isle Port."),
          ('swimmer_m', 52, 17, 'Gareth', [('Golduck', 60, 'Surf, Psychic, Calm Mind, Ice Beam'), ('Cloyster', 60, 'Icicle Spear, Rock Blast, Shell Smash, Ice Shard')],
           "The cliffs keep the wind off the channel. Perfect swimming!", "Perfect losing, too.",
           "Rock sticks up through the shallows along the foot of the cliffs. Mind your toes."),
          ('swimmer_f', 64, 40, 'Ffion', [('Vaporeon', 60, 'Surf, Ice Beam, Wish, Protect'), ('Mantine', 60, 'Surf, Air Slash, Roost, Ice Beam')],
           "This bit's a maze of rocks! I've been round it ten times.", "Eleven, now.",
           "The port's south of here. The rocks make you work for it, that's all."),
          ('fisherman', 63, 56, 'Owain', [('Kingler', 60, 'Crabhammer, X-Scissor, Knock Off, Agility'), ('Seaking', 60, 'Waterfall, Megahorn, Drill Run, Agility'), ('Poliwrath', 60, 'Waterfall, Close Combat, Ice Punch, Hypnosis')],
           "Three Isle Port's right there! Fancy a battle before you land?", "Off you go, then!",
           "The ferries stir the water up as they come in. The fish love it."),
          ('swimmer_f', 70, 35, 'Nia', [('Lapras', 60, 'Surf, Ice Beam, Thunderbolt, Sing'), ('Starmie', 60, 'Surf, Psychic, Thunderbolt, Recover')],
           "Every islet round here has a name, and I named all of them myself!", "I'll name that one after you.",
           "That one's Biscuit. That one's Pebble. And that one's yours now."),
          ('picnicker', 14, 42, 'Rhian', [('Wigglytuff', 60, 'Hyper Voice, Dazzling Gleam, Sing, Wish'), ('Clefable', 60, 'Moonblast, Moonlight, Flamethrower, Calm Mind')],
           "Kin Isle's so big I keep getting lost. Battle me while I work out which way's home?", "I still don't know which way's home.",
           "They say it's called Kin Isle because everybody on Three Island has a cousin who got lost here.")],
    'C': [('picnicker', 24, 46, 'Poppy', [('Jumpluff', 61, 'Acrobatics, Leech Seed, Sleep Powder, U-turn'), ('Bellossom', 61, 'Petal Blizzard, Moonblast, Sleep Powder, Quiver Dance')],
           "Hoppip Isle's where all the Hoppip land when the wind drops. Isn't it lovely?", "Lovely, but you're too strong!",
           "When the wind gets up they all float off again, towards Five Island."),
          ('fisherman', 60, 19, 'Ewan', [('Gyarados', 62, 'Waterfall, Crunch, Dragon Dance, Ice Fang'), ('Slowbro', 61, 'Surf, Psychic, Slack Off, Thunder Wave')],
           "I walked out along the spit to get away from everybody. Then you turned up!", "That's what I get for being friendly.",
           "The spit goes most of the way east. At the end the water's deep enough to swim."),
          ('swimmer_f', 62, 46, 'Isla', [('Starmie', 62, 'Surf, Psychic, Thunderbolt, Recover'), ('Lapras', 61, 'Surf, Ice Beam, Thunderbolt, Sing')],
           "You've come a long way from Four Island! Five's still a long way off, mind.", "You'll get there, going like that.",
           "The second half's the hard half. Keep an eye out for the reefs."),
          ('tuber_m', 84, 59, 'Alfie', [('Azumarill', 61, 'Aqua Tail, Play Rough, Aqua Jet, Belly Drum'), ('Politoed', 61, 'Surf, Ice Beam, Hypnosis, Perish Song')],
           "I'm not lost. I'm exploring!", "Exploring's hard work.",
           "My big sister's out here somewhere. She's meant to be looking after me."),
          ('hiker', 10, 47, 'Hamish', [('Steelix', 62, 'Iron Head, Earthquake, Stone Edge, Curse'), ('Donphan', 61, 'Earthquake, Ice Shard, Knock Off, Rapid Spin')],
           "I came all this way to see the Hoppip, and there's a Trainer in my way. That's you!", "Fine, fine. Back to the Hoppip.",
           "I've climbed every hill on Four Island, so now it's the little islands. This one's the flattest yet."),
          ('swimmer_m', 88, 50, 'Callum', [('Kingdra', 62, 'Surf, Dragon Pulse, Ice Beam, Agility'), ('Quagsire', 61, 'Earthquake, Waterfall, Recover, Toxic')],
           "The flats are lovely and warm. Have a battle, then have a paddle!", "Have a paddle, then. You've earned it.",
           "The water past here goes on for ages. You're only halfway to Five Island.")],
    'C2': [('tuber_f', 10, 51, 'Bonnie', [('Azumarill', 62, 'Aqua Tail, Play Rough, Aqua Jet, Belly Drum'), ('Wigglytuff', 62, 'Hyper Voice, Dazzling Gleam, Sing, Wish')],
            "I can touch the bottom here! Can you?", "I could touch the bottom, but I couldn't win.",
            "Where you can't touch the bottom, you swim. That's the rule."),
           ('picnicker', 42, 49, 'Heather', [('Victreebel', 62, 'Leaf Blade, Sludge Bomb, Sleep Powder, Sucker Punch'), ('Girafarig', 62, 'Psychic, Hyper Voice, Calm Mind, Thunderbolt')],
            "Welcome to the Twin Isles! This is the west one. The east one's just the same, only backwards.", "Backwards, like that battle.",
            "There's a channel between the two. You'll have to swim it."),
           ('bug_catcher', 62, 41, 'Fergus', [('Heracross', 63, 'Megahorn, Close Combat, Stone Edge, Night Slash'), ('Pinsir', 62, 'X-Scissor, Earthquake, Stone Edge, Swords Dance')],
            "The east isle has the biggest Bug Pokémon in Sevii. I've caught the proof!", "Proof's not much good if it loses.",
            "Heracross like the trees on this isle. Pinsir like the grass. They don't get on."),
           ('fisherman', 55, 47, 'Angus', [('Lanturn', 62, 'Surf, Thunderbolt, Ice Beam, Confuse Ray'), ('Gyarados', 63, 'Waterfall, Crunch, Dragon Dance, Ice Fang')],
            "Hush! You'll scare the fish. Battle me quietly.", "That wasn't very quiet.",
            "The kelp's east of here. The fish there are bigger, but they're cleverer too."),
           ('swimmer_m', 80, 55, 'Lachlan', [('Kingdra', 63, 'Surf, Dragon Pulse, Ice Beam, Agility'), ('Octillery', 62, 'Octazooka, Ice Beam, Fire Blast, Rock Blast')],
            "The kelp down there goes on for ages. I've been diving all day!", "I'm all puffed out.",
            "There's something shiny down at the end of the kelp. I ran out of breath before I got to it."),
           ('swimmer_f', 80, 26, 'Morag', [('Dewgong', 63, 'Surf, Ice Beam, Aqua Ring, Encore'), ('Starmie', 63, 'Surf, Psychic, Thunderbolt, Recover')],
            "Nearly at Five Island! Just me to get past first.", "Go on, then. You're nearly there.",
            "Swim round under the cliffs and you'll come to Five Island.")],
    'D2': [('swimmer_f', 14, 10, 'Wren', [('Lapras', 63, 'Surf, Ice Beam, Thunderbolt, Sing'), ('Mantine', 63, 'Surf, Air Slash, Roost, Ice Beam')],
            "Seven Island keeps the swell off, so it's always calm here. Lovely, isn't it?", "Calm water, rough battle.",
            "Further east it gets wilder. There are reefs right across the sound."),
           ('tuber_m', 14, 17, 'Ollie', [('Golduck', 63, 'Surf, Psychic, Calm Mind, Ice Beam'), ('Quagsire', 63, 'Earthquake, Waterfall, Recover, Toxic')],
            "I'm guarding this sandbar. It's my sandbar.", "You can share my sandbar.",
            "My dad says Seven Island's the end of the world. It isn't, though. Six Island's over there."),
           ('picnicker', 42, 24, 'Bryony', [('Miltank', 63, 'Body Slam, Milk Drink, Earthquake, Rollout'), ('Girafarig', 63, 'Psychic, Hyper Voice, Calm Mind, Thunderbolt')],
            "Tern Isle's my favourite picnic spot. The Pokémon here are ever so friendly.", "Ever so strong, too!",
            "Have you seen the Miltank? They wander about on the grass in the evening."),
           ('hiker', 52, 27, 'Gethin', [('Skarmory', 64, 'Drill Peck, Steel Wing, Spikes, Roost'), ('Rhydon', 63, 'Earthquake, Stone Edge, Megahorn, Hammer Arm')],
            "This is the only high ground between Seven and Six. I had to climb it!", "Well, I've climbed it now.",
            "Skarmory nest on the cliffs here. Don't look them in the eye."),
           ('swimmer_m', 70, 30, 'Ronan', [('Kingdra', 64, 'Surf, Dragon Pulse, Ice Beam, Agility'), ('Tentacruel', 63, 'Surf, Sludge Bomb, Toxic Spikes, Ice Beam')],
            "I swim the sound every morning. Right round all the reefs, there and back!", "Shall we call that a draw? No? Fair enough.",
            "The dark water out here goes right down. There's a cave under it."),
           ('fisherman', 106, 38, 'Brennan', [('Gyarados', 64, 'Waterfall, Crunch, Dragon Dance, Ice Fang'), ('Kingler', 63, 'Crabhammer, X-Scissor, Knock Off, Agility')],
            "All sorts wash up on these flats. Today it's a Trainer!", "I'll throw you back, then.",
            "The driftwood all comes from Six Island's woods. That's a long way to float, isn't it?")],
    'D': [('black_belt', 46, 22, 'Corwen', [('Hitmontop', 64, 'Close Combat, Sucker Punch, Rapid Spin, Mach Punch'), ('Machamp', 65, 'Dynamic Punch, Knock Off, Stone Edge, Bullet Punch')],
           "I train in the dark wood on Raven Isle. Nobody comes to bother me. Well, nearly nobody.", "Good! That's the most fun I've had all week.",
           "The Murkrow here pinch my lunch every day. I've stopped bringing any."),
          ('swimmer_m', 20, 12, 'Idris', [('Mantine', 64, 'Surf, Air Slash, Roost, Ice Beam'), ('Starmie', 64, 'Surf, Psychic, Thunderbolt, Recover')],
           "The rocks round here are full of nests. Mind nothing dives on you!", "I think something just dived on me.",
           "Rookery Rocks, they call these. Noisy in the spring."),
          ('swimmer_f', 52, 42, 'Elin', [('Lapras', 64, 'Surf, Ice Beam, Thunderbolt, Sing'), ('Slowking', 64, 'Surf, Psychic, Slack Off, Ice Beam')],
           "The water barely moves out here. It's like swimming in a bath.", "A warm bath, after that.",
           "Between the rocks it's just shallow enough to walk. Your shoes'll get wet, mind."),
          ('fisherman', 33, 22, 'Iolo', [('Lanturn', 64, 'Surf, Thunderbolt, Ice Beam, Confuse Ray'), ('Gyarados', 65, 'Waterfall, Crunch, Dragon Dance, Ice Fang')],
           "I came out to Raven Isle to fish where it's quiet. You've found me anyway!", "No more quiet for me.",
           "The fish here bite best at night. It's a bit spooky, mind."),
          ('swimmer_f', 28, 31, 'Seren', [('Starmie', 65, 'Surf, Psychic, Thunderbolt, Recover'), ('Dewgong', 64, 'Surf, Ice Beam, Aqua Ring, Encore')],
           "My name means star. Want to see me shine?", "Oh, I've gone dim.",
           "On a clear night out here you can see every star there is."),
          ('hiker', 40, 30, 'Emrys', [('Golem', 64, 'Earthquake, Stone Edge, Explosion, Rock Polish'), ('Ursaring', 65, 'Facade, Close Combat, Crunch, Swords Dance')],
           "Raven Isle's darker than it looks. I keep walking into trees!", "Ow. That one felt like a tree too.",
           "There's a way through the wood if you look for it. I found it in the end.")],
}
ITEMS = {'A': [(88, 9, 'BIG_PEARL'), (26, 24, 'MIRACLE_SEED')], 'B': [(12, 50, 'HARD_STONE'), (76, 44, 'MAX_REVIVE')], 'C': [(8, 60, 'SUN_STONE'), (90, 12, 'LEAF_STONE')],
         'C2': [(39, 47, 'KINGS_ROCK'), (67, 39, 'SILVER_POWDER')], 'D2': [(37, 26, 'SHARP_BEAK'), (110, 22, 'NUGGET')], 'D': [(56, 14, 'DUSK_STONE'), (8, 30, 'BLACK_GLASSES')]}
FLOOR_ITEMS = {'A': 'STAR_PIECE', 'B': 'BIG_PEARL', 'C': 'HEART_SCALE', 'C2': 'MYSTIC_WATER', 'D2': 'DRAGON_SCALE', 'D': 'PP_UP'}
CLASS = {'picnicker': ('Picnicker', 'Picnicker', 'Female', 'Girl', 'PICNICKER'), 'bug_catcher': ('Bug Catcher', 'Bug Catcher', 'Male', 'Male', 'BUG_CATCHER'),
         'swimmer_f': ('Swimmer F', 'Swimmer F', 'Female', 'Swimmer', 'SWIMMER_F'), 'swimmer_m': ('Swimmer M', 'Swimmer M', 'Male', 'Swimmer', 'SWIMMER_M'),
         'tuber_f': ('Tuber F', 'Tuber F', 'Female', 'Girl', 'TUBER_F'), 'tuber_m': ('Tuber M', 'Tuber M', 'Male', 'Male', 'TUBER_M'),
         'fisherman': ('Fisherman', 'Fisherman', 'Male', 'Hiker', 'FISHERMAN'), 'hiker': ('Hiker', 'Hiker', 'Male', 'Hiker', 'HIKER'),
         'black_belt': ('Black Belt', 'Black Belt', 'Male', 'Intense', 'BLACK_BELT')}
BETWEEN = {'A': 'One and Two Island', 'B': 'Two and Three Island', 'C': 'Four and Five Island', 'C2': 'Four and Five Island', 'D2': 'Six and Seven Island', 'D': 'Six and Seven Island'}

# ---------------------------------------------------------------- joins: (this map's join to, direction, offset)
JOINS = {'A': [('OneIsland_KindleRoad', 'left', -123), ('TwoIsland', 'right', -1)],
         'B': [('TwoIsland', 'up', -2), ('ThreeIsland_Port', 'right', 44)],
         'C': [('FourIsland', 'up', -10), ('SeviiSeaRouteC2', 'right', 0)],
         'C2': [('SeviiSeaRouteC', 'left', 0), ('FiveIsland', 'right', 20)],
         'D2': [('SevenIsland', 'left', -6), ('SeviiSeaRouteD', 'right', 0)],
         'D': [('SeviiSeaRouteD2', 'left', 0), ('SixIsland', 'right', -22), ('SeviiWhirlSea', 'up', 80)]}
OTHER_SIDE = {'FiveIsland': ('SeviiSeaRouteC', 'SeviiSeaRouteC2', -20), 'SevenIsland': ('SeviiSeaRouteD', 'SeviiSeaRouteD2', 6),
              'ThreeIsland_Port': ('SeviiSeaRouteB', 'SeviiSeaRouteB', -44), 'SeviiWhirlSea': ('SeviiSeaRouteD', 'SeviiSeaRouteD', -80)}
GATEWAYS = {'FiveIsland_SeviiSeaRouteC_Gateway': 'SeviiSeaRouteC2', 'SevenIsland_SeviiSeaRouteD_Gateway': 'SeviiSeaRouteD2'}   # placeholder gatehouses: their warp follows the island's join

# ---------------------------------------------------------------- wild Pokemon (compose.ENC is what the sheets show)
import compose                                                       # noqa: E402
FISH_FROM = {'A': 'A', 'B': 'A', 'C': 'C', 'C2': 'C', 'D2': 'D', 'D': 'D'}
UNDER_LV = {'C2': (60, 63), 'D2': (62, 65)}


def lv(k): a, b = map(int, compose.ENC[k]['lv'].split(' to ')); return a, b


# ================================================================ cells: collision and height, as Sevii's own maps have them
@functools.lru_cache(None)
def learned():
    """each General square's commonest collision and height on Sevii's land maps and S7's sea maps"""
    seen = collections.defaultdict(collections.Counter)
    for m in SOURCES + ('OneIsland', 'TwoIsland', 'FourIsland', 'FiveIsland', 'SixIsland', 'SevenIsland'):
        for v in layout(m)[1]: seen[v & 1023][v >> 10] += 1
    for m in S7_MAPS[:4]:
        for v in s7(m)[1]: seen[v & 1023][v >> 10] += 1
    return {k: n.most_common(1)[0][0] for k, n in seen.items()}


def cell(v):
    """the whole block value for a General square: sand and wading water at 3, the sea at 1, rock shut (S7's rule) unless Sevii's maps say otherwise"""
    if v in learned(): return v | (1 << 10 if learned()[v] & 3 else learned()[v] << 10)   # shut squares at height 0, as S7 has them
    b = behaviour()[v] & 0xFF
    return v | (3 << 12 if v == SAND or b == 0x17 else 1 << 12 if b in (0x15, 0x12) and v not in CLIFF else 1 << 10)


# ================================================================ the owner's pieces
GROUPS = (('palms', ('palm', 'palm_sand')), ('parasols', ('parasol_blue', 'parasol_red', 'parasol_green')), ('trees', ('tree_pair', 'tree_small')), ('boulders', ('boulders',)))
SOLID = {'boulders'}                                                 # every row shut, not only the foot
UNDER_PIECES = {'kelp': ('kelp', None), 'rocks_a': ('reef_rocks', (0, 32)), 'rocks_b': ('reef_rocks', (32, 64))}


def piece(name):
    im = supplied.remap(name)[0]; return im


def cols(names): return sorted({p[:3] for n in names for p in piece(n).get_flattened_data() if p[3]})


def empty_top(pair, v):
    m = pair.meta(v)
    return all(not any(map(any, pair.tile(e & 0x3FF))) for e in m[4:])


def tile_of(pair, e):
    """an entry's 8x8 picture as palette indices, flips applied"""
    t = pair.tile(e & 0x3FF); t = [r[::-1] for r in t] if e >> 10 & 1 else [list(r) for r in t]
    return t[::-1] if e >> 11 & 1 else t


def flat(s, v):
    """the ground's two layers as one (four entries), so a piece can go in the other; None if a quarter mixes two palettes.
    Each quarter: the bottom alone if nothing is over it, the top alone if it covers everything, both in one if they share a palette"""
    m = s.pair.meta(v); out = []
    for q in range(4):
        b, t = m[q], m[4 + q]; bt, tt = tile_of(s.pair, b), tile_of(s.pair, t)
        if not any(map(any, tt)): out.append(b)
        elif all(all(r) for r in tt): out.append(t)
        elif b >> 12 == t >> 12: out.append(s.tile([[tt[y][x] or bt[y][x] for x in range(8)] for y in range(8)]) | (b >> 12) << 12)
        else: return None
    return tuple(out)


def fresh_set(name, base, primary='general'):
    """an empty secondary set in data/tilesets/secondary/<name>, made from a copy of <base>'s folder"""
    s = K.Set(base, name, primary=primary)
    for f in os.listdir(s.dir):
        if f not in ('tiles.png', 'metatiles.bin', 'metatile_attributes.bin', 'palettes'): p = os.path.join(s.dir, f); os.remove(p) if os.path.isfile(p) else None
    s.tiles[:] = [[[0] * 8 for _ in range(8)]]; s.metas[:] = []; s.attrs[:] = []; s.look = {}
    for i, t in enumerate(s.pair.p.tiles): s._know(t, i)
    for i in range(6, 16): s.pals[i][:] = [(0, 0, 0)] * 16
    return s


def lay_pieces(R):
    """gTileset_SeviiSea: every piece cell drawn over the square it stands on. Returns the set, and the shut squares on each map"""
    s = fresh_set('sevii_sea', 'sevii_islands'); slot = {}
    for i, (g, names) in enumerate(GROUPS):
        c = cols(names); assert len(c) <= 15, (g, len(c)); s.palette(6 + i, [(255, 0, 255)] + c + [(0, 0, 0)] * (15 - len(c)))
        for n in names: slot[n] = 6 + i
    made, shut, clash = {}, {}, []
    for k in ORDER:
        r = R[k]['r']; g = r.g; shut[k] = set()
        for name, x, y in getattr(r, 'arts', []):
            im = piece(name); w, h = im.width // 16, im.height // 16
            for j in range(h):
                for i in range(w):
                    cx, cy = x + i, y - h + 1 + j; part = im.crop((i * 16, j * 16, i * 16 + 16, j * 16 + 16))
                    if not any(p[3] for p in part.get_flattened_data()): continue
                    ground = g[cy][cx]; assert ground < 512, (k, name, cx, cy, 'two pieces on one square'); low = flat(s, ground)
                    if low is None: clash.append((k, name, cx, cy, hex(ground))); continue
                    foot = j == h - 1 or name in SOLID
                    key = (ground, name, i, j)
                    if key not in made: made[key] = s.add(low, part, slot[name], COVERED if foot else NORMAL, 0 if foot else s.pair.attr(ground) & 0xFF); GROUND[made[key]] = ground
                    g[cy][cx] = made[key]
                    if foot: shut[k].add((cx, cy))
    assert not clash, ('a piece stands where the ground mixes two palettes in one quarter', clash)
    keep_island_edges(s, R)
    assert len(s.metas) <= 512 and len(s.tiles) <= 512, (len(s.metas), len(s.tiles))
    print(f'gTileset_SeviiSea: {len(s.metas)} metatiles, {len(s.tiles)} tiles')
    return s, shut


def near_joins(m, band=8):
    """the secondary squares a map has within band squares of its joins to the sea routes"""
    d = json.loads(K.rd(f'data/maps/{m}/map.json')); l, c = layout(m); w, h = l['width'], l['height']; out = set()
    for con in d['connections'] or []:
        if not con['map'].startswith('MAP_SEVII_SEA_ROUTE_'): continue
        dr = con['direction']
        cells = [(x, y) for y in range(h) for x in ({'right': range(w - band, w), 'left': range(band)}.get(dr, range(w)))
                 if dr in ('left', 'right') or (dr == 'down' and y >= h - band) or (dr == 'up' and y < band)]
        out |= {c[y * w + x] & 1023 for x, y in cells if c[y * w + x] & 1023 >= 512}
    return out


ISLANDS = ('TwoIsland', 'ThreeIsland_Port', 'FourIsland', 'FiveIsland', 'SixIsland', 'SevenIsland', 'OneIsland_KindleRoad')


def keep_island_edges(s, R):
    """the game draws a joined map with this map's tilesets, so the Sevii Islands squares an island has near its join to a sea route
    go into gTileset_SeviiSea at the same numbers (with their tiles and palette 10). The pieces are numbered round them"""
    import tsio
    src = tsio.Pair('primary/general', 'secondary/sevii_islands'); keep = set()
    for m in ISLANDS:
        keep |= near_joins(m)
    pal = sorted({e >> 12 for v in keep for e in src.meta(v) if e >> 12 >= 6}); assert set(pal) <= {10, 11, 12}, pal
    for p in pal: s.pals[p][:] = list(src.pal(p))
    pieces = list(zip(s.metas, s.attrs)); slots = [v for v in range(512, 1024) if v not in keep]; new = {512 + i: slots[i] for i in range(len(pieces))}
    top = max(list(new.values()) + list(keep)) - 511
    s.metas[:] = [(0,) * 8] * top; s.attrs[:] = [0] * top
    for i, (m, a) in enumerate(pieces): s.metas[new[512 + i] - 512] = m; s.attrs[new[512 + i] - 512] = a
    for v in keep:
        ent = []
        for e in src.meta(v):
            if e & 1023 < 512: ent.append(e); continue
            r = s.tile(src.tile(e & 1023)); ent.append((r & 1023) | (((r >> 10) & 3) ^ ((e >> 10) & 3)) << 10 | (e & 0xF000))
        s.metas[v - 512] = tuple(ent); s.attrs[v - 512] = src.attr(v)
    for k in ORDER:
        g = R[k]['r'].g
        for row in g:
            for x, v in enumerate(row):
                if v >= 512: row[x] = new[v]
    moved = {new[o]: g for o, g in GROUND.items()}; GROUND.clear(); GROUND.update(moved)
    KEPT[:] = sorted(keep)
    print(f'   kept {len(keep)} Sevii Islands squares from the islands\' edges at their own numbers: {", ".join(hex(v) for v in sorted(keep))}')


KEPT = []
UW_MARK = 'data/tilesets/secondary/underwater/sevii_sea_routes.json'     # how much of the Underwater set was there before this added to it


def lay_floor_pieces(R, write):
    """sheet 2's kelp and rocks, at half size, on the open floor of the new caves. They go at the end of the Underwater set, in its spare palette 12"""
    s = K.Set('underwater', 'underwater', primary='general'); mark = K.P(UW_MARK)
    n = json.load(open(mark)) if os.path.exists(mark) else {'metatiles': len(s.metas), 'tiles': []}
    del s.metas[n['metatiles']:]; del s.attrs[n['metatiles']:]
    for slot in n['tiles']: s.tiles[slot - 512] = [[0] * 8 for _ in range(8)]
    used = {e & 1023 for m in s.metas for e in m}
    s.free = [512 + i for i, t in enumerate(s.tiles) if not any(map(any, t)) and 512 + i not in used and not 496 <= i < 500]   # 496 to 499: the seaweed's animated tiles
    s.look = {}
    for i, t in enumerate(s.pair.p.tiles): s._know(t, i)
    for i, t in enumerate(s.tiles):
        if 512 + i not in s.free: s._know(t, 512 + i)
    was_free = set(s.free)
    im = {k: (piece(src) if not cut else piece(src).crop((cut[0], 0, cut[1], 16))) for k, (src, cut) in UNDER_PIECES.items()}
    c = sorted({p[:3] for x in im.values() for p in x.get_flattened_data() if p[3]}); assert len(c) <= 15; s.palette(12, [(255, 0, 255)] + c + [(0, 0, 0)] * (15 - len(c)))
    made, shut = {}, {}
    for k in ORDER:
        r, fg, ff = R[k]['r'], R[k]['fg'], R[k]['ff']; shut[k] = set(); rnd = random.Random('floor' + k)
        deep = {(x, y) for y in range(r.h) for x in range(r.w) if r.g[y][x] < 512 and behaviour()[r.g[y][x]] & 0xFF == 0x12}
        items = set(getattr(r, 'floor_items', []))
        def joined(f):                                               # every floor square still reached from under the dark water
            got = {c for c in f if c in deep}; q = list(got)
            while q:
                x, y = q.pop()
                for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if c in f and c not in got: got.add(c); q.append(c)
            return got == f
        near = lambda x, y: any((x + i, y + j) in used for i in (-1, 0, 1, 2) for j in (-1, 0, 1, 2))        # noqa: E731
        used, spots, left = set(), sorted(r.rooms & ff - deep - items), set(ff); rnd.shuffle(spots); n_k, most = 0, min(12, len(r.rooms & ff) // 10)
        for x, y in spots:
            if n_k >= most: break
            kind = rnd.choice(('kelp', 'kelp', 'rocks'))
            cells = [(x, y), (x, y + 1)] if kind == 'kelp' else [(x, y), (x + 1, y)]
            if not all(q in ff and q in r.rooms and q not in deep and q not in items and not near(*q) for q in cells) or not all(flat(s, fg[q[1]][q[0]]) for q in cells): continue
            feet = {cells[1]} if kind == 'kelp' else set(cells)
            if not joined(left - feet): continue
            if kind == 'kelp': parts = [im['kelp'].crop((0, 0, 16, 16)), im['kelp'].crop((0, 16, 16, 32))]
            else: src = im['rocks_a'] if rnd.random() < .5 else im['rocks_b']; parts = [src.crop((0, 0, 16, 16)), src.crop((16, 0, 32, 16))]
            for q, (cx, cy) in enumerate(cells):
                part = parts[q]
                if not any(p[3] for p in part.get_flattened_data()): continue
                foot = (cx, cy) in feet; ground = fg[cy][cx]; key = (ground, part.tobytes(), foot)
                if key not in made: made[key] = s.add(flat(s, ground), part, 12, COVERED if foot else NORMAL, 0 if foot else s.pair.attr(ground) & 0xFF)
                fg[cy][cx] = made[key]
            shut[k] |= feet; left -= feet; used |= set(cells); n_k += 1
        R[k]['ff'] = ff - shut[k]
    assert len(s.metas) <= 512 and len(s.tiles) <= 512
    n['tiles'] = sorted(was_free - set(s.free)); assert all(x - 512 < 496 for x in n['tiles'])
    print(f'gTileset_Underwater: {len(s.metas) - n["metatiles"]} metatiles and {len(n["tiles"])} tiles added for the kelp and rocks, in its blank slots')
    if write: s.save(); json.dump(n, open(mark, 'w'), indent=1)
    return shut


# ================================================================ walking it as the game does
def objects_at(k):
    return {(p[1], p[2]) for p in PEOPLE[k]} | {(x, y) for x, y, _ in ITEMS[k]} | {(o['x'] + SHIFT.get(k, 0), o['y']) for o in (s7(MAP[k])[2] if k in 'ABCD' else [])}


def walk(cells, w, h, starts, blocked=()):
    """every square reached from starts, surfing and walking. Walking squares meet at the same height (or 0); land and sea meet anywhere (Surf on and off)"""
    blocked = set(blocked); B = behaviour()
    def info(x, y):
        v = cells[y * w + x]; m = v & 1023; return v >> 10 & 3, v >> 12, (m < 512 and B[m] & 0xFF in (0x12, 0x15, 0x2A, 0x22))   # noqa: E306
    seen = {s for s in starts if not info(*s)[0] and s not in blocked}; q = list(seen)
    while q:
        x, y = q.pop(); c, e, sea = info(x, y)
        for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if not (0 <= a < w and 0 <= b < h) or (a, b) in seen or (a, b) in blocked: continue
            c2, e2, sea2 = info(a, b)
            if c2: continue
            if sea == sea2 and e and e2 and e != e2: continue
            seen.add((a, b)); q.append((a, b))
    return seen


# ================================================================ writing
def wr_json(f, d): K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')


def set_join(m, to, direction, offset, drop=()):
    f = f'data/maps/{m}/map.json'; d = json.loads(K.rd(f)); c = dict(map='MAP_' + K.const(to), offset=offset, direction=direction)
    gone = {'MAP_' + K.const(x) for x in drop} | {c['map']}
    d['connections'] = [x for x in d['connections'] or [] if x['map'] not in gone] + [c]; wr_json(f, d)


def claim_flags(names):
    """FREE item-ball flags from flags.h, from the middle of the list, renamed (the number stays). Ones already claimed stay"""
    f = 'include/constants/flags.h'; t = K.rd(f); want = [n for n in names if not re.search(r'#define %s\s' % n, t)]
    free = list(re.finditer(r'^#define (FLAG_ITEM_\w+)(\s+)(0x[0-9A-Fa-f]+) // FREE *$', t, re.M)); assert len(free) >= len(want), 'not enough FREE item flags'
    mid = (len(free) - len(want)) // 2
    for n, m in sorted(zip(want, free[mid:mid + len(want)]), key=lambda p: -p[1].start()):
        t = t[:m.start()] + f'#define {n}'.ljust(68) + f'{m[3]} // Sevii (was {m[1]})' + t[m.end():]
    K.wr(f, t)


def claim_trainer(const, note, body):
    """TRAINER_<const> in a FREE slot below 600 (Sevii's side of the split), taken from the middle of the list, as the trainer-slot note asks"""
    f, q = 'include/constants/opponents.h', 'src/data/trainers.party'; t = K.rd(f)
    if not re.search(r'#define TRAINER_%s\s' % const, t):
        m = [x for x in re.finditer(r'#define (TRAINER_\w+)(\s+)(\d+)\s+// FREE.*$', t, re.M) if int(x[3]) < 600]; assert m, 'no FREE trainer slot below 600'
        x = m[len(m) // 2]; old = x[1]; t = t[:x.start()] + f'#define TRAINER_{const}'.ljust(44) + x[3] + f'  // {note} (was {old})' + t[x.end():]; K.wr(f, t)
        p = K.rd(q); assert f'=== {old} ===' in p, old; K.wr(q, p.replace(f'=== {old} ===', f'=== TRAINER_{const} ===', 1))
    K.trainer(const, note, body)


def pory_block(m, body):
    """the part of the map's scripts this writes, between two marks. The rest of the file is S7's (or nothing, on a new map)"""
    f = f'data/maps/{m}/scripts.pory'; A, Z = '// ---- the longer sea route (dev_scripts/sevii_sea_routes/install.py writes from here to the end mark)\n', '// ---- end of the longer sea route\n'
    t = K.rd(f) if os.path.exists(K.P(f)) else f'mapscripts {m}_MapScripts {{}}\n'
    if A in t: t = t[:t.index(A)] + t[t.index(Z) + len(Z):]
    K.wr(f, t.rstrip('\n') + '\n\n' + A + body + Z)


def esc(s): return s.replace('"', '\\"')


def wild_entry(t, label, e, after_label):
    """puts (or replaces) one entry of src/data/wild_encounters.json, as text, so the rest of the file keeps its layout"""
    old = t.find(f'"base_label": "{label}"')
    if old >= 0: i = t.rindex('\n        {\n', 0, old) + 1; j = t.index('\n        },\n', i) + len('\n        },\n'); t = t[:i] + t[j:]
    b = t.index('\n        },\n', t.index(f'"base_label": "{after_label}"')) + len('\n        },\n')
    return t[:b] + '        ' + json.dumps(e, indent=2).replace('\n', '\n        ') + ',\n' + t[b:]


def entry_of(t, label):
    i = t.index(f'"base_label": "{label}"'); a = t.rindex('\n        {\n', 0, i) + 1; b = t.index('\n        },\n', i) + len('\n        },\n')
    return json.loads(t[a:b].rstrip().rstrip(','))


def wild(write):
    f = 'src/data/wild_encounters.json'; t = K.rd(f); S7W = {k: entry_of(t, 'gSevii_SeviiSeaRoute' + k) for k in 'ABCD'}
    S7U = {k: entry_of(t, 'gSevii_UnderwaterSeviiSeaRoute' + k) for k in 'ABCD'}
    sp = lambda n: 'SPECIES_' + n.upper().replace("'", '').replace('.', '').replace(' ', '_')      # noqa: E731
    after = 'gSevii_UnderwaterSeviiSeaRouteD'
    for k in ORDER:
        a, b = lv(k); e = compose.ENC[k]
        land = [{'min_level': a if i < 6 else a + 1, 'max_level': b - 1 if i < 6 else b, 'species': sp(s)} for i, s in enumerate(e['land'])]
        surf = [{'min_level': a if i < 3 else a + 2, 'max_level': b if i < 3 else b + 1, 'species': sp(s)} for i, s in enumerate(e['surf'])]
        fish = S7W[FISH_FROM[k]]['fishing_mons']
        en = {'map': 'MAP_' + K.const(MAP[k]), 'base_label': 'gSevii_' + MAP[k], 'land_mons': {'encounter_rate': 21, 'mons': land},
              'water_mons': {'encounter_rate': 4, 'mons': surf}, 'fishing_mons': fish}
        if k in 'ABCD': t = replace_entry(t, en['base_label'], en)
        else: t = wild_entry(t, en['base_label'], en, after); after = en['base_label']
        assert all(m['species'] in dex() for kind in ('land_mons', 'water_mons') for m in en[kind]['mons']), k
        if k in compose.UNDER:
            a, b = UNDER_LV[k]
            u = {'map': 'MAP_' + K.const(UNDER_MAP[k]), 'base_label': 'gSevii_' + UNDER_MAP[k].replace('_', ''),
                 'water_mons': {'encounter_rate': 4, 'mons': [{'min_level': a if i < 3 else a + 1, 'max_level': b - 1 if i < 3 else b, 'species': sp(s)} for i, s in enumerate(compose.UNDER[k])]}}
            assert all(m['species'] in dex() for m in u['water_mons']['mons']), k
            t = wild_entry(t, u['base_label'], u, after); after = u['base_label']
    json.loads(t)
    if write: K.wr(f, t)


def replace_entry(t, label, e):
    i = t.index(f'"base_label": "{label}"'); a = t.rindex('\n        {\n', 0, i) + 1; b = t.index('\n        },\n', i) + len('\n        },\n')
    return t[:a] + '        ' + json.dumps(e, indent=2).replace('\n', '\n        ') + ',\n' + t[b:]


@functools.lru_cache(None)
def dex():
    """SPECIES_ names of national dex 1 to 251"""
    t = K.rd('include/constants/species.h'); out = set()
    for m in re.finditer(r'(SPECIES_\w+)\s*=\s*(\d+)\b', t):
        if 1 <= int(m[2]) <= 251: out.add(m[1])
    return out


REGION = '''                // Sevii sea routes: where a strait is two maps, each takes its share of the cells, by how long it takes to cross
                {
                    static const struct { u16 map; u8 start, span, diagonal; } sTwoMapStraits[] = {
                        {MAP_SEVII_SEA_ROUTE_C, 0, 133, TRUE}, {MAP_UNDERWATER_SEVII_SEA_ROUTE_C, 0, 133, TRUE},
                        {MAP_SEVII_SEA_ROUTE_C2, 133, 123, FALSE}, {MAP_UNDERWATER_SEVII_SEA_ROUTE_C2, 133, 123, FALSE},
                        {MAP_SEVII_SEA_ROUTE_D2, 0, 135, FALSE}, {MAP_UNDERWATER_SEVII_SEA_ROUTE_D2, 0, 135, FALSE},
                        {MAP_SEVII_SEA_ROUTE_D, 135, 121, FALSE},
                    };
                    u32 j, here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
                    for (j = 0; j < ARRAY_COUNT(sTwoMapStraits); j++)
                    {
                        if (sTwoMapStraits[j].map != here)
                            continue;
                        progress = (gSaveBlock1Ptr->pos.x * 256) / mapWidth;
                        if (sTwoMapStraits[j].diagonal)
                            progress = (progress + (gSaveBlock1Ptr->pos.y * 256) / mapHeight) / 2;
                        progress = sTwoMapStraits[j].start + progress * sTwoMapStraits[j].span / 256;
                        break;
                    }
                }
'''


def region_map():
    f = 'src/region_map.c'; t = K.rd(f)
    if 'sTwoMapStraits' in t: return
    a = '''                progress = (gSaveBlock1Ptr->pos.x * 256) / mapWidth;
                if (s->diagonal)
                    progress = (progress + (gSaveBlock1Ptr->pos.y * 256) / mapHeight) / 2;
'''
    assert t.count(a) == 1; K.wr(f, t.replace(a, a + REGION))


# ================================================================ the whole thing
def build_all():
    R = {}
    for k in ORDER:
        r, lost = check(k); west, east = r.joins
        fg, ff = floor(k, r); assert check_floor(k, r, fg, ff), k
        R[k] = dict(r=r, west=west, east=east, fg=fg, ff=ff)
    return R


def main(write):
    R = build_all()
    ts, shut = lay_pieces(R)
    fshut = lay_floor_pieces(R, write)
    problems = []
    for k in ORDER:
        r, w, h = R[k]['r'], R[k]['r'].w, R[k]['r'].h
        cells = []
        for y in range(h):
            for x in range(w):
                v = r.g[y][x]
                if v < 512: cells.append(cell(v))
                elif (x, y) in shut[k]: cells.append(v | 1 << 10)                 # a piece's foot: shut
                else: cells.append(v | cell(GROUND[v]) & ~1023)                # the rest of it: as the ground under it
        R[k]['cells'] = cells
        under = SM.under_cells(R[k]['fg'], R[k]['ff']); R[k]['ucells'] = under
        # S7's squares where S7's map was pasted: the same collision and height as S7 gave them
        if k in 'ABCD':
            l, c, _ = s7(MAP[k]); x0 = SHIFT.get(k, 0); diff = 0
            for y in range(l['height']):
                for x in range(l['width']):
                    X = x + x0
                    if X < w and r.g[y][X] == c[y * l['width'] + x] & 1023 and cells[y * w + X] != c[y * l['width'] + x]: diff += 1
            if diff: problems.append(f'{k}: {diff} of S7\'s squares get a different collision or height')
        # across, as the game walks it, with everybody standing where they stand
        people = objects_at(k)
        seen = walk(cells, w, h, [c for c in R[k]['west']], people)
        if not any(c in seen for c in R[k]['east']): problems.append(f'{k}: NO WAY ACROSS with the people and pieces in place')
        back = walk(cells, w, h, [c for c in R[k]['east']], people)
        if not any(c in back for c in R[k]['west']): problems.append(f'{k}: NO WAY BACK')
        for (x, y) in people:
            v = cells[y * w + x]
            if v >> 10 & 3: problems.append(f'{k}: somebody at {x},{y} stands on a shut square')
        # the floor: every square you can come up from is under dark water you can reach, or under a lagoon you dive back out of
        deep = {(x, y) for y in range(h) for x in range(w) if r.g[y][x] < 512 and behaviour()[r.g[y][x]] & 0xFF == 0x12}
        fl = walk(under, w, h, [c for c in R[k]['ff'] if c in deep], ())
        if set(R[k]['ff']) - fl: problems.append(f'{k}: {len(set(R[k]["ff"]) - fl)} floor squares cut off once the kelp and rocks are in')
        print(f'{k}: across {"yes" if any(c in seen for c in R[k]["east"]) else "NO"}, back {"yes" if any(c in back for c in R[k]["west"]) else "NO"}, '
              f'{len(shut[k])} squares shut by pieces, {len(fshut[k])} by kelp and rocks on the floor')
    for p in problems: print('PROBLEM', p)
    if problems or not write: return R, problems
    install(R, ts)
    return R, problems


GROUND = {}                                                         # each piece metatile: the General square under it


def install(R, ts):
    ts.save(); K.tileset('SeviiSea', 'sevii_sea', note='the owner\'s pieces for the longer sea routes, at half size (dev_scripts/sevii_sea_routes/install.py)')
    for k in ORDER:
        r = R[k]['r']
        K.layout(MAP[k], R[k]['cells'], r.w, 'gTileset_General', 'gTileset_SeviiSea', border=[0x1170] * 4)
        K.layout(UNDER_MAP[k], R[k]['ucells'], r.w, 'gTileset_General', 'gTileset_Underwater', border=[0x613] * 4)
    # ---- the new maps
    c = json.loads(K.rd('data/maps/SeviiSeaRouteC/map.json')); d = json.loads(K.rd('data/maps/SeviiSeaRouteD/map.json'))
    for k, like, sect in (('C2', c, 'FOUR_FIVE_STRAIT'), ('D2', d, 'SIX_SEVEN_STRAIT')):
        K.new_map(MAP[k], sect, group='gMapGroup_Sevii', music=like['music'], weather=like['weather'].replace('WEATHER_', ''), kind='ROUTE', run=True, show=like['show_map_name'], connections=[])
        K.new_map(UNDER_MAP[k], sect, music='MUS_UNDERWATER', weather='UNDERWATER_BUBBLES', kind='UNDERWATER', connections=[dict(map='MAP_' + K.const(MAP[k]), offset=0, direction='emerge')])
    # ---- joins
    for k in ORDER:
        f = f'data/maps/{MAP[k]}/map.json'; m = json.loads(K.rd(f))
        m['connections'] = [dict(map='MAP_' + K.const(to), offset=o, direction=dr) for to, dr, o in JOINS[k]] + [dict(map='MAP_' + K.const(UNDER_MAP[k]), offset=0, direction='dive')]; wr_json(f, m)
    for m, (old, new, o) in OTHER_SIDE.items():
        f = f'data/maps/{m}/map.json'; d = json.loads(K.rd(f)); was = next(x for x in d['connections'] if x['map'] in ('MAP_' + K.const(old), 'MAP_' + K.const(new)))
        set_join(m, new, was['direction'], o, drop=(old,))
    for m, to in GATEWAYS.items():
        f = f'data/maps/{m}/map.json'; d = json.loads(K.rd(f))
        for w in d['warp_events']:
            if w['dest_map'].startswith('MAP_SEVII_SEA_ROUTE_'): w['dest_map'] = 'MAP_' + K.const(to)
        wr_json(f, d)
    # ---- flags, Trainers, items, people
    flags = [f'FLAG_ITEM_SEVII_SEA_ROUTE_{k}_{i}' for k in ORDER for _, _, i in ITEMS[k]] + [f'FLAG_ITEM_SEVII_UNDERWATER_{k}_{FLOOR_ITEMS[k]}' for k in ORDER]
    claim_flags(flags)
    for k in ORDER:
        r = R[k]['r']; w = r.w; cells = R[k]['cells']; E = f'{MAP[k]}_EventScript_'; objs = []; body = ''
        at = lambda x, y: cells[y * w + x]                          # noqa: E731
        if k in 'ABCD':
            for o in s7(MAP[k])[2]: o = dict(o); o['x'] += SHIFT.get(k, 0); objs.append(o)
        for cls, x, y, name, mons, intro, defeat, after in PEOPLE[k]:
            klass, pic, gender, music, gfx = CLASS[cls]; const = name.upper()
            claim_trainer(const, SEA + BETWEEN[k] + ', the longer route', PLAIN.format(name=name, cls=klass, pic=pic, g=gender, m=music) + ''.join(mon(*m, iv=20) for m in mons))
            move = 'FACE_LEFT_AND_RIGHT' if cls.startswith('swimmer') else 'LOOK_AROUND'
            objs.append(obj(gfx, x, y, E + name, move, trainer='NORMAL', sight=3 if not cls.startswith('tuber') else 2))
            body += (f'\nscript {E}{name} {{\n    trainerbattle_single(TRAINER_{const}, {MAP[k]}_Text_{name}Intro, {MAP[k]}_Text_{name}Defeat)\n'
                     f'    msgbox(format("{esc(after)}"), MSGBOX_AUTOCLOSE)\n}}\n\ntext {MAP[k]}_Text_{name}Intro {{\n    format("{esc(intro)}")\n}}\n\n'
                     f'text {MAP[k]}_Text_{name}Defeat {{\n    format("{esc(defeat)}")\n}}\n')
        for x, y, item in ITEMS[k]: objs.append(ball(x, y, item, 'SEA_ROUTE_' + k))
        for o in objs:
            v = at(o['x'], o['y']); assert not v >> 10 & 3, (k, o['script'], o['x'], o['y'], 'in a rock'); o['elevation'] = v >> 12
            assert (v >> 12 == 1) == o['graphics_id'].startswith('OBJ_EVENT_GFX_SWIMMER'), (k, o['script'], o['x'], o['y'], v >> 12)
        assert len({(o['x'], o['y']) for o in objs}) == len(objs), k
        f = f'data/maps/{MAP[k]}/map.json'; m = json.loads(K.rd(f)); m['object_events'] = objs; wr_json(f, m)
        pory_block(MAP[k], body)
        # the sea floor's things
        uf = f'data/maps/{UNDER_MAP[k]}/map.json'; u = json.loads(K.rd(uf)); uo = []
        if k in 'ABCD':
            for o in s7(UNDER_MAP[k])[2]: o = dict(o); o['x'] += SHIFT.get(k, 0); uo.append(o)
        (x, y), = R[k]['r'].floor_items; uo.append(ball(x, y, FLOOR_ITEMS[k], f'UNDERWATER_{k}'))
        for o in uo:
            v = R[k]['ucells'][o['y'] * w + o['x']]; assert o['graphics_id'] == 'OBJ_EVENT_GFX_PUSHABLE_BOULDER' or not v >> 10 & 3, (k, 'floor', o['x'], o['y']); o['elevation'] = 3 if o['graphics_id'] != 'OBJ_EVENT_GFX_PUSHABLE_BOULDER' else o['elevation']
        u['object_events'] = uo
        if k == 'D':
            for wp in u['warp_events']: wp['x'] = 4 + SHIFT['D'] if wp['x'] in (4, 4 + SHIFT['D']) else wp['x']
        wr_json(uf, u)
        if not os.path.exists(K.P(f'data/maps/{UNDER_MAP[k]}/scripts.pory')): K.wr(f'data/maps/{UNDER_MAP[k]}/scripts.pory', f'mapscripts {UNDER_MAP[k]}_MapScripts {{}}\n')
    wild(True); region_map()
    print('written. Now: rm build/emerald/data/maps.o, then make')


if __name__ == '__main__':
    main('--check' not in sys.argv)
