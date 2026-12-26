"""G15: every flag, var, trainer slot and key item it claims. Run once before the installs' scripts build; run again, it changes nothing."""
import common as C
import claim as K
import inst_forest as F

ITEM_FLAGS = list(zip(F.FREE_ITEM_FLAGS, [f for _, _, f in F.ITEMS])) + [
    ('FLAG_ITEM_ROUTE_123_CALCIUM', 'FLAG_ITEM_ASHFALL_CAVE_FIRE_STONE'),
    ('FLAG_ITEM_ROUTE_127_ZINC', 'FLAG_ITEM_ASHFALL_CAVE_MAX_ELIXIR'),
    ('FLAG_ITEM_ROUTE_127_CARBOS', 'FLAG_ITEM_ASHFALL_CAVE_OLD_AMBER'),
    ('FLAG_ITEM_ROUTE_132_RARE_CANDY', 'FLAG_ITEM_MT_DRAKE_B1F_MAGMA_STONE'),
]
STORY_FLAGS = [
    ('FLAG_REGISTER_RIVAL_POKENAV', 'FLAG_HOLON_PILLARS_TUNED', "Holon Lake's three pillars tuned: the sphere glows, the west dome opens"),
    ('FLAG_DEFEATED_RIVAL_ROUTE_104', 'FLAG_HOLON_CRYSTAL_LIT', "the crystal cave's light reached the big crystal: the east dome opens"),
    ('FLAG_MET_PRETTY_PETAL_SHOP_OWNER', 'FLAG_HOLON_HOLLOW_CABLE_FOUND', "the cable at the top of the dragons' hollow seen (G16 picks it up)"),
    ('FLAG_DEFEATED_RIVAL_ROUTE103', 'FLAG_HOLON_GOT_TRANSCEIVER', "the Researcher by the west dome gave the Holon Transceiver"),
]
VARS = [
    ('VAR_GIFT_UNUSED_1', 'VAR_HOLON_FOREST_WEATHER', "Mirage Forest's weather, the Adventurer's: 0 clear, 1 sun, 2 rain, 3 hail"),
    ('VAR_GIFT_UNUSED_2', 'VAR_HOLON_LAKE_PILLARS', "Holon Lake's pillars tuned in order so far: 0-3"),
    ('VAR_GIFT_UNUSED_3', 'VAR_HOLON_CRYSTAL_POSES', "the crystal cave's four crystals, one bit each (set: turned from where they started)"),
]


def party(name, cls, gender, music, mons):
    out = 'Name: %s\nClass: %s\nPic: %s\nGender: %s\nMusic: %s\nDouble Battle: No\nAI: Basic Trainer\n\n' % (name, cls, cls, gender, music)
    return out + '\n'.join('%s\nLevel: %d\n' % m for m in mons)


TRAINERS = [   # old slot, new name, note, party
    ('TRAINER_RICKY_4', 'TRAINER_HOLON_ORIN', 'Mirage Forest East, the hills', party('Orin', 'Hiker', 'Male', 'Hiker',
     [('SPECIES_PUPITAR_DELTA', 62), ('SPECIES_GOLEM', 62), ('SPECIES_TYRANITAR_DELTA', 64)])),
    ('TRAINER_RICKY_5', 'TRAINER_HOLON_WREN', 'Mirage Forest, by the coral coast', party('Wren', 'Picnicker', 'Female', 'Girl',
     [('SPECIES_BELLOSSOM_DELTA', 61), ('SPECIES_ALTARIA_DELTA', 62), ('SPECIES_SYLVEON_DELTA', 62)])),
    ('TRAINER_WILTON_2', 'TRAINER_HOLON_PIP', 'Mirage Forest South, the south woods', party('Pip', 'Bug Catcher', 'Male', 'Male',
     [('SPECIES_HERACROSS', 61), ('SPECIES_YANMEGA', 62), ('SPECIES_ARMALDO_DELTA', 62)])),
    ('TRAINER_WILTON_3', 'TRAINER_HOLON_TARO', 'Mirage Forest North, the north trail', party('Taro', 'Black Belt', 'Male', 'Intense',
     [('SPECIES_HARIYAMA', 62), ('SPECIES_PANGORO_DELTA', 63), ('SPECIES_GALLADE_DELTA', 63)])),
    ('TRAINER_WILTON_4', 'TRAINER_ASHFALL_DAX', 'Ashfall Cave 1F', party('Dax', 'Black Belt', 'Male', 'Intense',
     [('SPECIES_HITMONTOP', 62), ('SPECIES_CONKELDURR', 63)])),
    ('TRAINER_WILTON_5', 'TRAINER_ASHFALL_TOBIN', 'Ashfall Cave 1F', party('Tobin', 'Camper', 'Male', 'Male',
     [('SPECIES_CAMERUPT', 62), ('SPECIES_NINETALES_DELTA', 62), ('SPECIES_FLAREON_DELTA', 63)])),
    ('TRAINER_BROOKE_2', 'TRAINER_ASHFALL_KADE', 'Ashfall Cave B2F', party('Kade', 'Black Belt', 'Male', 'Intense',
     [('SPECIES_BRELOOM', 63), ('SPECIES_LUCARIO', 64)])),
    ('TRAINER_BROOKE_3', 'TRAINER_ASHFALL_GORRAN', 'Ashfall Cave B2F', party('Gorran', 'Hiker', 'Male', 'Hiker',
     [('SPECIES_TORKOAL', 63), ('SPECIES_RHYPERIOR', 64), ('SPECIES_FLYGON_DELTA', 64)])),
    ('TRAINER_BROOKE_4', 'TRAINER_ASHFALL_SELA', 'Ashfall Cave B2F', party('Sela', 'Picnicker', 'Female', 'Girl',
     [('SPECIES_ARCANINE', 63), ('SPECIES_CHARMELEON_DELTA', 63), ('SPECIES_DRIFBLIM_DELTA', 64)])),
]

ITEMS = [   # old enum line, new
    ('    ITEM_KEY_TO_ROOM_2 = 740,\n    ITEM_RM_2_KEY = ITEM_KEY_TO_ROOM_2, // Pre-Gen VI name\n',
     "    ITEM_MAGMA_STONE = 740, // Orchid G15: was Key to Room 2, which nobody gives. On Mt. Drake B1F; held at Ashfall Cave B4F's footprints it wakes Heatran\n"),
    ('    ITEM_KEY_TO_ROOM_4 = 741,\n    ITEM_RM_4_KEY = ITEM_KEY_TO_ROOM_4, // Pre-Gen VI name\n',
     "    ITEM_HOLON_TRANSCEIVER = 741, // Orchid G15: was Key to Room 4, which nobody gives. Says how hard Holon Lake's pillars hum\n"),
    ('    ITEM_KEY_TO_ROOM_6 = 742,\n    ITEM_RM_6_KEY = ITEM_KEY_TO_ROOM_6, // Pre-Gen VI name\n',
     "    ITEM_HOLON_FOSSIL = 742, // Orchid G15: was Key to Room 6, which nobody gives. From the crystal cave; Eight Island's Lab brings back Kabuto Delta\n"),
]


def run():
    for old, new in ITEM_FLAGS: K.flag(old, new, 'item ball')
    for old, new, note in STORY_FLAGS: K.flag(old, new, note)
    for old, new, note in VARS: K.var(old, new, note)
    for old, new, note, p in TRAINERS: K.trainer(old, new, note, p)
    rel = 'include/constants/items.h'; s = open(C.P(rel)).read()
    for old, new in ITEMS:
        if new.split(' =')[0] in s: continue
        assert old in s, old
        s = s.replace(old, new)
    open(C.P(rel), 'w').write(s)


if __name__ == '__main__':
    run()
