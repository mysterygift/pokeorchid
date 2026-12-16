---
name: gen3-building-tiles
description: House rules and workflow for designing, mocking up and installing new building / structure tiles (exteriors, gatehouses, decks, signs) into this game's Gen 3 tilesets (gTileset_General, gTileset_TosaPort). Also covers the depth pass: redrawing flat interior props, furniture and counters (hawker centre, Mart, Pokémon Centre) in 3/4 perspective with shading. Use before drawing or re-shading any metatile art, picking colours or outlines, sizing doors and windows, adding a building to a map, or packing tiles into a tileset.
---

# Building tiles for this game (Gen 3 / pokeemerald)

These are the owner's standing art rules plus the technical facts learned while building the
S2 station, route checkpoint, guardhouse and wooden lookout (Dec 2026). Follow them for any new
building or structure.

## How to work

1. **Mockups first.** Render options as PNG sheets (scaled 3x, on real ground metatiles, with
   the player / an NPC sprite for scale) and let the owner pick. Do not touch a tileset until a
   design is approved. Iterate on the chosen one; keep earlier rounds for comparison.
2. Every mockup reports: unique 8x8 tiles (flips merged), palettes used, palette clashes per
   8x8 tile (must be 0), and the budget left in the target tileset.
3. Build only the approved art, from the same code that drew the mockup (no redrawing).
4. Check the install by rendering back out of the tileset files, then in the emulator.

## Art rules (the owner's notes)

**Proportions and sizes: match vanilla Gen 3 buildings.**
- Doors are 1 metatile: a 16 px frame with a 12–16 px opening. A building's door must be
  centred, so **buildings are an odd number of metatiles wide**.
- Windows are 12x10 px (or 12 px round). Keep them low on the wall, not tucked under the eave.
- Small buildings should be sleek and not too tall. On a flat roof, bring the front lip down a
  tile and show more roof, so the top-down perspective reads correctly.

**Palette**
- Use only colours already in the target palette. When matching a reference building, use
  *exactly* its colours (colour-lock check: 0 pixels outside the reference's set).
- No dithering on buildings or small props, and no fussy shading on windows. Flat colours, plus one glint.
  Big plain tops (tables) may be dithered, if the owner picks it from a mockup.
- Each 8x8 tile can use only one 16-colour palette; index 0 is transparent.

**Outlines and shading**
- **Never use solid black outlines**; Gen 3 rarely does. Use selective outlining: a lighter top
  edge, mid-tone sides, and the darkest tone only where the building meets the ground.
- Light comes from the top-left: lit tops and left edges, darker right sides and south faces.
- Outlines are coloured (sel-out): the deep tone of the piece's own ramp on the sides and foot (maroon, forest, navy), one softer step
  along the lit top. `depth.sel_out()` does a whole piece, `depth.edge_shade()` small goods. Pale edges (white cloth, tin, glass) need it most.
- Contrast hierarchy: ground textures (soil, paths) stay in close tones, quieter than crops, props and characters.
- Foreshorten heights: less wall than roof, as on vanilla houses.

**Camera perspective (top-down, 3/4 view)**
- Doors on the back or sides would be hidden from the player. Show them as a small canopy
  outcrop instead, always **at least 3 metatiles wide**.
- Side exits sit one tile higher than the front. Side canopies hang off the roof (lifted),
  not sitting on the ground.
- The walk-under deck uses north-south boards; horizontal planks read as brick.

**Motifs**
- Reuse existing game assets for icons: for example, the train symbol is metatile 0x2C0
  `METATILE_UrbanInterior_StationSign`, recoloured to the building's palette.
- Frame a sign by building the door frame up around it, centred over the door.
- Use public-transport motifs (rail lines, stop ticks) rather than decorative bubbles. Use roof
  details (vents) sparingly: two, not a row.

## Depth pass (perspective and shading for props)

The repeatable process for "this looks flat, give it the hawker centre treatment". Toolkit:
`dev_scripts/tile_depth/depth.py`. It knows nothing about any tileset; import it, never copy it, and add new general
helpers there.

**The fault it fixes:** props drawn as a front elevation (a box with a 1-4 px top, goods pasted on the front, one
dark outline all round, flat fills). In 3/4 view you see the whole top face *and* the front.

**For each prop:**
1. Keep the footprint, cell, collision, behaviour and layer type. Only the pixels change.
2. Draw the top face first, in full: `oval()` for round things, `slab()` for boxes. Guide heights in a 16 px cell: stool
   8 px top over a 2-4 px side, round table 11 over 3, counter or bench 8-10 over 5-6. Tall cabinets: 5-8 px of top.
3. `extrude()` it upwards: side below the top, lit left to dark right, with a light `lip` where the top turns over.
4. Outline: mid-tone along the top and left, ink only right and bottom (`lit`, `dark`). Coloured things take a darker shade of
   their own colour.
5. Openings (shelves, coolers, ovens) are set back: a dark strip under the plank above, then the back panel, then 2 px of
   shelf seen from above, then its white edge. Goods stand on the shelf, so they overlap that strip.
6. Goods: two or three tones each (lit left, main, dark right and bottom). Lids and rims are ovals you look down into.
7. Things on tops cast a 1-2 px shadow on the top. Solids shade the floor right and down by 2-3 px: union every
   `ground_shadow()` and call `darken()` once, in the floor's own shade colours.
8. Wall-mounted signs, menus and posters may stay flat; give them a lit frame and a 1-2 px wall shadow at most.
9. Flat shading by default. Dither (`with depth.dithered():`) only big plain tops, and show flat against dithered.
10. Leave alone: anything the owner supplied or already approved, floors, vanilla pieces.

**Whole buildings and statues: `depth.Stage`.** If the owner says something "still looks front on", shading won't fix it: rebuild
it as solids. Give each part a plan (`chamfer(x0, x1, y0, y1, cut)`, `oval`) and a height; `Stage` draws screen row = ground + y - z
and lets nearer parts hide farther ones.
- Cut the plan's corners by 6-8 px. On a plain rectangle no side face is ever visible, so it always reads as flat.
- Show the platform's whole top, set the hall back on it, and stand the columns in front of the hall.
- Roofs are `surface()` over the full plan: back slope, both side slopes and front, with the ridge as its own solid on top.
- Cut stairs out of the platform's plan (2 px tread, 2 px riser), or the platform hides them.
- Swept Chinese eaves: lift the front corners 4-5 px, then run the corner ridge on into a small curl.
- Round things are stacked ovals (`depth.turned()`), so ropes and bands sag in front. Level pipes and arms at any angle are
  `depth.tube()`: one drawing gives every pose of something that turns (worked example: the Timah Gym sprinkler,
  `dev_scripts/timah_gym/sprinkler_depth.py`, east, west, facing you and both diagonals).
- Keep thin parts thin: a part that has to read (an arm, a spout) must stick out past the body's silhouette by 3 px or more.
- Worked example: `dev_scripts/tosa_reserve_tileset/solid.py` (temples, terraces, lanterns, statue).

**Palettes:** shading needs a dark partner for every bright. If the set has spare slots (6-12), split the goods over more
palettes by shelf or door, on 8 px lines. If it doesn't, use neighbouring colours already there (brown as dark orange).

**Workflow:** draw in a separate `*_depth.py`; leave the first version in place. Compare with `depth.sheet()`, both sides
rendered from packed tiles. Get an OK, then install. Before installing, check the old art script still
reproduces the files on disk (the owner edits art in place); if not, edit the room as it stands.

**Things people stand inside (stalls):** draw two layers, rear wall and posts below, roof, goods and counter above. In 8 px columns
that show ground, put the post in the top layer. Give palettes one slot order, and outline white with the ramp's own dark, so recoloured
roofs share tiles. Worked example: `dev_scripts/pinestamp_tileset/` (`stalls2.py`, `solid.py`, `vehicles.py`, `mockups2.py`).

**Worked examples**
- `dev_scripts/hawker_tileset/art_depth.py`: redraw by metatile label, ids fixed (furniture, pots, plates, stalls).
- `dev_scripts/centre_mart/mart_depth.py`: whole room repainted (shelves, coolers, freezer, till, cash machine).
- `dev_scripts/juran_casino/art_depth.py`: casino furniture, signs and crates, each rebuilt with `Stage`; Shaped floor
  shadows cost tiles (89 to 176 in three rooms), so count whole rooms, not pieces.
- `dev_scripts/centre_mart/centre_depth.py` + `install_depth.py`: single pieces lifted off the installed room and replaced.

## Tileset facts

| | Primary (gTileset_General) | Secondary (gTileset_TosaPort) |
|---|---|---|
| tiles / metatiles | 0–511 | 512–1023 |
| palettes | 0–5 | 6–12 (all 7 in use: no new palette possible) |

- **General palettes used here:**
  - pal 1: the gateway's reds, blues and greys
  - pal 2: grass greens and wood browns
  - pal 3: rock pinks and browns, greys, door dark
  - pal 4: Mart blue and yellow
  - pal 5: tan roof with blues and greys
  - Secondary metatiles can use primary palettes and primary tiles.
- **Animated tile slots** are never free:
  - General: Water 432–461, SandWaterEdge 464–473, LandWaterEdge 480–489, Waterfall 496–501, Flower 508–511.
  - Tosa: 224–227 (Slateport balloons).
- **Counting General's free tiles:** a tile is only free if no placed or labelled metatile needs it.
  - Approved pieces count as used even when no map has them yet: check every `dev_scripts/**/kit*.json`
    (the guardhouse once lost three tiles this way).
  - Include **secondary tilesets' metatiles that point at General tiles**. Most of General's
    "unused" tiles are used that way.
  - Contest, BattleFrontier and BattlePalace are also paired with gTileset_Building. Their
    references below 512 are ambiguous, so never merge or move a General tile they point at.
- **Budget after this work:** General has no free tiles; Tosa Port about 47 free tiles; gTileset_TosaReserve 25 (palette 10
  full); gTileset_TosaReserveShrines 9; gTileset_Lavaridge 57 (no free metatiles); gTileset_Desert about 310; gTileset_Tiksi 497 (palettes 09-12 free).
  Merging duplicate tiles (flips included) is how General gained room.
- **Metatile layers:**
  - COVERED: both layers draw under sprites. Use it for buildings.
  - NORMAL: the top layer draws over sprites. Use it for canopies, tree tops and deck boards.
  - A fully opaque quadrant goes in the bottom layer. A partly transparent one goes in the top
    layer over the ground metatile's bottom tiles.
- **map.bin cell** = metatile | collision << 10 | elevation << 12.
  - Town ground is elevation 3.
  - Building cells are collision 1, elevation 0.
  - Door cells are collision 0, elevation 0.
- **Warps:**
  - Front door: `MB_NON_ANIMATED_DOOR` (0x60) on the door cell.
  - Rear entry: `MB_SOUTH_ARROW_WARP` on the row behind the building (as the Tosa Port gateway does).
  - Side entries: `MB_EAST_ARROW_WARP` / `MB_WEST_ARROW_WARP`.
  - Arriving on a door, the player faces south and walks out **in the direction they face**
    (`Task_ExitNonAnimDoor`).
  - Escalators: warp event and escalator tile both elevation 4, the floor tile beside them elevation 0. Any
    other mix is either ignored or can't be walked onto.
  - Put warp 0 on the centre door. Append new warps rather than inserting, so other maps'
    `dest_warp_id`s don't shift.
- **Walk-under / walk-on structures** (Fortree-style):
  - Deck cells: elevation 15, boards in the top layer (NORMAL).
  - Stair cell: elevation 0.
  - Deck cell above the stairs: elevation 4.
  - Ground walkers (elevation 3) pass under the boards; deck walkers (elevation 4) draw over them.
  - Posts are collision 1. The front row (beam and posts) is COVERED.
- **Footbridges** (Tosa Reserve, `dev_scripts/tosa_reserve_tileset/install_props.py`): ground cell at each end elevation 0, first
  and last deck cell 4, between them 15, all NORMAL with `MB_BRIDGE_OVER_OCEAN` / `_POND_LOW`. Walkers stay on top, surfers pass
  under. A bank metatile already fills both layers: merge its top layer into the bridge's gaps.
- **Shrines and temples** (`dev_scripts/tosa_reserve_tileset/install_shrines.py`): two looks from one set of tiles by giving the second
  its own palettes in the same slot order. gTileset_TosaReserveShrines has no room for neighbours' town pieces: `--check` says which
  maps may use it.
- **Pinestamp** (`dev_scripts/pinestamp_tileset/install.py`): gTileset_Pinestamp (64 tiles free), gTileset_PinestampFestival (28) and
  gTileset_PinestampAllotments (80). Packing one base and deep-copying it into each set keeps shared pieces in the same slots, so
  touching maps agree. Stall counters are `MB_COUNTER`, with the vendor on the cell behind. `kit.json` lists every piece.
- **Lit windows:** if a building's glass has colours of its own in its palette, list them in a `NN.pla` beside `NN.pal` (with 0 for
  the lamp colour) and the windows glow at night.
- **Outline rims on the neighbour:** draw a bed's or path's edge in the ring of grass cells round it, and every inner cell is one metatile.
- **Hop stones:** `MB_BUMPY_SLOPE`, collision 0, elevation 15, on water. Only an Acro Bike hopping (hold B) crosses; surfers and
  walkers are stopped.
- Check `MB_*` values with the compiler, not by counting header lines (the enum has custom
  entries). For example, compile `char a[MB_NON_ANIMATED_DOOR];` and read the `.comm` size.

## Gotchas

- **Recolouring a region:** a palettes-only copy of General (`gTileset_General_Holon`, `gTileset_General_Tiksi`) plus palettes-only copies of its towns' secondaries. Every connected map must
  use the copy, as the primary isn't reloaded at a map edge. Also needed: `GetDoorGraphics` in `field_door.c`, and the grass rustle's palette (`field_tiksi.c`). A second ground colour costs no tiles: secondary
  metatiles can draw General's tiles in their own palettes (`dev_scripts/tiksi/tileset.py`).
- **A map draws its neighbour with its own tileset.** Anything seen across a map border needs the same metatile
  ids in both tilesets, and the same tile slots too if the player can walk over. Warps must be inside their map
  (a y past the last row never fires).
- **Close Porymap before editing map files by script.** It keeps the old map in memory and its next save undoes
  the change.
- **`make` does not rebuild maps after a `map.bin` edit.** `build/emerald/data/maps.o` doesn't
  track the layout files. Run `rm build/emerald/data/maps.o` before `make`, or the ROM keeps
  the old map.
- Use `.venv/bin/python`. System python has no Pillow.
- **Animated tiles in a new tileset** (worked example: `dev_scripts/timah_gym/install.py`): give every quadrant that changes
  between frames a fixed slot right after blank tile 0, then the static tiles. Write each `anim/<name>/N.png` as exactly one
  row of those slots: the copy into VRAM takes the whole image, so padding it to 16 tiles overwrites the next static tiles.
  Check by rendering every frame back out of the installed files.
- After packing, ids can move. Repoint placed cells by their position in the kit, carrying
  collision and elevation too, not just the metatile id.
- When re-laying a town, keep the path autotile rule: corners and edges on the outside, plain
  centre pieces for inner corners.
  - Cobble: TL 520, T 521, TR 522, L 528, M 529, R 530, BL 536, B 537, BR 538.
  - Sand: the same pattern at 280–298.
- A wider building means moving neighbours (trees, a house and its warp, NPCs). Report every
  cell the new footprint covers before writing.

## Tools in this repo

- `dev_scripts/tile_depth/depth.py`: shared 3/4-view toolkit (footprints, `extrude`, shadows, before/after `sheet`). See
  "Depth pass".
- `dev_scripts/station_gatehouse/`:
  - `mockups*.py`: drawing code and sheets for each round. Helpers include `Art`, `check()`
    (tiles, palettes, clashes), `gw_building()` (the gateway's building grammar) and `Scheme`
    (colour roles).
  - `install.py`: packs the Tosa pieces. Run `--general` for the guardhouse.
  - `kit.json`: metatile ids, map.bin rows and warp cells for every building.
  - `cities.py`: copies the route gatehouse from Tosa Port into the other towns' tilesets (Petalburg, Dewford,
    Lavaridge, Lilycove, UbeCity, SeviiIslands, Holon). Ids are in `kit_cities.json`: the same as Tosa Port's in the first four, their own in the rest.
    gTileset_SeviiIslands now has **no free metatile ids**. Never use tiles 496–511 of a secondary: opening
    doors are drawn there.
  - `render_kit.py`: renders buildings back from the installed tileset.
  - `relay.py`: the station swap in the 12 towns. A model for re-laying a map.
- `dev_scripts/rail_tileset/tsio.py`: `Pair` / `Tileset`, with `render_meta` to render metatiles.
- `dev_scripts/mgba_headless/`: headless emulator.
  - `harness_build.sh <repo> <out> <save>` builds a test ROM; a blank 128 KB 0xFF save boots a
    new game.
  - Push through the intro by pressing A (START every 25th press) until
    `gMain.callback2 == CB2_Overworld`.
  - Use `boot.warp(e, group, num, warp)` for the debug warp. A debug warp keeps the old facing
    direction, so walk onto exits the way a player would.
  - Read live map cells through `gBackupMapLayout` (offset 7) when something looks wrong.
  - Run a normal `make` afterwards.
