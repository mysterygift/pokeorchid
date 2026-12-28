"""Closes the edges of paths that a ledge or a tree's tip cuts across, on the installed maps. mend.py [--write]; safe to run again"""
from halves import *
WRITE = '--write' in sys.argv
STEP = {0x0CF, 0x0AF, 0x0A7, 0x0C7}
for lid, n in mine.items():
    l = Ln[lid]; w, hh = l['width'], l['height']; p = ROOT + '/' + l['blockdata_filepath']; raw = list(struct.unpack('<%dH' % (w * hh), open(p, 'rb').read())); old = n.endswith(('Reserve', 'Reserve2', 'Reserve3')); was = struct.unpack('<%dH' % (w * hh), show(l['blockdata_filepath'])) if old else None; done = []
    for base in (0x118, 0x1D0):
        N = [base + 8 * j + i for j in range(3) for i in range(3)]; I = lambda x, y: raw[y * w + x] & 1023 if 0 <= x < w and 0 <= y < hh else None
        own = lambda q: q is None or q in N or q in STEP or 0x118 <= q <= 0x12A or 0x1D0 <= q <= 0x1E2 and q not in {0x1D4, 0x1D5, 0x1D6, 0x1D7, 0x1DC, 0x1DD} or q > 511
        for _ in range(8):
            ch = 0
            for y in range(hh):
                for x in range(w):
                    v = I(x, y)
                    if v not in N or was and was[y * w + x] & 1023 in N: continue
                    i, j = (v - base) % 8, (v - base) // 8; W_, E_, U_, D_ = (own(I(x + a, y + b)) for a, b in ((-1, 0), (1, 0), (0, -1), (0, 1)))
                    if not (i > 0 and not W_ or i < 2 and not E_ or j > 0 and not U_ or j < 2 and not D_): continue
                    k = 0x001 if not W_ and not E_ or not U_ and not D_ else base + 8 * (0 if not U_ else 2 if not D_ else 1) + (0 if not W_ else 2 if not E_ else 1)
                    if k != v: raw[y * w + x] = raw[y * w + x] & ~1023 | k; ch += 1; done.append((x, y))
            if not ch: break
    if n == 'Route302' and raw[17 * w + 7] & 1023 == 0x1D5:                          # half a tree left standing by Timah's gatehouse
        for x, y, v in ((7, 16, 0x001 | 3 << 12), (7, 17, 0x0F5 | 1 << 10 | 3 << 12), (7, 18, 0x1CE | 3 << 12)): raw[y * w + x] = v; done.append((x, y))
    if was:                                                                            # the Reserve's own roads keep their look
        for i in range(w * hh):
            if was[i] & 1023 in range(0x1D0, 0x1E3) and raw[i] & 1023 in range(0x1D0, 0x1E3) and was[i] != raw[i] and was[i] & 1023 not in (0x1D4, 0x1D5, 0x1D6, 0x1D7, 0x1DC, 0x1DD): raw[i] = was[i]; done.append((i % w, i // w))
    print(n, len(done), done[:12])
    if WRITE and done: open(p, 'wb').write(struct.pack('<%dH' % len(raw), *raw))
