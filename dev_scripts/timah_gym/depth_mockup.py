"""Before / after sheet for the sprinkler's depth pass, every pose, on its bed and with the water.  -> mockups/06_sprinkler_depth.png"""
import os
import sys
import garden as g
import sprinkler_depth as sd
import mockups as m

sys.path.insert(0, os.path.join(g.ROOT, "dev_scripts", "tile_depth"))
import depth  # noqa: E402

BOX = (4 * 16, 15 * 16, 11 * 16, 17 * 16)


def view(style, pose, water):
    g.STYLE = style
    d = pose if pose in ("E", "W") else pose[-1] if pose != "S" else "W"
    s = (pose, d, (0, 1, 2, 3) if water else ())
    im = g.render("A", (s, "E", "W"), 0).crop(BOX)
    g.STYLE = "depth"
    return im


if __name__ == "__main__":
    old = {"E": "E", "W": "W", "S": "S", "SE": "S", "SW": "S"}
    cells = [("%s%s" % ({"E": "Pointing right", "W": "Pointing left", "S": "Halfway round, facing you", "SE": "Diagonal, right",
                          "SW": "Diagonal, left"}[p], ", with water" if w else ""),
              [view("flat", old[p], w), view("depth", p, w)]) for p in ("E", "W", "S", "SE", "SW") for w in ((1, 0) if p in "EW" else (0,))]
    im = depth.sheet("Sprinkler: depth pass", "Rebuilt as solids from its footprint: collar, stake, head, red valve cap, nozzle arm. "
                     "The diagonals are new frames for a smoother swing.", cells, 4)
    im.save(os.path.join(m.OUT, "06_sprinkler_depth.png"))
