"""Prove the Holon people landed in the BUILT ROM, without an emulator.

    ../../.venv/bin/python holon/verify_ingame.py      (from dev_scripts/trainer_classes, after `make`)

Follows the game's own pointers: gObjectEventGraphicsInfoPointers[OBJ_EVENT_GFX_HOLON_*] -> paletteTag and
images; the palette through sObjectEventSpritePalettes by tag (as FindObjectEventPaletteIndexByTag does).
Each sheet is compared index-for-index with holon/out/, and the palette colour-for-colour with npc_holon.pal.
Writes holon/out/ingame_rom.png: the four sheets as decoded from pokeemerald.gba.
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..'))
import verify_ingame as V  # noqa: E402  (reads pokeemerald.gba / .elf at import)
from kit import read_jasc, rgb555  # noqa: E402
from PIL import Image  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, 'out')
PEOPLE = ['FARMER', 'MENTOR', 'FIELDWORKER', 'ADVENTURER']
TAG = 0x1180


def main():
    spal = V.sprite_palettes()
    want_pal = [rgb555(c) for c in read_jasc(os.path.join(OUT, 'npc_holon.pal'))]
    gfx_ptrs, _ = V.syms['gObjectEventGraphicsInfoPointers']
    fails, sheets = [], []
    for who in PEOPLE:
        info = V.u32(gfx_ptrs + 4 * V.GFX['OBJ_EVENT_GFX_HOLON_' + who])
        tag, images = V.u16(info + 2), V.u32(info + 0x1C)
        frame_ptr, frame_size = V.u32(images), V.u16(images + 4)
        frames = [V.tiles_to_px(V.rd(frame_ptr + 256 * f, 256), 2, 4) for f in range(9)]
        px = [sum((frames[f][y] for f in range(9)), []) for y in range(32)]
        src, _ = V.load_src(os.path.join(OUT, f'holon_{who.lower()}.png'))
        pal = V.palette(spal[tag]) if tag in spal else None
        ok = (tag == TAG, frame_size == 256, px == src, pal == want_pal)
        sym = V.by_addr.get(frame_ptr, ('?', 0))
        print(f'HOLON_{who}: {sym[0]} ({sym[1]} bytes) tag=0x{tag:04X} '
              f'px={"ok" if ok[2] else "DIFF"} pal={"ok" if ok[3] else "DIFF"}')
        if not all(ok) or sym[1] != 9 * 256:
            fails.append(who)
        sheets.append(V.to_image(px, pal or want_pal, (232, 232, 232)))
    im = Image.new('RGB', (144, 4 * 34), (200, 200, 200))
    for i, s in enumerate(sheets):
        im.paste(s, (0, i * 34))
    im.resize((144 * 5, im.height * 5), Image.NEAREST).save(os.path.join(OUT, 'ingame_rom.png'))
    if fails:
        sys.exit('FAIL: ' + ', '.join(fails))
    print('all four match')


if __name__ == '__main__':
    main()
