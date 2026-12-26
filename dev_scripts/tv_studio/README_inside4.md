# TV studio inside, round 4

Mockups only. Run `.venv/bin/python inside4.py` from this folder. It builds on round 3b (`inside3b.py`, `inside3.py`), and the
new drawings are in `art4.py`. It imports `dev_scripts/tile_depth/depth.py` and `art3.py`'s 3D point and rod helpers.

The owner on round 3b: "exterior looks good and interiors all good except for the TVs in front of the presenters in the
studios – get rid of those. and do a perspetive pass on the studio lights, and add some extra NPCs in here that say what
their role is in the studio and what they do."

| File | What it shows |
|---|---|
| `mockups/10_floors_v1.png` | 1F, 2F, 3F and the lift car: the lights as they are, the boom stand at its first pass |
| `mockups/10_floors_v2.png` | The same with the lights and the boom after the perspective pass. **The one to judge** |
| `mockups/10_lights_v1_v2.png` | Each light (left and right of a set) and the boom stand, V1 beside V2, with the approved camera for comparison |
| `mockups/10_checks.png` | Counts per map, the secondary's budget, and a plan of each floor showing where people stand and where you can walk |

The exterior, the 3F gallery and round 3b's layout are kept exactly as approved.

## What changed

- **No laptops on the news desk.** All five middle cells of the desk now use the laptop counter's own top, with the laptop layer
  left off. That is the same plain piece round 3 used for the gap between the two laptops. The weather set had nothing like this, and
  the interview set's little plant isn't a screen, so they stay as they were. The newsroom desks on 3F keep their laptops,
  because they are work desks, not a set.
- **The news presenters sit at the desk.** They move from row 4 to row 5, the row that used to hold the laptops, so they sit at the counter:
  (17, 5) and (19, 5). In game, the desk's front row needs counter behaviour, as at a Mart, so you can talk to them across it.
- **The second presenter's sprite.** The Teachy TV host is FRLG-only: it sits inside `#if IS_FRLG` in
  `object_event_graphics_info_pointers.h`, so the map would crash (memory: frlg-only-npc-sprites-crash). She is now the
  Beauty, and her lines are unchanged. The other 13 people and all their lines are kept as written in `README.md`.
  The Cable Club receptionist and the MG delivery man were moved above the `#if` earlier, so they are safe to use.
- **Studio lights, perspective pass** (`art4.light_v2`), still 1 x 2 cells in Building primary palette 2, the camera's palette:
  - The lamp is a closed can built as a solid through `depth.Stage`. You see its lit top from above and its dark back cap facing you, with two vent
    slits. The amber lens rim glows round its front edge, and a barn door opens above and below it. The lower door's inside catches the light.
  - It is aimed at its set, turned a little away from you. The light on the right of each set is the same drawing mirrored.
  - The yoke is a U from the column to the pivot on each side of the lamp.
  - The column is `depth.turned()`, with a collar and a clamp ring with a knob.
  - The tripod has three 1 px legs to three rubber feet at three depths: one near you and two behind.
  - Each foot casts a short shadow to its right, one step darker in the floor's own colours.
  - V1 was a side-on box on a pole with a flat two-legged foot.
- **The lamp strip** along the top of the back wall is the Battle Dome's own tile, so it stays as it is.
- **Boom stand** (new: `art4.boom_v1` / `boom_v2`), 2 x 5 cells at (10-11, 3-7) on 2F, Building primary palette 2:
  - It stands in the weather bay, to the presenter's right.
  - The column (`depth.turned`) sits on three short legs with castors.
  - A counterweight (`depth.tube`) sits behind the pivot.
  - A thin arm rises over the presenter's shoulder to the microphone, which hangs from it in a furry windshield (`depth.tube`).
  - Vanilla has nothing like it to reuse. The Contest Hall and the TV-shaped props are all screens or seats.
- **Nine more people**, listed below.

## The new people (all lines written out in full, to edit freely)

Sprites are all outside the `#if IS_FRLG` block. The Policeman came in with the FRLG sprites but is already above the `#if`
and used safely at Changu Airport.

**1F reception**

- **Security guard** (Policeman, (10, 12), by the way out, facing down)
  - "I'm the security guard. Everyone who comes in signs in at the desk, and I walk guests up when they're called."
  - "Mostly I stop people's Pokémon from wandering into the lift."

**2F studio**

- **Sound engineer** (Man 3, (10, 7), at the boom, facing it)
  - "I'm on sound. The long arm is the boom, and the furry thing on the end is the microphone."
  - "I keep it just above the presenter's head, where the camera can't see it. If the air-con hums, I'm the first to hear
    it."
- **Lighting technician** (Man 4, (15, 8), under the news set's left light, facing up)
  - "I look after the lights. I point each one at the desk and fold the little flaps so they don't shine into the camera."
  - "If a bulb pops on air, I swap it between stories."
- **Make-up artist** (Woman 3, (26, 7), in front of the chat show guest, facing him)
  - "I'm the make-up artist. Under these lights everyone goes shiny, so I dab them with powder before they go on."
  - "Our guest is sweating like he's still at his wok, so I'll be busy today."
- **Camera operator, camera three** (Cameraman, (25, 11), behind the interview camera, which had no one on it)
  - "Camera three, on the chat show. I keep the guest in the picture, and when he leans back, I lean with him."
  - "Cooks talk with their hands, so I've zoomed out a bit today."

**3F gallery**

- **Autocue operator** (Fat Man, (8, 8), at the left end of the vision mixer, facing the screens)
  - "I run the autocue. The presenter's words scroll up a little screen in front of the camera lens."
  - "I keep pace with whoever's reading. If they stop for a sip of kopi, so do I."
- **Graphics operator** (Woman 5, (11, 8), at the right end of the vision mixer, facing the screens)
  - "I do the graphics: the names under people's faces, the sport scores and the weather map."
  - "I type them in here, and the director puts them on the picture. Spelling the guests' names right is half my job."

**3F newsroom**

- **News editor** (Man 1, (17, 4), at the front left desk, facing down)
  - "I'm the news editor. Every story comes across my desk, and I decide what goes on tonight and what can wait."
  - "The Wingull stealing chips at the port made it in. Nobody can resist a Wingull."
- **Researcher** (Woman 4, (21, 8), at the back right desk, facing down)
  - "I'm a researcher. Before anything goes on air, I check it: names, dates, and whether that Trainer really used just a
    Skitty."
  - "Then I ring round to find guests for the chat show."

The floor manager, the runner, the producer and the director from the owner's list were already there, so they keep their
round 2 lines. The lines tie in with the others:
- the editor's Wingull is the news presenter's story;
- the researcher's Skitty is the second presenter's sport story;
- the make-up artist's wok is the chat show guest's;
- the autocue is the "screen under the camera" the news presenter reads from.

## People per floor, and where you can walk

| Floor | People (objects, with the player and a follower) |
|---|---|
| 1F | 3 (5 of 16) |
| 2F | 12 (14 of 16) |
| 3F | 8 (10 of 16) |

`10_checks.png` checks each floor by flood fill from the way in, the lift landing on 2F and 3F and the exit mat on 1F:
- Nobody stands on a doorway, in front of the lift or the exit mat, or on the front walkway (rows 13-14 on 2F and 3F).
- No floor is cut off by anyone standing in the way (0 cells on every floor).
- Everyone can be talked to from the next cell, except the two news presenters, who are talked to across the desk.
- The strip behind the news desk (row 4) can't be reached. It was the same in round 3b, and only the presenters sit there.

## Counts (V2; clashes 0 everywhere)

| Map | Size | Unique 8 x 8 tiles V1 / V2 | Palettes | Clashes |
|---|---|---|---|---|
| 1F | 16 x 14 | 79 / 79 | 4 | 0 |
| 2F | 29 x 15 | 121 / 135 | 6 | 0 |
| 3F | 24 x 15 | 131 / 131 | 4 | 0 |
| Lift car | 5 x 7 | 18 / 18 | 2 | 0 |

**The secondary tileset uses 247 of 512 tiles across all maps, so 265 are left.** For comparison, the V1 sheet uses 233 and round 3b used 223.
- 2F gains tiles in V2 for the new lights, the boom and the lights' floor shadows.
- It still uses 5 of 7 palette slots (Dome 7, 9 and 10, Record Corner 8, Pokémon Center 8), so 2 are left.
- The lights and the boom are drawn in Building primary palette 2, the same as the camera, so they need no slot.

No new writing anywhere. The plaques and the on-air light are round 3's, in the invented script.

## For the owner to decide

- Keep the boom in the weather bay, or move it to the chat show? The interview bay is full between its lights, so it would
  need the right-hand light moved.
- The gallery's front row now has four people side by side (autocue, director, vision mixer, graphics). Drop one if it
  feels crowded.
