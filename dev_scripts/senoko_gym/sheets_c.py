"""Option C, "Lights across Tosa": the sheets. The floor plan and art are in tosa.py; the in-game pictures come from play.py.

usage: GRID=<solver> .venv/bin/python dev_scripts/senoko_gym/sheets_c.py <folder of play.py's pictures>"""
import os
import re
import sys

import kit
import tosa
from kit import Sheet, T
from tosa import AT, NAME

from PIL import Image

t = tosa.Tosa()
SHOTS = sys.argv[1]
way, steps = t.steps()
ALL = set(range(12))
presses = len(way) - 1


def tags(sh, px, py, k, lit, names=True):
    for n, (x, y) in AT.items():
        s = "%s  %d MW" % (NAME[n], t.rooms[n]["mw"])
        sh.label(px + (x + 3) * T * k, py + (y + 4) * T * k + 8, s + ("  (Mo)" if n == 3 else ""), 19)
    if names:
        for c, (n, m) in t.cab.items():
            sh.label(px + (c[0] + .5) * T * k, py + c[1] * T * k - 10, NAME[m], 14)
        for n, (x, y) in t.wheel.items():
            sh.label(px + (x + .5) * T * k + 30, py + (y + 1) * T * k - 8, "+1 MW", 14)
    for n, s, i, j, d in tosa.TRAINERS:
        if n in lit:
            sh.tag(px + (AT[n][0] + i + 1) * T * k - 2, py + (AT[n][1] + j) * T * k + 2, "T", (48, 48, 60), r=11)


def online(k):
    return {NAME.index(w[0].split(" at ")[1]) for w in way[:k] if w[0].startswith("turbine")}


def main():
    k = 12                                                  # just after Corral's lights come on
    im = t.draw(way[k - 1][2], online(k), player=way[k - 1][3][-1])
    sh = Sheet(28 + im.width * 3 + 36 + 800, 112 + 32 + im.height * 3 + 40, "C   Lights across Tosa", "The National Grid's control hall in Senoko. Its floor is a model of the whole region, and you are walking in it.")
    px, py = sh.pic(im, 28, 112, 3, "Part way through: both turbines are turning and all 8 MW are in use")
    tags(sh, px, py, 3, way[k - 1][2])
    h = t.head
    sh.notes(28 + im.width * 3 + 36, 112, 800, [
        ("How it plays", ["You come in by the jetty at Tosa Port, the only place with its lights on. Mo is in Senoko, in the dark.",
                          "Each place has one or two switches, and each switch feeds another place. The labels here are what the game says when you press A.",
                          "Press A and answer Yes. The camera flies to that place, its lights flicker on, the road line turns yellow, and the camera comes back.",
                          "A gate opens when the places on both sides have power.",
                          "Every place uses 1 to 3 MW. The four turbines at sea make 6 MW, and that is all you have. With too little to spare, the switch refuses.",
                          "Start the turbines at Telok and Timah for 1 MW more each.",
                          "So you keep cutting one town to light the next, and you have to plan how you will get back.",
                          "Beat Mo and the whole region lights up: every gate opens and you walk straight out. Ask the guide if you want another go."]),
        ("If you get it wrong", ["A switch works both ways, and no switch can cut the place you are standing in.",
                                 "From all %s positions you can reach, you can still get to Mo." % format(h["states"], ","),
                                 "Going out and in again, or asking the guide at the desk, resets the board."]),
        ("Length", ["Shortest way: %d switches, counting the 2 turbines, and %d steps." % (presses, steps), "You visit 11 of the 12 places. Pinestamp is a tempting dead end: it can switch Senoko on, but it uses 3 MW."]),
        ("Trainers", ["5 Trainers (T), level 30 to 32, off the road, each seeing one cell. You only see them once their town has power.", "Mo: level 33 to 35, as now."]),
        ("Why here", ["Senoko powers Tosa: the town's own signs say so. The coast is your region map's coast, each town stands where it really is, and the roads are its real links.",
                      "Each town has the thing its signs talk about: Timah's glasshouse, Faber's cliff, Palm Labs, the Grand Juran, Inka's crane, Corral's big wheel."]),
        ("Unlike the other Gyms", ["I know of no Pokémon Gym where you ration power between places. Gym 7 is closed office rooms and passes; this is one open map."]),
        ("What it needs", ["A new tileset: 435 of 512 tiles, 457 of 512 metatiles, all 7 palettes. It fits beside General's grass and sea.",
                           "Lights out is the same tiles on darker palettes.", "One small C file and scripts. Nothing in the engine changes, and nothing new goes in the save."])])
    sh.save("06_mini_tosa.png")

    a = [("The start: only Tosa Port", {8}, set(), (5, 36)), ("Half way: switch 8 of %d" % presses, way[7][2], online(8), way[7][3][-1]), ("After Mo: everything is lit", ALL, {0, 4}, (43, 13))]
    sh = Sheet(56 + 3 * im.width + 2 * 24, 112 + 32 + im.height + 30 + 2 * (480 + 50) + 20, "C   The board, and the game", "Above: the whole hall at three moments. Below: pictures from the game, not drawings.")
    for i, (cap, lit, on, at) in enumerate(a):
        sh.pic(t.draw(lit, on, player=at), 28 + i * (im.width + 24), 112, 1, cap)
    b = [("question", "A switch asks first"), ("pan", "The camera goes to look"), ("s01", "Moongrove has power: the gate is open"), ("refused", "No power to spare"), ("s06", "Timah's turbine, turning"), ("end", "Beside Mo")]
    y = 112 + 32 + im.height + 30
    for i, (f, cap) in enumerate(b):
        s = Image.open(os.path.join(SHOTS, f + ".png"))
        s = s.resize((240, 160), Image.NEAREST)
        sh.pic(s, 28 + i % 3 * (im.width + 24), y + i // 3 * 530, 3, cap)
    sh.save("07_mini_tosa_states.png")

    cols = 4
    half = (im.width // 4 * 3, im.height // 4 * 3)
    sh = Sheet(56 + cols * (im.width + 20), 120 + (len(way) + cols - 1) // cols * (im.height + 50), "C   The shortest way, switch by switch", "Each picture is the board after that switch. The white line is the walk since the one before. MW in use / supply.")
    for n, (what, mw, lit, path) in enumerate(way):
        on = online(n + 1)
        x, y = 28 + n % cols * (im.width + 20), 112 + n // cols * (im.height + 50)
        w = re.sub(r" from (.*)", r" (from \1)", what)
        px, py = sh.pic(t.draw(lit, on), x, y, 1, "%d  %s   %d/%d" % (n + 1, w[0].upper() + w[1:], mw, 6 + len(on)))
        pts = [(px + c[0] * T + 8, py + c[1] * T + 8) for c in path]
        sh.line(pts, (255, 255, 255), 4)
        sh.tag(*pts[-1], str(n + 1), (205, 65, 82), r=10)
    sh.save("08_mini_tosa_solution.png")


if __name__ == "__main__":
    main()
