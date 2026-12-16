# Senoko City Gym (Gym 5, Electric, Leader Mo)

Option C, "Lights across Tosa", is the one in the game. A and B are kept as drawings. Run Python with `.venv/bin/python -B`.
Solvers: `clang++ -O2 -std=c++17 -o grid grid.cpp` (same for `wind`, `cable`), then set `GRID=` to the result.

| | Sheets | Drawn by | Proved by |
|---|---|---|---|
| C, Lights across Tosa (built) | 06, 07, 08 | `tosa.py`, `sheets_c.py` | `grid.cpp`, `tosa.py` (cells), `play.py` (in game) |
| B, Laying the line | 02, 03 | `sheets_b.py` | `cable.cpp`, `cable_steps.py` |
| A, Into the wind | 04, 05 | `sheets_a.py` | `wind.cpp` |
| Power Plant turbines, V1 then V2: packed by `dev_scripts/power_plant_tileset` | 09-13 | `turbines.py`, `turbines2.py` | |

`kit.py` is the shared drawing kit, `layouts/` holds the puzzles.

## The puzzle
- 12 places, each 1-3 MW; supply 6, +1 for each turbine (Telok, Timah). A switch in one place lights or cuts another. Gates open when both sides are lit.
- Shortest way: 15 switches (2 are turbines), 296 steps. 4,225 positions, none trapped. `grid solve layouts/C_tosa.txt`; `grid tosa seed seconds lo hi` searches for others.
- After the Badge everything is lit. The guide resets the board at any time, so you can play it again.

## In the game
- `src/senoko_gym.c`: the board. VAR_TEMP_0 = places with power, VAR_TEMP_1 = turbines started, FLAG_TEMP_11-16 = people in the dark. Nothing new in the save.
- `data/maps/SenokoCity_Gym/scripts.pory`: switches, Trainers, Mo, the guide.
- `install.py` writes the tileset (435 of 512 tiles, 457 of 512 metatiles, 7 palettes), the layout and `src/data/senoko_gym.h`, and checks them against the drawing. `--maps` also writes map.json: not after editing it in Porymap.
- Object events 1-6 in map.json must stay in order (`sPeople`).

## Tested with play.py, in a copy of the repo
After every switch the whole live map is compared with the drawing, pictures and walls.
- `route`, `full`: the shortest way; all five Trainers, Mo, the Badge, every light on, walking out; with a follower Pokemon.
- `extras`: a refused switch, saving and loading, the guide's reset, leaving, losing, another go after the Badge.
- `wander`: 30 switches at random.

Not tested: how hard the battles or the puzzle feel, sound, real hardware.
