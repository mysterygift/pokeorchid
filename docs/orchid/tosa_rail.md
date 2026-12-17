# Tosa Rail (trains) — scripting reference

Code: `src/train_travel.c` (access rules, journey cutscene), `src/train_station_map.c` (station picker),
`data/scripts/train.inc` (shared script), station table `src/data/train_stations.h`.
Stations: `TRAIN_STATION_TOSA_PORT` (platform `TosaPort_StationPlatform`) plus the test stations
`TrainTestEast/North` (shared attendant + debug station master in `data/maps/TrainTestEast/scripts.inc`).
The Tosa Port gatehouse `TosaPort_Station` has the paid area at the back left: through the fare
gates (x 4), then the down escalator (warp (1,4)) to the platform's up escalator (warp (1,7)).

Concourse kit (gTileset_UrbanInterior 0x2B0+, `dev_scripts/station_tileset/concourse.py`): concourse wall,
tactile guide strips and blister pads, fare gate cabinet + gate closed/open (for a north-south gate line)
+ glass fence (east-west run), ticket booth (a small building: roof, fascia drawn over sprites, facade,
counter = MB_COUNTER), seats, exit mats, 2-wide rear exit arch and the train `StationSign`. The floor is
the platform's staggered paving (Paving_A on even rows, Paving_B on odd rows; the stock PC escalator
metatiles assume the same), so every floor prop has an `_A` and a `_B` version; the painter picks by row.
`export_tileset.py --paint-tosa-port` repaints the gatehouse and the Tosa Port platform (overwrites
Porymap edits to those two layouts).

Station furniture (`dev_scripts/station_furniture/`, same ids in gTileset_UrbanInterior and gTileset_UrbanPlatform):

| Piece | Even map rows (`_A`) | Odd map rows (`_B`) |
|---|---|---|
| Vending machine, top + base (go by the base's row) | 0x240 + 0x248 | 0x241 + 0x249 |
| Rubbish bin | 0x242 | 0x24A |
| Metal bench, left / middle / right (2 or more wide) | 0x243 / 0x244 / 0x245 | 0x24B / 0x24C / 0x24D |
| Metal seat facing left / right | 0x246 / 0x247 | 0x24E / 0x24F |

Give them all collision 1, except the machine's top when it stands away from a wall: leave that walkable and
the player passes behind it. Trainers on benches are ordinary object events on the bench cell.
The bin already answers "empty" when checked (`MB_TRASH_CAN`). For the machine, put a sign bg event on its base
with `Common_EventScript_DrinksVendingMachine` (`data/scripts/vending_machine.inc`): Lemonade ¥400, Fresh Water ¥200,
Green Tea ¥200 (`ITEM_GREEN_TEA`, restores 30 HP).
`export_tileset.py` and `station_dungeon/install.py` rewrite these tilesets without the furniture, so rerun
`station_furniture/install.py` after either.

Fare gates: the gate tiles are solid. Their bg events (`TosaGateway_FareGateNorth/South`) set the gate's
x/y in `VAR_0x8004/5` and run `TosaGateway_FareGate`: no Rail Card → refusal message; otherwise it swaps
in `FareGate_Gate_Open_B`, hides the follower, walks the player two tiles in the direction they face and
swaps `FareGate_Gate_B` back. A new gate on an even row needs the `_A` ids instead. The upper flap starts on
the block above the gate: that block is `FareGate_Cabinet_Flap_A`, and the script swaps it with
`FareGate_Cabinet_Flap_Open_A` at the same time (its y is `VAR_0x8007`). Only even-row blocks have a flap version.
The open gate's lower flap is in the top layer, so it draws over the player's feet. The concourse export is at
223 tiles; the furniture starts at 224, so move that (`station_furniture/kit.json`) before adding more. TEMP: the ticket
booth clerk gives a Rail Card if you have none.

Train sprite: `graphics/train/train.png` is Lo8jd's train, cut from `dev_scripts/train_sprite/lo8jd/sheet.png` by
`export_lo8jd.py`, which also draws the blue rail logo on it (three 64x64 pieces, then the sliding door's frames as 16x16 OBJs). The door must stay at
`TRAIN_DOOR_X` / `TRAIN_DOOR_Y`.

Departure boards: `DepartureBoard_L` / `_R` (0x2D9 / 0x2DA), 2 wide on the upper wall row, art in
`dev_scripts/station_tileset/wall_screens.py`.

## Macros (`asm/macros/event.inc`)

| Macro | What it does |
|---|---|
| `usetrain` | Full flow: checks for `ITEM_RAIL_CARD` (or `VAR_RAILWAY_TUNNELS_STATE` >= 4), says "Where would you like to go?", opens the station map, then boards → departs → warps → arrives. **Returns only if the player cancels or can't ride**; on departure the script never resumes. |
| `settrainstation STATION, MODE` | Sets a station's access. Clobbers `VAR_0x8004`/`VAR_0x8005`. |

`MODE` values:
- `TRAIN_ACCESS_OPEN`: usable now, even if never visited. Also clears "closed".
- `TRAIN_ACCESS_CLOSED`: greyed out as "closed right now", even if visited.
- `TRAIN_ACCESS_LOCKED`: back to the default (usable once visited). Clears both override flags.

Minimal attendant:
```
MyStation_EventScript_Attendant::
	lock
	faceplayer
	usetrain
	release
	end
```

## Specials (for custom flows)

| Special | In | Out |
|---|---|---|
| `TrainStation_CountDestinations` | — | `VAR_RESULT` = number of stations you can reach from here. **Also marks the current station visited.** |
| `TrainStation_OpenMap` (+ `waitstate`) | — | `VAR_RESULT` and `VAR_0x8004` = the chosen station, or `TRAIN_STATION_NONE`. If a station was chosen, the train is parked at the platform when the screen fades back in. |
| `TrainTravel_Depart` (+ `waitstate`) | `VAR_0x8004` = destination, `VAR_0x8005` = `TRUE` to make the train pull in first (story moments), `FALSE` if it's already parked | Never returns (warps). |
| `TrainStation_SetAccess` | `VAR_0x8004` = station, `VAR_0x8005` = mode | — (what `settrainstation` calls) |
| `TrainStation_BufferName` | `VAR_0x8004` = station | `STR_VAR_1` = station name |

Scripted ride to a fixed destination, with no picker (e.g. a story trip):
```
	lock
	hidefollower
	setvar VAR_0x8004, TRAIN_STATION_TEST_EAST
	setvar VAR_0x8005, TRUE      @ train arrives on screen first
	special TrainTravel_Depart
	waitstate
	end
```

## Constants (`include/constants/train_stations.h`)

- `TRAIN_STATION_*`: station ids (indexes into `sTrainStations`). `TRAIN_STATION_NONE` = 0xFF.
- Flags `0x40–0x4F`: one `FLAG_TRAIN_UNLOCK_*` / `FLAG_TRAIN_CLOSED_*` pair per station. The spare
  `STATION_3..7` pairs are there to rename when you add real stations (8 stations max before you need more flags).
- `ITEM_RAIL_CARD` (repurposed Rainbow Pass) is required to ride, until the Tosa Port guard has handed it over
  (`VAR_RAILWAY_TUNNELS_STATE` 4). After that the player can ride even if a full Key Items pocket lost them the card.

## Station states

A station is **closed** if its CLOSED flag is set. Otherwise it is **open** if its town's `visitedFlag`
or its UNLOCK flag is set. Otherwise it is **unvisited** (greyed out, "not visited yet").

## Gotchas

- **Platform layout:** the player must be standing *south* of the track. The train stops with its door
  on the player's column, and the player walks north up to the station's `trackY` row to board.
- **Arrival:** the player is warped onto (`trackX`, `trackY`), hidden, and then steps one tile south.
  That tile must be walkable platform.
- **Visiting = using the attendant.** `CountDestinations` "visits" a station by setting its UNLOCK flag.
  So `TRAIN_ACCESS_LOCKED` on a station with `visitedFlag = 0` also wipes that visit. Give real stations a
  `FLAG_VISITED_*` so that LOCKED behaves as you'd expect.
- `usetrain` always passes `VAR_0x8005 = FALSE`, because the picker has already parked the train. If you
  want the pull-in, call the specials directly.
- `usetrain` calls `hidefollower` for you. Do the same if you call `TrainTravel_Depart` directly.

## Adding a station

1. Add an id in `include/constants/train_stations.h` and bump `TRAIN_STATION_COUNT`.
2. Add a row in `src/data/train_stations.h`: name, map, `trackX/Y` (map tile, no `MAP_OFFSET`),
   `visitedFlag`, and the unlock/closed flags.
3. Rename a spare flag pair in `include/constants/flags.h`.
4. Add the station's node, label and edges to `dev_scripts/train_ui/network.json`, then regenerate the map art:
   `python3 dev_scripts/train_ui/export_station_map.py` (needs Pillow). Never hand-edit the generated
   `graphics/train_map/*` or `src/data/train_station_map.h`.
5. Put an attendant that runs `usetrain` on the platform.

## Outdoor track and level crossings (area tilesets)

`gTileset_General` has no room for scenery track, so the outdoor rail kit lives in the secondary
tileset of each area that has railway. `python3 dev_scripts/rail_tileset/install_area_kit.py [SECONDARY ...]`
(needs Pillow; default `petalburg`) appends it after the tileset's own tiles/metatiles at the bases in
its `KITS` table; rerunning rewrites the same range, so Porymap edits inside the kit are lost. To add
an area, add a `KITS` row (tile base after its last used tile, metatile base = its metatile count,
rounded up to a row of 8) and rerun. Slateport, TosaPort and Mauville are nearly out of tiles.
If a merge conflicts on a kit tileset's binaries, take the other side's `metatiles.bin` and
`metatile_attributes.bin` (both, so their lengths match) and rerun the installer; it keeps everything
below the kit bases and rewrites the kit on top.

What one install adds (Petalburg: tiles 320-378, metatiles 0x290-0x2E7; render with `--preview DIR`):

| Picker row | Contents |
|---|---|
| 0x290 | track on grass: H, V, foot crossing H/V, buffer W/E, buffer N/S |
| 0x298 | the same on sand |
| 0x2A0-0x2AF | 2x2 curves on grass: ES, WS, EN, WN blocks |
| 0x2B0-0x2C7 | warning sign (top/bottom), raised barriers facing E and W (top, mid, cabinet) |
| 0x2C8 | lowered barrier: cabinet E, arm 1-3 E, arm 3-1 W, cabinet W (on grass) |
| 0x2D0-0x2E7 | lowered arm segments over a 3-wide sand path: left edge, middle, right edge rows |

- Rails are a palette-3 overlay over the ground's own tiles, layer COVERED (top BG empty, which the
  train sprite needs). Signs use palette 4, whose spare slots 3-5 hold yellow / dark yellow / black.
- The warning sign's top and the raised arm draw over sprites (LAYER_NORMAL); cabinets, the sign
  post and lowered arms are COVERED. Collision is up to the map: block the cabinets and sign posts,
  and the lowered arm's tiles while it is down.
- Barrier pieces have labels (`METATILE_Petalburg_CrossingBarrier*`, `METATILE_Petalburg_CrossingSign_*`),
  so a script can raise or lower one with `setmetatile` + `special DrawWholeMapView`.
- `export_rails.py` is retired as an installer (its General slots now hold the Centre/Mart); it is
  still the art source for the track pieces.

## Palm's ride: the sea line opens (December 2026)

The owner's request: Professor Palm rings after an arc near that point of the story and asks to meet at Juran City's station; he talks to the
guard, the two of them ride to Corral City together, and on the way, inside the train, he asks how the journey's going and remarks on what
the player has done. Built in `data/scripts/palm_train.pory`.

- **Until then the sea line is shut.** Pokétopia Gate and Corral City no longer open on reaching Juran City: a road joins the two, so both
  wait for Palm. Juran's platform guard says the line is shut while the bridge is checked. Saves that have been to Corral City already
  aren't affected.
- **The call** comes once the Desalination Plant is over (`VAR_DESALINATION_STORY` ≥ `DESALINATION_OVER`), on the next visit to Inka City
  after Mo's call, or to Changu or Juran City. Palm waits on Juran's platform from then on, call or no call.
- **The platform:** talk to Palm (or the guard sends you to him). He shows the guard the bridge report, the train pulls in, Palm boards
  first (`special TrainTravel_DepartWithCompanion`, `VAR_0x8006` = his local id).
- **The carriage** (`MAP_TRAIN_CARRIAGE`, gTileset_TrainCarriage, `dev_scripts/train_carriage/`): 11x5, the size of the train sprite. The
  sea and the bridge's rail go past the windows (16 frames, `TilesetAnim_TrainCarriage`), and the view's palette follows the time of day.
  Palm asks how you're finding Tosa (three answers), then talks about the Pokédex, the plant, and up to three of: the petition, Tycoon Lee
  or Grand Table's contract, the ranch or Uncle Seng's allotment, Choi's carrots. Then your lead Pokémon.
  `special TrainTravel_LeaveCarriage` (`VAR_0x8004` = station, `VAR_0x8006` = who gets off with you there) fades out to the station.
- **Corral City's platform:** Palm gets off first and steps aside, says goodbye, and both stations open.
- Flags: `FLAG_PALM_CORRAL_CALL`, `_BOARDED`, `_DONE`. Palm isn't in Telok Town between the call and the goodbye.
