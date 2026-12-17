"""The review page: every mockup in story order, in one file that carries its own pictures. usage: page.py OUT.html"""
import base64
import io
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__)) + "/mockups/"


def uri(im):
    b = io.BytesIO()
    im.convert("RGB").quantize(256).save(b, "PNG", optimize=True)
    return "data:image/png;base64," + base64.b64encode(b.getvalue()).decode()


def sheet(n):
    return uri(Image.open(HERE + [f for f in sorted(os.listdir(HERE)) if f.startswith(n)][0]))


def plain(n):
    """the map alone, without the sheet's heading"""
    im = Image.open(HERE + [f for f in sorted(os.listdir(HERE)) if f.startswith(n)][0]).convert("RGB")
    return uri(im.crop((14, 100, 14 + 46 * 32, 100 + 42 * 32)).resize((46 * 16, 42 * 16), 0))


def fig(n, alt, cap):
    return '<figure><button class="pic" aria-label="Enlarge: %s"><img src="%s" alt="%s"></button><figcaption>%s</figcaption></figure>' % (alt, sheet(n), alt, cap)


SECTIONS = [
    ("rebuilt", "The rebuilt plant", """<p><b>New, and waiting for you to pick.</b> Once Courtney is beaten on Kantu Peak, the plant is rebuilt here. It works by reverse osmosis: pumps push sea water through membranes, so there are no chimneys, boilers or fuel. The power comes from Senoko's turbines. None of this is in the game yet.</p>
<p>All three looks keep the same gate, road, pipes and front door. <b>I'd pick C.</b> The plant is rebuilt here to protect the Reserve, and C is the look that shows it.</p>
<p>From the door they look the same, because only the middle block fits on the screen. The membranes come into view a few steps to either side, and the roof needs the camera to move up over it, as it does at the gate now.</p>""",
     [("25", "The rebuilt plant with two blue halls", "A. The same building, without the chimneys. The boiler house comes back as a second blue hall, with two fresh-water tanks on top."),
      ("26", "The rebuilt plant with glass along the whole front", "B. All glass. The racks of membranes are the front of the building."),
      ("27", "The rebuilt plant with trees and flowers on the roof", "C. A garden on the roof. The glass is lower, and everything above it is planted."),
      ("28", "Nine game-size screens, three for each look", "What the player sees: a few steps left of the door, at the door, and when the camera looks at the roof."),
      ("29", "The site with a crane, steel frames and a half-finished hall", "The building work, between the crater and the new plant. The barriers stop the player at the front."),
      ("30", "A hall with sea water on the left, racks in the middle and fresh water on the right", "Inside, if you'd like the player to visit. It would add people explaining the membranes, a first glass of the new water, and an item. The story works without it."),
      ("31", "The new outdoor tiles in three passes", "The new outdoor tiles, in three passes. The third brings them closer to vanilla Emerald."),
      ("32", "The new indoor tiles in three passes", "The new indoor tiles, in three passes."),
      ("33", "Each new tile beside the nearest vanilla Emerald tile", "Each new piece beside the nearest one in vanilla Emerald. The crane, the pump and the roof bushes now use vanilla's own pieces.")]),
    ("redraw", "Tiles already in the game", """<p><b>Also waiting for you.</b> I set every new tile already on dev beside vanilla Emerald's. They've all had their perspective and shading pass, but a good many have outlines that are too pale and too much fine detail.</p>
<p>The rubble and the hand wheels stood out most. The giant boiler, the sign and the furnace windows hold up, so they're unchanged. <b>These are mockups: nothing in the game has changed.</b></p>""",
     [("35", "The plant, crater and valve hall before and after", "The plant, the crater and the valve hall: as they are now, and redrawn."),
      ("34", "Each tile on dev beside its redrawn version and vanilla's", "Each piece: as it is now, redrawn, and the nearest one in vanilla Emerald.")]),
    ("game", "In the game", """<p><b>It's built, and on dev.</b> You can play it from the shut road in Inka City to the crater.</p>
<p>Until the Power Plant's own scripts are finished, start it from the debug menu: in Flags &amp; Vars, switch on "Power Plant won", then go to Inka City. "Desal. Plant gone" skips to the end of the story, or sets it back to the start.</p>
<p>The battles work, but I tested them with the Pokémon's HP changed by hand. How hard they are is for you to judge.</p>""",
     [("24", "Nine screens from the emulator", "Screens from the emulator: the map preview, the front door, the salt trap, the open shutter, the battle, Boiler 2, the steam, the Teleport and the crater.")]),
    ("way", "Getting there", """<p>Mo's phone rings after the Power Plant: the Desalination Plant by Inka City has stopped answering. The player takes <b>the train from Senoko to Inka</b>. The script opens the station, so it works even if they've never been.</p>
<p>Until then, the street east is shut by road works. The workmen are Torrent.</p>""",
     [("01", "Inka City's east side, three states", "Inka's top street today, shut, and open. 30 squares change."),
      ("02", "The coast road", "The coast road, 72 x 40. Down to the beach, along it, then inland. Past the pipes is beach that only Surf reaches."),
      ("03", "The coast road and the plant joined", "How the road and the plant join."),
      ("23", "The road barrier running north to south", "The road barrier, now with a version that runs north to south. The game uses the third one: the first board on the second one's feet.")]),
    ("dark", "Inka City in the dark", """<p>Every other town gets its lights back after the Power Plant. <b>Inka doesn't, until this event is over.</b> Torrent is using all its power to heat the boilers.</p>
<p>The Gym is shut. Frea is in the cold store next to the Pokémon Centre, with her whole team keeping Tosa's food cold. She's also noticed that the road works had no permit. The lights flicker back on the first time you return from the plant.</p>""",
     [("18", "Inka City at night, lit and dark, and by day", "The same map with no new tiles. Only the window colours change."),
      ("19", "The cold store", "The cold store behind the door that has never opened. Every tile is already in the game."),
      ("20", "Inka City in four screens", "The shut Gym, Frea, and the lights coming back.")]),
    ("plant", "The plant, before and after", """<p><b>The plant is now one huge building with a small forecourt.</b> It fills the map from fence to fence and its roofs run off the top, so you only ever see the front. Boilers are on the left, the way in is in the middle, and the sea water goes in on the right.</p>
<p>The after map keeps its crater, 30 x 19 squares of the game's own cliffs, now exactly where the building stood. The two basins were inside it, and a stump of the front wall is left at each end.</p>
<p>The player's screen never reaches the roofs, so the camera pans up the front once, when Haru speaks at the gate.</p>""",
     [("04", "The plant before", "Before. There is one door in, and no way round the sides."),
      ("21", "Walking up to the plant in three screens", "What the player sees on the way in, at the game's own screen size."),
      ("05", "The plant after", "After."),
      ("06", "Outdoor tiles in two passes", "The outdoor tiles I drew, first pass and second: stacks, pipes, sign, furnace windows, wall stumps and rubble.")]),
    ("inside", "Filter hall and valve hall", """<p>The puzzle is six valves. Turning one bends the water the other way. Torrent has sent the sea straight out of the outfall. It has to go <b>through the filters first, then to Boiler 1</b>, because salt water would wreck the boiler.</p>
<p>Channels with water in them can't be crossed. Dry ones can, at the yellow and black steps. So every turn opens one way and shuts another.</p>
<dl><div><dt>8</dt><dd>turns at the fewest</dd></div><div><dt>562</dt><dd>states a player can reach, all checked</dd></div><div><dt>0</dt><dd>states with no way to finish or leave</dd></div></dl>""",
     [("07", "Filter hall", "The filter hall, where you come in. The holding tanks are gone. The filters are now the old Aqua Hideout's pressure vessels."),
      ("08", "Valve hall at the start", "The valve hall as you find it."),
      ("09", "Valve hall solved", "Solved. Boiler 1 has clean water and the door is open."),
      ("10", "The path of the water", "The water's path, drawn over for this sheet only."),
      ("11", "The solution turn by turn", "One way through, turn by turn."),
      ("12", "Valve hall in two passes", "The room with the first-pass tiles, then the second."),
      ("13", "New indoor tiles close up", "The new pieces close up.")]),
    ("end", "The battle and the explosion", """<p>You and Haru fight Matt and Courtney. You solved the puzzle, and it did work: Boiler 1 is cold. But the board in the valve hall said <b>"Boiler 2: out of service"</b>, and Torrent lit that one too.</p>
<p>There's one more clue: Boiler 1 is cold, and Inka's lights are still off.</p>
<p>So the player's work still counts. One boiler goes up instead of two, everybody gets out, and Inka City is still standing. Matt leaves through the outfall the player has just drained for him.</p>
<p><b>The boiler hall has been rebuilt for this.</b> You walk up between a full basin and a dry one, then climb to a platform with a giant boiler on each side. It's quiet and cold until the battle ends. Then Boiler 2 blazes up and the whole room turns red.</p>""",
     [("14", "The boiler hall in three states", "The same map three times: walking in, after the battle, and the last few seconds. Only the light, steam and rubble change."),
      ("22", "The new boiler in two passes", "The big boiler is the one new piece, drawn from the hideout's smaller one. The fire lights by palette alone."),
      ("17", "The ending in nine screens", "The ending, screen by screen.")]),
    ("courtney", "Courtney", """<p>The game has no picture of Courtney, so this starts from the Magma grunt, who has the same hood. <b>You picked B</b>, with the wave badge and the cape, so that's the one in the battle screen now.</p>""",
     [("15", "Courtney's battle picture", "The battle picture, before and after, beside Matt's."),
      ("16", "Courtney's walking sprite", "The walking sprite, before and after.")]),
]

CSS = """:root{color-scheme:light dark;--bg:light-dark(#fff,#15182b);--ink:light-dark(#1d2036,#eceefa);--dim:light-dark(#555a78,#a9afd0);--sea:#2f3f9e;--sand:light-dark(#f0dfa6,#3d3526);--rock:light-dark(#8a4b45,#e0a595)}
:root[data-theme=light]{color-scheme:light}:root[data-theme=dark]{color-scheme:dark}
*{box-sizing:border-box;min-width:0}
html{scroll-padding-top:64px}
body{margin:0;background:var(--bg);color:var(--ink);font:17px/1.55 "Nunito Sans",system-ui,sans-serif;overflow-x:clip}
h1,h2,dt{font-family:"Pixelify Sans","Nunito Sans",sans-serif;font-weight:600;line-height:1.05;margin:0}
h1{font-size:clamp(34px,5vw,52px)}h2{font-size:clamp(28px,4vw,38px)}
p{max-width:66ch;margin:14px 0 0}
.band{padding:clamp(28px,4vw,60px) max(5vw,16px)}.band>*{max-width:1240px;margin-inline:auto}
header{background:var(--sea);color:#fff}
header>div{display:grid;grid-template-columns:minmax(0,5fr) minmax(0,6fr);gap:clamp(20px,4vw,56px);align-items:center}
.ba{position:relative;line-height:0}.ba img{width:100%;image-rendering:pixelated}.ba img+img{position:absolute;inset:0;clip-path:inset(0 0 0 var(--x,50%))}
.ba i{position:absolute;top:0;bottom:0;left:var(--x,50%);width:4px;margin-left:-2px;background:#fff}
.slide{display:flex;gap:12px;align-items:center;font-size:15px;margin-top:8px}.slide input{flex:1;height:44px;accent-color:#f0dfa6}
nav{display:flex;gap:4px;overflow-x:auto;background:var(--bg);padding:6px max(5vw,16px);position:sticky;top:0;z-index:2;border-bottom:1px solid color-mix(in srgb,var(--ink) 18%,transparent)}
nav a{flex:none;color:var(--ink);padding:10px 12px;text-decoration:none;font-weight:600;font-size:15px}nav a:hover{text-decoration:underline}
.sand{background:var(--sand)}
.pics{display:grid;gap:28px;margin-top:26px}
figure{margin:0}.pic{display:block;width:100%;padding:0;border:0;background:#20202c;cursor:zoom-in;overflow:auto;text-align:left}
.pic img{display:block;max-width:100%;margin:auto}.pic.big{cursor:zoom-out}.pic.big img{max-width:none;margin:0}
figcaption{margin-top:8px;font-size:15px;color:var(--dim)}
:focus-visible{outline:3px solid #e07a3f;outline-offset:2px}
dl{display:flex;flex-wrap:wrap;gap:12px 48px;margin:24px 0 0}dt{font-size:46px;color:var(--rock)}dd{margin:4px 0 0}
ol{padding:0;list-style:none;display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:24px 48px;margin-top:24px;counter-reset:q}
ol li{counter-increment:q}ol b{display:block;font-size:19px}ol b::before{content:counter(q) ". "}
ul{max-width:66ch;padding-left:20px}ul li{margin:8px 0}
@media(max-width:820px){header>div,ol{grid-template-columns:minmax(0,1fr)}}"""

out = ['<!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Desalination Plant mockups</title>',
       '<meta name="claude:search" content="Mockups and plan for a story event in a pixel-art monster-catching game: a blacked-out city, a coast road, a water plant before and after it explodes, a six-valve water puzzle, a double battle and a nine-screen ending. It also has screens from the finished version. The reader drags a before and after slider and enlarges the pictures. Pixel maps on white with a deep sea-blue header.">',
       '<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Nunito+Sans:wght@400;600;700&family=Pixelify+Sans:wght@600&display=swap"><style>', CSS, '</style></head><body>',
       '<header class="band"><div><div><h1>The Desalination Plant</h1><p>Torrent\'s second attack after Badge 5. The player and Haru get the water back to the boiler, beat Matt and Courtney, and still lose the plant.</p>'
       '<p>It\'s built, except for joining it to the Power Plant half. First come three looks for the plant when it\'s rebuilt, then screens from the game, then the mockups it was built from.</p></div>'
       '<div><div class="ba" id="ba"><img src="%s" alt="The plant before the explosion"><img src="%s" alt="The same place afterwards: a crater with the sea in it"><i></i></div>'
       '<label class="slide" for="cut">Before<input id="cut" type="range" min="0" max="100" value="50" aria-label="Slide between before and after">After</label></div></div></header>' % (plain("04"), plain("05")),
       "<nav>" + "".join('<a href="#%s">%s</a>' % s[:2] for s in SECTIONS) + '<a href="#build">What went in</a><a href="#next">What\'s next</a></nav>']
for i, (k, t, text, pics) in enumerate(SECTIONS):
    out.append('<section class="band%s" id="%s"><div><h2>%s</h2>%s<div class="pics">%s</div></div></section>' % (" sand" if i % 2 else "", k, t, text, "".join(fig(*p) for p in pics)))
out.append('''<section class="band sand" id="build"><div><h2>What went in</h2><ul>
<li><b>Tiles:</b> four new tilesets, for the road and plant, the ruin, the two halls and the boiler hall. The cold store and the blackout needed none.</li>
<li><b>Levels:</b> Torrent grunts 34 to 37, Courtney 37 to 38, Matt 37 to 39, Haru 37 to 38. Mo has 33 to 35 and Marina 38 to 40.</li>
<li><b>Teams:</b> Matt has Golbat, Alolan Muk and Swampert. Courtney has Houndoom, Weezing and Camerupt. Haru has Xatu, Torpesquid and Fraxure.</li>
<li><b>Names:</b> the road is Route 315. Battles say Team Torrent and Torrent Admin everywhere in the game.</li>
<li><b>Eight phases:</b> seven are done. The last one joins it to the Power Plant half, and waits for that to be finished.</li></ul>
<p>I assumed nobody dies, there's no real timer, and the player can come back to the ruin until it's rebuilt. Inka's Gym shuts at the Power Plant's bang, so Frea's Badge waits for this story. The dialogue and the full plan are in <code>docs/orchid/desalination_plant.md</code>.</p></div></section>''')
out.append('''<section class="band" id="next"><div><h2>What it leads to</h2>
<p>The whole region goes onto tight water limits. Officials go round Changu and the small towns, asking people to approve digging for aquifers in the North Tosa Reserve and a new water plant near Kantu Falls. <b>The locals are split.</b> The wells are dug and work starts at the falls, but that plant never opens.</p>
<p>Courtney comes back, and has to be fought off in the cave at the top of Kantu Peak. Beating her comes with a rally of public support for rebuilding here instead, whatever it costs, to protect the Reserve. Once this plant opens, the water limits end and the wells are filled in. That story's own plan is <code>docs/orchid/water_plant.md</code>.</p></div></section>''')
out.append('''<script>{const c=document.getElementById('cut'),b=document.getElementById('ba'),s=()=>b.style.setProperty('--x',100-c.value+'%');c.addEventListener('input',s);s();
for(const p of document.querySelectorAll('.pic'))p.addEventListener('click',()=>p.classList.toggle('big'))}</script></body></html>''')
open(sys.argv[1], "w").write("".join(out))
print(len("".join(out)) // 1024, "KB")
