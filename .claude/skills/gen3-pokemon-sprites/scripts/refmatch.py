"""Match a rendered design against a reference front sprite (an owner-supplied concept).

  refmatch.py palette REF.png            colour clusters in the reference, biggest first,
                                         grouped into suggested ramps (use them for m.ramp)
  refmatch.py compare REF.png DESIGN_DIR [OUT.png]
                                         scales the reference to the front's height, aligns
                                         bottom-centre, prints the silhouette IoU and the
                                         width/height of both, writes ref | front | overlay at 4x

Overlay colours: grey = both, red = only in the reference (your model is missing it),
blue = only in your front (your model sticks out there). Aim for IoU >= 0.75 and no big red
or blue blobs; then compare colours and feature positions (eyes, mouth, markings) by eye.
"""
import os
import warnings
import sys

from PIL import Image, ImageDraw

warnings.filterwarnings("ignore", category=DeprecationWarning)


def _load(path):
    im = Image.open(path)
    if im.mode == "P":
        idx = im.copy()
        rgba = im.convert("RGBA")
        px = rgba.load()
        ip = idx.load()
        for y in range(im.size[1]):
            for x in range(im.size[0]):
                if ip[x, y] == 0:
                    px[x, y] = (0, 0, 0, 0)
        return rgba
    return im.convert("RGBA")


def _bbox(im):
    return im.getchannel("A").point(lambda a: 255 if a > 0 else 0).getbbox()


def _lab(c):
    def f(u):
        u /= 255.0
        return ((u + 0.055) / 1.055) ** 2.4 if u > 0.04045 else u / 12.92
    r, g, b = (f(v) for v in c[:3])
    x = (0.4124 * r + 0.3576 * g + 0.1805 * b) / 0.9505
    y = 0.2126 * r + 0.7152 * g + 0.0722 * b
    z = (0.0193 * r + 0.1192 * g + 0.9505 * b) / 1.089

    def h(t):
        return t ** (1 / 3) if t > 0.008856 else 7.787 * t + 16 / 116
    return 116 * h(y) - 16, 500 * (h(x) - h(y)), 200 * (h(y) - h(z))


def palette(path):
    im = _load(path)
    counts = {}
    for c in im.getdata():
        if c[3]:
            counts[c[:3]] = counts.get(c[:3], 0) + 1
    cols = sorted(counts, key=lambda c: -counts[c])
    print("%d colours in %s" % (len(cols), os.path.basename(path)))
    # group by hue/chroma: same family if a,b close relative to lightness differences
    fams = []
    for c in cols:
        L, a, b = _lab(c)
        for f in fams:
            L2, a2, b2 = _lab(f[0])
            if ((a - a2) ** 2 + (b - b2) ** 2) ** 0.5 < 18 + 0.15 * abs(L - L2):
                f.append(c)
                break
        else:
            fams.append([c])
    for f in fams:
        f.sort(key=lambda c: -_lab(c)[0])
        n = sum(counts[c] for c in f)
        print("  ramp (%4d px): %s" % (n, "  ".join("#%02x%02x%02x(%d)" % (c + (counts[c],)) for c in f)))


def compare(ref_path, design_dir, out=None):
    ref = _load(ref_path)
    front = _load(os.path.join(design_dir, "front.png"))
    rb, fb = _bbox(ref), _bbox(front)
    ref = ref.crop(rb)
    fw, fh = fb[2] - fb[0], fb[3] - fb[1]
    k = fh / ref.size[1]
    rs = ref.resize((max(1, round(ref.size[0] * k)), fh), Image.NEAREST)
    # place the scaled reference bottom-centre on the front's bbox
    canvas = Image.new("RGBA", (64, 64), (0, 0, 0, 0))
    cx = (fb[0] + fb[2]) / 2
    canvas.paste(rs, (round(cx - rs.size[0] / 2), fb[3] - fh), rs)
    A = canvas.getchannel("A").load()
    B = front.getchannel("A").load()
    inter = union = 0
    ov = Image.new("RGB", (64, 64), (250, 250, 244))
    op = ov.load()
    for y in range(64):
        for x in range(64):
            a, b = A[x, y] > 0, B[x, y] > 0
            inter += a and b
            union += a or b
            if a and b:
                op[x, y] = (150, 150, 150)
            elif a:
                op[x, y] = (220, 40, 40)
            elif b:
                op[x, y] = (40, 90, 220)
    iou = inter / max(1, union)
    print("IoU %.2f   ref (scaled) %dx%d   front %dx%d   (ref aspect %.2f, front %.2f)" % (
        iou, rs.size[0], rs.size[1], fw, fh, rs.size[0] / rs.size[1], fw / max(1, fh)))
    if out:
        S = 4
        o = Image.new("RGB", (64 * S * 3 + 16, 64 * S + 20), (236, 236, 228))
        bg = Image.new("RGB", (64, 64), (250, 250, 244))
        for i, im in enumerate((canvas, front)):
            t = bg.copy()
            t.paste(im, (0, 0), im)
            o.paste(t.resize((64 * S, 64 * S), Image.NEAREST), (i * (64 * S + 8), 20))
        o.paste(ov.resize((64 * S, 64 * S), Image.NEAREST), (2 * (64 * S + 8), 20))
        d = ImageDraw.Draw(o)
        for i, s in enumerate(("reference (scaled)", "front", "overlay IoU %.2f" % iou)):
            d.text((i * (64 * S + 8) + 4, 4), s, fill=(40, 40, 40))
        o.save(out)
        print("wrote", out)
    return iou


if __name__ == "__main__":
    if len(sys.argv) >= 3 and sys.argv[1] == "palette":
        palette(sys.argv[2])
    elif len(sys.argv) >= 4 and sys.argv[1] == "compare":
        compare(sys.argv[2], sys.argv[3], sys.argv[4] if len(sys.argv) > 4 else None)
    else:
        print(__doc__)
