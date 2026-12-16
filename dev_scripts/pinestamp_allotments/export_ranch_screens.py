"""The few pieces the herd's screens (src/ranch_screens.c) need that the farm's don't have: the header's heart, and a star.
Once they're there, graphics/pinestamp_farm/ranch_glyphs.png is the one to edit, so this only writes it if it's missing.
usage: cd dev_scripts/pinestamp_allotments && ../../.venv/bin/python -B export_ranch_screens.py"""
import os, sys
from export_screens import *                                                # noqa: F401,F403
import mock_quests as Q

path = os.path.join(OUT, "ranch_glyphs.png")
if os.path.exists(path):
    sys.exit("it's there already")
im = kit.new_sheet(32, 16, "leaf"); cv = Canvas(im)
rounded_box(cv, 0, 0, 14, 12, 3, ACCENT_LIGHT, INK, WHITE, ACCENT); X.centred_sil(cv, 1, 1, 13, 10, "heart", ACCENT_DARK, None)
stamp(cv, 16, 0, Q.STAR, {"k": INK, "y": SELECT, "w": SELECT_LIGHT})
save(im, "ranch_glyphs.png", PAL); print("written")
