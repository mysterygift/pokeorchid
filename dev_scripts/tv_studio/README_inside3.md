# TV studio inside, round 3 (floors)

Mockups only. Run `.venv/bin/python inside3.py` from this folder (it imports round 1 and 2's `kit.py`, `inside.py`,
`inside2.py`, `new_tiles.py`, `camera.py` and `dev_scripts/tile_depth/depth.py`).

| File | What it shows |
|---|---|
| `mockups/08_floors_v1.png` | 1F, 2F, 3F and the lift car side by side, new pieces at their first pass |
| `mockups/08_floors_v2.png` | The same after the perspective, colour and shading pass. **The one to judge** |
| `mockups/08_new_pieces_v1_v2.png` | Lift door (vanilla colours / recoloured), wall screen, the three floor plaques, on-air light |
| `mockups/08_checks.png` | Counts per map and for the interior's secondary tileset |

## Three floors, a lift between them

Every floor has the same back wall (lamp strip, two rows of wall, red skirting), the lift at x1-3 with its door at x2,
mint floor where people walk and blue-grey floor in the working rooms. The lift is the Battle Tower's door, recoloured
onto the Dome's wall palette. Each floor's door warps to a lift car map (5 x 7, the Battle Tower car, as Lilycove's
store does it).

- **1F reception, 16 x 11.** Exit mat at (7-8, 10). The Dome lobby's two L counters are joined into one U-shaped desk
  (x5-10, y5-8) under the station's emblem. A wall screen over the seating corner shows the live programme. The seating is
  an armchair, the low table and the sofa. Plants stand in three corners and the lift is on the left.
- **2F studio, 29 x 12.** A landing with the lift (x0-4) behind a full wall (x5), with the on-air light on that wall's end.
  The three sets sit evenly on the back wall, each in its own bay with a light either side (rows 5-6) and its camera in
  front (rows 7-8). The bays are split by clear one-cell aisles (x6, x14, x22):
  weather (green screen x8-10, weather map x11-12), news (video wall and a five-wide desk x16-20, a laptop for each
  presenter), interview (emblem centred, two armchairs and a little plant x24-26). A walkway runs along the front (rows 10-11).
- **3F gallery and newsroom, 24 x 12.** The same lift landing, then full walls at x5 and x14. Gallery (x6-13): the monitor bank
  on the wall, the vision mixer in front, the crew behind it facing the screens. Newsroom (x15-23): four desks in two rows
  under two banks of wall screens, with an aisle down the middle. The same front walkway joins all three.

No gallery window this time: the gallery is a floor above the studio, so the monitor bank carries the live picture.

## People (14 with lines in round 2's README; all lines kept as written)

| Floor | Who | Where |
|---|---|---|
| 1F | Receptionist | (7, 6), inside the desk |
| 1F | Guest waiting | (13, 6), on the sofa |
| 2F | Weather presenter | (9, 4), at the green screen |
| 2F | News presenter, second presenter | (17, 4), (19, 4), behind the desk |
| 2F | Chat show host, guest | (24, 5), (26, 5), in the armchairs |
| 2F | Camera one, camera two | (9, 9), (18, 9), behind the weather and news cameras (the interview camera is unmanned) |
| 2F | Floor manager | (22, 7), in the aisle between news and interview |
| 3F | Director, vision mixer | (9, 7), (10, 7), behind the mixer |
| 3F | Producer | (21, 4), at a newsroom desk (was the gallery's side terminal; "planning tomorrow's programme" fits) |
| 3F | Runner | (19, 8), in the newsroom aisle (collecting the notes on the Bura Gym) |

Objects per map with the player and a follower: 4, 10, 6 (limit 16).

## New and changed pieces (V1, then V2)

| Piece | Size | Palette | V2 |
|---|---|---|---|
| Wall screen (1F) | 2 x 2 cells | Dome 10 | thin panel: its top edge is seen, the left edge lit, ink only right and below; picture set back with one glint; red tally dot; 2 px wall shadow |
| Floor plaque, one per floor | 1 cell | Dome 7 | a plate standing off the wall: lit rim, grey right and below, no ink frame, letters in the wall's deep tone, 1 px shadow |
| On-air light (2F) | 1 cell | Dome 7 | lit box: 2 px top face, red front, maroon right and below, letters glowing lamp yellow with a white core |
| Lift door and car | 3 x 2 cells / 5 x 3 | Battle Frontier, recoloured onto Dome 7 | vanilla's own perspective; only recoloured |

All writing is in the invented script. The plaques are `mh` / `mf` / `md`: a shared shape for "floor" and one for each floor.
The on-air light is `on`. None of it is meant to be read.
Rearranged from vanilla tiles with no new drawing: the U desk, the five-wide news desk (its plain middle is the laptop
counter without the laptop), and the emblem moved half a cell to centre it over the interview set. Partitions shade the
floor to their right and below (V2).

## Counts (clashes 0 everywhere)

| Map | Size | Unique tiles (V2) |
|---|---|---|
| 1F | 16 x 11 | 79 |
| 2F | 29 x 12 | 113 |
| 3F | 24 x 12 | 131 |
| Lift car | 5 x 7 | 18 |

**Secondary tileset, all maps together: 223 of 512 tiles (V1: 199). It uses 5 of 7 palettes:** Dome 7, 9, 10, Record Corner 8
and Pokémon Center 8. The Battle Frontier and Weather Institute pieces take no palette of their own. The primary
palettes are Building 0 and 2, used as they are.

## Questions for the owner

- Three floors (1F, 2F, 3F). Is that the height you want outside?
- Is a lift alone enough, or do you also want stairs (the Pokémon Centre's escalator, recoloured)?
- Keep the gallery on 3F without a window, or move it under the studio on 2F with round 2's window?
- The newsroom is quiet (producer and runner only). Should round 1's roving reporter and cameraman sit there?

---

# Round 3b: dividers on 2F, deeper floors

The owner on round 3: "we'd need dividers between each studio on 2F and maybe make the rooms deeper on all three floors?"
Run `.venv/bin/python inside3b.py`. It reuses `inside3.py`'s pieces and draws nothing new.

| File | What it shows |
|---|---|
| `mockups/09_floors_v1.png` | 1F, 2F, 3F and the lift car, new pieces at their first pass |
| `mockups/09_floors_v2.png` | The same after the depth pass. **The one to judge** |

- **2F studio, 29 x 15 (was 12).**
  - **Dividers:** full walls at x14 and x22, the same recoloured Weather Institute partition as the landing wall at x5. They split the studio into three bays: weather (x6-13), news (x15-21) and interview (x23-28).
  - **Walkway:** every wall stops on row 12, so the front walkway (rows 13-14) joins the lift landing and all three bays.
  - **Inside each bay:** lights stand at the sides (rows 5-6) and the cameras are pulled back to rows 9-10, leaving open floor in front of each set.
- **3F gallery and newsroom, 24 x 15 (was 12).**
  - **Gallery:** the vision mixer moves back a row (rows 6-7), crew at row 8.
  - **Newsroom:** the second row of desks moves to rows 9-10, with a wider gap between the rows.
  - **Walls and walkway:** same as 2F (rows 13-14).
- **1F reception, 16 x 14 (was 11).** The desk and seating stay where they were. The extra rows are open floor between the desk and the exit mat (now at 7-8, 13). The corner plants move down with it.
- **Lift:** the door is at x1-3 on every floor, as before.

**People, where they moved:**
- 1F: the player arrives at (7, 11).
- 2F: camera operators at (9, 11) and (18, 11). The floor manager moves from the old aisle to (24, 10), beside the interview camera.
- 3F: director (9, 8), vision mixer (10, 8), runner (19, 10).
- Everyone else is unchanged. Objects per map, counting the player and a follower: 4, 10 and 6.

| Map | Size | Unique tiles V1 / V2 | Clashes |
|---|---|---|---|
| 1F | 16 x 14 | 75 / 79 | 0 |
| 2F | 29 x 15 | 105 / 116 | 0 |
| 3F | 24 x 15 | 113 / 131 | 0 |
| Lift car | 5 x 7 | 18 / 18 | 0 |

**Secondary across all maps: 223 of 512 (V1: 199).** It still uses 5 of 7 palette slots: Dome 7, 9 and 10, Record Corner 8 and Pokémon
Center 8. The dividers reuse the partition's tiles. On 2F, V2 adds 3 tiles, for their floor shadows.
