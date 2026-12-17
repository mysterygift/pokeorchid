"""
Puts Tosa's eight badge icons in the game.

Writes graphics/trainer_card/badges.png, then reruns dev_scripts/orchid_ui/export_permit.py, which cuts the same icons into
graphics/trainer_card/orchid/badges.png and src/data/trainer_card_orchid.h. After install, graphics/ is the source of truth:
if badges.png has been edited by hand since, run export_permit.py on its own instead of this.

usage (repo root): .venv/bin/python -B dev_scripts/gym_badges/install.py
"""
import os
import subprocess
import sys
import picks as P

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))

if __name__ == "__main__":
    im = P.S.strip(P.FINAL)
    im.putpalette([v for _, c in P.S.PAL for v in c])
    im.save(os.path.join(ROOT, "graphics", "trainer_card", "badges.png"), bits=4)
    subprocess.check_call([sys.executable, "-B", os.path.join(ROOT, "dev_scripts", "orchid_ui", "export_permit.py")])
