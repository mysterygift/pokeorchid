"""B_TRANSITION_AQUA played with a Team Torrent logo, frame by frame.

    .venv/bin/python dev_scripts/team_torrent_logo/transition.py

Follows src/battle_transition.c: Aqua_Init/SetGfx, PatternWeave_Blend1 (BG0
alpha 0 -> 16, one step every 2 frames), Blend2 (the map's weight 16 -> 0),
a sine wave on BG0HOFS (amplitude 64 px falling 1 px a frame, index +8 a
frame, +132 a scanline), 60 frames held, then PatternWeave_CircularMask
closing to black. The map is the Torrent hideout (LAYOUT_CHANGU_AIRPORT_
HIDDEN_BASE) drawn from the repo, with a grunt wearing mark A and the player.
Writes 03_transition.gif (A), 03_transition_b.gif (B) and
03_transition_strip.png (A's key frames, then B's). 60 fps is sampled every 3rd frame (50 ms a frame).
"""
import math, os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw
from gbalogo import ROOT, OUT, PY, EVIL, grid_to_image
from concepts import CONCEPTS, logo_grid
from sprites import edited, OW_BANDANA, OW_FRAMES, G, rgb

SCRATCH = os.path.join(OUT, 'out')


def sin_q8(idx, amp):
    # gSineTable is Q8.8 sin(idx * pi / 128); Sin(i, a) = (gSineTable[i] * a) >> 8
    s = int(round(math.sin(idx * math.pi / 128) * 256))
    return (s * amp) >> 8


def background(grunt_key='A2'):
    path = os.path.join(SCRATCH, 'hideout_layout.png')
    if not os.path.exists(path):
        subprocess.check_call([PY, os.path.join(ROOT, 'dev_scripts', 'train_ui', 'render_layout.py'),
                               'layout', 'LAYOUT_CHANGU_AIRPORT_HIDDEN_BASE', path])
    full = Image.open(path).convert('RGB')
    ox, oy = 48, 48
    bg = full.crop((ox, oy, ox + 240, oy + 160))
    # grunt two tiles above the player, facing down; player facing up
    grunt = edited(os.path.join(G, 'object_events/pics/people/team_aqua/aqua_member_m.png'),
                   OW_BANDANA, grunt_key, OW_FRAMES).crop((0, 0, 16, 32))
    player = Image.open(os.path.join(G, 'object_events/pics/people/brendan/walking.png')).crop((16, 0, 32, 32))
    for spr, (x, y) in ((grunt, (112, 16)), (player, (112, 48))):
        im = spr.convert('RGBA')
        px = im.load()
        key = spr.getpalette()[0:3]
        for yy in range(32):
            for xx in range(16):
                if spr.getpixel((xx, yy)) == 0:
                    px[xx, yy] = (0, 0, 0, 0)
        bg.paste(im, (x, y), im)
    return bg


def frames(logo_grid_, grunt_key='A2'):
    """Yield (label, RGB frame) for every game frame of the transition."""
    bg = background(grunt_key)
    bgp = bg.load()
    # BG0 is a 256-px-wide tilemap (32 tiles), so HOFS wraps at 256
    bg0 = [[0] * 256 for _ in range(160)]
    for y in range(160):
        for x in range(240):
            bg0[y][x] = logo_grid_[y][x]
    for _ in range(20):
        yield 'map', bg.copy()
    eva, evb, sin_index, amp, delay = 0, 16, 0, 0x4000, 0
    state = 'blend1'
    hold = 60
    radius, rdelta = 160, 1 << 8
    while True:
        if state == 'blend1':
            if delay == 0 or (delay := delay - 1) == 0:
                eva += 1
                delay = 2
            if eva > 15:
                state = 'blend2'
            sin_index += 8
            amp -= 256
        elif state == 'blend2':
            if delay == 0 or (delay := delay - 1) == 0:
                evb -= 1
                delay = 2
            if evb == 0:
                state = 'finish'
            sin_index += 8
            amp -= 256
        elif state == 'finish':
            sin_index += 8
            amp -= 256
            if amp <= 0:
                state = 'hold'
        elif state == 'hold':
            hold -= 1
            if hold == 0:
                state = 'mask'
        elif state == 'mask':
            if rdelta < (4 << 8):
                rdelta += 128
            radius = max(0, radius - (rdelta >> 8))
        a = max(amp, 0) >> 8
        out = Image.new('RGB', (240, 160))
        op = out.load()
        for y in range(160):
            hofs = sin_q8((sin_index + y * 132) & 0xFF, a) if state in ('blend1', 'blend2', 'finish') else 0
            row = bg0[y]
            if state == 'mask':
                half = int(math.sqrt(max(radius * radius - (y - 80) ** 2, 0))) if abs(y - 80) < radius else -1
            for x in range(240):
                if state == 'mask' and not (half >= 0 and 120 - half <= x < 120 + half):
                    op[x, y] = (0, 0, 0)
                    continue
                i = row[(x + hofs) & 0xFF]
                m = bgp[x, y]
                if i == 0:
                    op[x, y] = m
                else:
                    c = EVIL[i]
                    op[x, y] = tuple(min(255, (c[k] * eva + m[k] * evb) // 16) for k in range(3))
        yield state, out
        if state == 'mask' and radius == 0:
            break
    for _ in range(12):
        yield 'black', Image.new('RGB', (240, 160))


def make(key, gif_name, step=3):
    fn = dict((k, f) for k, _, f in CONCEPTS)[key]
    g = logo_grid(fn, 2)
    seq = list(frames(g))
    shots = [im for n, (_, im) in enumerate(seq) if n % step == 0]
    shots[0].save(os.path.join(OUT, gif_name), save_all=True, append_images=shots[1:],
                  duration=step * 1000 // 60, loop=0, optimize=False)
    print(gif_name, len(seq), 'game frames,', len(shots), 'gif frames')
    return seq


def main():
    os.makedirs(SCRATCH, exist_ok=True)
    seq_a = make('A', '03_transition.gif')
    seq_b = make('B', '03_transition_b.gif')
    # strip: A at its key moments, then B's, 2x
    picks = [('A', seq_a, p) for p in (0, 26, 36, 46, 56, 66, 76, 90, 150, 170, 180, 188)]
    picks += [('B', seq_b, p) for p in (46, 66, 90, 170)]
    cols = 4
    w, h = 240 * 2, 160 * 2
    strip = Image.new('RGB', (cols * (w + 8) + 8, ((len(picks) + cols - 1) // cols) * (h + 24) + 8), (24, 28, 36))
    d = ImageDraw.Draw(strip)
    for n, (key, seq, p) in enumerate(picks):
        state, im = seq[p]
        x, y = 8 + (n % cols) * (w + 8), 8 + (n // cols) * (h + 24)
        d.text((x, y), '%s  frame %d (%s)' % (key, p - 20, state), fill=(255, 255, 255))
        strip.paste(im.resize((w, h), Image.NEAREST), (x, y + 14))
    strip.save(os.path.join(OUT, '03_transition_strip.png'))

if __name__ == '__main__':
    main()
