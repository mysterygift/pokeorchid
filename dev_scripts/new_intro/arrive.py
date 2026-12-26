"""The intro's last beat: fade in on Tosa Port, the Seagallop-20 docked and nobody about, then a hop
out of the ship: you rise from behind its bow (hidden until then) onto the dock in front of it, and turn round.

Built from two emulator shots of the pier (ref/tosa_port.png with the player at (16,36), ref/tosa_port_right.png one
step right), the player cut out by patching from the second shot. The player is the real walking sprite.

usage: .venv/bin/python -B dev_scripts/new_intro/arrive.py      writes out/arrive.gif and out/arrive_*.png"""
import math
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
REF = os.path.join(HERE, 'ref')
OUT = os.path.join(HERE, 'out')
W, H = 240, 160
DOCK_TOP = 56                                                     # the sprite's top when standing at (16,36)
X = 112


def pier():
    """Tosa Port with nobody on the pier."""
    a = Image.open(os.path.join(REF, 'tosa_port.png')).convert('RGB').resize((W, H), Image.NEAREST)
    b = Image.open(os.path.join(REF, 'tosa_port_right.png')).convert('RGB').resize((W, H), Image.NEAREST)
    for y in range(52, 91):
        for x in range(108, 128):
            a.putpixel((x, y), b.getpixel((x - 16, y)))
    return a.convert('RGBA')


def frames_of(path):
    im = Image.open(path).convert('P')
    out = []
    for i in range(im.width // 16):
        f = im.crop((i * 16, 0, i * 16 + 16, 32)).convert('RGBA')
        px = f.load()
        key = im.getpalette()[0:3]
        for y in range(32):
            for x in range(16):
                if list(px[x, y][:3]) == key:
                    px[x, y] = (0, 0, 0, 0)
        out.append(f)
    return out


def shadow():
    im = Image.open(os.path.join(ROOT, 'graphics/field_effects/pics/shadow_medium.png')).convert('P')
    f = im.convert('RGBA')
    px = f.load()
    key = im.getpalette()[0:3]
    for y in range(f.height):
        for x in range(f.width):
            if list(px[x, y][:3]) == key or px[x, y][:3] == (255, 255, 255):
                px[x, y] = (0, 0, 0, 0)
            else:
                px[x, y] = (16, 16, 40, 110)                     # the game blends its shadows
    return f


def boat_mask(bg):
    """The Seagallop's own pixels (everything not sea in its box): drawn back over the player, as the game sorts
    the ship in front of someone standing just north of it."""
    px = bg.load()
    sea = {px[x, y][:3] for y in range(100, 160) for x in range(0, 60)}
    m = Image.new('L', bg.size, 0)
    for y in range(97, 140):
        for x in range(84, 158):
            if px[x, y][:3] not in sea:
                m.putpixel((x, y), 255)
    return m


def scene():
    """[(image, ms)] for the whole beat: the pier and the docked ship fade in with nobody about; then you hop out of
    the ship, rising from behind its bow onto the dock, and turn round."""
    bg = pier()
    walk = frames_of(os.path.join(ROOT, 'graphics/object_events/pics/people/brendan/walking.png'))
    DOWN, UP = 0, 1
    sh = shadow()
    mask = boat_mask(bg)
    start = DOCK_TOP + 32                                         # two tiles south: inside the ship, behind its bow
    seq = []

    def at(top, frame, shade=None, lift=0):
        im = bg.copy()
        if shade is not None:
            im.alpha_composite(sh, (X + 8 - sh.width // 2, shade + 28))
        im.alpha_composite(walk[frame], (X, top - lift))
        im.paste(bg, (0, 0), mask)                                # the ship stays in front
        return im
    for k in range(8):                                            # fade in: just the pier and the ship
        seq.append((Image.blend(Image.new('RGBA', (W, H), (0, 0, 0, 255)), bg, k / 7), 70))
    seq.append((bg.copy(), 700))
    n = 16                                                        # the hop: up out of the ship, two tiles north
    for i in range(1, n + 1):
        t = i / n
        ground = round(start - 32 * t)
        lift = round(16 * math.sin(math.pi * t))
        seq.append((at(ground, 5 + (i // 3) % 2 if i < n else UP, ground if t > .35 else None, lift), 33))
    seq.append((at(DOCK_TOP, UP), 300))
    seq.append((at(DOCK_TOP, DOWN), 1200))                        # turns round, as the game hands over
    return seq


def main():
    os.makedirs(OUT, exist_ok=True)
    seq = scene()
    big = [im.convert('RGB').resize((W * 2, H * 2), Image.NEAREST) for im, _ in seq]
    big[0].save(os.path.join(OUT, 'arrive.gif'), save_all=True, append_images=big[1:], duration=[ms for _, ms in seq], loop=0)
    for name, i in (('boat', 8), ('hop', 8 + 1 + 4), ('dock', len(seq) - 1)):
        seq[i][0].save(os.path.join(OUT, 'arrive_%s.png' % name))


if __name__ == '__main__':
    main()
