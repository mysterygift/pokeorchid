"""Cut Merapura out of the owner's design sheet (design.png): drop the blue sheet, the pale circle
(only where it joins the outside, so same-coloured fur inside the body stays), the lettering and
the signature. Writes cutout.png (RGBA, same size as the sheet)."""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
CIRCLE = (212, 223, 225)

im = Image.open(os.path.join(HERE, "design.png")).convert("RGB")
W, H = im.size
px = im.load()

CLEAR = [(0, 0, 150, 100), (285, 0, 447, 75), (370, 400, 447, 447)]   # lettering


def bg_like(x, y):
    if any(x0 <= x < x1 and y0 <= y < y1 for x0, y0, x1, y1 in CLEAR):
        return True
    r, g, b = px[x, y]
    if b - r > 30:
        return True
    return sum(abs(a - k) for a, k in zip((r, g, b), CIRCLE)) <= 12


# flood the background in from the border
bg = [[False] * W for _ in range(H)]
stack = [(x, y) for x in range(W) for y in (0, H - 1)] + [(x, y) for y in range(H) for x in (0, W - 1)]
while stack:
    x, y = stack.pop()
    if not (0 <= x < W and 0 <= y < H) or bg[y][x] or not bg_like(x, y):
        continue
    bg[y][x] = True
    stack += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]

# the signature: faint strokes on the tail's grey; repaint them with the grey just below
for y in range(368, 400):
    for x in range(160, 230):
        r, g, b = px[x, y]
        if not bg[y][x] and r > 150:
            # nearest darker tail pixel below
            for yy in range(y + 1, min(H, y + 20)):
                if px[x, yy][0] < 150 and not bg[yy][x]:
                    px[x, y] = px[x, yy]
                    break

out = Image.new("RGBA", (W, H), (0, 0, 0, 0))
o = out.load()
for y in range(H):
    for x in range(W):
        if not bg[y][x]:
            o[x, y] = px[x, y] + (255,)

# drop specks
seen = [[False] * W for _ in range(H)]
for y in range(H):
    for x in range(W):
        if o[x, y][3] and not seen[y][x]:
            st, comp = [(x, y)], []
            seen[y][x] = True
            while st:
                cx, cy = st.pop()
                comp.append((cx, cy))
                for nx, ny in ((cx + 1, cy), (cx - 1, cy), (cx, cy + 1), (cx, cy - 1)):
                    if 0 <= nx < W and 0 <= ny < H and not seen[ny][nx] and o[nx, ny][3]:
                        seen[ny][nx] = True
                        st.append((nx, ny))
            if len(comp) < 40:
                for p in comp:
                    o[p] = (0, 0, 0, 0)
out.save(os.path.join(HERE, "cutout.png"))
print("bbox", out.getbbox())
