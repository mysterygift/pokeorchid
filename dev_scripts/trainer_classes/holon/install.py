"""Install the Holon overworld people from holon/out/ into graphics/ (the files the C tables INCGFX).

    ../../.venv/bin/python holon/install.py [--force]      (from dev_scripts/trainer_classes)

- holon/out/holon_<who>.png -> graphics/object_events/pics/people/holon_<who>.png (4-bit, 16 colours)
- holon/out/npc_holon.pal   -> graphics/object_events/palettes/npc_holon.pal (OBJ_EVENT_PAL_TAG_NPC_HOLON)

Never overwrites hand edits: graphics/ is the source of truth once installed. If an installed PNG is newer
than its out/ source and looks different, nothing is installed; copy it back to out/ or pass --force.
"""
import os
import shutil
import sys

sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..'))
from install import load16, write16, hand_edited  # noqa: E402
from kit import ROOT, read_jasc, rgb555  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, 'out')
OW_DIR = os.path.join(ROOT, 'graphics/object_events/pics/people')
PAL_DIR = os.path.join(ROOT, 'graphics/object_events/palettes')
PEOPLE = ['holon_farmer', 'holon_mentor', 'holon_fieldworker', 'holon_adventurer']


def main(force=False):
    pal = [rgb555(c) for c in read_jasc(os.path.join(OUT, 'npc_holon.pal'))]
    edited = [n for n in PEOPLE if hand_edited(os.path.join(OUT, n + '.png'), os.path.join(OW_DIR, n + '.png'))]
    if edited and not force:
        sys.exit('Nothing installed; edited after their out/ source: ' + ', '.join(edited))
    for n in PEOPLE:
        px, own = load16(os.path.join(OUT, n + '.png'), (144, 32))
        assert own == pal, f'{n}: its palette is not npc_holon'
        write16(os.path.join(OW_DIR, n + '.png'), (144, 32), px, pal)
        print('installed', n)
    shutil.copy2(os.path.join(OUT, 'npc_holon.pal'), os.path.join(PAL_DIR, 'npc_holon.pal'))
    print('installed npc_holon.pal')


if __name__ == '__main__':
    main('--force' in sys.argv)
