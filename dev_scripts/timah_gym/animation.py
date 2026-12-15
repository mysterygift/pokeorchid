"""The water loop and a sprinkler's turn: a frame sheet and a GIF at game scale.  -> mockups/04_frames.png, 05_turning.gif"""
import os
from PIL import Image, ImageDraw
import garden as g
import mockups as m

LOOP = 8                                                  # ticks per water frame, 60 ticks a second


def timeline(start="W"):
    """[(first sprinkler's state, ticks)]: rest, turn, rest, turn back"""
    other = "E" if start == "W" else "W"
    return [(start, 64)] + g.turn(start) + [(other, 96)] + g.turn(other) + [(start, 32)]


def screen(s, tick):
    im = m.room("A", (s, "E", "W"), tick // LOOP % g.WATER_FRAMES, (7, 17, "up"))
    return im.crop((0, 13 * 16 - 8, 240, 23 * 16 - 8))


def gif():
    frames, waits, tick = [], [], 0
    for s, ticks in timeline():
        left = ticks
        while left:
            n = min(left, LOOP - tick % LOOP)
            frames.append(screen(s, tick).resize((720, 480), Image.NEAREST))
            waits.append(n)
            tick += n
            left -= n
    pal = frames[0].copy()
    strip = Image.new("RGB", (720, 480 * 3))
    for i, f in enumerate((frames[0], frames[len(frames) // 2], frames[14])):
        strip.paste(f, (0, 480 * i))
    pal = strip.quantize(255, dither=Image.Dither.NONE)
    frames = [f.quantize(palette=pal, dither=Image.Dither.NONE) for f in frames]
    frames[0].save(os.path.join(m.OUT, "05_turning.gif"), save_all=True, append_images=frames[1:],
                   duration=[max(20, round(w * 100 / 60) * 10) for w in waits], loop=0, optimize=False)
    print("gif:", len(frames), "frames,", round(tick / 60, 1), "s; one turn", sum(t for _, t in g.turn("W")), "ticks")


def sheet():
    z, pad = 3, 14
    box = (2 * 16, 15 * 16, 13 * 16, 17 * 16)                # the bed row and the path under it
    cw, ch = (box[2] - box[0]) * z, (box[3] - box[1]) * z
    crop = lambda s, fr: g.render("A", (s, "E", "W"), fr).crop(box).resize((cw, ch), Image.NEAREST)
    water = [("Water loop, frame %d of 4 (%d ticks)" % (i + 1, LOOP), crop("W", i)) for i in range(g.WATER_FRAMES)]
    words = ["water stops at the nozzle", "the rest lands", "last of the foam", "off, left gap open", "head swings to the front",
             "facing right", "water shoots out", "over the bed", "reaches the gap"]
    if g.STYLE == "depth":
        words[4:6] = ["head swings: diagonal", "facing you", "diagonal", "facing right"]
    steps = [("%d. %s (%d ticks)" % (i + 1, w, t), crop(s, i % 4)) for i, ((s, t), w) in enumerate(zip(g.turn("W"), words))]
    steps.append(("%d. right gap blocked, loop carries on" % (len(steps) + 1), crop("E", 1)))
    cells, cols = water + steps, 2
    im = Image.new("RGB", (pad + cols * (cw + pad), 84 + (len(cells) + 1) // 2 * (ch + 34) + 60), m.BG)
    d = ImageDraw.Draw(im)
    d.text((pad, 10), "Sprinkler animation", font=m.font(26), fill=m.FG)
    d.text((pad, 46), "60 ticks = 1 second. Top: the water's loop while it rests. Below: what plays when you press A.", font=m.font(16), fill=m.DIM)
    y = 80
    for i, (cap, p) in enumerate(cells):
        if i == len(water):
            y += 30
        x = pad + i % cols * (cw + pad)
        d.text((x, y), cap, font=m.font(16), fill=m.FG)
        im.paste(p, (x, y + 22))
        y += (ch + 34) * (i % cols)
    im.save(os.path.join(m.OUT, "04_frames.png"))


if __name__ == "__main__":
    sheet()
    gif()
