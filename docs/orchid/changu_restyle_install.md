# Changu base, warehouse, control tower and Gyms: restyle install list

Status: **installed on 17 December 2026** (branch `claude/changu-restyle`), with the copies in the two plants, listed next. The owner lifted the hold that day, once both plants were on dev.

To redo the search, which compares finished pixels on every map and writes nothing:
`.venv/bin/python -W ignore -B dev_scripts/airport_ops_tileset/where_used.py`
It skips the secret bases and any map paired with the snow copy of General.

## The copies in the two plants

**Power Plant: `dev_scripts/power_plant/changu_copies.py yard|basement|stripes|outlines|doorways [--write]`.** Every metatile keeps its id, behaviour and collision. Don't run `install_outside.py` or `install_basement.py`: they'd put the old art back.

- **Yard: installed.** The big crate, loaded pallet, air containers and two blue drums: 15 metatiles, 38 cells, nothing else changes. They go in the tile slots the old ones leave and take colours that no tile of the yard used, in any frame. 14 slots are free now (there were 10). Pictures: `dev_scripts/power_plant/mockups/changu_yard_before_after.png`.
- **Basement (B1F): installed**, after the owner saw it and said yes, with dark doorways. The whole room is the hideout's walls, floor and props, so its look changes. It was made with `basement --write`, then `stripes --write`, which gives the arcs' floor stripes their dark half back, then `outlines --write`, which gives the burnt-out transformer its navy edge back, then `doorways --write`, for the dark inside of the open doorways and the lift. 16 tile slots are free and every palette is full; palette 12 ends with both outline colours, (41, 49, 90) and (32, 32, 48), and the floor's. Pictures: `dev_scripts/power_plant/mockups/changu_basement_before_after.png`.
- **Stairs: nothing to do.** They're the museum's, not the tower's. The Generating Hall's lift has the new tower's one changed row of pixels (086fd0157b).

Each part is for running once, on the old art. Running it again changes nothing you can see, but can move tiles about.

**Desalination Plant: done.** Its only copies were the blue drum (0x282), the orange drum (0x284) and the sacks (0x28C), all outside. `airport_ops_tileset/copies.py` redraws them from the installed warehouse, in palette 10, which only the drums used; ids, collision and every other block are unchanged. Its rooms and the ruin have no copies. Don't run `desalination_plant/install.py` as it is: it would put the drums and sacks in the old palettes. Picture: `dev_scripts/desalination_plant/mockups/changu_copies_before_after.png`.

## If you run the scripts again

- `airport_ops_tileset/install.py` and `changu_gym/install.py` (no `--maps`) can be run again.
- **`senoko_gym/install.py` can't, for now.** It borrows the tower's walls and screens, which have changed, and its own are meant to stay as they were. It stops with "a tile on no palette" and writes nothing. To run it, first point its `tower` pair at a copy of `data/tilesets/secondary/changu_tower` from before this change (commit 065f5c0a1d).
- `airport_ops_tileset/shade.py` adds the 28 shaded floor cells (0x2B0 to 0x2CB) to the hideout. Run on its own, it shades ChanguAirport_HiddenBase. The install only adds the cells, never touches the map.

## Open doorways

The open blast door is dark inside, with the floor running in (`base_depth.blast_door(True)`, the owner's pick, 17 December): the flat slate one could pass for a shut door. It's in the Torrent hideout (main floor, B1F and B2F, no map edits) and the Power Plant's basement. Picture: `dev_scripts/airport_ops_tileset/mockups/open_doorway_before_after.png`.

## What was tested

- Collision and behaviours are the same as before on every map. The base, warehouse and tower kept all their metatile ids.
- The same walk was done in the emulator on a build from before and one from after: every floor, the warehouse's sliding panel, both warp pad directions, the lifts and their doors, the stairs, the Gym's reception, desks, pass doors (shut and open) and lift, and two switches in the Senoko Gym. The player ended in the same place every time.
- Power Plant: the same walk before and after, in the yard (calm, and after the explosion) and the basement (no lines, one thrown by hand, two, three, all of them, and after Shelly), with arcs live and out and blast doors shut and open. Same places every time. The battles with Shelly and her grunts weren't fought.
- Not tested: the Trainer battles, or the Gym's green and blue doors opened by their own pass (they were walked through with the badge).

Pictures from the game: `dev_scripts/airport_ops_tileset/mockups/installed_before_after.png`, `dev_scripts/changu_gym/mockups/09_in_game_before_after.png`.

## What changes, and where it is kept

| Tileset | Maps | New art | How it gets installed |
|---|---|---|---|
| `gTileset_ChanguBase` | ChanguAirport_HiddenBase, _B1F, _B2F | `base_depth.py` | `airport_ops_tileset/install.py`, use `base_depth_mock.new_set()` |
| `gTileset_ChanguCargo` | ChanguAirport_Cargo | `cargo_depth.py` | the same run: use `cargo_depth.new_set()` |
| `gTileset_ChanguTower` | ChanguAirport_Tower, _TowerFloors, _TowerLift | `tower_depth.py` | the same run: use `tower_depth.new_set()` |
| `gTileset_ChanguGymPrimary` + `gTileset_ChanguGym` | ChanguCity_Gym, _2F to _6F | nothing of its own | run `changu_gym/install.py` **after** the tower: it copies the installed tower |
| `gTileset_SenokoGym` | SenokoCity_Gym | **only the switch** (`senoko_gym/switch_depth.py`, **V2**, the owner's pick). Its walls and screens stay as they are | use `switch_depth.v2` for `tosa.cabinet`, then `senoko_gym/install.py` **before** the tower: it draws its walls and screens from the installed tower |

## What must not move

Checked on 17 December: with the same piece names, sizes and order, `install.py` gives every piece its present metatile id and collision. The scripts and C code need these:

- `METATILE_ChanguCargo_SlidingPanel` and `_Top`: `data/maps/ChanguAirport_Cargo/scripts.pory`
- `METATILE_ChanguTower_Lift_Door` and `_CabLift_Door`: `src/field_door.c`
- `METATILE_ChanguTower_LiftCar_Wall0` to `2`: `src/field_specials.c`
- The Gym's doors, desks and lifts: `src/data/changu_gym.h`, which its own install writes. Its ids do move, and its maps are rewritten with them.

The two lift doors in `graphics/door_anims/` can stay: the tower keeps its dark walls (the owner's pick, 17 December), and the lift's middle cells haven't changed.

## Doorways

Every doorway was checked against the wall and floor beside it. The fixes are in the new art, except for two places, both done:

- **Map:** in `ChanguAirport_Tower`, the floor cells (11, 22) and (18, 22), under the hall's lift and stairs, go from "lino" to "lino, shade" (`tower_depth.SHADE_FIX`). Every other doorway already has the shaded floor.
- **Changu Gym:** the wall ends beside a way through have their outline carried up to the top (`kit.post()`, called from `plan_a2.py`).

## Sizes (504 tiles at most in the first three)

| Set | Tiles | Palette clashes |
|---|---|---|
| Base, everything in | 349 | 0 |
| Warehouse | 426 | 0 |
| Control tower | 450 | 0 |
| Changu Gym | 680, over its two tilesets | 0 |
| Senoko Gym | 435 | 0 |

## The last base pieces

Drawn on 17 December (`mockups/base_v2/6_last_pieces.png`): floor hatch shut (base and warehouse) and open (warehouse only), the four turning chairs in the tower's red, and the seven edge pieces. No ids or collision change.

- **Edges: V2, steel wall tops** (`base_depth.steel_edge`, the owner's pick, 17 December). It's what `new_set()` uses. No map uses the edge pieces yet.
- **New cells, added at the end so nothing moves:** the floor in shade, and the rock wall's two ends.
- **Floor shade** is placed in ChanguAirport_HiddenBase only (69 cells). B1F and B2F are the owner's, still being laid out, so their maps weren't touched: use the shaded cells there when they're furnished.
- The five crates carried over from the old map (590, 591, 598, 606, 621) stay as they are, in palette 12.

## Left alone

- **Crates** in Tosa Port, Wavebreak Town, South Tosa Reserve, the Night Safari, Palm Labs and the airport hall: older art the warehouse borrowed, not part of this set.
- **Juran casino cage:** borrows the tank creature's shape, and the creature isn't changing.
- **Bura, Timah, Faber, Moongrove, Corral and Inka Gyms:** they share none of this art and already sit close to vanilla.
