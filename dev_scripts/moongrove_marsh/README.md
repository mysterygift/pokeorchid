# Moongrove Marsh

A mangrove labyrinth, crossed in the rowboat from Tork's Gym.

- `marsh_maze.py`: the labyrinth and its solver (seed 218). It proves that there's a way home from everywhere, at both tides.
- `marsh_art.py`: willows, banks, mud, races and the gaps that lead to the groves.
- `build.py --preview <folder>`: draws the four maps. `--write` (`marsh_install.py`) installs them. **Never run it after editing the maps in Porymap.**
- `play.py`: headless proof. Each part takes under two minutes, so run them side by side.
- In the game: `src/moongrove_marsh.c` (tides), `src/hidden_grotto.c` (the ways into the groves).

Tides: high from 9 to 3, low from 3 to 9, twice a day. At low tide the flats can be waded; at high tide they're water, and the races turn into currents.
The tide is read on the way in and holds until the player leaves.

| Find | Tide |
|---|---|
| Damp Rock, Dusk Stone, Black Sludge, Prism Scale | any |
| Toxic Orb, Ability Capsule | high |
| Shiny Stone, PP Max | low |
| Spring grove: Leftovers, Sliggoo Lv 34 | any |
| Wreck grove: Reaper Cloth, Dhelmise Lv 36 (night only) | any |
| Hollow grove: Swampertite, Trevenant Lv 36 | any |
