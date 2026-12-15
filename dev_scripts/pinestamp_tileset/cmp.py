"""quick look: V1 beside V2 at 6x on grass. usage: cmp.py out.png module1.fn module2.fn ..."""
import sys
import sheet as Z
from core import *


def show(path, pairs, scale=5, cols=2):
    ims = []
    for a, b in pairs:
        w = max(a.w, b.w) + 16; h = max(a.h, b.h) + 16
        W, H = -(-w // 16), -(-h // 16)
        im = Z.Image.new("RGB", (W * 32 + 4, H * 16), Z.BG)
        for k, q in enumerate((a, b)):
            g = Z.ground(W, H); Z.paste(g, q, 8, 8); im.paste(g, (k * (W * 16 + 4), 0))
        ims.append(im)
    rows, y, W = [], 0, 0
    for i in range(0, len(ims), cols):
        r = ims[i:i + cols]; rows.append((y, r)); y += max(q.height for q in r) + 4; W = max(W, sum(q.width + 8 for q in r))
    out = Z.Image.new("RGB", (W, y), Z.BG)
    for y, r in rows:
        x = 0
        for q in r:
            out.paste(q, (x, y)); x += q.width + 8
    out.resize((out.width * scale, out.height * scale), 0).save(path)
