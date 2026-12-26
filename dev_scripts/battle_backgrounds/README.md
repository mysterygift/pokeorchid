# Localised battle backgrounds

The map preview art kit (`dev_scripts/map_previews/`), adapted to draw a battle background for a place, to
the background's real size and limits. Every outdoor place and cave with battles has one, in the game
(the first six are on dev; the rest wait on the owner's look on `claude/battle-backgrounds`).

```
.venv/bin/python -B dev_scripts/battle_backgrounds/build.py [--module scenes_x] [key ...]  # mockups/v1
.venv/bin/python -B dev_scripts/battle_backgrounds/install.py OUT_DIR [key ...]  # files + exact round-trip check
.venv/bin/python -B dev_scripts/battle_backgrounds/install.py --game             # into graphics/ and the table
```

After changing a picture: rebuild its module, then `install.py --game` (it converts every picture again and
rewrites `src/data/battle_backdrops.h`). Each scene file has `PLACES`, `WHERE` (key -> MAPSEC_/MAP_ ids) and
optionally `KEEP` (maps that keep their environment's own background, such as a cave inside an outdoor section).

| File | What it does |
|---|---|
| `bbkit.py` | Widens the preview kit's canvas, the battle camera, the two floor pads, the finish (soften, Gen 3 saturation, 5-bit colours), palette packing, night palettes, budget stats |
| `scenes_v1.py` | The six first places (and the shared `KEEP` list) |
| `scenes_tosa_*.py`, `scenes_tiksi_*.py`, `scenes_sevii_*.py` | Every other place, by region |
| `render_map.py` | Draws a map's layout to a PNG, to draw a place from |
| `build.py` | Renders each place: the bare picture, the wide canvas, the night version, and both in the battle screen; contact sheets |
| `frame.py` | Puts a picture into the battle screen with the Orchid tray, healthboxes and stand-in Pokémon (the battle UI mock) |
| `install.py` | Converts a picture into `tiles.png`, `map.bin`, `palette.pal`, `palette_night.pal` and draws them back to prove they match |

## How battle backgrounds work in this tree

- **Where it goes.** BG3: tiles at char block 2 (0x8000), a 64x32 map (two 32x32 screen blocks) at screen
  block 26, palettes loaded into BG palettes 2, 3 and 4. `LoadBattleEnvironmentGfx()` in `src/battle_bg.c`
  loads it at the start, `LoadChosenBattleElement()` cases 3-5 reload it after the bag and party screens,
  and `DrawMainBattleBackground()` puts it back after move backgrounds (Psychic etc.) and terrains.
- **What shows.** 240x112, tile rows 0-13. The Orchid tray (BG0) is opaque from row 14 down, so the lower
  part of the player's pad is always hidden, as in vanilla. The enemy's healthbox covers about x 5-130,
  y 14-44 and the player's about x 110-238, y 80-112; the enemy sprite stands at 176,40 and the player's
  back sprite at 72,80 (64x64 each). So a place's landmark wants the upper middle or the right, round the
  enemy.
- **Scrolling.** The intro slide is a window wipe (WIN0H), not a scroll. Move animations shake BG3 sideways
  (`AnimTask_HorizontalShake`, power / 10 + 3 px: about 13 px for Earthquake). The picture is therefore drawn
  16 px wider each side, and the map wraps round onto it (columns 30-31 and 62-63). Rows below 13 and
  columns 32-61 are never seen; the converter fills them with copies, costing no tiles.
- **Tiles.** At most **512** (0x8000-0xBFFF; BG0's map starts at 0xC000). After the intro, move-animation
  layers BG1/BG2 use char block 0 at tiles 0x200 and 0x300, so nothing else writes there. Vanilla uses up to
  256, the current Orchid placeholders up to 289. V1 pictures use 310-432, flips included.
- **Palettes.** Three, of 15 colours each (colour 0 shows the backdrop and is never used), one per 8x8 tile:
  up to 45 colours if the sky, the scenery and the floor keep mostly to their own tiles. V1 uses 12-21
  colours in 1-3 palettes. Vanilla uses 2.
- **Tilemap.** 16-bit Gen 3 entries: tile 0-1023, h/v flip, palette 2-4. Built with `.4bpp.smol` tiles and
  a `.smolTM` map like the Orchid ones; one place is 10-14 KB of tiles before compression, 4-5 KB after.
- **Floor pads.** Part of the picture, not separate sprites: the enemy's centred about 176,63 (124x30), the
  player's about 66,117 (156x42, mostly under the tray). A real disc that size would come out as a long egg in
  perspective, so like Gen 3 and 4 the scenery and the floor are in perspective and the pads are flat ovals
  laid on it, a little fuller on the near half, shaded the Gen 3 way (outline, near bevel, lit far lip,
  paler middle, highlight) in the place's own floor colours. Each pad must lie on open floor: `build.py`
  prints, for each pad, how many floor pixels there are between its top edge and the first wall, water, tree
  or scenery above it (`pad_clearance()`, from the depth buffer). Aim for at least 5; if a place falls short,
  lift its horizon (`hz`), and if that isn't enough, set the wall or water further back.
- **Entry animation.** Separate art on BG1/BG2 (`ENVIRONMENT_ENTRY`, e.g. the tall grass sweeping across).
  A place keeps the entry of its kind of ground (grass, sand, rock, building), so no new entry art is needed.
- **Time of day.** Already in: each Orchid environment has `palette_night.pal` over the same tiles, chosen by
  `IsBattleNight()` (`TIME_NIGHT` only; evening uses the day palette). A night version can therefore change
  colours only, never shapes: the renderer pairs every day colour with its night colour, so the packing
  always leaves room for both. Underground places keep their day colours.

## How places get their own background (as built)

Keep the gameplay environment exactly as it is (`gBattleEnvironment` from the metatile and the map's battle
scene: Secret Power, Nature Power, Camouflage, the entry animation and the intro slide) and add a
**backdrop**: graphics only.

1. `struct BattleBackdrop { const u32 *tiles, *tilemap; const u16 *palette, *paletteNight; }` and a table
   of them in `src/data/battle_backdrops.h`, files in `graphics/battle_environment/place_<name>/`.
2. A lookup table, `{ MAPSEC_ROUTE_403, BACKDROP_ROUTE_403 }`, keyed by map section (so Route 311 East and
   West share one), with a per-map table checked first for exceptions (a cave's own picture, or NULL to keep
   the environment's). Section entries only apply to outdoor and underground maps, never indoor ones.
3. One helper in `battle_bg.c` that returns the tiles/map/palette to load: the backdrop if the place has one
   and the battle would otherwise use its natural environment; else today's environment. It is called from
   `LoadBattleEnvironmentGfx()` and `LoadChosenBattleElement()` cases 3-5, so the bag/party return, move
   backgrounds and terrains all fall back to it. Frontier, link, legendary, Leader, Champion, Club and debug
   battles keep their own backgrounds, as now.
4. Battles on the water (surfing, fishing) keep the water/pond environment unless a place is given a
   water version of its own.

**Save data: unchanged.** The choice comes from the current map at the start of each battle (already in the
save), and every table is const ROM data: no flags, vars or save fields. ROM cost, measured with the build's
own compressors on the V1 six: 4.6-5.7 KB a place (tiles, map and both palettes), so a hundred places come to
about half a megabyte.

## Art rules the renderer follows

From the map previews and the owner: Gen 3 muted colour with clear shading (`finish()` grades the
saturation), light dithering only on large surfaces (V1: 1.4-3.3 %), real perspective, darks never too dark
except a cave's way on, each place drawn from its finished map, any writing in the invented script
(`dev_scripts/gateways/sign_font.txt`). Battle backgrounds also keep the floor open where the pads are, keep
busy detail away from behind the Pokémon, and put the landmark where the healthboxes leave it visible.

## V1 places

| Key | Place | Map | Notes |
|---|---|---|---|
| `route403` | Route 403 (Tiksi desert) | `Route403` | Sandstorm, ruined round tower and walls on the terrace, sand pads |
| `route315` | Route 315 (Tosa coast) | `Route315` | Beach, palms and forest, the plant's two intake pipes out to sea |
| `damp_path` | Damp Path (cave) | `DampPath` | Brown cave with boulders and pools, the way on into the dark; no night |
| `kantu_peak` | Kantu Peak (snow) | `KantuPeak` | Snow shelf, the cascade off the red rock terraces, firs, snowfall |
| `galangal_forest` | Galangal Forest | `GalangalForest` | Clearing on the sandy path, round trees, canopy, light shafts, ginger |
| `victory_village` | Victory Village (landmark) | `PokemonLeague` | The battle court, hedge and stone lanterns, a red-roofed house, the palace on the summit |

## Waiting swaps

- **Holon (G15).** `scenes_tiksi_more.py` draws Holon Lake, Holon Village and Mirage Forest as the maps are in the game
  today (red roofs). The G15 look (grey stone houses, tuned pillars, the volcano) is kept beside them: when Holon is
  rebuilt, set `HOLON_LOOK = "g15"` in that file, rebuild the module and run `install.py --game`.

## The League's rooms

`scenes_league.py` draws the four Elite Four rooms and the Champion's room. They are indoor maps, so they're in the
per-map table. Each room's court is a platform with an eight-sided hole either side showing the layer beneath (the
map's hexagons are holes, not pillars); the uplighters along the back wall each throw a cone of light up it.
Rooms 1-3 were rethemed for Tosa's Elite Four (owner, 26 December 2026): Siya's Ghost (`lg_room1_ghost`), Fue's Fire
(`lg_room2_fire`), Stern's Steel (`lg_room3_steel`); the rooms themselves were recoloured to match by
`dev_scripts/league_town/retheme_rooms.py` (palettes 07-09 and each room's own pit tiles). `lg_room1`-`lg_room3` are
the rooms as Hoenn left them, kept as mockups. Mawray's room 4 (Dragon) kept its spikes. The rooms have no night.
If a room's colours change, change both `ROOMS` here and `THEMES` there: the ring's far half and the rims' middle band
are one palette slot in the rooms.

## Story interiors

`scenes_interiors_a.py`, `_b.py` and `_c.py` draw 14 indoor places and Ashfall Cave (owner, 26 December 2026), one
picture per place, each for every room of that place: Torrent's base under Changu Airport, the control tower, the
Holon lab (drawn from the Research Tower 2F as it is on dev; redraw it when G16's rebuild lands), the Sevii Lab, Silph
Co., the Power Plant and the Desalination Plant inside, Tosa Port's cold store, Matt's ship inside, the Juran casino, the
Industrial Park units, the punks' den (with the den's own Koffing tag, cut from its tileset), Resort Gorgeous and Ashfall
Cave. All three share one camera: eye 2.4 high, horizon 16, back wall at 13.5 (about 13 map squares across), so props
read at map size. Use it for any new interior. The ship's deck keeps `tx_matt_ship_deck` (in the map's rain);
`in_ship_deck` is a sunny mockup only.

## What falls back on purpose

Indoor maps keep their battle scene (Gyms, buildings) unless they're in the per-map table (the League's rooms and the story interiors); underwater maps and battles on the water keep the water;
Routes 312-314 are open sea; the lake caves, the Cliffs and the snow test map are in `KEEP`. Groudon, Kyogre and
Rayquaza keep theirs. On a map whose battle scene is the lake (the rice terraces) only surfing keeps the lake.
