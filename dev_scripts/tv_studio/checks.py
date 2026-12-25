"""03: the perspective and colour check. Vanilla Gen 3 next to the studio at the same scale, and the camera's two passes."""
import importlib
import sys

from kit import *
import camera
import inside
import outside

sys.path.insert(0, os.environ.get("S", ""))


def vanilla(src, rows):
    b = Board(len(rows[0]), len(rows))
    for y, r in enumerate(rows):
        for x, m in enumerate(r):
            b.put(src, m, x, y)
    return b.render()


def cam_pair():
    """V1 (flat, 16 x 24) and V2 (solid, 16 x 32) on the Battle Dome floor, the cameraman beside them, 1 x scale."""
    out = []
    for v in (1, 2):
        inside.V = v
        b = Board(4, 3)
        for y in range(3):
            for x in range(4):
                b.put(inside.D, 0x346 if (x + y) % 2 else 0x345, x, y)
        inside.cam(b, 1, 1 if v == 2 else 1, inside.D.p.pal(7), dict(K=1, M=2, L=3, W=4, R=12, G=6, D=2))
        b.who("cameraman", 2, 2, 1)
        out.append(("camera V%d" % v, b.render()))
    inside.V = 2
    return out


if __name__ == "__main__":
    M, LC = outside.M, outside.LC
    sc = vanilla(M, [[0x3A0, 0x3A1, 0x3A2, 0x3A3, 0x3A4, 0x3A5, 0x3A6, 0x3A7, 0x32E],
                     [0x3A8, 0x3A9, 0x3AA, 0x3AB, 0x3AC, 0x3AD, 0x3AE, 0x3AF, 0x336],
                     [0x3B0, 0x3B1, 0x3B2, 0x3B3, 0x3B4, 0x3B5, 0x3B6, 0x3B7, 0x35B],
                     [0x3B8, 0x3B9, 0x3B9, 0x3BA, 0x2DD, 0x3BB, 0x3BC, 0x3BC, 0x3BD],
                     [0x3C0, 0x3C1, 0x3C1, 0x3C2, 0x2DD, 0x3C3, 0x3C4, 0x3C4, 0x3C5],
                     [0x2DA, 0x2DB, 0x2DB, 0x2DC, 0x2DD, 0x2DE, 0x2DF, 0x2DF, 0x2C7],
                     [0x2E2, 0x2E3, 0x2E3, 0x2E4, 0x2E5, 0x2E6, 0x2E7, 0x2E7, 0x2CF],
                     [0x2EA, 0x2EB, 0x2EB, 0x2EC, 0x2ED, 0x2EE, 0x2EF, 0x2EF, 0x2D7]])
    ch = vanilla(LC, [[0x2C0, 0x2C1, 0x2C1, 0x2C1, 0x2C1, 0x2C1, 0x2C2], [0x2C8, 0x2C9, 0x2C9, 0x2C9, 0x2C9, 0x2C9, 0x2CA],
                      [0x2C8, 0x2C9, 0x2C9, 0x2C9, 0x2C9, 0x2C9, 0x2CA], [0x2C8, 0x2C9, 0x2C9, 0x2C9, 0x2C9, 0x2C9, 0x2CA],
                      [0x2D0, 0x2D1, 0x2D1, 0x2D1, 0x2D1, 0x2D1, 0x2D2], [0x2D8, 0x2D9, 0x2DA, 0x2D9, 0x2DB, 0x2D9, 0x2DC],
                      [0x2E0, 0x2E1, 0x2E2, 0x2E1, 0x2E3, 0x2E1, 0x2E4]])
    a, _ = outside.build(outside.look_a)
    b, _ = outside.build(outside.look_b)
    crop = lambda im: im.crop((outside.X0 * 16, (outside.Y0 - 1) * 16, (outside.X0 + 7) * 16, (outside.Y0 + 6) * 16))
    ra, rb = inside.room_a().render(), inside.room_b().render()
    cells = [("vanilla Space Center (Mossdeep)", sc), ("A as cut down", crop(a.render())),
             ("vanilla Contest Hall (Lilycove)", ch), ("B with the dish", crop(b.render()))]
    sheet("03_checks_outside.png", "Perspective check: outside, vanilla on the left", cells, 3,
          "Both looks keep the vanilla 3/4 view: roof tops seen in full, walls foreshortened, light from the top left.", cols=4)
    sheet("03_checks_camera.png", "Studio camera: V1 and V2", cam_pair(), 6,
          "V1 drawn flat in each room's palette; V2 built as solids (depth.Stage) in Building primary palette 2.", cols=2)
