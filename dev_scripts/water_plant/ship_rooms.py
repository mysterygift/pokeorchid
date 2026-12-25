"""Matt's ship as a dungeon (W7, docs/orchid/water_plant_w7.md, part 2). Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/ship_rooms.py

Sheet 26: how the ship's parts join, drawn as a cut through the ship from the side, numbered in the order the player goes through them;
then three rooms in a first look, each borrowed from a room the game already has and given the ship's worn colours (palettes only):
the container stacks from Inka Gym's second hall, the pump room from the Desalination Plant's valve hall, the engine room from the
Power Plant's generating hall. The bridge is all new art, so it gets its two passes before it's shown."""
import colorsys
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant")]
import falls  # noqa: E402,F401    points kit's sheets at this folder
import kit  # noqa: E402
import layout_view  # noqa: E402
from ship_out import WHITE, PALE, PALE2, NAVY, RUST, GREY, RED, BLUE  # noqa: E402
from PIL import Image, ImageDraw  # noqa: E402

STEEL = [PALE, GREY[0], GREY[1], GREY[2], GREY[3], NAVY[1], NAVY[2], NAVY[3]]
RUSTS = [RUST[0], RUST[1], RUST[2], RUST[3], RUST[4]]
GOLD = (248, 216, 120)


def lum(c):
    return .3 * c[0] + .59 * c[1] + .11 * c[2]


def ship_tone(im, keep_blue=True):
    """the ship's worn colours over any room: greens, olives, beiges and lilacs to grey steel; oranges and browns to rust; the water's
    blues, the handwheels' reds, the hazard yellows and white kept, so what the player has to read stays as it was"""
    memo = {}

    def to(c):
        if c in memo:
            return memo[c]
        h, l, s = colorsys.rgb_to_hls(*[v / 255 for v in c])
        h *= 360
        if l > .9 or s < .12 and l > .8:
            out = c                                                    # white
        elif keep_blue and 195 <= h <= 235 and s > .35:
            out = c                                                    # water
        elif (h < 12 or h > 340) and s > .4:
            out = c                                                    # red handwheels and lamps
        elif 42 <= h <= 60 and s > .5 and l > .45:
            out = c                                                    # hazard yellow
        elif 12 <= h < 42:
            out = min(RUSTS, key=lambda k: abs(lum(k) - lum(c)))
        else:
            out = min(STEEL, key=lambda k: abs(lum(k) - lum(c)))
        memo[c] = out
        return out
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            r, g, b, a = px[x, y]
            if a and (r, g, b) != (0, 0, 0):
                px[x, y] = to((r, g, b)) + (a,)
    return im


def who(im, name, x, y, f="down"):
    p = kit.person(name, f)
    im.alpha_composite(p, (x * 16, y * 16 - (p.height - 16)))


# ------------------------------------------------------------------ the cut through the ship
PARTS = [  # number, name, box in squares on the cut (x0, y0, x1, y1), y 0 the deck, y 6 the keel; colour
    (1, "Deck aft", (21, -2, 26, -1), RUST[1]),
    (2, "Container stacks, cranes", (5, -3, 20, -1), BLUE[1]),
    (3, "The hold: tanks, crates, cages", (6, 1, 21, 5), GREY[1]),
    (4, "Pump room", (22, 3, 27, 5), (115, 189, 246)),
    (5, "Engine room", (28, 1, 35, 5), RUST[2]),
    (6, "Passage, cabins", (27, -2, 34, -1), PALE2),
    (7, "Canteen", (27, -4, 34, -3), PALE2),
    (8, "Bridge: Matt", (27, -6, 34, -5), WHITE),
]
LINKS = [(1, 2, "over and between the stacks (the cranes)"), (2, 3, "down the forward hatch"), (3, 4, "a ladder, past the crates"),
         (4, 5, "the watertight door, once cooling water flows"), (5, 6, "stairs up, once the switchboard powers them"),
         (6, 7, "the first mate's key card, from his cabin"), (7, 8, "the last stairs"), (3, 1, "short cut: the hold's ladder up to the ladder aft")]


def cut():
    S = 16
    W, H = 40 * S, 22 * S
    im = Image.new("RGBA", (W, H), (32, 40, 70, 255))
    d = ImageDraw.Draw(im)
    oy = 8 * S                                                         # the deck's line on the picture
    d.rectangle((0, oy + 4 * S, W, oy + 7 * S), fill=(65, 98, 205))   # the sea, the hull deep in it
    hull = [(1 * S, oy), (37 * S, oy), (37 * S, oy + 5 * S), (36 * S, oy + 6 * S), (6 * S, oy + 6 * S), (3 * S, oy + 3 * S)]
    d.polygon(hull, fill=NAVY[2], outline=NAVY[3])
    d.line((1 * S, oy, 37 * S, oy), fill=PALE2, width=2)
    d.rectangle((27 * S - 4, oy - 7 * S, 35 * S + 4, oy - 1), outline=PALE, width=2)    # the tower
    d.line((0, oy + 4 * S, W, oy + 4 * S), fill=PALE2)

    def box(n):
        for k, name, (x0, y0, x1, y1), c in PARTS:
            if k == n:
                return (x0 * S + 1, oy + y0 * S + 1, (x1 + 1) * S - 2, oy + (y1 + 1) * S - 2), name, c
    centre = {}
    for k, _, _, _ in PARTS:
        b, name, c = box(k)
        d.rectangle(b, fill=c, outline=NAVY[3], width=2)
        d.text((b[0] + 22, b[1] + 3), name, fill=NAVY[3] if lum(c) > 120 else WHITE, font=kit.font(12))
        centre[k] = (b[0] + 10, (b[1] + b[3]) // 2)
    for a_, b_, _ in LINKS:
        d.line((centre[a_], centre[b_]), fill=GOLD if (a_, b_) == (3, 1) else RED, width=3)
    for k, (x, y) in centre.items():                                   # a numbered disc on each part
        d.ellipse((x - 8, y - 8, x + 8, y + 8), fill=NAVY[3], outline=GOLD)
        d.text((x - 4, y - 8), str(k), fill=WHITE, font=kit.font(13))
    y = oy + 7 * S + 6
    for a_, b_, why in LINKS:
        d.text((S, y), "%d to %d: %s" % (a_, b_, why), fill=GOLD if (a_, b_) == (3, 1) else WHITE, font=kit.font(13))
        y += 17
    return im


# ------------------------------------------------------------------ three rooms, borrowed and worn
def stacks():
    im = ship_tone(layout_view.render("LAYOUT_INKA_CITY_GYM_HALL2"))
    who(im, "brendan/walking", 8, 20, "up")
    who(im, "team_aqua/aqua_member_m", 3, 12, "right")
    return im


def pump_room():
    im = ship_tone(layout_view.render("LAYOUT_DESALINATION_PLANT_VALVE_HALL"))
    who(im, "brendan/walking", 18, 19, "up")
    who(im, "team_aqua/aqua_member_f", 3, 16, "right")
    return im


def engine_room():
    im = ship_tone(layout_view.render("LAYOUT_POWER_PLANT_HALL_1F", 13, 9, 22, 15))
    who(im, "brendan/walking", 11, 12, "up")
    who(im, "team_aqua/aqua_member_m", 4, 7, "right")
    return im


def main():
    kit.sheet("26_ship_dungeon.png", "W7: Matt's ship as a dungeon, how its parts join, and three rooms in a first look", [
        ("The cut through the ship: eight parts, numbered in the order you go through them", cut()),
        ("2  Container stacks: Inka Gym's cranes and belts, in the ship's colours", stacks()),
        ("4  Pump room: the valve hall's valves and channels, worn", pump_room()),
        ("5  Engine room: the Power Plant's generators, worn", engine_room())], scale=2, cols=2,
        notes=("The three rooms are borrowed whole, to show what each part plays like: the real ones are drawn to the ship's own plan, from the same pieces.",
               "Only the palettes change (steel and rust), and the water's blue, the handwheels' red and the hazard yellow are kept, as the puzzles read by them.",
               "The bridge (Matt), the canteen and the hold's ladder come next: the bridge is new art, so it gets its two passes first."))


if __name__ == "__main__":
    main()
