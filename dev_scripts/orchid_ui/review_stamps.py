"""Design-review page: Pokétopia Pass, symbols -> passport stamps. usage: review_stamps.py MOCK_DIR OUT_DIR
MOCK_DIR = output of mock_stamps.py. Writes OUT_DIR/index.html and copies the mockups beside it (publish the folder)."""
import os
import shutil
import sys

MOCK, OUT = sys.argv[1], sys.argv[2]


def fig(name, title, desc):
    return (f'<figure class="card"><div class="mat"><img class="shot" src="{name}" alt="{title}" loading="lazy"></div>'
            f'<figcaption><b>{title}</b><span>{desc}</span></figcaption></figure>')


SHEET = [
    ("stamp_sheet.png", "Six stamps, two looks (3×)",
     "Each facility gets its own stamp shape, the way each country has its own border stamp: Spire peaked like a "
     "tower, Club a double circle, Garden scalloped like a flower, Market a ticket with notched corners, Factory an "
     "octagon, Dungeon a doorway arch. Every stamp has a double ink rule, the pictogram and the short name. The ink "
     "wears a little: a lighter tone and a few dropped pixels on the rules, never on the name. Rows: look A silver, "
     "A gold (gold foil seal), look B silver (slate ink), B gold (gold ink + star rule), unearned."),
]
LOOK_A = [
    ("A_stamps_spire.png", "A · STAMPS, hovering a gold stamp",
     "The coin boxes are gone: earned stamps sit straight on the page, each nudged a pixel off-centre so they look "
     "hand-stamped. The gold seal overlaps the stamp's top-right corner. Right page: the stamp, its name, how to get "
     "the stamp and the seal, and the Brain."),
    ("A_stamps_club.png", "A · hovering a silver stamp",
     "Silver = the ink stamp alone. The seal row is faint until you win a rematch."),
    ("A_stamps_garden.png", "A · hovering an unearned space",
     "A faint dashed outline of that facility's stamp shape, so you can see what's left to collect. The name stays ???."),
    ("A_stamps_fresh.png", "A · a new pass", "Six faint outlines."),
    ("A_map_spire.png", "A · MAP details",
     "The two coins in the facility details become a small stamp (no name) and the gold seal, faint until earned."),
    ("A_new_stamp_x3.gif", "A · a new stamp (3×)",
     "The first time you open STAMPS after earning one, it comes down onto the page (large and pale, then it lands with "
     "a 1 px jolt and a thud); a new gold seal then appears on its corner."),
]
LOOK_B = [
    ("B_stamps_spire.png", "B · gold stamp",
     "Silver stamps in slate ink, gold stamps re-inked in gold with dots between the rules. No separate seal."),
    ("B_stamps_club.png", "B · silver stamp", "All silver stamps share one ink, so shape is the only difference."),
    ("B_map_spire.png", "B · MAP details", "A slate stamp and a gold stamp, faint until earned."),
]
QUESTIONS = [
    ("Call them stamps",
     "<b>Recommendation: yes.</b> The book is a passport and the tab icon is already a rubber stamp. Tab and header "
     "read STAMPS, and the six become Summit, Groove, Bloom, Spice, Knowledge and Brave Stamp. The PASS page count "
     "(n/12) stays: a stamp counts 1 and a gold seal counts 1 more. The flags keep their vanilla names "
     "(FLAG_SYS_*_SYMBOL); nobody sees them."),
    ("Look",
     "<b>Recommendation: A.</b> Each facility has its own ink as well as its own shape, so the page reads at a glance "
     "and looks like a well-travelled passport. Gold is a foil seal on top, which is how a real document is "
     "endorsed, and it shines next to flat ink. In B all silver stamps share one slate ink and gold has to recolour the "
     "whole stamp."),
    ("Silver and gold wording",
     "<b>Recommendation:</b> \"stamp\" and \"gold seal\" (rows: Beat the Brain → stamp, Win a rematch → gold seal). "
     "With B it would be \"silver stamp\" and \"gold stamp\"."),
    ("Unearned spaces",
     "<b>Recommendation:</b> a faint dashed outline of the facility's stamp shape and name, as shown, instead of the "
     "dashed boxes."),
    ("Hover",
     "<b>Recommendation:</b> drop the hover pop on stamps. Scaling 1 px ink rules by 1.1–1.25 makes them uneven, "
     "so the gold brackets alone mark the cursor."),
    ("New stamp moment",
     "<b>Recommendation: yes.</b> Stamp it onto the page the first time you open STAMPS after earning it. It needs "
     "to remember which stamps and seals you have seen: 12 bits in one var, no save-block change. "
     "The battle-facilities work could also open the pass straight to STAMPS after a Brain win, later."),
    ("Facility dialogue",
     "The vanilla Frontier text says \"Symbol\" (\"…the Tactics Symbol!\"). The facilities are being built on the "
     "battle-facilities branch, so their dialogue should say stamp and gold seal too. I'll leave that session a note "
     "once you pick."),
]
NOTES = [
    "Tried: tilting each stamp ±4° like a real hand stamp. At GBA scale it breaks the pictogram and the name into "
    "stair-steps, so the stamps stay upright and are nudged a pixel instead.",
    "Build: on the STAMPS spread the six stamps are drawn into BG1, which that spread doesn't use, with one ink "
    "palette: 6 inks × 2 tones + 3 seal tones fits 16 colours. Seals are small OBJs. The new-stamp moment is a "
    "single affine OBJ for the stamp that lands. The book, MAP and PASS spreads don't change.",
]


def main():
    os.makedirs(OUT, exist_ok=True)
    for name, *_ in SHEET + LOOK_A + LOOK_B:
        shutil.copy(os.path.join(MOCK, name), os.path.join(OUT, name))
    grid = lambda items: '<div class="grid">' + "".join(fig(*i) for i in items) + "</div>"
    html = f"""<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Pokétopia Pass Stamps</title>
<meta name="claude:search" content="Design review for a Game Boy Advance ROM hack: the facility symbols in a passport-style pass become ink passport stamps. Pixel-art mockups at 3x compare two looks, coloured inks with a gold foil seal or slate and gold inks, plus an animated new-stamp moment, followed by numbered questions with recommendations.">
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
<header><h1>Pokétopia Pass · stamps</h1>
<p>Should the facility symbols become passport stamps? Yes, I'd recommend it: the pass is already a passport.
Below are two looks for the six stamps on the STAMPS spread and in the MAP details. Only those pages change;
the book, PASS and MAP spreads stay as built. Mockups are 240×160 at 3× with ROM fonts; the save data is a
sample (Spire gold, Club and Market silver).</p></header>
<section><h2>The stamps</h2>{grid(SHEET)}</section>
<section><h2>Look A · facility inks + gold seal (recommended)</h2>{grid(LOOK_A)}</section>
<section><h2>Look B · slate and gold inks</h2>{grid(LOOK_B)}</section>
<section><h2>Notes</h2><ul>{"".join(f"<li>{n}</li>" for n in NOTES)}</ul></section>
<section><h2>Questions</h2><p>Each has a recommendation; "use your suggestions" accepts them all.</p>
<ol>{"".join(f"<li><b>{t}.</b> {d}</li>" for t, d in QUESTIONS)}</ol></section>
</main></body></html>
"""
    open(os.path.join(OUT, "index.html"), "w").write(html)


if __name__ == "__main__":
    main()
