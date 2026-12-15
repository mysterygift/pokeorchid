"""Reference sheet for the Faber Gym: the rooms whose tiles it may reuse.

  Petalburg Gym (Norman's; layout deleted in 1d1d50b3a2, tileset still built), Saffron Fighting Dojo (FireRed; on
  gTileset_PewterGym, map from 8ee39561d7^), Battle Arena lobby, corridor and battle room (Emerald Battle Frontier).
"""
import os
import struct
import subprocess
import sys

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import tsio  # noqa: E402


class FrlgPair(tsio.Pair):
    """FireRed numbering: 640 primary tiles and metatiles, 7 primary palettes"""

    def tile(self, n):
        if n < 640:
            return self.p.tiles[n] if n < len(self.p.tiles) else [[0] * 8] * 8
        n -= 640
        return self.s.tiles[n] if n < len(self.s.tiles) else [[0] * 8] * 8

    def pal(self, n):
        return self.p.pals[n] if n < 7 else self.s.pals[n]

    def meta(self, n):
        return self.p.metatiles[n] if n < 640 else self.s.metatiles[n - 640]


def git_bin(commit, path):
    return subprocess.run(["git", "show", "%s:%s" % (commit, path)], cwd=ROOT, capture_output=True, check=True).stdout


def room(pair, raw, w):
    cells = struct.unpack("<%dH" % (len(raw) // 2), raw)
    h = len(cells) // w
    im = Image.new("RGB", (w * 16, h * 16))
    for i, c in enumerate(cells):
        pair.render_meta(im, c & 0x3FF, i % w * 16, i // w * 16)
    return im


def metas(pair, first, count, cols=16):
    im = Image.new("RGB", (cols * 16, (count + cols - 1) // cols * 16), (255, 0, 255))
    for i in range(count):
        pair.render_meta(im, first + i, i % cols * 16, i // cols * 16)
    return im


def label(im, text, scale):
    big = im.resize((im.width * scale, im.height * scale), Image.NEAREST)
    out = Image.new("RGB", (big.width, big.height + 14), (40, 40, 48))
    out.paste(big, (0, 14))
    ImageDraw.Draw(out).text((2, 1), text, fill=(240, 240, 240))
    return out


def row(ims, gap=8, bg=(40, 40, 48)):
    out = Image.new("RGB", (sum(i.width for i in ims) + gap * (len(ims) - 1), max(i.height for i in ims)), bg)
    x = 0
    for i in ims:
        out.paste(i, (x, 0))
        x += i.width + gap
    return out


def main():
    pet = tsio.Pair("primary/building", "secondary/petalburg_gym")
    arena = tsio.Pair("primary/building", "secondary/battle_arena")
    dojo = FrlgPair("primary/building_frlg", "secondary/pewter_gym_frlg")
    p = room(pet, git_bin("1d1d50b3a2^", "data/layouts/PetalburgCity_Gym/map.bin"), 9)
    # Norman's Gym is nine rooms stacked in one 9x112 map: lay them side by side
    parts = [p.crop((0, y, p.width, min(p.height, y + 28 * 16))) for y in range(0, p.height, 28 * 16)]
    rooms = [label(row(parts, 4), "Petalburg Gym (Norman), 9x112 in four strips", 2),
             label(room(dojo, git_bin("8ee39561d7^", "data/layouts/SaffronCity_Dojo_Frlg/map.bin"), 13), "Saffron Fighting Dojo (FRLG)", 2)]
    for name, w in (("BattleFrontier_BattleArenaLobby", 16), ("BattleFrontier_BattleArenaCorridor", 18), ("BattleFrontier_BattleArenaBattleRoom", 16)):
        raw = open(os.path.join(ROOT, "data", "layouts", name, "map.bin"), "rb").read()
        rooms.append(label(room(arena, raw, w), name.replace("BattleFrontier_", ""), 2))
    out = os.path.join(HERE, "mockups")
    row(rooms[:2], 16).save(os.path.join(out, "00a_sources_rooms.png"))
    row(rooms[2:], 16).save(os.path.join(out, "00b_sources_arena.png"))
    row([label(metas(pet, 512, len(pet.s.metatiles)), "gTileset_PetalburgGym metatiles", 2),
         label(metas(arena, 512, len(arena.s.metatiles)), "gTileset_BattleArena metatiles", 2),
         label(metas(dojo, 640, len(dojo.s.metatiles)), "gTileset_PewterGym (FRLG) metatiles", 2)], 16).save(os.path.join(out, "00c_sources_metatiles.png"))


if __name__ == "__main__":
    main()
