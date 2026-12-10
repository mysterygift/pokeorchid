"""Design-review page: Pokétopia Pass round 1. usage: review_pass.py MOCK_DIR OUT_DIR
Writes OUT_DIR/index.html and copies the mockups beside it (publish the folder)."""
import os
import shutil
import sys

MOCK, OUT = sys.argv[1], sys.argv[2]


def fig(name, title, desc):
    return (f'<figure class="card"><div class="mat"><img class="shot" src="{name}" alt="{title}" loading="lazy"></div>'
            f'<figcaption><b>{title}</b><span>{desc}</span></figcaption></figure>')


MOTION = [
    ("pass_motion.gif", "The whole flow (2×)",
     "Open from the start menu, turn to MAP, hop between places, turn to SYMBOLS, hover the stamps, turn back with L, "
     "close with B."),
    ("open_x3.gif", "Opening (3×)",
     "The closed pass zooms in at the centre with a small overshoot, slides right onto the spine, and the cover swings "
     "open to the left. Mid-swing the front darkens and swaps to the inside of the cover at the fold. The index tabs "
     "slide out and the page content fades in from paper."),
    ("turn_x3.gif", "Page turn + symbol hover (3×)",
     "R: the page content fades to paper (4 frames), a blank leaf flips over the spine (14 frames, darker as it stands "
     "up, slightly taller mid-flip for perspective), then the new spread fades in (4 frames). On SYMBOLS the gold "
     "brackets glide to the next stamp and the symbol pops (1.0 → 1.25 → 1.1)."),
    ("motion_stills.png", "Key frames", "Zoom, slide, swing, inside cover, leaf lifting, leaf landing."),
]
SCREENS = [
    ("01_start_menu.png", "Start menu: new PASS entry",
     "Shown only with FLAG_SYS_FRONTIER_PASS. A passport icon in the menu-icon palette, between PLAYER and SAVE. With "
     "9 rows the banner pitch drops from 18 to 17 px so it still fits the screen."),
    ("10_cover.png", "Cover",
     "Teal leather, gold foil border, crest (sun over waves, palm frond), e-passport chip mark, TOSA."),
    ("02_pass.png", "PASS: inner cover + data page",
     "Left: perforated serial, crest, admits line. Right: passport photo (the trainer front pic, cropped to head and "
     "chest), name in your name colour, ID No., BP, symbols earned (out of 12), a machine-readable zone. The gold "
     "Trainer Card pill is the page's only target: A opens the Orchid trainer card."),
    ("09_pass_female.png", "Data page, female player", "Photo and name colour follow the save; 0 BP."),
    ("03_map_spire.png", "MAP: hovering a facility",
     "A printed tourist map of Pokétopia. Facilities are colour tiles with their pictogram, places are grey discs; the "
     "gold ring is the region map's cursor. Right page: name, three lines, the silver and gold symbols, and the Brain."),
    ("04_map_gate.png", "MAP: hovering a place",
     "Your head marks where you are. Stations get the Tosa Rail pill."),
    ("05_map_market.png", "MAP: the Battle Market (off the island)",
     "The Market is held elsewhere, so it sits on the map edge by the rail line with a red chevron pointing off the "
     "island."),
    ("06_symbols_spire.png", "SYMBOLS: earned",
     "Six stamp spaces. Earned ones are stamped in teal with the silver or gold symbol. Right page: the symbol on a "
     "rosette, its name, how to earn each metal, and the Brain."),
    ("07_symbols_garden.png", "SYMBOLS: not yet earned",
     "A dashed space with the pictogram printed faintly; the symbol's name stays ??? until you earn it."),
    ("08_symbols_fresh.png", "SYMBOLS: new save", "Nothing earned yet."),
]
DONE = [
    "<b>Records removed</b> (your note): no RECORDS tab and no best streaks on the map page. Records stay in the "
    "Record Hall. The pass has three tabs: PASS, MAP, SYMBOLS.",
    "<b>Battle Garden Brain = Orchid Queen</b> (your note).",
]
QUESTIONS = [
    ("Start-menu entry",
     "PASS sits between PLAYER and SAVE; the banner pitch is 17 px only when there are 9 rows. PLAYER goes back to "
     "always opening the Trainer Card (vanilla swapped it for the Frontier Pass). <b>Recommendation:</b> as shown."),
    ("Book colour",
     "The pass is an object, like the Rotom Phone, so it is always teal leather with gold foil, and it ignores gender "
     "and the FRAME option. Any popup on top of it follows FRAME. <b>Recommendation:</b> teal."),
    ("Controls",
     "L / R turn the page (the gold tab moves with it), the D-pad hops between targets, A acts, B closes the book. "
     "<b>Recommendation:</b> the first open in a session starts on PASS; after that it reopens on the last page."),
    ("Battle Video",
     "Vanilla's pass was the only place to watch your saved Battle Video. It went with the records. "
     "<b>Recommendation:</b> leave it off the pass. If the facilities still save battles, the Record Hall can play it."),
    ("Symbol names",
     "Summit (Spire), Groove (Club), Bloom (Garden), Spice (Market), Knowledge (Factory, kept), Brave (Dungeon, kept "
     "from the Pyramid). The spare Dome slot stays hidden. <b>Recommendation:</b> these names."),
    ("Battle Market location",
     "Shown as an edge marker and described as the food market in Bura City (TODO.md: Bura has a great food hall). "
     "<b>Recommendation:</b> Bura City; tell me if it is somewhere else."),
    ("Map layout",
     "The island shape and where things sit are my placeholders: Gate (station) in the north, the Battle Park's five "
     "facilities around a plaza, Corral City and the Marina in the south-east, the Night Safari in the south-west "
     "woods. <b>Recommendation:</b> keep this until the real Battle Park maps exist, then redraw it to match."),
    ("Your head on the map",
     "<b>Recommendation:</b> shown only on Pokétopia, on the place you are in (inside a facility = that facility). "
     "Elsewhere the map shows no head."),
    ("Cursors",
     "Map: the gold ring (bobs 1 px). Symbols: gold corner brackets plus the affine pop. Buttons: the gold pill. "
     "<b>Recommendation:</b> as shown. None uses a ▶."),
    ("Page-turn leaf",
     "The leaf is a blank page and the content fades out before it lifts and back in after it lands. Drawing the real "
     "page on the leaf would need about 320 more OBJ tiles plus the text. <b>Recommendation:</b> a blank leaf."),
    ("Trainer Card round trip",
     "<b>Recommendation:</b> A fades to the Orchid trainer card (it keeps its own flip). B comes back to the open pass "
     "on the PASS page with no opening animation."),
    ("Locked info",
     "<b>Recommendation:</b> every facility, place and Brain is shown from the start (it's a guide), and only the "
     "symbol names are ??? until earned. Brain names other than the Orchid Queen are placeholders until the story "
     "pass."),
]


def main():
    os.makedirs(OUT, exist_ok=True)
    for name, *_ in MOTION + SCREENS:
        shutil.copy(os.path.join(MOCK, name), os.path.join(OUT, name))
    grid = lambda items: '<div class="grid">' + "".join(fig(*i) for i in items) + "</div>"
    html = f"""<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Pokétopia Pass Review</title>
<meta name="claude:search" content="Design review of the Pokétopia Pass, a passport-style book screen for a Game Boy Advance ROM hack that replaces the Frontier Pass. Pixel-art mockups at 3x and animated GIFs show the cover opening, page turns, a resort island map and facility symbol stamps, followed by numbered open questions with recommendations.">
<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Silkscreen&family=Inter:wght@400;600&display=swap">
<style>
/* VOICE: a studio design review, calm. IDEA: plates in a passport. PICTURE: the mockups themselves.
   COLOUR: passport teal + foil gold on paper. TYPE: Silkscreen headings, Inter body. LAYOUT: one column of plates. */
:root {{ color-scheme: light dark; --bg: light-dark(#f3efe2, #10191c); --fg: light-dark(#1f2b2e, #e8efee);
  --muted: light-dark(#5c6a6c, #9fb2b3); --plate: #121a1d; --accent: light-dark(#1d7380, #6cc3c6); --gold: #d8a530;
  --display: "Silkscreen", "Courier New", monospace; --body: "Inter", system-ui, sans-serif; }}
:root[data-theme=light] {{ color-scheme: light }} :root[data-theme=dark] {{ color-scheme: dark }}
* {{ box-sizing: border-box; min-width: 0 }}
body {{ margin: 0; background: var(--bg); color: var(--fg); font: 16px/1.55 var(--body); overflow-x: clip }}
main {{ max-width: 1160px; margin: 0 auto; padding: 32px max(16px, 4vw) 64px; display: grid; gap: 44px }}
h1, h2 {{ font-family: var(--display); font-weight: 400; margin: 0; text-wrap: balance; line-height: 1.1 }}
h1 {{ font-size: clamp(26px, 4vw, 36px) }} h2 {{ font-size: 20px; color: var(--accent) }}
header p, section > p {{ color: var(--muted); max-width: 70ch; margin: 10px 0 0 }}
header {{ border-left: 6px solid var(--gold); padding-left: 16px }}
section {{ display: grid; gap: 16px }}
.grid {{ display: grid; grid-template-columns: repeat(auto-fit, minmax(min(100%, 460px), 1fr)); gap: 24px }}
.card {{ margin: 0; display: grid; gap: 10px; align-content: start }}
.mat {{ background: var(--plate); border-radius: 6px; padding: 10px }}
.shot {{ display: block; width: 100%; height: auto; image-rendering: pixelated }}
figcaption {{ display: grid; gap: 2px }} figcaption span {{ color: var(--muted); font-size: 15px }}
ol, ul {{ margin: 0; padding-left: 1.4em; display: grid; gap: 12px; max-width: 82ch }}
li::marker {{ color: var(--accent); font-weight: 600 }}
</style></head><body>
<main>
<header><h1>Pokétopia Pass · round 1</h1>
<p>A passport that replaces the Frontier Pass. It is enabled by the same flag (FLAG_SYS_FRONTIER_PASS) and opened from
a new PASS entry in the start menu. Three index tabs: PASS (your data page and the Trainer Card), MAP (Pokétopia)
and SYMBOLS (silver / gold stamps). Mockups are 240×160 at 3× in the Orchid kit, with ROM fonts and real palette
limits; the save data is a sample.</p></header>
<section><h2>Changes from your notes</h2><ul>{"".join(f"<li>{d}</li>" for d in DONE)}</ul></section>
<section><h2>Motion</h2>{grid(MOTION)}</section>
<section><h2>Screens</h2>{grid(SCREENS)}</section>
<section><h2>How it would be built</h2><ul>
<li>BG3 grid · BG2 the book (cover, pages, gutter, security print) · BG1 the spread's art (map, photo frame, stamp
spaces) · BG0 text. BG1/BG0 and the content sprites use their own palettes, so a page turn just fades those to paper,
swaps the spread while it is invisible, and fades back.</li>
<li>The cover and the leaf are 2×3 OBJs sharing one affine matrix, pivoted on the spine; the photo is the trainer
front-pic OBJ behind BG1, showing through a hole in the page art.</li>
<li>No new save data: symbols come from FLAG_SYS_&lt;FACILITY&gt;_SILVER/GOLD (the Orchid aliases), BP from the frontier
save block.</li></ul></section>
<section><h2>Open questions</h2><p>Each has a recommendation; "use your suggestions" accepts them all.</p>
<ol>{"".join(f"<li><b>{t}.</b> {d}</li>" for t, d in QUESTIONS)}</ol></section>
</main></body></html>
"""
    open(os.path.join(OUT, "index.html"), "w").write(html)


if __name__ == "__main__":
    main()
