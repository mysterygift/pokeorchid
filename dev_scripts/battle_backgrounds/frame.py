"""Put a battle background into the battle screen as the game shows it: the Orchid tray, both healthboxes and a
stand-in Pokemon on each pad, drawn by the battle UI mock (dev_scripts/orchid_ui/mock_battle.py).

    .venv/bin/python -B dev_scripts/battle_backgrounds/frame.py BG.png OUT.png [player enemy [mode]]

BG.png is the 240x112 visible picture (or a 240x160 screen; only the top 112 rows show). Runs in its own process:
the battle UI kit and the map preview kit are both called `kit`.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "orchid_ui"))

from PIL import Image  # noqa: E402

import battle_ext as BX  # noqa: E402
import mock_battle as M  # noqa: E402


def framed(bg_path, player="grovyle", enemy="zigzagoon", mode="action"):
    bg = Image.open(bg_path).convert("RGBA")
    screen = Image.new("RGBA", (240, 160), (0, 0, 0, 255))
    screen.paste(bg.crop((0, 0, 240, 112)), (0, 0))
    BX._ENV_CACHE["__bg__"] = screen
    p = M.default_player()
    e = M.default_enemy()
    if player != p.species:
        p = M.Mon(player, player.capitalize(), 18, 48, 52, "M", exp=0.4)
    if enemy != e.species:
        e = M.Mon(enemy, enemy.capitalize(), 16, 30, 30, "F", caught=True)
    out = M.render(mode=mode, env="__bg__", player=p, enemy=e,
                   msg="A wild %s appeared!" % e.name if mode == "msg" else None)
    return out.convert("RGB")


if __name__ == "__main__":
    a = sys.argv[1:]
    framed(a[0], *(a[2:5])).save(a[1])
