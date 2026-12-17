"""The plan's pictures: story scenes at 240 x 160 with the game's text box and font, the whole maps, and two short animations.
usage: scenes.py OUT_DIR"""
import importlib.util, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(HERE, "..", "senoko_gym"), os.path.join(HERE, "..", "tile_depth")]
from PIL import Image, ImageDraw
import ppkit as K, kit as gym, art, interior as I, exterior as E, teeter, base_art as BA, basement_board as BB
T = 16
sp = importlib.util.spec_from_file_location("gamefont", os.path.join(HERE, "../orchid_ui/gamefont.py")); font = importlib.util.module_from_spec(sp); sp.loader.exec_module(font)
BOX = Image.open(os.path.join(K.ROOT, "graphics/text_window/message_box.png")); BP = BOX.getpalette()


class Cv:
    def __init__(self, im): self.p = im.load()
    def set(self, x, y, c): self.p[x, y] = c


def box(im, text):
    """the Orchid message box, tiled the way menu.c tiles it"""
    raw = BOX.tobytes()
    def tile(slot, c, r):
        for y in range(8):
            for x in range(8):
                v = raw[(slot // 7 * 8 + y) * 56 + slot % 7 * 8 + x] & 15
                if v and c * 8 + x < 240: im.putpixel((c * 8 + x, r * 8 + y), tuple(BP[v * 3:v * 3 + 3]))
    for r in range(14, 20):
        L2, L1, M, R1, R = (1, 3, 4, 5, 6) if r == 14 else (11, 12, 13, 2, 0) if r == 19 else (7, 9, None, 8, 10)
        tile(L2, 0, r); tile(L1, 1, r); tile(R, 29, r)
        for c in range(2, 28):
            if M is None: im.paste(tuple(BP[3:6]), (c * 8, r * 8, c * 8 + 8, r * 8 + 8))
            else: tile(M, c, r)
        tile(R1, 28, r)
    for l in text.split("\n"): assert font.text_width(l) <= 216, (l, font.text_width(l))
    font.draw_text(Cv(im), 16, 121, text, tuple(BP[6:9]), tuple(BP[9:12]))
    return im


def who(im, name, facing, x, y, dx=0, dy=0):
    p = gym.person(name, facing); im.paste(p.convert("RGB"), (int(x * T + dx) + (16 - p.width) // 2, int((y + 1) * T - p.height + dy)), p.getchannel("A"))


def shot(im, cx, cy, text=None, dx=0):
    """the screen with the player at cell (cx, cy)"""
    x, y = cx * T - 112 + dx, cy * T - 72; o = Image.new("RGB", (240, 160)); o.paste(im.crop((x, y, x + 240, y + 160)), (0, 0))
    return box(o, text) if text else o


def blend(im, c, a): return Image.blend(im, Image.new("RGB", im.size, c), a)


def layout(lid): return K.draw(*K.load(lid))


def city(*people):
    im = CITY.copy()
    for p in sorted(people, key=lambda q: q[3]): who(im, *p)
    return im


CITY = layout("LAYOUT_SENOKO_CITY")
P = "brendan/walking"


def big(im, s): return im.resize((im.width * s, im.height * s), 0)


def save_gif(path, frames, ms):
    fr = [big(f, 2).quantize(96, dither=0) for f in frames]; fr[0].save(path, save_all=True, append_images=fr[1:], duration=ms, loop=0)


if __name__ == "__main__":
    out = sys.argv[1]; S = {}
    # ---- the trigger
    px, py = 30, 14
    S["01_outside"] = shot(city((P, "down", px, py)), px, py)
    S["02_blast"] = blend(shot(city((P, "down", px, py)), px, py, dx=5), (255, 255, 255), .72)
    S["03_mo"] = shot(city((P, "right", px + 1, py), ("mo", "down", px, py)), px, py, "Mo: What was THAT?!\nThat came from the plant!")
    S["04_town"] = shot(city((P, "up", 12, 18), ("woman_5", "down", 12, 17), ("boy_3", "right", 9, 18), ("scientist_2", "left", 16, 16)), 12, 18, "The ground jumped! Was that thunder?\nPlease tell me that was thunder.")
    c = layout("LAYOUT_POKEMON_CENTER_1F"); c = blend(c, (16, 16, 48), .42); who(c, "nurse", "down", 7, 2); who(c, P, "up", 7, 4); who(c, "old_man", "down", 12, 2)
    S["05_centre"] = shot(c, 7, 4, "The lights keep dipping. If the healing\nmachine stops now...")
    g = layout("LAYOUT_GATEWAY_NORTH_SOUTH"); S["06_gatehouse"] = None
    who(g, "link_receptionist", "right", 1, 5); who(g, P, "left", 3, 5); S["06_gatehouse"] = shot(g, 4, 5, "Mo ran straight past me! He said to let\nyou in and nobody else.")
    # ---- outside
    dark = E.render(False, 0, True); still = E.render(False, 0, False); E.AFTER[0] = True; done = E.render(True, 1, False); E.AFTER[0] = False
    def ext(x, y, f="down", t=None, im=dark, gfx=P, extra=()):
        q = im.copy()
        for e in extra: who(q, *e)
        who(q, gfx, f, x, y); return shot(q, x, y, t)
    S["07_forecourt"] = ext(33, 8, "down")
    S["08_switch"] = ext(27, 19, "up", "The brake is off.\nThe turbine adds 1 MW to the grid!")
    S["09_board"] = ext(37, 23, "up", "SUPPLY 1 MW   USED 0 MW\nSwitch on the South gate? (1 MW)")
    b = still.copy(); m = teeter.image(teeter.frames("may")[13], teeter.load_pal("may")).transpose(0); b.paste(m.convert("RGB"), (33 * T - 8, 57 * T - 32 - 8 + 8), m.getchannel("A")); S["10_beam"] = shot(b, 33, 56)
    S["11_station_yard"] = ext(45, 33, "up"); S["12_hall"] = ext(61, 18, "up")
    S["12b_hall_lit"] = ext(61, 18, "up", im=done)
    # ---- inside
    st = I.station(shut=("blue",)).im; who(st, P, "right", 16, 16); S["13_station"] = shot(st, 18, 16)
    m1 = I.main1(shut=("Workshop barrier", "Store barrier", "Cooling barrier")).im; who(m1, P, "up", 24, 19); S["14_hall_floor"] = shot(m1, 24, 18)
    m2 = I.main2(bridges=("North bridge",)).im; q = teeter.image(teeter.frames("brendan")[14], teeter.load_pal("brendan")).transpose(0); m2.paste(q.convert("RGB"), (31 * T - 8, 18 * T - 32), q.getchannel("A")); S["15_gantry"] = shot(m2, 31, 17)
    two = ("Timah and Faber", "Tosa Port and Moongrove"); base = I.basement(on=two).im
    def low(x, y, f, t, on=two, cx=0, cy=0, **k):
        q = I.basement(on=on, **k).im; who(q, P, f, x, y); return shot(q, x + cx, y + cy, t)
    S["16_arc"] = low(9, 48, "up", "The current is jumping the gap.\nIt needs less than 8 MW to spare.", on=(*two, "Pinestamp")[:2])
    S["17_breakers"] = low(13, 39, "up", "PINESTAMP is back on the grid!\nTo spare: 6 MW", on=(*two, "Pinestamp"))
    S["18_shelly"] = low(30, 38, "up", "Shelly: You again. Feel that hum?\nThat's every light in Tosa, with no exit.", on=tuple(BB.LINES), cy=-1)
    S["19_inka"] = low(33, 40, "up", "INKA CITY\nThe breaker clicks. Nothing happens.", on=tuple(BB.LINES), over=True, cy=-1)
    calm = I.basement(on=tuple(BB.LINES), over=True).im; who(calm, P, "up", 30, 37); who(calm, "mo", "up", 31, 37)
    S["20_after"] = shot(calm, 30, 36, "Mo: Everyone's back but Inka. And now\nthe Desalination Plant's calling.")
    for n, im in S.items(): im.save("%s/scene_%s.png" % (out, n))
    W = Image.new("RGB", (4 * 244 + 4, 6 * 164 + 4), (30, 30, 36))
    for i, im in enumerate(S.values()): W.paste(im, (4 + i % 4 * 244, 4 + i // 4 * 164))
    W.save(out + "/scenes.png")
    # ---- whole maps
    g.save(out + "/map_gatehouse.png"); E.render(False, 0, True, (33, 8, "down")).save(out + "/map_outside_before.png"); done.save(out + "/map_outside_after.png")
    I.station().im.save(out + "/map_station.png"); I.main1(shut=("Workshop barrier", "Control barrier", "Store barrier", "Cooling barrier")).im.save(out + "/map_main_1f.png"); I.main2(bridges=("North bridge",)).im.save(out + "/map_main_2f.png"); base.save(out + "/map_main_b1f.png"); I.basement(on=tuple(BB.LINES), over=True).im.save(out + "/map_main_b1f_after.png")
    # ---- the explosion, moving
    fr = [shot(city((P, "down", px, py)), px, py)] * 6
    for i in range(16):
        f = shot(city((P, "down", px, py)), px, py, dx=(6, -6)[i % 2] * (1 if i < 10 else .5) // 1 if False else int((6, -6)[i % 2] * (1 if i < 10 else .5))); a = max(0, 1 - i * .12); fr.append(blend(f, (255, 255, 255), a))
    fr += [shot(city((P, "up", px, py)), px, py)] * 4
    fr += [shot(city((P, "up", px, py), ("mo", "down", px, py - 1)), px, py)] * 2
    for k in (6, 12, 16): fr.append(shot(city((P, "right", px, py, k, 0), ("mo", "down", px, py - 1, 0, k)), px, py))
    fr += [shot(city((P, "left", px + 1, py), ("mo", "down", px, py)), px, py, "Mo: What was THAT?!\nThat came from the plant!")] * 12
    for k in range(0, 100, 10): fr.append(shot(city((P, "left", px + 1, py), ("mo", "left", px, py, -k, 0)), px, py))
    save_gif(out + "/explosion.gif", fr, 90)
    # ---- a turbine coming on
    on = [E.render(False, f, False) for f in (0, 1, 2, 3)]; fr = []
    for i in range(22):
        q = on[0 if i < 6 else (i - 6) % 4].copy(); who(q, P, "up", 27, 19); fr.append(shot(q, 27, 16))
    save_gif(out + "/turbine.gif", fr, 110)
    # ---- B1F's new pieces, first pass beside second
    g = K.tile_img("ChanguBase", 512); im = Image.new("RGB", (368, 264))
    for y in range(0, 264, 16):
        for x in range(0, 368, 16): im.paste(g, (x, y))
    for k, (h, a, b, t) in enumerate(((BA.housing_v1(), BA.arc_v1(), BA.arc_v1(False), BA.trunk_v1), (BA.housing_v2(), BA.arc_v2(), BA.arc_v2(False), BA.trunk_v2))):
        y = k * 132; art.lay(im, h, 4, y + 4); art.lay(im, a, 160, y + 12); art.lay(im, b, 222, y + 8)
        if k: art.lay(im, BA.arc_v2(live=False), 160, y + 70)
        for j, c in enumerate(("hot", "live", "dead")):
            for i, q in enumerate(("ew", "ew", "ew", "ew", "sw")): art.lay(im, t(q, c, **({"clamp": i == 1} if k else {})), 260 + i * 16, y + 8 + j * 36)
            art.lay(im, t("ns", c), 324, y + 24 + j * 36)
    big(im, 3).save(out + "/two_passes_basement.png")
    # ---- the outdoor detailing pass: first pass beside second, on their own ground
    import yard_art as Y
    tar, grass, sea, quay = K.tile_img("ChanguAirport", 577), K.tile_img("TosaPort", 1), K.tile_img("TosaPort", 368), K.tile_img("TosaPort", 963)
    im = Image.new("RGB", (368, 144))
    for y in range(0, 144, 16):
        for x in range(0, 368, 16): im.paste(tar, (x, y))
    for k in (0, 1):
        y = 8 + k * 72; T2 = art.transformer_v2()
        for i, q in enumerate("ew"): art.lay(im, (Y.pipe_end_v1, Y.pipe_end_v2)[k](q), 8 + i * 48, y + 16); art.lay(im, (art.pipe_v1("h") if not k else art.pipe_v2("h")), 24 + i * 16, y + 16)
        for i, q in enumerate("we"): art.lay(im, (Y.landing_v1, Y.landing_v2)[k](q), 120 + i * 32 - 0, y + 16) if q == "w" else art.lay(im, (Y.landing_v1, Y.landing_v2)[k](q), 88, y + 16)
        art.lay(im, art.beam_v1("h") if not k else art.beam_v2("h"), 104, y + 16)
        for x in (160, 224): art.lay(im, T2, x, y)
        art.lay(im, (Y.wires_v1, Y.wires_v2)[k](), 195, y); art.lay(im, (Y.scorch_v1, Y.scorch_v2)[k](), 284, y + 8); art.lay(im, (Y.sign_v1, Y.sign_v2)[k](), 348, y + 40)
        for i, q in enumerate(((Y.anemometer_v1, Y.vane_v1), (Y.anemometer_v2, Y.vane_v2))[k]): art.lay(im, q(), 8 + i * 24, y + 34)
    big(im, 3).save(out + "/two_passes_yard.png")
