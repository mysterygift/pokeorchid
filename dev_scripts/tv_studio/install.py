"""Install the approved TV studio (rounds 3, 3b and 4) from the same boards that drew the mockups. Close Porymap first.

  gTileset_BuraCity   gTileset_TosaPort's copy for Bura City and Route 309 (Route 309 sees the studio across the border, so it
                      must draw Bura's cells with the same tileset). Every TosaPort block that Bura, Route 309 and Route 308
                      use keeps its id and its tile slots (Route 308 still uses TosaPort and the player walks between them);
                      the rest are dropped and the studio's art goes in the gaps. The marquee's 8 animated tiles sit in one
                      run (MARQUEE_SLOT), its 16 frames in anim/marquee/. TosaPort itself isn't touched.
  gTileset_TVStudio   the interior's own secondary (primary gTileset_Building): the four maps' cells, 5 palettes
                      (Battle Dome 7, 9, 10, Record Corner 8, Pokemon Center 8 in slots 7, 9, 10, 8, 11)
  layouts             BuraCity (the studio, House1 and the tree two columns east, the path stub), BuraCity_TVStudio_1F,
                      _2F, _3F, _Lift
  graphics/door_anims/bura_tv_studio.png   Rustboro's door frames on General palette 5 with the canopy and its shadow drawn in

usage: .venv/bin/python -B dev_scripts/tv_studio/install.py [--check]   (--check renders everything back and compares)
"""
import json
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import kit  # noqa: E402
from kit import ROOT, Board, Layer, CLEAR, flips  # noqa: E402

NORMAL, COVERED = 0x0000, 0x1000
MB_NORMAL, MB_COUNTER, MB_SOUTH_ARROW_WARP, MB_NON_ANIMATED_DOOR, MB_ANIMATED_DOOR = 0x00, 0x80, 0x65, 0x60, 0x69
WALK, BLOCK, DOORBITS = 0x3000, 0x0400, 0x0000
FLIPBITS = (0, 1 << 10, 1 << 11, 3 << 10)
STUDIO_DOOR = (6, 27)
MARQUEE_FRAMES = 16


def flat(t):
    return tuple(v for r in t for v in r)


def unflat(t):
    return [list(t[i * 8:i * 8 + 8]) for i in range(8)]


class Pack:
    """tiles and blocks for one secondary tileset; primary tiles are referenced where the pixels match"""

    def __init__(self, primary_tiles, pal_slots, reserved=()):
        self.index, self.tiles = {}, [None] * 512
        self.tiles[0] = (0,) * 64
        for i, t in enumerate(primary_tiles[:512]):
            ft = flat(t)
            if i == 0 or any(ft):
                self.add_index(ft, i)
        self.reserved = set(reserved) | set(range(496, 512))
        self.pal_slots = pal_slots                     # {palette tuple: slot}
        self.meta, self.attrs, self.cells = {}, {}, {}

    def add_index(self, ft, i):
        for v, fb in zip(flips(ft), FLIPBITS):
            self.index.setdefault(v, i | fb)

    def keep_tile(self, i, ft):
        self.tiles[i] = ft
        self.add_index(ft, 512 + i)

    def entry(self, layer, pal=None):
        if layer is None:
            return 0
        slot = self.pal_slots[tuple(layer.pal)] if pal is None else pal
        t = tuple(layer.t)
        if t in self.index:
            return self.index[t] | slot << 12
        i = next((i for i in range(1, 512) if self.tiles[i] is None and i not in self.reserved), None)
        assert i, "no tiles left"
        self.keep_tile(i, t)
        return 512 + i | slot << 12

    def block(self, entries, attr, start=0x200):
        key = (tuple(entries), attr)
        if key not in self.cells:
            i = next(i for i in range(start, 0x400) if i not in self.meta)
            self.meta[i], self.attrs[i], self.cells[key] = key[0], attr, i
        return self.cells[key]

    def used_tiles(self):
        return sum(t is not None and (i == 0 or any(t)) for i, t in enumerate(self.tiles))


def stacks(b, x, y):
    out = []
    for q in range(4):
        st = b.q.get((x, y, q), [])
        assert len(st) <= 2, (x, y, q, [l.src for l in st])
        out.append(st)
    return out


def write_tileset(d, p, pals, extra_pla=()):
    os.makedirs(os.path.join(d, "palettes"), exist_ok=True)
    im = Image.new("P", (128, 256), 0)
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
    dot = im.load()
    for n, t in enumerate(p.tiles):
        for j in range(8):
            for i in range(8):
                dot[n % 16 * 8 + i, n // 16 * 8 + j] = t[j * 8 + i] if t else 0
    im.save(os.path.join(d, "tiles.png"), bits=4)
    open(os.path.join(d, "metatiles.bin"), "wb").write(
        struct.pack("<4096H", *(e for m in range(512, 1024) for e in p.meta.get(m, (0,) * 8))))
    open(os.path.join(d, "metatile_attributes.bin"), "wb").write(
        struct.pack("<512H", *(p.attrs.get(m, 0) for m in range(512, 1024))))
    for n in range(16):
        open(os.path.join(d, "palettes", "%02d.pal" % n), "w", newline="").write(
            "JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in pals[n]))
    for src, name in extra_pla:
        open(os.path.join(d, "palettes", name), "w").write(open(src).read())


def write_layout(name, w, h, cells, border):
    d = os.path.join(ROOT, "data", "layouts", name)
    os.makedirs(d, exist_ok=True)
    open(os.path.join(d, "map.bin"), "wb").write(struct.pack("<%dH" % (w * h), *cells))
    open(os.path.join(d, "border.bin"), "wb").write(struct.pack("<4H", *border))


# ======================================================================== the interior
INSIDE_MAPS = (("1F  reception", "BuraCity_TVStudio_1F"), ("2F  studio", "BuraCity_TVStudio_2F"),
               ("3F  gallery and newsroom", "BuraCity_TVStudio_3F"), ("lift car", "BuraCity_TVStudio_Lift"))
INSIDE_SLOTS = {"Battle Dome 7": 7, "Record Corner 8": 8, "Battle Dome 9": 9, "Battle Dome 10": 10, "Pokemon Center 8": 11}


def inside_boards():
    import inside2 as I
    import inside3 as T
    import inside4 as F
    T.V = I.V = 2
    F.L4 = 2
    T.FLOORS = F.FLOORS
    return T, F, {name: T.build(f) for name, f in F.FLOORS}


def interior():
    T, F, boards = inside_boards()
    D = T.D
    prim = D.p.p.tiles
    slots = {tuple(D.p.pal(n)): n for n in range(6)}
    for pal, name in T.PALN.items():
        if name in INSIDE_SLOTS:
            slots[pal] = INSIDE_SLOTS[name]
    p = Pack(prim, slots)
    out = {}
    for name, mapname in INSIDE_MAPS:
        b = boards[name]
        wc = F.walk_check(name, b)
        cells = []
        for y in range(b.h):
            for x in range(b.w):
                st = stacks(b, x, y)
                low = [p.entry(s[0] if s else None) for s in st]
                high = [p.entry(s[1]) if len(s) > 1 else 0 for s in st]
                beh, walk = MB_NORMAL, F.floor_cell(b, x, y)
                if (x, y) == (2, 3) and name != "lift car":
                    beh, walk = MB_NON_ANIMATED_DOOR, True
                elif name == "1F  reception" and (x, y) in ((7, 13), (8, 13)):
                    beh, walk = MB_SOUTH_ARROW_WARP, True
                elif name == "lift car" and (x, y) == (2, 6):
                    beh, walk = MB_SOUTH_ARROW_WARP, True
                elif name == "2F  studio" and y == 6 and 16 <= x <= 20:
                    beh = MB_COUNTER                     # talk to the news presenters across the desk
                m = p.block(low + high, beh | COVERED)
                cells.append(m | (WALK if walk else BLOCK))
        out[mapname] = (b.w, b.h, cells)
    pals = [list(D.p.pal(n)) for n in range(6)] + [[(0, 0, 0)] * 16 for _ in range(10)]
    for pal, n in slots.items():
        if n >= 6:
            pals[n] = list(pal)
    return p, pals, out, boards


# ======================================================================== the outside
def keep_ref():
    if not os.path.exists(REF):
        m, L, w, h, raw, border = read_layout("BuraCity")
        assert L["secondary_tileset"] == "gTileset_TosaPort", "no reference copy of Bura and it is no longer on TosaPort"
        os.makedirs(os.path.dirname(REF), exist_ok=True)
        open(REF, "wb").write(struct.pack("<%dH" % (w * h), *raw))


def city_as_was(name):
    """kit.city, but Bura's blocks come from the reference copy (the mockups were drawn over the town as it was)"""
    assert name == "BuraCity"
    m, L, w, h, raw, border = read_layout(name, as_was=True)
    src = kit.Source("general", "tosa_port", "Bura")
    b = Board(w, h)
    for i, v in enumerate(raw):
        b.put(src, v & 1023, i % w, i // w)
    return b, src, m


def bura_boards():
    keep_ref()
    import outside3 as O3
    O3.city = city_as_was
    b, y0 = O3.build("A", 2, 0)
    b.settle()
    b0, _ = O3.base("A", 2)
    frames = []
    for f in range(MARQUEE_FRAMES):
        c = O3.with_frame(b0, 2, f)
        c.settle()
        frames.append(c)
    return O3, b, y0, frames


REF = os.path.join(HERE, "ref", "BuraCity_TosaPort.bin")    # Bura as it was before the studio (TosaPort ids)


def read_layout(name, as_was=False):
    """map.json, layout, size, blocks and border; as_was=True reads Bura's blocks from before the studio"""
    m = json.load(open(os.path.join(ROOT, "data/maps", name, "map.json")))
    L = next(l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if l.get("id") == m["layout"])
    w, h = L["width"], L["height"]
    path = REF if as_was else os.path.join(ROOT, L["blockdata_filepath"])
    raw = list(struct.unpack("<%dH" % (w * h), open(path, "rb").read()[:w * h * 2]))
    border = list(struct.unpack("<4H", open(os.path.join(ROOT, L["border_filepath"]), "rb").read()[:8]))
    return m, L, w, h, raw, border


def new_grid(raw, w, y0):
    """the metatiles outside3.clear_site lays, with their collision and elevation (the usual bits for each block)"""
    from collections import Counter
    usual = {}
    for v in raw:
        usual.setdefault(v & 0x3FF, Counter())[v >> 10] += 1
    put = lambda m: m | usual[m].most_common(1)[0][0] << 10 if m in usual else m | WALK
    g = list(raw)
    at = lambda x, y: raw[y * w + x]
    for y in range(19, 28):
        for x in range(2, 16):
            if (x, y) == (14, 20) or (x in (4, 5) and y < 22):
                continue
            g[y * w + x] = put(0x001)
    for x in range(10, 14):
        for y in range(24, 28):
            g[y * w + x + 2] = at(x, y)
    for y in (26, 27):
        g[y * w + 11] = put(0x004)
    for x in (10, 11):
        for y in range(19, 22):
            g[y * w + x + 2] = at(x, y)
    end = y0 - 2
    for y in range(18, 22):
        if y < end:
            a, c = 0x210, 0x212
        elif y == end:
            a, c = 0x218, 0x21A
        else:
            a, c = 0x001, 0x001
        g[y * w + 4], g[y * w + 5] = put(a), put(c)
    return g


def tosa_used():
    used = set()
    for n in ("BuraCity", "Route309", "Route308"):
        m, L, w, h, raw, border = read_layout(n, as_was=n == "BuraCity")
        assert L["secondary_tileset"] in ("gTileset_TosaPort", "gTileset_BuraCity"), n
        used |= {v & 0x3FF for v in raw + border if v & 0x3FF >= 512}
    return used


def exterior():
    O3, b, y0, frames = bura_boards()
    BURA = O3.BURA
    m, L, w, h, raw, border = read_layout("BuraCity", as_was=True)
    grid = new_grid(raw, w, y0)
    tp = BURA.p
    slots = {}
    for n in range(13):
        slots.setdefault(tuple(tp.pal(n)), n)
    # which canopy quadrants move, and which slot each shares (the same frames, or the same frames mirrored)
    keys = sorted({k for k in frames[0].q if 4 <= k[0] <= 8 and k[1] == 26})
    seqs, slot_of, slot_seq = {}, {}, []
    for k in keys:
        seq = tuple(tuple(f.q[k][-1].t) for f in frames)
        if len(set(seq)) == 1:
            continue
        fl = tuple(flips(t)[1] for t in seq)
        key = min(seq, fl)
        if key not in seqs:
            seqs[key] = len(slot_seq)
            slot_seq.append(key)
        slot_of[k] = (seqs[key], 0 if seq == key else FLIPBITS[1])
    used = tosa_used() | {v & 0x3FF for v in grid if v & 0x3FF >= 512}
    keep_tiles = {}
    for mt in used:
        for e in tp.meta(mt):
            if e & 0x3FF >= 512:
                keep_tiles[(e & 0x3FF) - 512] = flat(tp.tile(e & 0x3FF))
    balloons = {i for i in range(224, 228) if i in keep_tiles}
    free = [i for i in range(1, 496) if i not in keep_tiles and not 224 <= i < 228]
    run = next(i for i in free if all(i + k in free for k in range(len(slot_seq))))
    marquee = list(range(run, run + len(slot_seq)))
    p = Pack(tp.p.tiles, slots, reserved=set(range(224, 228)) | set(marquee))
    for i, t in keep_tiles.items():
        p.keep_tile(i, t)
    for s, i in enumerate(marquee):
        p.tiles[i] = slot_seq[s][0]                       # frame 0 is what the tileset itself holds
    for mt in sorted(used):
        p.meta[mt], p.attrs[mt] = tuple(tp.meta(mt)), tp.attr(mt)
    # every cell that still looks like its block keeps it; the rest are the studio
    ref = Board(w, h)
    for y in range(h):
        for x in range(w):
            ref.put(BURA, grid[y * w + x] & 0x3FF, x, y)
    ref.settle()
    changed = []
    out = list(grid)
    for y in range(h):
        for x in range(w):
            mine = [[(l.t, l.pal) for l in s] for s in stacks(b, x, y)]
            theirs = [[(l.t, l.pal) for l in s] for s in stacks(ref, x, y)]
            if mine == theirs:
                continue
            changed.append((x, y))
            st = stacks(b, x, y)
            low, high = [], []
            for q in range(4):
                s = st[q]
                ents = [p.entry(l) for l in s] + [0] * (2 - len(s))
                if (x, y, q) in slot_of:                    # the moving layer is the uppermost one (sometimes the only one)
                    n, fb = slot_of[x, y, q]
                    assert tuple(s[-1].pal) == tuple(tp.pal(5))
                    ents[len(s) - 1] = 512 + marquee[n] | fb | 5 << 12
                low.append(ents[0]), high.append(ents[1])
            over = y == y0 - 1 or (y == 26 and 4 <= x <= 8)
            if (x, y) == STUDIO_DOOR:
                attr, bits = MB_ANIMATED_DOOR | COVERED, DOORBITS
            elif y == y0 - 1:
                attr, bits = MB_NORMAL | NORMAL, grid[y * w + x] & 0xFC00     # dish tops over grass you walk on
            else:
                attr, bits = MB_NORMAL | (NORMAL if over else COVERED), BLOCK
            # the door gets its own block (the door table finds it by id); nothing else may share it
            mid = p.block(low + high, attr)
            out[y * w + x] = mid | bits
    bad = [c for c in changed if not (2 <= c[0] <= 10 and y0 - 1 <= c[1] <= 27)]
    assert not bad, ("cells outside the studio differ from their blocks", bad)
    door_id = out[STUDIO_DOOR[1] * w + STUDIO_DOOR[0]] & 0x3FF
    assert sum((v & 0x3FF) == door_id for v in out) == 1
    anim = [[tuple(flips(t)[0]) for t in [seq[f] for seq in slot_seq]] for f in range(MARQUEE_FRAMES)]
    pals = [list(tp.pal(n)) for n in range(16)]
    return dict(p=p, pals=pals, out=out, w=w, h=h, border=border, door=door_id, marquee=marquee, anim=anim,
                changed=changed, used=used, balloons=balloons, board=b, frames=frames, y0=y0, O3=O3, grid=grid,
                keep=len(keep_tiles))


def door_frames(O3):
    """Rustboro's door opening, three frames of 2 x 4 tiles, recoloured index for index onto General palette 5 (as the
    building is), with the canopy (marquee frame 0) over the upper cell and its shadow on the lower one"""
    import art3 as A3
    im = Image.open(os.path.join(ROOT, "graphics/door_anims/rustboro_tan.png"))
    px = im.load()
    cv = A3.canopy_v2(0)
    shadow = A3.canopy_shadow()
    cx = STUDIO_DOOR[0] * 16 - O3.CANOPY_XY[0]                # the door's columns in the canopy's frame
    out = Image.new("P", (16, 96), 0)
    out.putpalette(im.getpalette())
    op = out.load()
    for f in range(3):
        for y in range(32):
            for x in range(16):
                v = px[x, f * 32 + y] & 15
                if (cx + x, y) in shadow and v in A3.DARKER:          # the canopy's shadow, as outside3 lays it first
                    v = A3.DARKER[v]
                if y < 16 and 0 <= cx + x < cv.w and y < cv.h and cv.px[y][cx + x] is not None:
                    v = cv.px[y][cx + x]
                op[x, f * 32 + y] = v
    return out


def install():
    ins_p, ins_pals, ins_maps, boards = interior()
    ext = exterior()
    print("interior: %d tiles, %d blocks" % (ins_p.used_tiles(), len(ins_p.meta)))
    print("Bura: %d tiles (%d kept from TosaPort), %d blocks (%d kept), %d studio cells, marquee slots %s, door block 0x%X"
          % (ext["p"].used_tiles(), ext["keep"], len(ext["p"].meta), len(ext["used"]), len(ext["changed"]),
             ext["marquee"], ext["door"]))
    if "--dry" in sys.argv:
        return ins_p, ext
    tp_dir = os.path.join(ROOT, "data/tilesets/secondary/tosa_port/palettes")
    pla = [(os.path.join(tp_dir, f), f) for f in sorted(os.listdir(tp_dir)) if f.endswith(".pla")]
    bura_dir = os.path.join(ROOT, "data/tilesets/secondary/bura_city")
    write_tileset(bura_dir, ext["p"], ext["pals"], pla)
    os.makedirs(os.path.join(bura_dir, "anim/marquee"), exist_ok=True)
    for f, tiles in enumerate(ext["anim"]):
        im = Image.new("P", (8 * len(tiles), 8), 0)
        im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
        d = im.load()
        for n, t in enumerate(tiles):
            for j in range(8):
                for i in range(8):
                    d[n * 8 + i, j] = t[j * 8 + i]
        im.save(os.path.join(bura_dir, "anim/marquee/%02d.png" % f), bits=4)
    write_tileset(os.path.join(ROOT, "data/tilesets/secondary/tv_studio"), ins_p, ins_pals)
    door_frames(ext["O3"]).save(os.path.join(ROOT, "graphics/door_anims/bura_tv_studio.png"), bits=4)
    write_layout("BuraCity", ext["w"], ext["h"], ext["out"], ext["border"])
    inborder = [0x001] * 4                    # gTileset_Building's black block, the usual border inside (House1's 0x201 is a secondary id)
    for name, (w, h, cells) in ins_maps.items():
        write_layout(name, w, h, cells, inborder)
    write_maps(boards)
    json.dump(dict(door=ext["door"], marquee=ext["marquee"], balloons=sorted(ext["balloons"])),
              open(os.path.join(HERE, "installed.json"), "w"), indent=1)
    print("wrote tilesets, layouts, door frames; door block 0x%X, marquee slots %d-%d" %
          (ext["door"], ext["marquee"][0], ext["marquee"][-1]))
    return ins_p, ext



# ======================================================================== maps, people and the lift
GFX = {"cable_club_receptionist": "CABLE_CLUB_RECEPTIONIST", "rich_boy": "RICH_BOY", "reporter_f": "REPORTER_F",
       "reporter_m": "REPORTER_M", "beauty": "BEAUTY", "singer": "SINGER", "gentleman": "GENTLEMAN",
       "cameraman": "CAMERAMAN", "man_2": "MAN_2", "scientist_1": "SCIENTIST_1", "woman_2": "WOMAN_2",
       "devon_employee": "DEVON_EMPLOYEE", "mg_deliveryman": "MG_DELIVERYMAN", "policeman": "POLICEMAN",
       "man_3": "MAN_3", "man_4": "MAN_4", "woman_3": "WOMAN_3", "fat_man": "FAT_MAN", "woman_5": "WOMAN_5",
       "man_1": "MAN_1", "woman_4": "WOMAN_4"}

# (role for the script's name, line); "\p" starts a new box. Rounds 2 and 4, as in README.md and README_inside4.md
LINES = {
    ("1F", 7, 6): ("Receptionist", "Welcome to the studio! We're live right now, so please keep your voice down near the studio door. If you're a guest, take a seat and someone will come and fetch you."),
    ("1F", 13, 6): ("Guest", "I'm on tomorrow's programme to talk about my Skitty's sailing club. They gave me a script, but I keep reading it to the sofa. I just hope I don't freeze when the camera turns my way."),
    ("1F", 10, 12): ("SecurityGuard", "I'm the security guard. Everyone who comes in signs in at the desk, and I walk guests up when they're called.\\pMostly I stop people's Pokémon from wandering into the lift."),
    ("2F", 17, 5): ("NewsPresenter", "We're live with the evening news from Bura. Tonight it's the new train timetable and a Wingull that keeps stealing chips at the port. I read it all off the screen under the camera, so try not to stand in front of it!"),
    ("2F", 19, 5): ("SecondPresenter", "I read the sport and anything with a Pokémon in it. Today's big story is a Trainer who beat the Bura Gym with just a Skitty. I've been told to smile more, so I'm practising."),
    ("2F", 9, 4): ("WeatherPresenter", "To me this is just a green wall, but at home you can see a map of Tosa behind me. Tonight it's sun in the south and showers rolling in over Moongrove. I watch the little screen by the camera so I point at the right town."),
    ("2F", 24, 5): ("ChatShowHost", "This is our afternoon chat show, and today's guest has cooked at the hawker centre for forty years. We'll talk for ten minutes, then hand over to the weather. It's much less scary than it looks on television, honestly."),
    ("2F", 26, 5): ("ChatShowGuest", "They asked me on to talk about my noodle stall. I thought I'd be nervous, but the host is lovely. These lights are hotter than my wok, though!"),
    ("2F", 9, 11): ("CameraOne", "I'm on camera one, the wide shot of the weather wall. When the little light on top comes on, I'm live, so I keep very still. My knees ache by the end of the programme."),
    ("2F", 18, 11): ("CameraTwo", "Camera two, on the news desk. The director talks in my headphones and tells me when to move in close. Most days I just hear her counting down from ten."),
    ("2F", 24, 10): ("FloorManager", "I'm the floor manager, so I'm the director's voice in here. I count the presenters in with my fingers and wave when it's time to wrap up. If anyone sneezes on air, it's my job to look calm."),
    ("2F", 10, 7): ("SoundEngineer", "I'm on sound. The long arm is the boom, and the furry thing on the end is the microphone.\\pI keep it just above the presenter's head, where the camera can't see it. If the air-con hums, I'm the first to hear it."),
    ("2F", 15, 8): ("LightingTechnician", "I look after the lights. I point each one at the desk and fold the little flaps so they don't shine into the camera.\\pIf a bulb pops on air, I swap it between stories."),
    ("2F", 26, 7): ("MakeUpArtist", "I'm the make-up artist. Under these lights everyone goes shiny, so I dab them with powder before they go on.\\pOur guest is sweating like he's still at his wok, so I'll be busy today."),
    ("2F", 25, 11): ("CameraThree", "Camera three, on the chat show. I keep the guest in the picture, and when he leans back, I lean with him.\\pCooks talk with their hands, so I've zoomed out a bit today."),
    ("3F", 9, 8): ("Director", "I decide which camera goes out to everyone's television. The big screen in the red frame is what Tosa is watching right now. The little ones show everything else, including the Skitty that wandered in after lunch."),
    ("3F", 10, 8): ("VisionMixer", "I press the buttons that cut from one camera to the next, right when the director says so. This lever fades the picture across to the weather. Get it wrong and the whole region sees a camera operator's elbow."),
    ("3F", 21, 4): ("Producer", "I keep the running order, so I know what's on and how long each part takes. We're two minutes over, so the chat show will have to be quick today. Once we're off air, I start planning tomorrow's programme."),
    ("3F", 19, 10): ("Runner", "I'm the runner, so I take scripts, tea and spare batteries wherever they're needed. The presenters want fresh notes on the Bura Gym before the sport. Nobody runs in the studio, though, so I just walk very fast."),
    ("3F", 8, 8): ("AutocueOperator", "I run the autocue. The presenter's words scroll up a little screen in front of the camera lens.\\pI keep pace with whoever's reading. If they stop for a sip of kopi, so do I."),
    ("3F", 11, 8): ("GraphicsOperator", "I do the graphics: the names under people's faces, the sport scores and the weather map.\\pI type them in here, and the director puts them on the picture. Spelling the guests' names right is half my job."),
    ("3F", 17, 4): ("NewsEditor", "I'm the news editor. Every story comes across my desk, and I decide what goes on tonight and what can wait.\\pThe Wingull stealing chips at the port made it in. Nobody can resist a Wingull."),
    ("3F", 21, 8): ("Researcher", "I'm a researcher. Before anything goes on air, I check it: names, dates, and whether that Trainer really used just a Skitty.\\pThen I ring round to find guests for the chat show."),
}

STUDIO_WARP = 9                       # BuraCity's warp to the studio (it is the tenth)
HOUSE1_WARP = 6
LIFT_WARPS = {"1F": 2, "2F": 0, "3F": 1}   # each floor's lift door: no two share an id (that's how the car knows its floor)


def facing(frame, flip):
    return "MOVEMENT_TYPE_FACE_" + {0: "DOWN", 1: "UP", 2: "RIGHT" if flip else "LEFT"}[frame]


def warp(x, y, dest, wid):
    return {"x": x, "y": y, "elevation": 0, "dest_map": dest, "dest_warp_id": str(wid)}


def map_json(mapname, layout_id, objects, warps, bgs):
    return {"id": "MAP_" + const(mapname), "name": mapname, "layout": layout_id, "music": "MUS_VERDANTURF",
            "region": "REGION_HOENN", "region_map_section": "MAPSEC_BURA_CITY", "requires_flash": False,
            "weather": "WEATHER_NONE", "map_type": "MAP_TYPE_INDOOR", "allow_cycling": False, "allow_escaping": False,
            "allow_running": False, "show_map_name": False, "battle_scene": "MAP_BATTLE_SCENE_NORMAL",
            "connections": None, "object_events": objects, "warp_events": warps, "coord_events": [], "bg_events": bgs}


def const(name):
    import re
    s = name.replace("TVStudio", "TV_Studio")
    s = re.sub(r"(?<=[a-z])(?=[A-Z])", "_", s)
    return s.upper().replace("__", "_")


LIFT_SCRIPT = '''// The studio's lift. The car takes you back by whichever door the dynamic warp points at, so that warp is also how
// it knows which floor it is on: no two lift doors share a warp id (dev_scripts/tv_studio/install.py writes this).
const LIFT_WARP_1F = %(1F)d    // BuraCity_TVStudio_1F's lift door
const LIFT_WARP_2F = %(2F)d    // BuraCity_TVStudio_2F's
const LIFT_WARP_3F = %(3F)d    // BuraCity_TVStudio_3F's (its warp 0 is a dummy in the wall, to keep the ids apart)

mapscripts BuraCity_TVStudio_Lift_MapScripts {}

script BuraCity_TVStudio_Lift_EventScript_Buttons {
    lockall
    specialvar(VAR_0x8005, GetDynamicWarpId)
    if (var(VAR_0x8005) == LIFT_WARP_1F) {
        setvar(VAR_0x8005, DEPT_STORE_FLOORNUM_1F)
    } elif (var(VAR_0x8005) == LIFT_WARP_2F) {
        setvar(VAR_0x8005, DEPT_STORE_FLOORNUM_2F)
    } else {
        setvar(VAR_0x8005, DEPT_STORE_FLOORNUM_3F)
    }
    special(ShowDeptStoreElevatorFloorSelect)
    message(format("Which floor?"))
    waitmessage
    // the list runs from 3F down, so a floor's row is 3F less its number, and the other way about
    setvar(VAR_TEMP_1, DEPT_STORE_FLOORNUM_3F)
    subvar(VAR_TEMP_1, VAR_0x8005)
    dynmultichoice(0, 0, FALSE, 4, VAR_TEMP_1, DYN_MULTICHOICE_CB_NONE, "3F  Gallery", "2F  Studio", "1F  Reception", "Exit")
    special(CloseDeptStoreElevatorWindow)
    closemessage
    if (var(VAR_RESULT) > 2 || var(VAR_RESULT) == VAR_TEMP_1) {    // Exit, B, or the floor you are on
        releaseall
        end
    }
    setvar(VAR_0x8006, DEPT_STORE_FLOORNUM_3F)
    subvar(VAR_0x8006, VAR_RESULT)
    switch (var(VAR_RESULT)) {
        case 0:
            setdynamicwarp(MAP_BURA_CITY_TV_STUDIO_3F, LIFT_WARP_3F)
        case 1:
            setdynamicwarp(MAP_BURA_CITY_TV_STUDIO_2F, LIFT_WARP_2F)
        case 2:
            setdynamicwarp(MAP_BURA_CITY_TV_STUDIO_1F, LIFT_WARP_1F)
    }
    waitse
    special(MoveElevator)
    releaseall
}
'''


def write_maps(boards):
    lay_path = os.path.join(ROOT, "data/layouts/layouts.json")
    layouts = json.load(open(lay_path))
    names = {"1F  reception": "1F", "2F  studio": "2F", "3F  gallery and newsroom": "3F", "lift car": "Lift"}
    new_maps = []
    for name, mapname in INSIDE_MAPS:
        b, fl = boards[name], names[name]
        lid = "LAYOUT_" + const(mapname)
        entry = {"id": lid, "name": mapname + "_Layout", "width": b.w, "height": b.h,
                 "primary_tileset": "gTileset_Building", "secondary_tileset": "gTileset_TVStudio",
                 "border_filepath": "data/layouts/%s/border.bin" % mapname,
                 "blockdata_filepath": "data/layouts/%s/map.bin" % mapname, "layout_version": "emerald"}
        layouts["layouts"] = [l for l in layouts["layouts"] if l.get("id") != lid] + [entry]
        objects, lines = [], []
        for y, x, spr, frame, flip in sorted(b.sprites, key=lambda s: (s[0], s[1])):
            if spr not in GFX:
                continue                                         # the player
            role, text = LINES[(fl, x, y)]
            script = "%s_EventScript_%s" % (mapname, role)
            objects.append({"graphics_id": "OBJ_EVENT_GFX_" + GFX[spr], "x": x, "y": y, "elevation": 3,
                            "movement_type": facing(frame, flip), "movement_range_x": 0, "movement_range_y": 0,
                            "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0",
                            "script": script, "flag": "0"})
            lines.append('script %s {\n    msgbox(format("%s"), MSGBOX_NPC)\n}\n' % (script, text))
        bgs = []
        if fl == "1F":
            warps = [warp(7, 13, "MAP_BURA_CITY", STUDIO_WARP), warp(8, 13, "MAP_BURA_CITY", STUDIO_WARP),
                     warp(2, 3, "MAP_BURA_CITY_TV_STUDIO_LIFT", 0)]
        elif fl == "2F":
            warps = [warp(2, 3, "MAP_BURA_CITY_TV_STUDIO_LIFT", 0)]
        elif fl == "3F":
            warps = [warp(1, 3, "MAP_BURA_CITY_TV_STUDIO_LIFT", 0), warp(2, 3, "MAP_BURA_CITY_TV_STUDIO_LIFT", 0)]
        else:
            warps = [warp(2, 6, "MAP_DYNAMIC", "WARP_ID_DYNAMIC")]
            warps[0]["dest_warp_id"] = "WARP_ID_DYNAMIC"
            bgs = [{"type": "sign", "x": x, "y": 2, "elevation": 0, "player_facing_dir": "BG_EVENT_PLAYER_FACING_NORTH",
                    "script": "BuraCity_TVStudio_Lift_EventScript_Buttons"} for x in (1, 2, 3)]
        if fl in LIFT_WARPS:
            assert warps[LIFT_WARPS[fl]]["x"] == 2 and warps[LIFT_WARPS[fl]]["y"] == 3
        d = os.path.join(ROOT, "data/maps", mapname)
        os.makedirs(d, exist_ok=True)
        json.dump(map_json(mapname, lid, objects, warps, bgs), open(os.path.join(d, "map.json"), "w"), indent=2, ensure_ascii=False)
        open(os.path.join(d, "map.json"), "a").write("\n")
        if fl == "Lift":
            pory = LIFT_SCRIPT % LIFT_WARPS
        else:
            pory = "// %s: written by dev_scripts/tv_studio/install.py\nmapscripts %s_MapScripts {}\n\n" % (name.strip(), mapname) + "\n".join(lines)
        open(os.path.join(d, "scripts.pory"), "w").write(pory)
        new_maps.append(mapname)
        print("%-24s %d people, %d warps" % (mapname, len(objects), len(warps)))
    # Bura City and Route 309 on gTileset_BuraCity
    for l in layouts["layouts"]:
        if l.get("id") in ("LAYOUT_BURA_CITY", "LAYOUT_ROUTE309"):
            l["secondary_tileset"] = "gTileset_BuraCity"
    s = json.dumps(layouts, indent=2, ensure_ascii=False) + "\n"
    open(lay_path, "w").write(s)
    # Bura's warps: House1 two columns east, the studio's door
    bp = os.path.join(ROOT, "data/maps/BuraCity/map.json")
    bura = json.load(open(bp))
    w = bura["warp_events"]
    assert w[HOUSE1_WARP]["dest_map"] == "MAP_BURA_CITY_HOUSE1"
    w[HOUSE1_WARP]["x"] = 13
    studio = warp(STUDIO_DOOR[0], STUDIO_DOOR[1], "MAP_BURA_CITY_TV_STUDIO_1F", 0)
    if len(w) == STUDIO_WARP:
        w.append(studio)
    w[STUDIO_WARP] = studio
    json.dump(bura, open(bp, "w"), indent=2, ensure_ascii=False)
    open(bp, "a").write("\n")
    # the map group and the scripts
    gp = os.path.join(ROOT, "data/maps/map_groups.json")
    groups = json.load(open(gp))
    if "gMapGroup_BuraTVStudio" not in groups["group_order"]:
        groups["group_order"].append("gMapGroup_BuraTVStudio")
    groups["gMapGroup_BuraTVStudio"] = new_maps
    json.dump(groups, open(gp, "w"), indent=2, ensure_ascii=False)
    open(gp, "a").write("\n")
    ep = os.path.join(ROOT, "data/event_scripts.s")
    es = open(ep).read()
    for m in new_maps:
        inc = '\t.include "data/maps/%s/scripts.inc"\n' % m
        if inc not in es:
            es = es.rstrip("\n") + "\n\n" + inc
    open(ep, "w").write(es)

# ======================================================================== render back and compare
def render_game(pair, w, h, cells, backdrop):
    """the way the game draws it: bottom layer (colour 0 is the backdrop), then the top layer"""
    img = Image.new("RGB", (w * 16, h * 16), backdrop)
    for i, v in enumerate(cells):
        x, y = i % w, i // w
        m = pair.meta(v & 0x3FF)
        for li in (0, 1):
            for q in range(4):
                pair.render_entry(img, m[li * 4 + q], x * 16 + q % 2 * 8, y * 16 + q // 2 * 8, transparent=True)
    return img


def check():
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
    from tsio import Pair
    T, F, boards = inside_boards()
    shots = os.path.join(HERE, "mockups", "installed")
    os.makedirs(shots, exist_ok=True)
    ok = True
    pair = Pair("primary/building", "secondary/tv_studio")
    for name, mapname in INSIDE_MAPS:
        b = boards[name]
        cells = list(struct.unpack("<%dH" % (b.w * b.h), open(os.path.join(ROOT, "data/layouts", mapname, "map.bin"), "rb").read()))
        got = render_game(pair, b.w, b.h, cells, pair.pal(0)[0])
        want = Board(b.w, b.h)
        want.q = b.q
        want = want.render()
        diff = sum(1 for a, c in zip(got.getdata(), want.getdata()) if a != c)
        print("%-24s %2d x %2d  pixels differing from the mockup: %d" % (mapname, b.w, b.h, diff))
        ok &= diff == 0
        got.save(os.path.join(shots, mapname + ".png"))
    O3, bb, y0, frames = bura_boards()
    pair = Pair("primary/general", "secondary/bura_city")
    m, L, w, h, raw, border = read_layout("BuraCity")
    got = render_game(pair, w, h, raw, pair.pal(0)[0])
    want = Board(w, h)
    want.q = bb.q
    want = want.render()
    diff = sum(1 for a, c in zip(got.getdata(), want.getdata()) if a != c)
    print("%-24s %2d x %2d  pixels differing from the mockup: %d" % ("BuraCity", w, h, diff))
    ok &= diff == 0
    got.save(os.path.join(shots, "BuraCity.png"))
    # the marquee: each frame's slot tiles in the blocks give the mockup's frame
    inst = json.load(open(os.path.join(HERE, "installed.json")))
    bad = 0
    for f in range(MARQUEE_FRAMES):
        anim = Image.open(os.path.join(ROOT, "data/tilesets/secondary/bura_city/anim/marquee/%02d.png" % f)).load()
        for n, slot in enumerate(inst["marquee"]):
            pair.s.tiles[slot] = [[anim[n * 8 + i, j] & 15 for i in range(8)] for j in range(8)]
        img = render_game(pair, w, h, raw, pair.pal(0)[0])
        wb = Board(w, h)
        wb.q = frames[f].q
        wim = wb.render()
        box = (2 * 16, 25 * 16, 11 * 16, 28 * 16)
        bad += sum(1 for a, c in zip(img.crop(box).getdata(), wim.crop(box).getdata()) if a != c)
    print("marquee, 16 frames: pixels differing %d" % bad)
    ok &= bad == 0
    # Route 309 on the new tileset draws as it did on TosaPort
    m2, L2, w2, h2, raw2, _ = read_layout("Route309")
    a = render_game(Pair("primary/general", "secondary/tosa_port"), w2, h2, raw2, (0, 0, 0))
    c = render_game(pair, w2, h2, raw2, (0, 0, 0))
    d2 = sum(1 for u, v in zip(a.getdata(), c.getdata()) if u != v)
    print("Route309 on gTileset_BuraCity vs TosaPort: pixels differing %d" % d2)
    ok &= d2 == 0
    print("ALL MATCH" if ok else "MISMATCH")
    return ok


if __name__ == "__main__":
    if "--check" in sys.argv:
        sys.exit(0 if check() else 1)
    install()
