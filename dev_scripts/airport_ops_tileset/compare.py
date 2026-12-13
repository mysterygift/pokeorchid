"""round 1 against round 2, cut from the room mock-ups: compare.py -> mockups/before_after.png"""
from PIL import Image
from kit import depth

A, B = "mockups/round1/%s.png", "mockups/%s.png"


def cut(path, room, x, y, w, h):
    return Image.open(path % room).crop((x * 48, y * 48, (x + w) * 48, (y + h) * 48)).resize((w * 16, h * 16), 0)


CELLS = [("Desks", ("tower", 11, 3, 8, 3), ("tower", 10, 3, 7, 3)), ("Desk from behind", ("tower", 12, 11, 6, 2), ("tower", 12, 11, 6, 2)),
         ("Radar desk", ("tower", 10, 6, 3, 3), ("tower", 10, 7, 3, 3)), ("Stairs up", ("tower", 13, 16, 4, 2), ("tower", 17, 16, 5, 2)),
         ("Stairs down", ("tower", 16, 6, 4, 3), ("tower", 16, 0, 4, 3)), ("Bin", ("tower", 19, 10, 1, 1), ("tower", 19, 10, 1, 1)),
         ("Holding tank", ("hidden_base", 14, 1, 2, 3), ("hidden_base", 14, 1, 2, 3)),
         ("Safe", ("hidden_base", 20, 9, 2, 2), ("hidden_base", 20, 9, 2, 2)),
         ("Planning table", ("hidden_base", 4, 4, 3, 2), ("hidden_base", 4, 4, 3, 2)),
         ("Drums", ("cargo_other_pieces", 1, 10, 2, 2), ("cargo_other_pieces", 1, 10, 2, 2))]
depth.sheet("Second pass", "matte Gen 3 metal, museum stairs, existing bin, one-tile drums", [(n, [cut(A, *a), cut(B, *b)]) for n, a, b in CELLS], 4).save("mockups/before_after.png")
