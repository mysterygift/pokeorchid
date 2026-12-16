# Inka City Gym (Frea, Ice type)

**Design A, the four halls, is built into the game.** Design B was the alternative and is only drawn. The approved sheets are in `mockups/`, the layouts in `halls/`.

## Rules, the same in both designs

- **One press of A on a control tile moves its machine to its next position.** There are no menus. After the last position it goes back to the first.
- **Cranes** hold one container for good and have 3 or 4 fixed positions. Going from one to the next can swing, turn, raise or lower the load, or several at once.
- **Containers** are walls at ground level and floors on top. Each is one level high, three cells long, and covers different cells when turned.
  - Long (red): a bridge or a step.
  - Ladder (amber): has a ladder on its long side, so you can climb on from the level below.
  - Reefer (blue): its roof is ice, so you slide. On the floor it freezes any coolant pool it touches. Lift it and the pool thaws.
- **Belts** change direction. They carry you, and any loose container on them rides to the other end.
- **Platforms** set off the way their arrow points when you step on, and stop at the end of the track or at an obstacle. The control tile turns the arrow.
- **Blocked:** if a load's next position is taken, the crane buzzes and stays where it is.
- **Heights:** floor, level 1 (yellow edge), level 2 (blue edge), level 3 (white edge). You change level by ladder, container or doorway.

## Never trapped

`yard safe <hall>` follows everything you can still do, also after the way out is open. In all four halls the count of trapped positions is 0:

- from the way in;
- coming back in through the far door, when the machines are at their first positions and you are on the far side;
- with each Trainer standing wherever they may have walked up to you. This is why Trainers see only 1 to 3 steps (the `sight` lines): at 4 steps, some in halls 2 and 3 could block the only way.

Run it again after changing a layout, a rule or a Trainer.

## Terminal, lift and progress

- A terminal by each way in resets that hall. In halls 2 to 4 its lift goes to the entrance; in hall 1 it goes to the furthest hall you have reached (`VAR_INKA_GYM_HALL`).
- Machine positions survive battles, menus, saving and loading. Leaving a hall, or going through a door, puts them back.
- After the battle Frea offers the lift down.

## Design A: four halls (built)

Four halls, each its own map, joined by curtained doorways. You get through one to reach the next.

| Hall | Size | Machines | Shortest way | Ends at |
|---|---|---|---|---|
| 1: belt and cold store | 13 x 17 | 2 cranes, belt | 8 presses, 73 steps | level 1 |
| 2: platforms | 17 x 17 | 2 cranes, 2 platforms | 11 presses, 4 rides, 106 steps | level 2 |
| 3: three cranes | 17 x 17 | 3 cranes, coolant pool | 19 presses, 118 steps | level 3 |
| 4: the yard | 17 x 21 | 4 cranes, belt, platform | 18 presses, 2 rides, 169 steps | Frea, level 3 |

- In all: 56 presses, 6 rides, 466 steps. Every machine is needed for the shortest way.
- Cold Storage takes about 62 inputs to reach its boss, with two kinds of machine.
- Belts here only carry containers: no belt can be walked on in these four halls.
- Trainers: one in hall 1 (level 1), two in hall 2 (level 2 and level 1), two in hall 3 (level 1 and level 3), two in hall 4 (floor). All stand beside the route.

## Design B: the cold shaft

One puzzle over three floors of 13 x 17. Doors join the floors, and cranes carry loads between floors through an open shaft, so you often move something you can't see.

- 4 cranes, a belt and a platform. Shortest way: 10 presses, 2 rides, 129 steps. All six machines are needed.
- It is shorter and gentler than A. There are no teaching halls.
- Floor 3 is mostly open shaft.
- The machines' positions must be saved across three maps, which takes about two saved variables.
- Trainers: one on floor 1, four on floor 2. Frea is on floor 3.
- Not tested in the emulator: doors between floors and loads that change floor.

## New art

- Reused as it is: the Cold Storage floors, ice, walls, pipes, fans, cooling units and shipping containers, with their palettes.
- New: containers turned end-on, ladder container, steel decks at three heights, pits and platform tracks, platform, belts, coolant pool, crane (mast, cab, jib, hook), control tiles, strip-curtain doorway.
- Tile budget for the Gym's own tileset: 305 of 512 tiles, 239 of 512 metatiles, and the seven Cold Storage palettes. No new palette.
- Frea uses her own sprite, which is already on `dev`.

## Code

1. `src/inka_gym.c` is the engine and `include/inka_yard.h` the rules. The solver includes the same header, so the puzzle that is proved is the one that runs.
2. Hooks: walking collision, sight and path collision, height, and the ground under the player in `src/event_object_movement.c`; stepping on a platform in `src/field_control_avatar.c`.
3. Cranes and moving loads are sprites. Containers at rest are map tiles.
4. If the load is out of view, the camera goes to it, shows the move and comes back.
5. All scripts and text are in `data/maps/InkaCity_Gym/scripts.pory`; halls 2 to 4 only point to it.

## Tested in the emulator with `play.py` (2026-12-16)

After every action the machines are compared with the solver and every cell of the map with the sheets' drawing.

- `route`: the shortest way through all four halls, door to door, up to Frea.
- `full`: all seven Trainers see you, walk over and battle; then Frea, the Badge and her lift.
- `extras`: doors both ways, reset, the lift both ways, out to the city and back, saving in mid-hall, loading and finishing.
- `wander`: 56 presses at random controls in all four halls, 12 of them blocked. The way out stayed open after each.

Not tested: losing a battle in the Gym, how it sounds, real hardware, and balance (battles in the tests are fixed so that you win).

## Files

- `install.py` writes the tileset, layouts, sprites and `src/data/inka_gym.h`. With `--maps` it also writes the four `map.json` files: not after editing them in Porymap.
- `yard.cpp` solver (`clang++ -O2 -std=c++17 -o yard yard.cpp`), `search.cpp` layout search, `halls.py` places the Trainers
- `art.py`, `crane.py`, `paint.py`, `sheets.py` drawing
- `play.py` emulator tests, `gif.sh` makes a GIF from `play.py film2`
