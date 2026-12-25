#!/usr/bin/env python3
"""Install Merapura's battle art into graphics/pokemon/merapura/ and rebuild its animated front.

The current sprites are a stand-in drawn from Boncielart's design (merapura.py). When a new
sprite arrives, put its front.png, back.png, normal.pal, shiny.pal, icon.png and footprint.png
in one folder (64x64 indexed, front and back sharing the 16-colour palette, index 0
transparent) and run:

    .venv/bin/python dev_scripts/merapura/install_art.py [ART_DIR]    (default dev_scripts/merapura/out/v2)

then check species.json's sizes against .frontPicSize / .frontPicYOffset / .backPicSize in
src/data/pokemon/species_info/orchid_families.h, and the B frame (the "merapura" pose in
dev_scripts/new_species/anim_frames.py), and rebuild.
"""
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
FILES = ["front.png", "back.png", "normal.pal", "shiny.pal", "icon.png", "footprint.png"]


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "out", "v2")
    dst = os.path.join(REPO, "graphics", "pokemon", "merapura")
    os.makedirs(dst, exist_ok=True)
    for f in FILES:
        shutil.copyfile(os.path.join(src, f), os.path.join(dst, f))
    subprocess.check_call([sys.executable, os.path.join(REPO, "dev_scripts", "new_species", "anim_frames.py")])
    print("installed", src, "->", dst)


if __name__ == "__main__":
    main()
