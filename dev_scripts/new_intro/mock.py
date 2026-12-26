"""New intro mockups: three directions as storyboards of game screens (240x160, shown at 3x).

  A  Welcome, rewritten  the speech we have, in front of Tosa (the title scene), with words that fit the story
  B  The call            Palm rings the player in Galar on the Rotom Phone; the ferry details give boy/girl and name
  C  The crossing        on board the Seagallop-20, the player rereads Palm's letter as Tosa comes into view

Every direction ends where the game starts now: off the ferry in Tosa Port, met by Palm's aide.
Built from game art only: the title scene's BG0 (ref/title_bg0.png, captured headless), the field message box
(ref/msgbox.png, cut from the intro), the game font, Palm's intro picture, the players' pictures, the Seagallop
ferry, Rotom/Wingull/Ducklett, the Rotom Phone CALL kit (dev_scripts/orchid_ui) and the gateway signs' invented letters.

usage: .venv/bin/python -B dev_scripts/new_intro/mock.py     writes out/A.png, out/B.png, out/C.png, out/frames/*.png"""
import os
import random
import sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import kit_intro as KI  # noqa: E402

UI = os.path.join(KI.ROOT, 'dev_scripts', 'orchid_ui')
sys.path.insert(0, UI)
import kit  # noqa: E402
from kit import (INK, INK_SOFT, WHITE, PANEL, PANEL_SHADE, PANEL_DARK, ACCENT_DARK, ACCENT, ACCENT_LIGHT,  # noqa: E402
                 ACCENT_PALE, rounded_box, disc, ring)
import kit_ext as K  # noqa: E402
import windows as Wn  # noqa: E402
import mock_call as MC  # noqa: E402
from gamefont import draw_text, text_width  # noqa: E402

OUT = os.path.join(HERE, 'out')
G = lambda *p: os.path.join(KI.ROOT, 'graphics', *p)  # noqa: E731
PLAYER = 'ALEX'


# ------------------------------------------------------------------ shared art
def ferry():
    return KI.keyed(G('seagallop', 'ferry_sprite.png'))


def mon(species, frame=0):
    return K.mon_front(species, frame)


def platform(im, cx, cy, rx=44, ry=9, col=(216, 200, 152, 255), edge=(176, 152, 104, 255)):
    """The speech's lit platform, as an ellipse of flat colour with a darker rim."""
    px = im.load()
    for y in range(cy - ry, cy + ry + 1):
        for x in range(cx - rx, cx + rx + 1):
            d = ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2
            if d <= 1:
                px[x, y] = edge if d > 0.72 else col


def shade(im, k=0.55, tint=(16, 24, 48)):
    """Darken a scene (a fade the GBA does with BLDY / a blend), snapped to BGR555."""
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            r, g, b, a = px[x, y]
            px[x, y] = tuple(kit.snap((int(r * k + tint[0] * (1 - k)), int(g * k + tint[1] * (1 - k)),
                                       int(b * k + tint[2] * (1 - k))))) + (a,)
    return im


def palm_portrait():
    """Palm's head and shoulders cut round for the phone's portrait disc (48x48)."""
    p = KI.palm().crop((8, 0, 56, 48))
    mask = Image.new('L', p.size, 0)
    mp = mask.load()
    for y in range(48):
        for x in range(48):
            if (x - 23.5) ** 2 + (y - 23.5) ** 2 <= 24.5 ** 2:
                mp[x, y] = 255
    out = Image.new('RGBA', p.size, (0, 0, 0, 0))
    out.paste(p, (0, 0), Image.composite(p.split()[3], mask, mask).point(lambda v: 255 if v > 0 else 0))
    return out


def menu(out, x, y, items, cursor, w=None):
    """A small Orchid window with gold-pill selection (no arrow cursor, as the UI rules say)."""
    w = w or max(text_width(s) for s in items) + 24
    h = 16 * len(items) + 12

    def fn(cv):
        rounded_box(cv, x, y, w, h, 4, WHITE, INK, WHITE, PANEL_SHADE)
        for i, s in enumerate(items):
            if i == cursor:
                Wn.selection_bar(cv, x + 4, y + 6 + 16 * i, w - 8, 14)
            draw_text(cv, x + 12, y + 5 + 16 * i - 1, s, INK, PANEL_SHADE)
    K.layer(out, fn, 'orchid')
    return out


# ------------------------------------------------------------------ the invented script for Palm's letter
def sign_glyphs():
    g, cur = {}, None
    for line in open(os.path.join(KI.ROOT, 'dev_scripts', 'gateways', 'sign_font.txt')):
        line = line.rstrip('\n')
        if line.startswith('//') or not line:
            continue
        if line.startswith(':'):
            cur = line[1:]
            g[cur] = []
        else:
            g[cur].append(line)
    return g


def scribble(im, x0, y0, x1, lines, seed, ink=(56, 64, 120, 255)):
    """Lines of 'handwriting' in the invented letters, shrunk to 4x5 so a letter fits. Not readable on purpose."""
    gl = sign_glyphs()
    keys = [k for k in gl if k.islower()]
    rnd = random.Random(seed)
    px = im.load()
    for li in range(lines):
        x, y = x0, y0 + li * 9
        end = x1 - (rnd.randint(10, 50) if li == lines - 1 else rnd.randint(0, 6))
        while x < end - 6:
            for _ in range(rnd.randint(2, 6)):
                rows = gl[rnd.choice(keys)]
                gw = len(rows[0])
                if x + gw > end:
                    break
                for ry, row in enumerate(rows[::2] + rows[-1:]):  # drop alternate rows: 7 -> 5 tall
                    for rx, ch in enumerate(row):
                        if ch == '#':
                            px[x + rx, y + ry] = ink
                x += gw + 1
            x += 4


# ------------------------------------------------------------------ A: welcome, rewritten
def a_scene(dark=0.62):
    im = shade(KI.title_scene(), dark)
    platform(im, 120, 100)
    return im


def A():
    f = []
    im = a_scene()
    im.alpha_composite(KI.palm(), (88, 38))
    f.append((KI.msgbox(im, ['Hello again! It\'s Professor Palm.', 'I\'m so glad you\'re coming to Tosa!'], True), 'Palm on the speech\'s platform, in front of Tosa at dusk'))

    im = a_scene()
    im.alpha_composite(KI.palm(), (104, 38))
    im.alpha_composite(mon('ducklett'), (56, 40))
    f.append((KI.msgbox(im, ['Pokémon live all over Tosa, and', 'each kind needs the right home.'], True), 'Ducklett out of its Poké Ball, as Lotad was'))

    im = a_scene()
    im.alpha_composite(KI.palm(), (104, 38))
    f.append((KI.msgbox(im, ['But the island\'s changing fast, and', 'its Pokémon are changing with it.'], True), 'why you\'re coming: the habitats'))

    im = a_scene()
    im.alpha_composite(KI.player(0), (60, 38))
    menu(im, 172, 8, ['Boy', 'Girl'], 0)
    f.append((KI.msgbox(im, ['Now, for the ferry\'s passenger list.', 'Are you a boy or a girl?']), 'boy or girl, with the gold-pill menu'))

    im = a_scene()
    im.alpha_composite(KI.player(0), (88, 38))
    f.append((KI.msgbox(im, ['%s! Of course. The Seagallop-20' % PLAYER, 'sails at dawn. See you in Tosa!'], True), 'after the naming screen; then the player shrinks away'))

    im = KI.title_scene()
    fe = ferry().resize((32, 20), Image.NEAREST)
    im.alpha_composite(fe, (150, 92))
    f.append((KI.msgbox(im, ['Three days later...'], True), 'the title scene by day, the ferry coming in; then Tosa Port'))
    return f


# ------------------------------------------------------------------ B: the call
def phone(header_right, body):
    s = MC.Sheet()
    MC.header(s, 'CALL', header_right)
    body(s)
    out = K.grid_frame(3)
    out.alpha_composite(s.rgba())
    return out


def call_disc(s, cx, cy, rings=None):
    cv = s.cv
    if rings is not None:
        for k in range(3):
            r = 30 + ((rings * 2 + k * 8) % 24)
            if cy - r > 17:
                ring(cv, cx, cy, r, ACCENT_LIGHT if r < 40 else ACCENT)
    disc(cv, cx, cy, 30, ACCENT, INK)
    disc(cv, cx, cy, 27, WHITE, INK)
    disc(cv, cx - 1, cy - 1, 25, ACCENT_PALE, None)


def name_pill(s, cx, y, name):
    nw = text_width(name)
    rounded_box(s.cv, cx - nw // 2 - 8, y, nw + 16, 14, 4, PANEL, INK, WHITE, PANEL_SHADE)
    draw_text(s.cv, cx - nw // 2, y - 1, name, INK, PANEL_SHADE)


def talk(out, lines):
    def fn(cv):
        Wn.dialogue_box(cv, 2, 15, 27, 4)
        for i, s in enumerate(lines):
            draw_text(cv, 16, 120 + 16 * i, s, INK, PANEL_SHADE)
    K.layer(out, fn, 'male')
    return out


# the boarding pass: Seagallop colours (the ferry's white hull and red stripe), BGR555
PAPER, PAPER_SH, PAPER_DK = (248, 240, 224, 255), (224, 208, 184, 255), (176, 160, 136, 255)
RED, RED_DK, RED_LT = (208, 64, 72, 255), (144, 32, 48, 255), (240, 128, 120, 255)
BLUE_INK = (48, 64, 120)
PHOTO_BG = (168, 208, 232, 255)
TINK = (40, 40, 64, 255)
PERF = 170          # the tear line between the pass and its stub
TX0, TY0, TX1, TY1 = 6, 20, 233, 108


def fits(lines, w=208):
    for ln in lines:
        assert text_width(ln) <= w, (ln, text_width(ln))
    return lines


def say(out, lines):
    return talk(out, fits(lines))


class Fit:
    """Text that must sit inside its box: measures each string's real ink and stops the script if it crosses its
    box, comes within GAP of the box's edge, or comes within GAP of another string (the UI spacing rule)."""
    GAP = 1

    def __init__(self, im):
        self.im, self.boxes = im, []

    def put(self, x, y, s, fg, sh, box, font='normal'):
        lay = Image.new('RGBA', self.im.size, (0, 0, 0, 0))
        KI.text(lay, x, y, s, fg, sh, font=font)
        bb = lay.getbbox()
        x0, y0, x1, y1 = box
        g = self.GAP
        assert bb and bb[0] >= x0 + g and bb[1] >= y0 + g and bb[2] <= x1 - g and bb[3] <= y1 - g, \
            ('%r overflows its box' % s, bb, box)
        for other, ob in self.boxes:
            sep = bb[2] + g <= ob[0] or ob[2] + g <= bb[0] or bb[3] + g <= ob[1] or ob[3] + g <= bb[1]
            assert sep, ('%r touches %r' % (s, other), bb, ob)
        self.boxes.append((s, bb))
        self.im.alpha_composite(lay)
        return bb


def ticket(im, photo=None, name=None):
    """A Seagallop boarding pass on the phone: red band, route, passenger, a stub with the cabin and a barcode,
    punched notches and a dotted tear line between them. Every string goes through Fit."""
    px = im.load()
    notch = lambda x, y: (x - PERF) ** 2 + (y - TY0) ** 2 <= 16 or (x - PERF) ** 2 + (y - TY1) ** 2 <= 16  # noqa: E731
    for y in range(TY0, TY1 + 1):
        for x in range(TX0, TX1 + 1):
            corner = (x - TX0 < 2 or TX1 - x < 2) and (y - TY0 < 2 or TY1 - y < 2) and \
                     (min(x - TX0, TX1 - x) + min(y - TY0, TY1 - y) < 2)
            if corner or notch(x, y):
                continue
            edge = x in (TX0, TX1) or y in (TY0, TY1) or \
                (abs((x - PERF) ** 2 + (y - TY0) ** 2 - 16) <= 5 and y >= TY0) or \
                (abs((x - PERF) ** 2 + (y - TY1) ** 2 - 16) <= 5)
            if edge:
                px[x, y] = TINK
            elif TY0 < y <= TY0 + 13:
                px[x, y] = RED_LT if y == TY0 + 1 else (RED_DK if y == TY0 + 13 else RED)
            elif y >= TY1 - 2 or x >= TX1 - 1:
                px[x, y] = PAPER_SH
            else:
                px[x, y] = PAPER
    for y in range(TY0 + 6, TY1 - 5, 3):         # tear line
        px[PERF, y] = PAPER_DK if y > TY0 + 13 else RED_DK
        px[PERF, y + 1] = PAPER_DK if y > TY0 + 13 else RED_DK
    fe = ferry().resize((16, 10), Image.NEAREST)
    im.alpha_composite(fe, (TX0 + 5, TY0 + 2))
    F = Fit(im)
    W_, SH_ = (248, 248, 248), (144, 32, 48)
    band_main = (TX0 + 22, TY0 + 1, PERF - 4, TY0 + 13)
    band_stub = (PERF + 4, TY0 + 1, TX1 - 1, TY0 + 13)
    F.put(TX0 + 25, TY0 - 1, 'SEAGALLOP FERRIES', W_, SH_, band_main, font='narrow')
    F.put(PERF + 9, TY0 - 1, 'Pass', W_, SH_, band_stub, font='narrow')
    lab, val, sh, grey = (120, 112, 104), BLUE_INK, (224, 208, 184), (176, 160, 136)
    # photo slot
    fx, fy = TX0 + 6, TY0 + 18
    for y in range(fy, fy + 46):
        for x in range(fx, fx + 38):
            px[x, y] = TINK if x in (fx, fx + 37) or y in (fy, fy + 45) else ((248, 248, 248, 255) if
                     (x in (fx + 1, fx + 36) or y in (fy + 1, fy + 44)) else PHOTO_BG)
    if photo is not None:
        im.alpha_composite(photo.crop((13, 0, 47, 42)), (fx + 2, fy + 2))
    else:
        for y in range(fy + 4, fy + 42, 2):
            px[fx + 4, y] = px[fx + 33, y] = (120, 160, 192, 255)
        for x in range(fx + 4, fx + 34, 2):
            px[x, fy + 4] = px[x, fy + 41] = (120, 160, 192, 255)
        F.put(fx + 19 - KI.width('Photo', 'narrow') // 2, fy + 11, 'Photo', (120, 160, 192), None,
              (fx + 4, fy + 4, fx + 34, fy + 42), font='narrow')
    # three rows: route, passenger, ship; each a narrow label over a value, hairlines between
    x1, xr, xm = TX0 + 52, PERF - 3, TX0 + 106     # left column, right edge, second column
    R1, R2, R3 = TY0 + 14, TY0 + 42, TY0 + 70       # tops of the three rows (ink sits 3 below a string's y)
    for yy in (R2 - 1, R3 - 1):
        for xx in range(x1, xr):
            px[xx, yy] = PAPER_SH
    col1, col2 = (x1, xm - 6), (xm, xr)

    def field(col, top, label, value, vcol=val):
        F.put(col[0], top - 2, label, lab, sh, (col[0] - 2, top, col[1], top + 14), font='narrow')
        F.put(col[0], top + 11, value, vcol, sh, (col[0] - 2, top + 13, col[1], top + 26))
    field(col1, R1, 'From', 'GALAR')
    field(col2, R1, 'To', 'TOSA PORT')
    for i in range(4):                             # the route arrow, between the two
        for yy in range(-i, i + 1):
            px[xm - 9 + (3 - i), R1 + 19 + yy] = TINK
    for xx in range(xm - 16, xm - 8):
        px[xx, R1 + 19] = TINK
    field(col1, R2, 'Passenger', name or '- - - - -', val if name else grey)
    field(col2, R2, 'Sails', 'At dawn')
    F.put(x1, R3 - 2, 'Ship', lab, sh, (x1 - 2, R3, x1 + 24, R3 + 14), font='narrow')
    F.put(x1 + 26, R3 - 2, 'SEAGALLOP-20', val, sh, (x1 + 24, R3, xr, R3 + 14), font='narrow')
    # the stub
    sx = PERF + 6
    scol1, scol2 = (sx, sx + 30), (sx + 32, TX1 - 2)
    field(scol1, R1, 'Cabin', '20')
    field(scol2, R1, 'Deck', 'B')
    rnd = random.Random(20)
    x = sx
    while x < TX1 - 6:
        w = rnd.choice((1, 1, 2, 3))
        for xx in range(x, min(x + w, TX1 - 6)):
            for yy in range(R2 + 1, R2 + 25):
                px[xx, yy] = TINK
        x += w + rnd.choice((1, 2))
    F.put(sx, R3 - 2, 'SG20 0412', lab, None, (sx - 2, R3, TX1 - 1, R3 + 14), font='narrow')
    return im


def id_photo(gender):
    """A passport-style print: white border, pale blue backdrop, head and shoulders."""
    p = KI.player(gender).crop((13, 0, 51, 46))
    out = Image.new('RGBA', (44, 52), (248, 248, 248, 255))
    bg = Image.new('RGBA', (38, 46), PHOTO_BG)
    bg.alpha_composite(p)
    out.paste(bg, (3, 3))
    px = out.load()
    for x in range(44):
        px[x, 0] = px[x, 51] = TINK
    for y in range(52):
        px[0, y] = px[43, y] = TINK
    return out


def gold_frame(im, x, y, w, h):
    px = im.load()
    for t, col in ((0, (216, 128, 32, 255)), (1, (248, 208, 88, 255)), (2, (248, 208, 88, 255)), (3, (216, 128, 32, 255))):
        for xx in range(x - 4 + t, x + w + 4 - t):
            px[xx, y - 4 + t] = px[xx, y + h + 3 - t] = col
        for yy in range(y - 4 + t, y + h + 4 - t):
            px[x - 4 + t, yy] = px[x + w + 3 - t, yy] = col


def black_line(s):
    im = Image.new('RGBA', (KI.W, KI.H), (0, 0, 0, 255))
    KI.text(im, (KI.W - KI.width(s)) // 2, 64, s, (248, 248, 248), (88, 88, 104))
    return im


def B():
    f = []
    line = 'That\'s my phone, I best pick it up.'
    f.append((black_line(line[:21]), 'black screen, the ringtone plays; white text types out in the centre'))
    f.append((black_line(line), 'the line in full; A goes on to the call'))

    def ringing(s):
        call_disc(s, 120, 58, rings=6)
        name_pill(s, 120, 92, 'PROF. PALM')
        draw_text(s.cv, 120 - text_width('Incoming call', 'narrow') // 2, 108, 'Incoming call', WHITE, INK_SOFT, font='narrow')
        MC.hint(s.cv, 120 - 22, 140, 'A', 'Answer')
    im = phone('Incoming', ringing)
    im.alpha_composite(palm_portrait(), (96, 34))
    f.append((im, 'Palm calling; Answer only, no Decline'))

    def talking(s):
        call_disc(s, 120, 58)
        name_pill(s, 120, 92, 'PROF. PALM')
    im = phone('0:04', talking)
    im.alpha_composite(palm_portrait(), (96, 34))
    f.append((say(im, ['PALM: Hello? Ah, there you are!', 'Sorry, it\'s late in Galar, isn\'t it?']), 'the call, in the CALL app\'s own look'))

    im = phone('0:21', talking)
    im.alpha_composite(palm_portrait(), (96, 34))
    im.alpha_composite(mon('rotom'), (168, 44))
    f.append((say(im, ['ROTOM: Bzzt! Zzt-zzt!', 'PALM: Ha! Lively as ever, I see.']), 'your Rotom pops out of the phone: the Pokemon moment'))

    im = phone('0:48', lambda s: None)
    ticket(im)
    f.append((say(im, ['PALM: I\'ve booked your ferry. I\'ll', 'send the ticket to your phone now.']), 'the boarding pass arrives on the phone'))

    im = phone('1:02', lambda s: None)
    ticket(im)
    shade(im, 0.45, (8, 8, 24))
    for i, gx in enumerate((64, 132)):
        ph = id_photo(i)
        im.alpha_composite(ph, (gx, 34))
        if i == 0:
            gold_frame(im, gx, 34, 44, 52)
    f.append((say(im, ['PALM: The office sent two photos for', 'your Tosa Pass. Which one\'s you?']), 'which photo is right for your ID in Tosa (sets boy/girl); then the naming screen'))

    im = phone('1:30', lambda s: None)
    ticket(im, photo=KI.player(0), name=PLAYER)
    f.append((say(im, ['PALM: %s... there, all done!' % PLAYER, 'It sails at dawn. See you in Tosa!']), 'the pass filled in: your photo and name'))

    f.append((black_line('Three days later...'), 'the call ends; black screen, the same white text'))
    import bow
    f.append((bow.frame(2, 74, 0, 0.0), 'looking over the Seagallop\'s bow: it bobs, Tosa on the horizon'))
    f.append((bow.frame(-2, 52, 40, 1.0), 'Tosa slowly grows; then a fade to black'))
    import arrive
    beat = [im for im, _ in arrive.scene()]
    f.append((beat[8], 'fade in at Tosa Port: the Seagallop docked, nobody about'))
    f.append((beat[13], 'you hop out of the ship onto the dock in front of it'))
    f.append((beat[-1], 'on the dock, you turn round; the game is yours'))
    return f


# ------------------------------------------------------------------ C: the crossing
def c_sea():
    return KI.title_scene()


def letter(im, seed, photo=True):
    """Palm's letter on cream paper, handwriting in the invented letters, his photo clipped to the corner."""
    px = im.load()
    x0, y0, x1, y1 = 40, 6, 200, 108
    for y in range(y0, y1):
        for x in range(x0, x1):
            edge = x in (x0, x1 - 1) or y in (y0, y1 - 1)
            px[x, y] = (152, 128, 96, 255) if edge else ((240, 232, 208, 255) if (x + y) % 23 else (232, 224, 200, 255))
    for x in range(x0 + 2, x1):
        px[x, y1] = (24, 32, 56, 120)
    for y in range(y0 + 2, y1 + 1):
        px[x1, y] = (24, 32, 56, 120)
    if photo:
        p = KI.palm().crop((14, 0, 50, 36))
        ph = Image.new('RGBA', (40, 40), (248, 248, 248, 255))
        sky = Image.new('RGBA', (36, 36), (168, 208, 232, 255))
        sky.alpha_composite(p)
        ph.paste(sky, (2, 2))
        im.alpha_composite(ph.rotate(-6, resample=Image.NEAREST, expand=True, fillcolor=(0, 0, 0, 0)), (x1 - 50, y0 + 4))
        clip = [(x1 - 34 + i, y0 + 1) for i in range(4)] + [(x1 - 34, y0 + 2), (x1 - 31, y0 + 2)]
        for c in clip:
            px[c] = (144, 144, 152, 255)
        scribble(im, x0 + 8, y0 + 10, x1 - 56, 4, seed)
        scribble(im, x0 + 8, y0 + 50, x1 - 8, 5, seed + 1)
    else:
        scribble(im, x0 + 8, y0 + 10, x1 - 8, 9, seed)
    return im


def C():
    f = []
    im = c_sea()
    im.alpha_composite(ferry(), (14, 76))
    f.append((KI.msgbox(im, ['The Seagallop-20, three days out', 'of Galar...'], True), 'the title scene, with the ferry crossing in front'))

    im = shade(c_sea(), 0.5)
    letter(im, 3)
    f.append((KI.msgbox(im, ['You read Professor Palm\'s letter', 'one more time.'], True), 'his letter: handwriting in the invented letters, photo clipped on'))

    im = shade(c_sea(), 0.5)
    letter(im, 9, photo=False)
    f.append((KI.msgbox(im, ['“Tosa\'s Pokémon are changing, and', 'I need someone I trust to see it.”'], True), 'the letter read out, page two'))

    im = c_sea()
    im.alpha_composite(ferry(), (14, 76))
    im.alpha_composite(mon('wingull'), (96, 8))
    f.append((KI.msgbox(im, ['A Wingull glides alongside,', 'riding the wind off the bow.'], True), 'a Wingull flies by: the "this is a Pokémon" beat'))

    im = shade(c_sea(), 0.5)
    menu(im, 172, 8, ['Boy', 'Girl'], 1)
    im.alpha_composite(KI.player(1), (60, 38))
    f.append((KI.msgbox(im, ['A steward with the landing cards:', '“Name and details, please.”']), 'boy or girl, then the naming screen, for the landing card'))

    im = c_sea()
    im.alpha_composite(ferry().resize((48, 30), Image.NEAREST), (150, 82))
    f.append((KI.msgbox(im, ['Now arriving at Tosa Port.', 'Welcome to Tosa, %s!' % PLAYER], True), 'the ferry pulls in under the island; then off the boat into Tosa Port'))
    return f


# ------------------------------------------------------------------ boards
def board(name, title, frames):
    from PIL import ImageDraw, ImageFont
    fnt = ImageFont.load_default(size=22)
    small = ImageFont.load_default(size=17)
    S, cols = 3, 3
    rows = (len(frames) + cols - 1) // cols
    cw, ch = 240 * S, 160 * S
    out = Image.new('RGB', (cols * (cw + 24) + 24, 60 + rows * (ch + 56)), (28, 30, 40))
    d = ImageDraw.Draw(out)
    d.text((24, 16), title, fill=(240, 240, 240), font=fnt)
    for i, (im, cap) in enumerate(frames):
        x, y = 24 + (i % cols) * (cw + 24), 60 + (i // cols) * (ch + 56)
        out.paste(KI.up(im, S), (x, y))
        d.text((x, y + ch + 10), '%s%d  %s' % (name, i + 1, cap.replace('é', 'e')), fill=(200, 200, 210), font=small)
        im.convert('RGB').save(os.path.join(OUT, 'frames', '%s%d.png' % (name, i + 1)))
    out.save(os.path.join(OUT, name + '.png'))


def main():
    os.makedirs(os.path.join(OUT, 'frames'), exist_ok=True)
    board('A', 'A  Welcome, rewritten: the speech we have, in front of Tosa, with new words', A())
    board('B', 'B  The call (revised): black screen, Palm rings, your Seagallop boarding pass and Tosa Pass photo', B())
    board('C', 'C  The crossing: on the Seagallop-20, Palm\'s letter, Tosa coming into view', C())


if __name__ == '__main__':
    main()
