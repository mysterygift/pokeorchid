"""Phase 12's mockup sheets: the last three buildings on the map, and a day at the show ring.
usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/mock_phase12.py [map] [show]   -> mockups/phase12_*.png, touches nothing else"""
from mock_phase10 import *                                                  # noqa: F401,F403
import install_shows as IS
import install_ranch as I
from world import tsio


class Laid(RM.RanchWorld):
    """the map just as it would be installed, with people on it"""
    def __init__(self, t, g):
        super().__init__(t); self.g = {c: e & 1023 for c, e in g.items()}


def sheet_map(t):
    full = IS.lay(); ims = []
    for cap, on in (("After phase 10", (1, 1, 1, 0, 0, 0)), ("The milking shed, the big barn and the show ring", (1,) * 6)):
        ims.append((cap, I.picture(IS.built(full, *on), tsio.Pair("primary/general", "secondary/" + I.REL))))
    w, h = ims[0][1].size; o = Image.new("RGB", (2 * w + 48, h + 110), BG); d = ImageDraw.Draw(o)
    d.text((16, 10), "The last three buildings: the milking shed (¥8,000), the big barn (¥15,000) and the show ring (¥15,000)", font=F_(22), fill=HEAD)
    d.text((16, 42), "Where the farmyard you picked has them. Every tile is already in the ranch's set, and nothing changes at the ranch's east edge.", font=F_(13), fill=SUB)
    for i, (c, im) in enumerate(ims):
        d.text((16 + i * (w + 16), 66), c, font=F_(16), fill=CAP); o.paste(im, (16 + i * (w + 16), 94))
    o.save(os.path.join(Wd.OUT, "phase12_1_map.png")); print("phase12_1_map.png", o.size)


JUDGE, LINE = (24, 36), ((18, 34), (20, 34), (25, 34), (27, 34))


def ring(t, text, line=(), me=(23, 36), face="right", judge="left", ask=False, more=True, emote=None):
    w = Laid(t, IS.lay())
    for (n, x, y) in (("woman_2", 17, 32), ("little_boy", 19, 32), ("old_man_1", 26, 32), ("girl_3", 28, 32)):
        w.who(n, x, y, "down")
    w.who("contest_judge", *JUDGE, judge); w.player(*me, face)
    for n, c in zip(line, LINE):
        w.mon(n, *c, "down")
    if emote is not None:
        w.emote("exclamation" if os.path.exists(os.path.join(ROOT, "graphics/field_effects/pics/emotion_exclamation.png")) else "heart", *LINE[emote])
    o = screen(w.draw(), *me); say(o, text, more)
    if ask:
        X.yes_no(o)
    return o


def choose_show():
    s = Screen("FOR THE SHOW", "", "heart")
    rows = (("SPARK", "ponyta", 4, "Ready", GREEN[0]), ("BLUEBELL", "wooloo", 3, "Not brushed", GOLD[0]), ("DAISY", "miltank", 4, "Hungry", RED[0]), ("PIP", "wooloo", 4, "Too young", RED[0]))
    for r, (n, m, st, t, c) in enumerate(rows):
        y = 20 + 23 * r; sel = r == 0; sh = SELECT_DARK if sel else PANEL_SHADE
        s.pill(8, y, 224, 21, sel); row_mon(s, m, 22, y + 19); s.text(40, y + 2, n, INK, sh); stars(s, 96, y + 6, st); s.text(226, y + 2, t, c, sh, right=True)
    s.tray(None, "Fed, brushed and ready. It looks very\npleased with itself.", [("A", "This one"), ("B", "Back")], "Ponyta, Lv 24, female"); return s.done()


def sheet_show(t):
    four = ("miltank", "ponyta", "tauros", "mudbray")
    board("phase12_2_show.png", "A day at the show", "Every fourth market day there's a show, always a week away from the harvest festival. One entry each. The judge marks stars, how well it knows you, and whether it's been brushed today",
          [("1  The judge and the visitors are only there on the day", ring(t, "Welcome to the Pinestamp Show! Have\nyou got somebody to enter?", ask=True, more=False)),
           ("2  Who to enter, and why not the others", choose_show()),
           ("3  Three others turn up to beat you", ring(t, "A big hand for SPARK, from Pinestamp\nRanch!", four, judge="up", face="up")),
           ("4  What the judge made of yours", ring(t, "Four stars, if I'm any judge. And I am.\nIt clearly adores you, too.", four, judge="up", face="up")),
           ("5  Third, second, then first", ring(t, "And first prize goes to… SPARK!", four, judge="up", face="up", emote=1)),
           ("6  ¥8,000, ¥4,000, ¥2,000 or ¥500", ring(t, "BRENDAN won ¥8,000!", more=False))], cols=3, scale=2)


if __name__ == "__main__":
    want = sys.argv[1:] or ["map", "show"]; T_ = RM.Ranch()
    if "map" in want:
        sheet_map(T_)
    if "show" in want:
        sheet_show(T_)
