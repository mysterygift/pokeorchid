"""Minimal GBA mode-0 renderer (text BGs + regular/affine OBJs, priorities, WIN0 layer masks,
alpha blending of semi-transparent OBJs onto BLDCNT 2nd targets)."""
import struct
from PIL import Image

SIZES = {(0, 0): (8, 8), (0, 1): (16, 16), (0, 2): (32, 32), (0, 3): (64, 64),
         (1, 0): (16, 8), (1, 1): (32, 8), (1, 2): (32, 16), (1, 3): (64, 32),
         (2, 0): (8, 16), (2, 1): (8, 32), (2, 2): (16, 32), (2, 3): (32, 64)}


def col(pal, i):
    c = pal[2 * i] | (pal[2 * i + 1] << 8)
    return ((c & 31) << 3, ((c >> 5) & 31) << 3, ((c >> 10) & 31) << 3)


def render(io, reg, vram, pal, oam):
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
            # unrotated affine BG (8bpp, byte map): screen (x, y) -> texture (x*pa + refx, y*pd + refy)
            s32 = lambda o: struct.unpack_from('<i', reg, o)[0]
            pa, pd = struct.unpack_from('<h', reg, 0x20 + (bg - 2) * 0x10)[0], struct.unpack_from('<h', reg, 0x26 + (bg - 2) * 0x10)[0]
            refx, refy = s32(0x28 + (bg - 2) * 0x10), s32(0x2C + (bg - 2) * 0x10)
            refx = (refx << 4) >> 4
            refy = (refy << 4) >> 4
            side = 128 << size
            wrap = (cnt >> 13) & 1
            for y in range(H):
                for x in range(W):
                    tx, ty = (refx + x * pa) >> 8, (refy + y * pd) >> 8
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
    # OBJ
    if dispcnt & 0x1000:
        map1d = dispcnt & 0x40
        objs = [[None] * (W * H) for _ in range(4)]
        semis = [[False] * (W * H) for _ in range(4)]
        for i in range(127, -1, -1):
            a0, a1, a2 = struct.unpack_from('<HHH', oam, i * 8)
            aff = a0 & 0x100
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
            if mode_ == 2:
                continue  # obj window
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
                            objs[prio][sy * W + sx] = col(pal, 256 + c)
                            semis[prio][sy * W + sx] = mode_ == 1
                    else:
                        tn = tile + ((ty // 8) * (w // 8) if map1d else (ty // 8) * 32) + (tx // 8)
                        addr = 0x10000 + (tn & 0x3FF) * 32 + (ty & 7) * 4 + (tx & 7) // 2
                        c = (vram[addr] >> ((tx & 1) * 4)) & 15 if addr < 0x18000 else 0
                        if c:
                            objs[prio][sy * W + sx] = col(pal, 256 + palb + c)
                            semis[prio][sy * W + sx] = mode_ == 1
        for p in range(4):
            layers.append((p, 0, -1, objs[p], semis[p]))
    layers.sort(key=lambda l: (-l[0], -l[1], -l[2]))  # draw back to front
    img = Image.new('RGB', (W, H), back)
    data = list(img.getdata())
    win0 = dispcnt & 0x2000
    if win0:
        w0h, w0v, winin, winout = h16(reg, 0x40), h16(reg, 0x44), h16(reg, 0x48), h16(reg, 0x4A)
        l, r, t, b = w0h >> 8, w0h & 255, w0v >> 8, w0v & 255
    bldcnt, bldalpha = h16(reg, 0x50), h16(reg, 0x52)
    eva, evb = min(16, bldalpha & 31), min(16, (bldalpha >> 8) & 31)
    under = [5] * (W * H)  # layer bit of the pixel drawn so far (5 = backdrop)
    for _, _, bg, px, semi in layers:
        lb = 4 if bg < 0 else bg
        bit = 1 << lb
        for i, c in enumerate(px):
            if c is None:
                continue
            m = 0x3F
            if win0:
                x, y = i % W, i // W
                m = winin if (l <= x < r and t <= y < b) else winout
                if not m & bit:
                    continue
            if semi and semi[i] and m & 0x20 and bldcnt & (1 << (8 + under[i])):
                d = data[i]
                c = tuple(min(248, ((a >> 3) * eva + (b >> 3) * evb) >> 4 << 3) for a, b in zip(c, d))
            data[i] = c
            under[i] = lb
    img.putdata(data)
    return img
