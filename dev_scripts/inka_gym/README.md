# Inka City Gym (Frea, Ice type): design notes

Nothing here is installed in the game. The sheets are in `mockups/`, the layouts in `halls/`.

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

## Reset

- The solver tries every position that can be reached. Frea can be reached from all of them, so you cannot get stuck.
- A reset tile by each entrance puts that hall's machines back to the start. It is there for convenience; the sheets do not show it.
- Positions survive battles, menus, saving and reloading.

## Design A: four halls (recommended)

Four halls, each its own map, joined by curtained doorways. You get through one to reach the next.

| Hall | Size | Machines | Shortest way | Ends at |
|---|---|---|---|---|
| 1: belt and cold store | 13 x 17 | 2 cranes, belt | 8 presses, 73 steps | level 1 |
| 2: platforms | 17 x 17 | 2 cranes, 2 platforms | 11 presses, 4 rides, 106 steps | level 2 |
| 3: three cranes | 17 x 17 | 3 cranes, coolant pool | 19 presses, 118 steps | level 3 |
| 4: the yard | 17 x 21 | 4 cranes, belt, platform | 18 presses, 2 rides, 169 steps | Frea, level 3 |

- In all: 56 presses, 6 rides, 466 steps. Every machine is needed for the shortest way.
- Cold Storage takes about 62 inputs to reach its boss, with two kinds of machine.
- Leaving a hall resets its machines. Finished halls should stay finished: one saved variable, and a lift by the entrance to the furthest hall reached. Neither is on the sheets.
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

## New C code

1. `src/inka_gym.c`, about 450 lines, plus `yard.h`, the rules. The solver uses the same `yard.h`, so the puzzle that was proved is the one that runs.
2. Four small hooks: walking collision, player height, the ground type under the player, and stepping on a platform.
3. Crane, hook and moving loads are sprites. Containers at rest are map tiles, so they do not use up the limit of 16 people and objects.
4. When you press and the load is out of view, the camera goes to it, shows the move and comes back.
5. Still to write: door warps, the lift, reset tiles, final sounds, and the Gym's trainers, scripts and text.

## Tested in the emulator (a throwaway copy of the game)

- All four halls of design A, played from the entrance to the end by `replay.py`. The machines matched the solver after every press and ride.
- That covers: cranes swinging, turning, raising and lowering, stacked containers, ladders up to level 3, sliding on ice, platform rides and arrow turns, the belt moving a container, and the camera going to a load and back.
- In an earlier test yard: machines keep their positions after a trainer battle and after saving, resetting and reloading. They go back to the start after leaving the map.
- Faults found and fixed: a second player figure after reloading, and a front wall you could walk along.

## Not tested

- The trainers in these halls: they only stood there during the replays.
- The belt carrying the player.
- Doors between halls, reset tiles and the lift (not written yet).
- Wrong turns in the real game: the solver checks every position, but the replays follow only the shortest way.
- How hard it feels to a person.

## Files

- `yard.h` rules, `yard.cpp` solver, `search.cpp` layout search
- `art.py`, `crane.py`, `paint.py`, `sheets.py` drawing; `halls.py` places the trainers
- `prototype/` the engine test, `install_proto.py` (writes to a copy you name, never to this repo) and `replay.py` (plays a whole solution)
