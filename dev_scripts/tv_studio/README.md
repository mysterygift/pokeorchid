# TV studio mockups (Bura City)

Mockups only: nothing in `data/`, `src/`, `include/` or `graphics/` is touched. Purely for world building.
Run with the project's `.venv/bin/python` from this folder: `outside.py`, `inside.py`, `checks.py`.

## Where it goes

**Bura City, the empty south-west corner: 7 x 6 at x2-8, y22-27, door at (5, 27) on the south road.**
Bura has no point of interest today (Centre, Mart, hawker centre, Gym, station and two houses). The north-west ground
(x2-13, y4-7) is kept for the planned library, so the studio sits at the other end of town, at the start of the south
road with the houses, the Centre, the hawker centre and the Mart. One tree at (6-7, 23-25) goes; the bushes at x9 stay.
The old path stub at x4-5, y18-21 now ends behind the studio. It could stay as the back way in.

## What already ties in

- Vanilla TV code is still in the game (`src/tv.c`, `data/text/tv.inc`, `data/scripts/gabby_and_ty.inc`,
  `interview.inc`), and house TVs (`METATILE_Building_TV_On`) light up when a show is on. The studio could be where those
  broadcasts come from.
- Film crews already turn up across Tosa: a cameraman and reporter on the Resort Boardwalk ("take nineteen") and at the
  Battle Resort's party, a reporter at Pokétopia Park, a cameraman filming challengers at Victory Village, and one at
  the Night Safari. All could be from this studio.
- Bura's Skitty in a sailor hat, and the Pinestamp neighbour who gives away an old television.

## The pictures (`mockups/`, 3x, real tiles)

| File | What it shows |
|---|---|
| `01_outside.png` | The studio on Bura as it stands, two looks, with a reporter and cameraman filming outside |
| `02_inside_v1.png` | The room, 16 x 12, both looks, first pass (camera drawn flat) |
| `02_inside_v2.png` | The same after the perspective pass (camera rebuilt as solids). **The one to judge** |
| `03_checks_outside.png` | Each outside next to the vanilla building it comes from, same scale |
| `03_checks_camera.png` | The camera, V1 and V2, at 6x beside the cameraman |

**Outside A: the Mossdeep Space Center, cut down** to 7 x 6: olive flat roof, dish, fan, glass column and door, all as is.
**Outside B: the Lilycove Contest Hall** (blue studded flat roof, red front, its own glass door), with the Space Center's
dish set on the roof.

**Inside A: a stage show** from the Contest Hall and its lobby: curtains, the Contest emblem as the show's sign, a stage
with footlights and steps, the hall's armchairs as a talk-show set, armchairs along the walls for the audience, the
lobby terminal as the sound desk, a backstage door.
**Inside B: a newsroom with weather** from the Battle Dome: lamp strip, lilac walls, the lobby's curved desks (a
control desk with its monitor, a laptop desk and a board desk for the presenters), the guests' table and chairs from the
pre-battle room, rope barrier, plants and mat. Set into the wall are the Record Corner's framed green screen (behind
the presenters, for the weather) and its bank of grey screens (over the control desk), and the Pokémon Center's wall map
is the weather map.

Two studio cameras on pedestals in both rooms, with the cameraman behind one.
No writing anywhere: the signs are the vanilla Contest and Battle Frontier emblems.

## My picks

- **Outside B.** Its blue roof and red front match Bura's Mart and Centre, it uses palette 1, which Bura already loads,
  and it needs about half the tiles of A. A's olive is Mossdeep's alone and needs a palette slot of its own.
- **Inside B.** It reads as a TV studio at once (green screen, monitors, desks, lamps); A reads more as a contest hall.
  The two picks don't need to match: B outside with A inside would also pair well (same Contest Hall family).

## Reused and new

| Piece | Source tileset | How |
|---|---|---|
| Outside A, whole building | `gTileset_Mossdeep` (Space Center) | as is, only cut down; 3 roof cells built from its own plain-roof quarters |
| Outside B, roof, front, corners | `gTileset_Lilycove` (Contest Hall) | as is |
| Outside B, door | `graphics/door_anims/contest.png`, closed frame | as is (the Contest Hall's own door) |
| Outside B, dish | `gTileset_Mossdeep` (Space Center dish) | the same drawing with the olive roof knocked out around it, recoloured 1:1 onto General palette 1 |
| Inside A: walls, emblem, stage, chairs, tables, plants, mat, terminal | `gTileset_Contest` (+ Building primary PC) | as is |
| Inside B: lamps, walls, door, desks, mirror chair, table, chairs, ropes, plants, mat | `gTileset_BattleDome` (lobby and pre-battle room) | as is |
| Inside B: green screen and monitor bank | `gTileset_CableClub` (Record Corner) | as is; the Dome's red skirting under their bottom row |
| Inside B: weather map | `gTileset_PokemonCenter` (wall map) | as is, top layer on the Dome wall |
| Studio camera | **new** (`camera.py`) | see below |

**The only new drawing is the studio camera: 8 tiles (2 x 4), shared by both rooms.** Nothing vanilla stands in for a
studio camera on a pedestal: the cameraman's sprite carries a shoulder camera, but a set needs cameras that stay put. It
is drawn in Building primary palette 2 (a grey ramp with a blue-grey and an amber, loaded in every interior), so it
costs no palette slot; matte grey, no shiny rims, mirrored for the second camera at no cost. Not drawn: cables (nothing
vanilla, not essential) and a weather map of Tosa (the Pokémon Center's map is Hoenn's; a Tosa one would be up to 8
more tiles if wanted).

## Counts (8 x 8 tiles, flips merged; clashes are quarters with more than two layers: 0 everywhere)

| Picture | Unique tiles | New drawing | Cut out (vanilla, recoloured) | Copied as is | Palettes |
|---|---|---|---|---|---|
| Outside A | 60 | 0 | 0 | 59 Mossdeep + 1 General | General 2 + Mossdeep 8 (**needs a free slot**) |
| Outside B | 36 | 0 | 13 (dish) | 15 Lilycove + 5 door + 3 General | General 1 and 2 only (**no new palette**) |
| Inside A | 76 | 8 (camera) | 0 | 60 Contest + 8 Building primary | Secondary: Contest 6-11 (6 of 7). Primary: 0, 1, 2 |
| Inside B | 115 | 8 (camera) | 0 | 62 Battle Dome + 21 Record Corner + 8 Pokémon Center + 16 Building primary | Secondary: 5 of 7 (Dome 7, 9, 10, Record Corner, Pokémon Center). Primary: 0, 2 |

**Budget.** gTileset_TosaPort is fuller than the skill says: about 5 unreferenced tile slots below 496, plus about 10
duplicates that could be merged. Outside B adds 33 tiles not yet in General or Tosa Port, and outside A adds 59. So
either look needs Bura to get its own copy of the tileset (as Juran City did). Bura never uses Tosa Port palettes 8, 10
or 12, so A's olive palette could go in one of them in that copy. Keep the metatile ids of anything seen across Bura's
borders. The interior would get its own small secondary tileset: about 68 tiles for A or 99 for B (8 of them new). B's
door needs a door entry pointing at the Contest door frames, which General no longer holds (its old Contest door
metatile is reused).

## Who stands there (one line each)

- **News presenter** (reporter M, at the desk): "Six o'clock, every night. In ten years I've only sneezed on air once.
  Bura still hasn't let me forget it."
- **Weather presenter** (reporter F, by the green screen): "On air I'm pointing at clouds. In here I'm pointing at a green
  wall and hoping for the best."
- **Camera operator** (cameraman): "Mind the dolly. It rolls off if you so much as look at it."
- **Producer at the control desk** (scientist): "Three screens, three battles, and the director only wants the one with
  the Skitty in the hat."
- **Roving interviewers, Gabby and Ty style** (a reporter and cameraman by the door): "We're off round Tosa again
  tomorrow. Say something interesting and you might be on the news." (Where the vanilla interview shows could come from.)
- **Guest waiting on the sofa** (rich boy): "They said ten minutes. That was before lunch."
- **Studio audience** (Poké Fan in the armchairs): "I came for the quiz. I've clapped for an hour and nobody's asked me
  anything."

## Unsure

- Inside A's top row shows the Contest lobby's black strip above the curtain, as vanilla does.
- In look B the dish hides most of the roof studs; the Contest Hall is one roof row shorter than in Lilycove.
- The guest corner's table is three cells long (from the pre-battle room). A shorter table would need the lobby's.

---

# Round 2 (owner's notes: liked inside B; wants other outsides, apartment sized, and several rooms inside)

Run `outside2.py`, `inside2.py`, `checks2.py` (they import round 1's `kit.py`, `outside.py`, `inside.py`, `camera.py`).
New drawings are all in `new_tiles.py`, each with its first pass (V1) and its depth pass (V2).

| File | What it shows |
|---|---|
| `04_outside_ABC.png` | Three 9 x 6 buildings on Bura as it would be, with the player, a film crew and a girl for scale |
| `04_checks_outside.png` | Each look beside the vanilla building it comes from, same scale |
| `05_inside_rooms_v1.png` | The three-room interior with the new pieces at their first pass |
| `05_inside_rooms_v2.png` | The same after the perspective, colour and shading pass. **The one to judge** |
| `06_new_tiles_v1_v2.png` | Each new piece, V1 beside V2, on its own wall or floor with a person for scale |

## Outside: three apartment-sized looks (9 x 6, door centred)

- **A: Rustboro's block of flats** (flat roof with its parapet and roof unit, two rows of arched windows, the
  Rustboro door), recoloured 1:1 onto General palette 5, which is the Bura Gym's own tan, blue-grey and navy, so the
  shading is untouched. TV cues: the Mossdeep rocket gantry's red lattice as a mast on the roof, and the Space
  Center's little dish (olive roof knocked out).
- **B: Slateport's Oceanic Museum front**, which is already in gTileset_TosaPort and used on no Tosa map. Widened from
  7 to 9: four rows of orange striped roof over two rows of wall, exactly as vanilla; square windows, the two
  portholes either side of the door. The lifebuoy over the door is redrawn as a small television in the same frame
  band (2 tiles). The gantry lattice stands behind the ridge as the mast.
- **C: Tosa Port's own blue terminal** (as in Inka City and Tosa Port), widened to 9 with a fourth roof row, the glass
  door centred, its shutter as the scenery dock, its clock kept, and the Space Center's big dish on the roof.

No writing anywhere: the only emblem is B's little television.

**Where:** all three cover **x2-10, y22-27** (54 cells), door **(6, 27)** on the south road. Also covered: A's mast
(3, 20-21) over grass; B's mast (9, 18-21) on grass behind the building (its foot cell (9, 21) needs collision).
**What moves:** the tree at (6-7, 23-25) and the four bushes at (9, 24-27) go; **House1 slides two columns east**
(x10-13 -> x12-15, y24-27; its warp (11, 27) -> (13, 27)); its two flowers at (14, 26-27) move to (11, 26-27). The old
path stub at x4-5, y18-21 then ends behind the studio (keep or grass it over).

**My pick: B.** It is already in Bura's tileset (4 new tiles: the television and the gantry's box and lattice), its
proportions are vanilla's, its orange roof matches Bura's station, and no other Tosa town has it. **A** reads most like a
block of flats, so if "apartment" matters most, take A; it costs 46 tiles, so Bura would need its own copy of the
tileset (as Juran City has). **C** reads most like a modern studio but is the same building as the terminals in Inka
and Tosa Port.

| Look | Unique tiles | Not yet in General or Tosa Port | Palettes | Clashes |
|---|---|---|---|---|
| A | 57 | 46 (37 Rustboro recoloured, 4 dish, 5 gantry) | General 2, 5 + Tosa Port's grass/house ones (no new palette) | 0 |
| B | 48 | 4 (2 television, 2 gantry) | General 1, 2 + Tosa Port's own (no new palette) | 0 |
| C | 68 | 13 (the dish, cut out) | Tosa Port 12 + General 2 (no new palette) | 0 |

**Budget:** Tosa Port's tiles.png holds all 512 slots; round 1 found about 5 unreferenced and about 10 duplicates that
could be merged. B fits in that; C only after merging duplicates; A needs a Bura copy of the tileset. Keep the metatile
ids of anything seen across Bura's borders if it gets a copy.

## Inside: three rooms on one map, 21 x 18

The liked newsroom (inside B), grown into a building the Gen 3 way: one map, rooms split by partition walls like the
Weather Institute's (a wall across with an opening, a wall down with a gap at its foot).

- **Studio** (rows 0-8, full width, blue-grey Dome floor): the weather corner on the left (Record Corner green screen
  and the Pokemon Center's wall map), the news desk in the middle (Dome laptop and board counters) in front of a video
  wall (the Record Corner's screen bank), and an interview set on the right (two Dome armchairs facing each other, a
  little plant, the station's emblem on the wall, a plant either side). Three pedestal cameras (round 1's), four
  lights on stands, a floor manager.
- **Lobby** (bottom left, the Dome lobby's mint floor): the way in at the foot (the Dome lobby's own exit mat, warp
  at (4, 17)); reception desk under the station's emblem; a TV on the wall showing the live programme; a sofa and table
  for guests. An opening in the wall (x7-8, between two posts) leads straight into the studio.
- **Gallery** (bottom right, blue-grey floor): through the gap at the foot of the dividing wall (11, 17). On its back
  wall, a **window onto the studio** (it works in 3/4 view because the gallery is south of the studio: its back wall is
  the wall we look at) and the **monitor bank** with the live picture in a red frame; in front, the **vision mixer**
  with the director and vision mixer behind it; the producer at a side terminal.

Reused as is: Battle Dome walls, lamp strip, skirting, floors, counters, chairs, sofa, table, plants, emblem, mat, terminal;
Record Corner green screen and screen bank; Pokemon Center wall map; the Building primary's TV. Recoloured 1:1 onto the
Dome's wall palette 7: the Weather Institute's partition cap, column and posts (11 tiles).

## New pieces (`new_tiles.py`, `06_new_tiles_v1_v2.png`)

Nothing vanilla stands in for these. V1 was drawn flat (front on, one dark frame); V2 is the depth pass:

| Piece | Size | Palette | V2 pass |
|---|---|---|---|
| Monitor bank | 4 x 2 cells, on the wall | Dome 10 (its blues, greens, red, salmon, yellow) | top of the rack seen, lit top and left, coloured outline right and below only, screens set back under a dark strip with one glint, red tally lamp on top, 2 px wall shadow in the wall's own shade. Screens: the news (programme, red frame), the weather map, colour bars, Bura's Skitty in its sailor hat, the green screen, the interview, one off |
| Vision mixer | 4 x 2 cells, on the floor | Dome 10 | built as solids (`depth.Stage`): whole top seen with four rows of buttons each with its shadow, a T-bar standing up out of its slot, a riser at the back with four preview screens facing the crew, front face under a white lip, corners cut so its sides show; shades the floor right and below (3 floor tiles) |
| Studio light | 1 x 2 cells, on the floor (mirrored for the other side) | Building primary 2 (the camera's greys and amber) | a fresnel built as a level tube pointing at the set, amber lens, barn doors, round pole and yoke, a three-legged stand with its feet seen from above |
| Gallery window | 2 x 2 cells, in the wall | Dome 7 (the walls' own) | opening set back: lit frame, dark strip under the top, the studio seen through it (its lamps, its mint floor, a camera and a light stand as dark shapes), two glints, a sill seen from above |

Matte greys everywhere, no shiny rims, no black outlines (the darkest tone is each palette's own navy), flat shading,
no dithering.

## Counts and budget (8 x 8 tiles, flips merged; clashes 0 in every picture)

| | Unique tiles | New drawing | Recoloured | Copied as is |
|---|---|---|---|---|
| Inside V1 | 171 (151 in the room's own secondary) | 61 + 8 camera | 11 Weather Institute | 42 Dome, 21 Record Corner, 8 Pokemon Center, 20 Building primary |
| Inside V2 | 191 (171 in the room's own secondary) | 78 + 3 floor shadow + 8 camera | 11 | as V1 |

V2 new drawing by piece: monitor bank 32, vision mixer 25 (+3 floor shadow), gallery window 14, studio light 7.
**Palettes:** secondary Dome 7, 9, 10, Record Corner and Pokemon Center (5 of 7, 2 spare); primary Building 0, 1, 2.
The interior gets its own small secondary tileset (about 171 of 512 tiles), as round 1 planned.

## Who's there (2-3 sentences each, world building only)

**Lobby**
- **Receptionist** (Cable Club receptionist sprite, behind the desk): "Welcome to the studio! We're live right now, so please keep
  your voice down near the studio door. If you're a guest, take a seat and someone will come and fetch you."
- **Guest waiting** (rich boy, on the sofa): "I'm on tomorrow's programme to talk about my Skitty's sailing club. They gave
  me a script, but I keep reading it to the sofa. I just hope I don't freeze when the camera turns my way."
- **Runner** (delivery man, heading for the studio): "I'm the runner, so I take scripts, tea and spare batteries wherever
  they're needed. The presenters want fresh notes on the Bura Gym before the sport. Nobody runs in the studio, though, so
  I just walk very fast."

**Studio**
- **News presenter** (reporter M, at the desk): "We're live with the evening news from Bura. Tonight it's the new train
  timetable and a Wingull that keeps stealing chips at the port. I read it all off the screen under the camera, so try not
  to stand in front of it!"
- **Second presenter** (Teachy TV host, at the desk): "I read the sport and anything with a Pokémon in it. Today's big
  story is a Trainer who beat the Bura Gym with just a Skitty. I've been told to smile more, so I'm practising."
- **Weather presenter** (reporter F, at the green screen): "To me this is just a green wall, but at home you can see a map
  of Tosa behind me. Tonight it's sun in the south and showers rolling in over Moongrove. I watch the little screen by the
  camera so I point at the right town."
- **Chat show host** (singer, in the armchair): "This is our afternoon chat show, and today's guest has cooked at the
  hawker centre for forty years. We'll talk for ten minutes, then hand over to the weather. It's much less scary than it
  looks on television, honestly."
- **Chat show guest** (gentleman, in the other armchair): "They asked me on to talk about my noodle stall. I thought I'd
  be nervous, but the host is lovely. These lights are hotter than my wok, though!"
- **Camera operator, camera one** (cameraman, behind the weather camera): "I'm on camera one, the wide shot of the weather
  wall. When the little light on top comes on, I'm live, so I keep very still. My knees ache by the end of the programme."
- **Camera operator, camera two** (cameraman, behind the news camera): "Camera two, on the news desk. The director talks in
  my headphones and tells me when to move in close. Most days I just hear her counting down from ten."
- **Floor manager** (man, by the interview set): "I'm the floor manager, so I'm the director's voice in here. I count the
  presenters in with my fingers and wave when it's time to wrap up. If anyone sneezes on air, it's my job to look calm."

**Gallery**
- **Director** (scientist, behind the mixer): "I decide which camera goes out to everyone's television. The big screen in
  the red frame is what Tosa is watching right now. The little ones show everything else, including the Skitty that
  wandered in after lunch."
- **Vision mixer** (woman, at the mixer): "I press the buttons that cut from one camera to the next, right when the director
  says so. This lever fades the picture across to the weather. Get it wrong and the whole region sees a camera operator's
  elbow."
- **Producer** (Devon employee, at the side terminal): "I keep the running order, so I know what's on and how long each
  part takes. We're two minutes over, so the chat show will have to be quick today. Once we're off air, I start planning
  tomorrow's programme."

## For the owner to decide

- Outside A, B or C (my pick B; A if the block-of-flats look matters most). Whether House1 may move two columns east.
- Whether the lobby, studio and gallery stay one map (as drawn) or become separate maps joined by Battle Dome doors.
- Which of the twelve people to keep (the second presenter, floor manager and producer are the easiest to drop).
- The Dome's emblem (its floor mat) hangs on the wall as the station's sign in two places; a Tosa station emblem would
  be new art (about 4 tiles).

---

# Round 3 (owner: "I like the exterior of A but I want it to be taller and have the big satellite dishes from C, maybe one pointing forward and one pointing right ... a scrolling marquee ... on an overhang above the entrance that wraps around")

Run `outside3.py` and `checks3.py`. New drawings are in `art3.py` (V1 and V2 of each), built with `dev_scripts/tile_depth/depth.py`.

| File | What it shows |
|---|---|
| `07_outside_tall_v1.png` | Outside A, three storeys, dishes and marquee at their first pass |
| `07_outside_tall_v2.png` | The same after the perspective, colour and shading pass. **The one to judge** |
| `07_dishes_v1_v2.png` | Both dish poses at 6x on A's roof: V1, V2, and the vanilla Space Center dish |
| `07_marquee.gif` | The marquee scrolling on the building, 3x, 16 frames at 100 ms |
| `07_checks.png` | Counts, and the marquee's 8 animated tile slots frame by frame |

## What changed from A

- **Three storeys** (matches the inside's 1F reception, 2F studio, 3F gallery and newsroom): Rustboro's window row repeated
  once, so 9 x 7, x2-10, y21-27, door still centred at (6, 27). Flat roof, parapet and roof unit as they were. (A four-storey
  version is still in `outside3.HEIGHTS` as "B", y20-27, but isn't drawn.)
- **Two big dishes** on the roof, the gantry mast and the small dish dropped (they cluttered the roof). Facing you (left):
  the Space Center's bowl, cut out and kept as drawn (Mossdeep palette 8's indices 1-8 are General palette 5's, so no
  remap); in V2 it stands on a new base plate and column. Facing east (middle): new, a paraboloid drawn as a solid in 3D through
  `depth.Stage` (the inside lit from overhead like the vanilla bowl, the back lit from the left), with a feed arm and horn on its
  axis that stick out past the rim on the right, two stays, a yoke axle, a column and a base plate. Both bowls rise about 12 px
  past the back parapet. In V2 they cast short shadows on the roof.
- **Marquee canopy** over the door: 5 cells wide (x4-8) in the door's upper cell (y26), top layer (NORMAL) over the wall. Its plan
  is a trapezoid: 8 px out from the wall, with both front corners cut at 45 degrees back to the wall. So the LED band runs across
  the front and turns both corners, and the returns climb 1 px per px, as Gen 3 bevels do. Top face seen from above, a pale lip,
  the band, a slate rim, and a 2 px shadow on the wall and door below (y27). The player standing in the door is under it.
- **Text:** the invented script (`gateways/sign_font.txt`) cut to 5 rows (rows 3-5 merged) and spelling "tivi", then the
  station's little TV glyph. Pale gold LEDs on deep navy, all in palette 5.

## Animation

16 frames, 2 px a step. The message repeats every 32 px, so the front's 8 tiles are only 4 different ones. Each return
takes 2 more. **8 animated tile slots** (front 4, returns 2 + 2), 20 canopy quadrants in all (8 static).
`anim/marquee/N.png` would be 16 files of exactly 8 tiles each (128 tile images). Suggested speed: 6 ticks a frame.

## Counts (8 x 8 tiles, flips merged, marquee frame 0; clashes 0 in both)

| Pass | Unique tiles | Not in General or Tosa Port | Breakdown | Palettes |
|---|---|---|---|---|
| V1 | 95 | 93 | Rustboro recoloured 35, dish facing you 27, dish facing east 17, canopy 11, wall shadow 3, General grass 2 | General 2 and 5: **no new palette** |
| V2 | 108 | 105 | Rustboro recoloured 34, dish facing you 25 + mount 4, dish facing east 22, canopy 9, roof and wall shadows 12, grass 2 | General 2 and 5: **no new palette** |

So Bura needs its own copy of the tileset, as round 2 said for A. Dropping the roof shadows under the dishes would save about 9 tiles.

## Cells covered (what is there today, from `data/layouts/BuraCity/map.bin`)

- **Building x2-10, y21-27 (63 cells).** Row y21 is new compared with round 2: x2-3 grass, (4, 21) and (5, 21) the path stub's end
  pieces (0x218, 0x21A), x6-9 grass, (10, 21) the bottom of the tree at x10-11, y19-21. Rows y22-27 as round 2: grass, the tree
  at (6-7, 23-25), bushes at (9, 24-27), House1's left column at (10, 24-27).
- **Dish tops over the row behind, y20 (top layer, walkable: the player behind passes under them):** (2, 20), (3, 20), (4, 20),
  (6, 20), (7, 20). Today all grass except (4, 20), the path stub.
- **Canopy:** (4-8, 26) top layer over the wall; its shadow in the bottom layer of (4-8, 27), the door cell included.
- **Moves:** as round 2 (tree at 6-7 and bushes go; House1 x10-13 -> x12-15, warp (11, 27) -> (13, 27); flowers (14, 26-27) ->
  (11, 26-27)), plus: the tree at (10-11, 19-21) slides two columns east to (12-13, 19-21) (grass today) and the flower at
  (13, 21) goes; the path stub at x4-5 now ends at y19 (end pieces moved up from y21), or could be grassed over.

## For the owner to decide

- **The door.** Rustboro's door is animated (`MB_ANIMATED_DOOR`, `door_anims/rustboro_*`), and its opening animation redraws both
  door cells with the top layer blank. So the canopy over (6, 26) and its shadow on (6, 27) would blink out while the door
  opens. Either give this door its own door frames with the canopy drawn in (a new `door_anims` picture, not tileset tiles), or
  use a non-animated door (`MB_NON_ANIMATED_DOOR`).
- Dishes: forward on the left and east in the middle, or the other way round. The roof unit keeps the right-hand end.
- Path stub behind the studio: keep it short (ends at y19) or grass it over.

## Owner decisions (25 December)

- Outside round 3 approved, dishes at V2.
- Door: its own opening animation with the canopy drawn in (not Rustboro's, which blanks the top layer).
