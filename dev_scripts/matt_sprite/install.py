"""Install the owner's picks for Matt: battle picture A (trainer_pic.py, V2) over aqua_admin_m.png, and the V2 walking sprite
(overworld.py) as matt.png with its own matt.pal. Run with --write to write; without it, only checks and writes check_install.png here.
The battle picture keeps vanilla's 64 x 64 frame, palette order and transparent slot 0, so the build still makes its palette from it."""
import sys

from PIL import Image

import common as cm
import overworld
import trainer_pic

PIC = cm.PICS + "aqua_admin_m.png"
OW_PIC = cm.PEOPLE + "matt.png"
OW_PAL = cm.PALS + "matt.pal"


def indexed(g, pal):
    im = Image.new("P", (len(g[0]), len(g)), 0)
    im.putpalette([v for c in pal for v in c])
    im.putdata([v for r in g for v in r])
    return im


def write_pal(path, pal):
    open(path, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in pal))


def main():
    write = "--write" in sys.argv
    g, pal = trainer_pic.option("A")
    assert len(g) == 64 and len(g[0]) == 64 and len(pal) == 16
    ow = overworld.strip(True)
    assert len(ow) == 32 and len(ow[0]) == 144 and max(cm.used(ow)) <= 15
    if write:
        indexed(g, pal).save(PIC, bits=4, transparency=0)
        indexed(ow, overworld.PAL).save(OW_PIC, bits=4)
        write_pal(OW_PAL, overworld.PAL)
    # read back what is on disk and compare with the mockup's pixels
    on = Image.open(PIC)
    assert cm.grid(on) == g and cm.pal_of(on) == pal, "battle picture differs from option A"
    on = Image.open(OW_PIC)
    assert cm.grid(on) == ow, "walking sprite differs from V2"
    assert cm.load_pal(OW_PAL) == overworld.PAL, "palette differs"
    print("installed files match the mockups")


if __name__ == "__main__":
    sys.exit(main())
