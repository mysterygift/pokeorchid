"""Minimal GBA renderer for modes 0 to 2: text and affine BGs, regular/affine OBJs, priorities, WIN0/WIN1/OBJ windows and colour
effects (alpha blend, lighten, darken, semi-transparent OBJs). `reg` should be the game's sGpuRegBuffer, since
BLDY and the window registers are write-only."""
import struct
from PIL import Image

SIZES = {(0, 0): (8, 8), (0, 1): (16, 16), (0, 2): (32, 32), (0, 3): (64, 64),
         (1, 0): (16, 8), (1, 1): (32, 8), (1, 2): (32, 16), (1, 3): (64, 32),
         (2, 0): (8, 16), (2, 1): (8, 32), (2, 2): (16, 32), (2, 3): (32, 64)}


def col(pal, i):
    c = pal[2 * i] | (pal[2 * i + 1] << 8)
    return ((c & 31) << 3, ((c >> 5) & 31) << 3, ((c >> 10) & 31) << 3)


def render(io, reg, vram, pal, oam, lines=None, affine_lines=None):
    """affine_lines: BG2's (pa, pb, pc, pd, x, y) for each line, when an HBlank DMA rewrites them (mode 7)."""
    h16 = lambda b, o: struct.unpack_from('<H', b, o)[0]
    dispcnt = h16(reg, 0)
    mode = dispcnt & 7
    layers = []  # (prio, order, pixels dict)
    W, H = 240, 160
    back = col(pal, 0)
    # BG
    for bg in range(4):
        if not (dispcnt >> (8 + bg)) & 1:
            continue
        if mode == 1 and bg == 3 or mode == 2 and bg < 2 or mode > 2:
            continue
        cnt = h16(reg, 8 + 2 * bg)
        prio = cnt & 3
        cbase = ((cnt >> 2) & 3) * 0x4000
        bpp8 = (cnt >> 7) & 1
        sbase = ((cnt >> 8) & 31) * 0x800
        size = cnt >> 14
        hofs = h16(reg, 0x10 + 4 * bg) & 511
        vofs = h16(reg, 0x12 + 4 * bg) & 511
        affine = (mode == 1 and bg == 2) or (mode == 2)
        px = [None] * (W * H)
        if affine:
            # affine BG (8bpp, byte map): screen (x, y) -> texture (refx + x*pa + y*pb, refy + x*pc + y*pd)
            s32 = lambda o: struct.unpack_from('<i', reg, o)[0]
            pa, pb, pc, pd = struct.unpack_from('<4h', reg, 0x20 + (bg - 2) * 0x10)
            refx, refy = s32(0x28 + (bg - 2) * 0x10), s32(0x2C + (bg - 2) * 0x10)
            refx = (refx << 4) >> 4
            refy = (refy << 4) >> 4
            side = 128 << size
            wrap = (cnt >> 13) & 1
            for y in range(H):
                if affine_lines is not None and bg == 2:
                    pa, pb, pc, pd, lx, ly = affine_lines[y]
                    lx, ly = (lx << 4) >> 4, (ly << 4) >> 4
                for x in range(W):
                    if affine_lines is not None and bg == 2:
                        tx, ty = (lx + x * pa) >> 8, (ly + x * pc) >> 8
                    else:
                        tx, ty = (refx + x * pa + y * pb) >> 8, (refy + x * pc + y * pd) >> 8
                    if wrap:
                        tx, ty = tx % side, ty % side
                    elif not (0 <= tx < side and 0 <= ty < side):
                        continue
                    t = vram[sbase + (ty // 8) * (side // 8) + tx // 8]
                    c = vram[cbase + t * 64 + (ty & 7) * 8 + (tx & 7)]
                    if c:
                        px[y * W + x] = col(pal, c)
            layers.append((prio, 1, bg, px, None))
            continue
        tw = 512 if size & 1 else 256
        th = 512 if size & 2 else 256
        for y in range(H):
            yy = (y + vofs) % th
            for x in range(W):
                xx = (x + hofs) % tw
                blk = (xx // 256) + ((yy // 256) * (2 if tw == 512 else 1))
                se = h16(vram, sbase + blk * 0x800 + (((yy % 256) // 8) * 32 + (xx % 256) // 8) * 2)
                t = se & 0x3FF
                fx = (xx & 7) ^ (7 if se & 0x400 else 0)
                fy = (yy & 7) ^ (7 if se & 0x800 else 0)
                if bpp8:
                    a = cbase + t * 64 + fy * 8 + fx
                    if a >= 0x10000:
                        continue
                    c = vram[a]
                    if c:
                        px[y * W + x] = col(pal, c)
                else:
                    a = cbase + t * 32 + fy * 4 + fx // 2
                    if a >= 0x10000:
                        continue
                    c = (vram[a] >> ((fx & 1) * 4)) & 15
                    if c:
                        px[y * W + x] = col(pal, (se >> 12) * 16 + c)
        layers.append((prio, 1, bg, px, None))
    objwin = [False] * (W * H)
    # OBJ
    if dispcnt & 0x1000:
        map1d = dispcnt & 0x40
        objs = [[None] * (W * H) for _ in range(4)]
        semi = [set() for _ in range(4)]
        for i in range(127, -1, -1):
            a0, a1, a2 = struct.unpack_from('<HHH', oam, i * 8)
            aff = a0 & 0x100
            bpp8 = a0 & 0x2000
            if not aff and a0 & 0x200:
                continue
            shape = a0 >> 14
            if shape == 3:
                continue
            sz = a1 >> 14
            w, h = SIZES[(shape, sz)]
            dbl = aff and (a0 & 0x200)
            y0 = a0 & 255
            x0 = a1 & 511
            if y0 >= 160:
                y0 -= 256
            if x0 >= 240:
                x0 -= 512
            if aff:
                # affine: the OAM matrix maps screen offsets from the box centre to texture offsets
                mi = (a1 >> 9) & 31
                pa, pb, pc, pd = (struct.unpack_from('<h', oam, (mi * 4 + k) * 8 + 6)[0] for k in range(4))
                bw, bh = (w * 2, h * 2) if dbl else (w, h)
            hf = (not aff) and (a1 & 0x1000)
            vf = (not aff) and (a1 & 0x2000)
            tile = a2 & 0x3FF
            prio = (a2 >> 10) & 3
            palb = (a2 >> 12) * 16
            mode_ = (a0 >> 10) & 3
            if aff:
                pix = []
                for yy in range(bh):
                    for xx in range(bw):
                        dx, dy = xx - bw // 2, yy - bh // 2
                        tx = ((pa * dx + pb * dy) >> 8) + w // 2
                        ty = ((pc * dx + pd * dy) >> 8) + h // 2
                        if 0 <= tx < w and 0 <= ty < h:
                            pix.append((x0 + xx, y0 + yy, tx, ty))
            else:
                pix = [(x0 + xx, y0 + yy, (w - 1 - xx) if hf else xx, (h - 1 - yy) if vf else yy)
                       for yy in range(h) for xx in range(w)]
            for sx, sy, tx, ty in pix:
                if not (0 <= sy < H and 0 <= sx < W):
                    continue
                if True:
                    if bpp8:
                        tn = tile + ((ty // 8) * (w // 8) * 2 if map1d else (ty // 8) * 32) + (tx // 8) * 2
                        addr = 0x10000 + (tn & 0x3FF) * 32 + (ty & 7) * 8 + (tx & 7)
                        c = vram[addr] if addr < 0x18000 else 0
                        if c:
                            if mode_ == 2:
                                objwin[sy * W + sx] = True
                            else:
                                objs[prio][sy * W + sx] = col(pal, 256 + c)
                                (semi[prio].add if mode_ == 1 else semi[prio].discard)(sy * W + sx)
                    else:
                        tn = tile + ((ty // 8) * (w // 8) if map1d else (ty // 8) * 32) + (tx // 8)
                        addr = 0x10000 + (tn & 0x3FF) * 32 + (ty & 7) * 4 + (tx & 7) // 2
                        c = (vram[addr] >> ((tx & 1) * 4)) & 15 if addr < 0x18000 else 0
                        if c:
                            if mode_ == 2:
                                objwin[sy * W + sx] = True
                            else:
                                objs[prio][sy * W + sx] = col(pal, 256 + palb + c)
                                (semi[prio].add if mode_ == 1 else semi[prio].discard)(sy * W + sx)
        for p in range(4):
            layers.append((p, 0, -1, objs[p], semi[p]))
    layers.sort(key=lambda l: (l[0], l[1], l[2]))  # front to back
    win0, win1, wobj = dispcnt & 0x2000, dispcnt & 0x4000, dispcnt & 0x8000
    winin, winout = h16(reg, 0x48), h16(reg, 0x4A)

    def span(hv, limit):
        a, b = hv >> 8, hv & 255
        if a == b: return 0, 0                          # nothing, even at 255, which is off the screen
        b = min(b, limit) if b else 0
        return a, b

    w0 = (span(h16(reg, 0x40), W), span(h16(reg, 0x44), H))
    w1 = (span(h16(reg, 0x42), W), span(h16(reg, 0x46), H))

    def inside(win, x, y):
        (l, r), (t, b) = win
        inx = (l <= x < r) if l <= r else (x >= l or x < r)
        iny = (t <= y < b) if t <= b else (y >= t or y < b)
        return inx and iny and not (l == r or t == b)

    bldcnt, bldalpha = h16(reg, 0x50), h16(reg, 0x52)
    effect, t1, t2 = (bldcnt >> 6) & 3, bldcnt & 0x3F, (bldcnt >> 8) & 0x3F
    eva, evb, evy = min(bldalpha & 31, 16), min((bldalpha >> 8) & 31, 16), min(h16(reg, 0x54) & 31, 16)

    def c5(c):
        return [v >> 3 for v in c]

    def out(v):
        return tuple(min(31, x) << 3 for x in v)

    img = Image.new('RGB', (W, H))
    data = []
    for i in range(W * H):
        x, y = i % W, i // W
        if win0 and (lines[y] >> 8 <= x < (lines[y] & 255) if lines else inside(w0, x, y)):
            m = winin & 0x3F
        elif win1 and inside(w1, x, y):
            m = (winin >> 8) & 0x3F
        elif wobj and objwin[i]:
            m = (winout >> 8) & 0x3F
        elif win0 or win1 or wobj:
            m = winout & 0x3F
        else:
            m = 0x3F
        top = []  # (colour, layer bit, semi-transparent OBJ)
        for _, _, bg, px, sm in layers:
            c = px[i]
            if c is None:
                continue
            bit = 1 << (4 if bg < 0 else bg)
            if not m & bit:
                continue
            top.append((c, bit, bool(sm) and i in sm))
            if len(top) == 2:
                break
        while len(top) < 2:
            top.append((back, 0x20, False))
        (a, abit, asemi), (b, bbit, _) = top
        if m & 0x20:
            if asemi and bbit & t2:
                a = out([(p * eva + q * evb) >> 4 for p, q in zip(c5(a), c5(b))])
            elif abit & t1:
                if effect == 1 and bbit & t2:
                    a = out([(p * eva + q * evb) >> 4 for p, q in zip(c5(a), c5(b))])
                elif effect == 2:
                    a = out([p + ((31 - p) * evy >> 4) for p in c5(a)])
                elif effect == 3:
                    a = out([p - (p * evy >> 4) for p in c5(a)])
        data.append(a)
    img.putdata(data)
    return img
