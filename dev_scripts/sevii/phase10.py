"""S10, the laboratory: the weather, Lee's last battle, the Dotted Hole and the quarry, Faba's lab under the strait, Looker and Anabel.

Run after lab.py and looker.py. It can run again: it replaces what it put in. Scripts are written by hand.
usage: .venv/bin/python -B dev_scripts/sevii/phase10.py
"""
import json, re, struct
import kit as K
import lab
from kit import obj, warp, sign, step
from phase2 import mon
from phase5 import ball


def flags():
    f = 'include/constants/sevii.h'; t = K.rd(f)
    rows = [('FLAG_SEVII_LAB_FABA_GONE', "Faba's been taken away, and Lee with him"), ('FLAG_ITEM_SEVII_LAB_MAX_REVIVE', '')]
    for n, _ in rows: t = re.sub(r'#define %s +\(.*\n' % n, '', t)
    at = t.index('\n', t.index('#define SEVII_FLAGS_LAB ')) + 1
    t = t[:at] + ''.join(f'#define {n}'.ljust(35) + f' (SEVII_FLAGS_LAB + 0x{i:02X})' + (f' // {c}' if c else '') + '\n' for i, (n, c) in enumerate(rows)) + t[at:]
    if 'SEVII_LAB_OFF' not in t:
        at = t.index('\n', t.index('#define SEVII_NINE_GYM_OPEN')) + 1
        t = t[:at] + "#define SEVII_LAB_OFF               1 // Faba's beaten and the machine's off: the weather clears\n#define SEVII_LAB_DONE              2 // Looker and Anabel have been, and the player has the gems for Celio\n" + t[at:]
    K.wr(f, t)


def battler(const, name, cls, pic, g, music, mons, note, iv, items=''):
    K.trainer(const, note, f'Name: {name}\nClass: {cls}\nPic: {pic}\nGender: {g}\nMusic: {music}\n' + (f'Items: {items}\n' if items else '') + 'Double Battle: No\nAI: Basic Trainer / Smart Trainer / Ace Pokemon\n' + ''.join(mon(*m, iv=iv) for m in mons), last=True)


def trainers():
    battler('TYCOON_LEE', 'Lee', 'Tycoon', 'Hotelier', 'Male', 'Suspicious', [
        ('Greedent', 70, 'Body Slam, Crunch, Earthquake, Swords Dance', 'Cheek Pouch', 'Sitrus Berry'), ('Swalot', 70, 'Sludge Bomb, Giga Drain, Yawn, Earthquake', 'Liquid Ooze', 'Black Sludge'),
        ('Honchkrow', 71, 'Sucker Punch, Brave Bird, Heat Wave, Superpower', 'Moxie', 'Scope Lens'), ('Persian', 71, 'Fake Out, Play Rough, U-turn, Knock Off', 'Technician', 'Silk Scarf'),
        ('Gholdengo', 72, 'Make It Rain, Shadow Ball, Nasty Plot, Recover', 'Good as Gold', 'Leftovers')], 'Sevii: Resort Gorgeous, his last battle', 31, 'Full Restore / Full Restore')
    battler('LAB_FABA', 'Faba', 'Holon Leader', 'Holon Leader Faba', 'Male', 'Holon', [
        ('Hypno', 73, 'Psychic, Focus Blast, Nasty Plot, Hypnosis', 'Insomnia', 'Leftovers'), ('Claydol', 73, 'Reflect, Light Screen, Earth Power, Psychic', 'Levitate', 'Light Clay'),
        ('Bruxish', 74, 'Psychic Fangs, Aqua Jet, Crunch, Ice Fang', 'Dazzling', 'Life Orb'), ('SPECIES_LEAFEON_DELTA', 74, 'Leaf Blade, Iron Head, X-Scissor, Swords Dance', 'Leaf Guard', 'Sitrus Berry'),
        ('SPECIES_JOLTEON_DELTA', 74, 'Thunderbolt, Flash Cannon, Shadow Ball, Volt Switch', 'Volt Absorb', 'Expert Belt'),
        ('SPECIES_METAGROSS_DELTA', 75, 'Wild Charge, Meteor Mash, Zen Headbutt, Bullet Punch', 'Clear Body', 'Weakness Policy')], 'Sevii: the laboratory under the strait', 31, 'Full Restore / Full Restore / Full Restore / Full Restore')
    for const, name, g, mons in (('ARKEN', 'Arken', 'Male', [('Magnezone', 68, 'Thunderbolt, Flash Cannon, Volt Switch, Thunder Wave'), ('Porygon-Z', 69, 'Tri Attack, Ice Beam, Thunderbolt, Nasty Plot')]),
                                 ('TOVE', 'Tove', 'Female', [('Bronzong', 68, 'Gyro Ball, Earthquake, Psychic, Trick Room'), ('Klefki', 68, 'Flash Cannon, Dazzling Gleam, Spikes, Thunder Wave'), ('Metang', 69, 'Meteor Mash, Zen Headbutt, Bullet Punch, Agility')]),
                                 ('MIREL', 'Mirel', 'Male', [('Electivire', 69, 'Wild Charge, Ice Punch, Cross Chop, Earthquake'), ('Magmortar', 69, 'Flamethrower, Thunderbolt, Focus Blast, Psychic')])):
        battler(const, name, 'Holon Researcher', 'Holon Researcher', g, 'Holon', mons, 'Sevii: the laboratory under the strait', 20)


H, M = 'SeviiLab_EventScript_', 'SeviiLab_Machine_EventScript_'


def maps():
    K.new_map('SeviiLab', 'SIX_SEVEN_STRAIT', music='MUS_AQUA_MAGMA_HIDEOUT', objects=[
        obj('HOLON_RESEARCHER', 8, 7, H + 'Arken', 'FACE_RIGHT', trainer='NORMAL', sight=2), obj('HOLON_RESEARCHER', 9, 12, H + 'Tove', 'FACE_RIGHT', trainer='NORMAL', sight=3),
        obj('HOLON_RESEARCHER', 16, 12, H + 'Mirel', 'FACE_LEFT', trainer='NORMAL', sight=3), ball(24, 13, 'MAX_REVIVE', 'LAB')],
        warps=[warp(2, 1, 'MAP_SIX_ISLAND_DOTTED_HOLE_SAPPHIRE_ROOM', 2), warp(23, 1, 'MAP_SEVEN_ISLAND_SEVAULT_CANYON', 2), warp(12, 13, 'MAP_SEVII_LAB_MACHINE', 0), warp(13, 13, 'MAP_SEVII_LAB_MACHINE', 1)],
        signs=[sign(5, 1, H + 'Computer'), sign(19, 1, H + 'Computer'), sign(8, 2, H + 'Shelves'), sign(10, 2, H + 'Shelves'), sign(14, 2, H + 'Shelves'), sign(16, 2, H + 'Shelves')])
    K.new_map('SeviiLab_Machine', 'SIX_SEVEN_STRAIT', music='MUS_AQUA_MAGMA_HIDEOUT', objects=[
        obj('FABA', 10, 6, M + 'Faba', 'FACE_UP', 'FLAG_SEVII_LAB_FABA_GONE', 'LOCALID_LAB_FABA'),
        obj('LOOKER', 9, 11, M + 'Police', 'FACE_UP', 'FLAG_TEMP_11', 'LOCALID_LAB_LOOKER'), obj('ANABEL', 10, 11, M + 'Police', 'FACE_UP', 'FLAG_TEMP_12', 'LOCALID_LAB_ANABEL'),
        obj('HOTELIER', 8, 11, M + 'Police', 'FACE_UP', 'FLAG_TEMP_13', 'LOCALID_LAB_LEE'), obj('POLICEMAN', 11, 11, M + 'Police', 'FACE_UP', 'FLAG_TEMP_14', 'LOCALID_LAB_POLICEMAN')],
        warps=[warp(9, 12, 'MAP_SEVII_LAB', 2), warp(10, 12, 'MAP_SEVII_LAB', 3)], steps=[step(x, 10, 'VAR_SEVII_LAB', 0, M + 'Scene') for x in range(1, 19)],
        signs=[sign(9, 4, M + 'Machine'), sign(10, 4, M + 'Machine'), sign(6, 4, M + 'Dome'), sign(13, 4, M + 'Dome'), sign(2, 2, M + 'Shelves'), sign(4, 2, M + 'Shelves'), sign(14, 2, M + 'Shelves'), sign(16, 2, M + 'Shelves')])


def ways_in():
    """a ladder down in the Sapphire's room, and the warp at Crag's quarry (its mouth is drawn by the canyon's scripts once Lee's given the key)"""
    f = 'data/layouts/SixIsland_DottedHole_SapphireRoom/map.bin'; b = bytearray(open(K.P(f), 'rb').read()); i = (10 * 16 + 9) * 2
    assert struct.unpack_from('<H', b, i)[0] & 1023 in (0x201, 0x23F); struct.pack_into('<H', b, i, 0x23F | 0x3000); open(K.P(f), 'wb').write(b)
    for m, w in (('SixIsland_DottedHole_SapphireRoom', warp(9, 10, 'MAP_SEVII_LAB', 0)), ('SevenIsland_SevaultCanyon', warp(11, 3, 'MAP_SEVII_LAB', 1))):
        d = json.loads(K.rd(f'data/maps/{m}/map.json')); d['warp_events'] = d['warp_events'][:2] + [w]
        K.wr(f'data/maps/{m}/map.json', json.dumps(d, indent=2, ensure_ascii=False) + '\n')


if __name__ == '__main__':
    flags(); trainers(); lab.main()
    K.gfx('looker', 'the international police (dev_scripts/sevii/looker.py)')
    maps(); ways_in()
    for m in ('SeviiLab', 'SeviiLab_Machine'):
        if not K.os.path.exists(K.P(f'data/maps/{m}/scripts.pory')): K.wr(f'data/maps/{m}/scripts.pory', f'mapscripts {m}_MapScripts {{}}\n')
