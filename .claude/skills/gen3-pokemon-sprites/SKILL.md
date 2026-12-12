---
name: gen3-pokemon-sprites
description: Design brand-new placeholder Pokémon for the Tosa / Tiksi regions in authentic Gen 3 (Ruby/Sapphire/Emerald) battle-sprite style. Covers the concept, biome fit, stats, types, abilities and dex text, plus the front, back and shiny sprites, palettes, icon and footprint, drawn with this repo's spritekit engine and checked against measurements of all 386 Gen 1-3 GBA sprites. Use whenever asked to create, sketch, redesign, balance or install a new / fakemon / custom / Orchid species, or to make any new Pokémon sprite.
---

# New Pokémon in Gen 3 style (placeholder designs)

The owner will later commission final art. These designs exist so the world can be played and
tested now. They must still look like they shipped on the GBA: when someone flicks through the
designs and vanilla sprites together, nothing should stand out. Owner feedback that applies
to every design:

- **Perspective first, and never isometric.** The body is fairly side-on, seen near eye level;
  the **head twists round towards the viewer** so both eyes show. Legs tuck under and behind
  the body. Hand-drawn 2D poses kept coming out side-on or isometric, so **every sprite is now
  modelled in 3D** (`scripts/model3d.py`) and rendered by fixed Gen 3 cameras.
- **Heads are not huge.** Keep the skull inside the per-stage bands in `references/model3d.md`.
- **It must read as a Pokémon,** not a generic animal: a characterful face, one strong
  signature feature and a simple bold silhouette.
- **Vary the eyes.** There are 12 vanilla-derived eye styles. A batch where every species has
  the same bead eyes looks machine-made.
- **Feathered edges, not a black ring.** Lit edges are a darker tone of the colour just inside;
  only shadow-side edges go black. The stylizer does this for you; don't override it with
  `outline="black"`.

`references/model3d.md` covers all of this. Read it before modelling anything.

## Read before starting

| File | What it gives you |
|---|---|
| `references/model3d.md` | **Read first.** The 3D workflow: axes, joints, view presets for each body plan, head proportions by stage, recipes for each body plan, eye styles, edge feathering, troubleshooting. |
| `references/anatomy_and_pose.md` | What makes a design read as a Pokémon, back-view rules and how an evolution line grows. Its 2D drawing advice is superseded by `model3d.md`. |
| `references/sprite_style.md` | Measured style numbers: sizes by evolution stage, palette and ramps, selective outline, light direction, dithering, and back-sprite framing. |
| `references/balance.md` | Base-stat tables by stage, exp / catch / growth, typing, abilities, evolution levels, and dex-text rules. |
| `references/tosa_region.md` | Tosa and Tiksi geography and biomes, what already lives where, naming style, and which niches are open. |
| `references/spritekit_api.md` | The drawing API: shapes, parts, markings, faces, ramps, shiny, and `save()`. |
| `examples/` | Worked designs. Copy the `*_3d.py` example closest to your body plan (quadruped, biped, bird). `quadruped_basic.py` is the old 2D route: don't copy its pose. |

## Scripts (`scripts/`)

| Script | Use |
|---|---|
| `model3d.py` | **The default way to draw:** 3D model (ellipsoids, tubes, cones, paints, joints, eyes), with Gen 3 front/back cameras feeding spritekit's stylizer |
| `spritekit.py` | The stylizer and 2D engine: ramps → shaded, feather-outlined, palette-packed sprites + `save()` |
| `build_assets.py` | Used by `save()`: JASC palettes, icon, footprint, `preview.png` |
| `validate.py` | Checks designs against the corpus ranges and balance rules |
| `lineup.py` | Review sheet for a batch |
| `contact_sheets.py` | Zoomed vanilla front/back sheets (`--names` or `--only 252-386`) |
| `study_corpus.py` / `corpus.py` | Re-measure the vanilla sprites; writes `references/corpus_metrics.json` |

## Owner-supplied sprites: shrink them, don't remodel them

When the owner provides finished pixel art, convert it with `scripts/downscale.py REF.png OUT_DIR`
(default `--scale 0.8`, Gen 4 to Gen 3 size). Do NOT rebuild it in 3D. The owner tried that on
20 concepts and judged it worse than the originals.

The script keeps the owner's pixels:
- it merges the cheapest column or row in each run, keeping the darker or opaque pixel, so
  outlines stay connected;
- it caps the palette at 15 colours;
- it places the front like vanilla, centred and standing on row 60.

`--back BACK.png` snaps a back image to the front's palette.

## Workflow

1. **Brief.** For each species, write one paragraph covering:
   - where in Tosa it lives (a real map from `tosa_region.md`) and what local animal, plant,
     object or folklore it riffs on;
   - its role (route filler, mid-game threat, pseudo, regional bird, etc.);
   - its evolution line and the level band it is met at;
   - its signature feature, which must be visible in silhouette.

   Check that the slot is open: no vanilla or Orchid species already fills that niche on that map.
2. **Data.** Choose types, abilities and stats with `balance.md`. Then fill in category, height,
   weight, growth, egg groups, a 4-line dex entry and a level-up learnset.
3. **Thumbnail on paper first.** Write down the body plan and the facing. List the parts back to
   front, which parts hide which, and where each eye is in pixels. Then pick two or three vanilla
   sprites of the same body plan and stage as `refs`. Open them zoomed with:

   `.venv/bin/python .claude/skills/gen3-pokemon-sprites/scripts/contact_sheets.py OUT --scale 5 --cols 2 --per 6 --names a,b,c`

   Study how their legs, face and back pose are built before you copy their solutions.
4. **Model** it in 3D: a design script per species (or per line) built on `model3d.Model`.
   - Put the head (and neck) inside `with m.joint(...)`, so the view preset can twist it
     towards the viewer.
   - Render with `d.front3d(m, height=<stage px>, plan=<body plan>)` and then
     `d.back3d(m, plan=...)`.
   - Evolutions reuse and grow the same model code.
5. **Look at it.** `save()` writes `preview.png`, which shows:
   - an in-battle mock-up;
   - 4x front and back;
   - the shiny version, the palette and the icon;
   - your refs at the same scale.

   **Open it and compare it to the refs every time.** Ask yourself:
   - Is the perspective right?
   - Is the head big enough?
   - Is the face in the right place?
   - Is the silhouette distinctive?
   - Is it the right size for its stage?

   Iterate until it holds up next to the refs. Expect 3–6 rounds.
6. **Validate.** Run:

   `.venv/bin/python .claude/skills/gen3-pokemon-sprites/scripts/validate.py DIR [DIR...]`

   Pass a whole line together. Fix every FAIL. Fix each WARN, or write one line in the design
   notes on why it is intended.
7. **Show the owner** the preview sheets and a lineup of the whole set. The lineup comes from
   `scripts/lineup.py OUT.png BATCH_DIR...`, which shows front, back, shiny, types and stats per
   species, grouped by folder. Do not install anything until they approve a design.
8. **Install** only approved designs (see "Installing" below).

Run every script with `.venv/bin/python`, because system Python has no Pillow. Keep design scripts
and outputs in `dev_scripts/new_species/<batch>/`, so they can be re-rendered later.

## Non-negotiables (from the measured corpus)

- **Canvas and palette.** Each sprite is 64x64 and 4bpp. The front and back **share one
  16-colour palette**; index 0 is transparent, so 15 colours are usable. The shiny palette
  recolours the same indices.
- **Facing.**
  - Front: the body faces left, in 3/4 view, towards the player's Pokémon.
  - Back: a rear 3/4 view from above and behind. The Pokémon faces right and away; its head is
    turned so a sliver of cheek, eye or snout shows on the right.
- **Light** comes from the top-left.
  - Lit tops and left edges; shadow on the bottom and right.
  - A nearer part casts shadow on the parts behind it.
- **Feathered outline** (measured on all vanilla fronts):
  - Lit edges are a darker tone of the pixel just inside (about 0.6x its luminance). They are
    black only 9–15% of the time, so the edge colour changes along the contour with the shading.
  - Shadow-side edges (right and down) are near-black (16,16,16) 61–72% of the time.
  - Never a uniform pure-black line all round. spritekit's default `outline="feather"` does
    this, and lines between overlapping parts get the same treatment.
- **Ramps** have 3–4 tones per material plus its dark outline tone, about 32 luminance apart. The
  light end loses saturation and the dark end gains it.
  - Dither only as a thin checker band where shadow meets base, on big forms.
  - No pillow shading. No anti-aliasing against the background.
- **Size by stage.** Front height median, in px:

  | Line | Stages |
  |---|---|
  | 3-stage | 37 → 48 → 59 |
  | 2-stage | 39 → 54 |
  | Single stage | 53 |
  | Legendary | fills the box |

  - Back sprites are the closer camera: ~1.2x the front's area, sitting low.
  - Big backs are cut off by the bottom edge.
- **Grounded mons** stand on their lowest pixel; the game aligns every sprite to that row. Floaters
  and flyers get `d.elevation` (vanilla 4–16 px).

## Installing (approved designs only)

Follow the worked example of commits `d92944d475` (Pinguin, Iyepure, Torpesquid) and `cd6c27db74`
(Purrchi, Laomeow). Per species:

1. Copy `front.png`, `back.png`, `normal.pal`, `shiny.pal`, `icon.png` and `footprint.png` into
   `graphics/pokemon/<name>/`. The build makes the `.4bpp`, `.smol` and `.gbapal` files.
2. Add `SPECIES_<NAME>` after the last Orchid species. Check whether
   `include/constants/species.h` is an enum or `#define`s, and follow what is there.
3. Add `NATIONAL_DEX_<NAME>` and `HOENN_DEX_<NAME>` in `include/constants/pokedex.h`. Move
   `NATIONAL_DEX_COUNT` and `HOENN_DEX_COUNT` to point at the new last entry.
4. Add `HOENN_TO_NATIONAL(<NAME>)` to `sHoennToNationalOrder` in `src/pokemon.c`.
5. Insert into the alphabetical, weight and height lists in `src/data/pokemon/pokedex_orders.h`,
   at the right positions.
6. In `src/data/graphics/pokemon.h`, add the front, back, palette, shiny, icon and footprint
   INCBINs. Copy the Orchid block.
7. Add the species block to `src/data/pokemon/species_info/orchid_families.h`.
   - Take `frontPicSize`, `frontPicYOffset`, `backPicSize`, `backPicYOffset`,
     `enemyMonElevation` and `iconPalIndex` from `species.json`. The yOffset is `63 - bottom row`.
   - `noFlip = TRUE` if the design is asymmetric.
   - Pick `frontAnimId` / `backAnimId` from vanilla species with a similar body.
8. Learnsets go in `src/data/pokemon/orchid_learnsets.h`; teachables go in
   `src/data/pokemon/all_learnables.json`.
9. **Cry.** Either borrow a vanilla cry (`.cryId = CRY_<SIMILAR>`), or synthesise one with
   `dev_scripts/orchid_cries.py` and add it to `cries.h`, `cry_tables.inc` and
   `direct_sound_data.inc`.
10. **Encounters.** Edit the `MAPS` spec in `dev_scripts/orchid_encounters/encounters.py` and
    re-run it. Never hand-edit `wild_encounters.json`.
11. **Build and check in the emulator:** the battle, the summary, the dex page and the party icon.

## Gotchas

- **Palette limit.** Over 15 colours, `build()`/`save()` merges the closest pair (Lab distance,
  weighted by pixel count; black and white are kept) until it fits, and prints what merged. A
  merge is a hint that the design has too many materials: prefer dropping a tone (`n=3`) or
  sharing a ramp. Vanilla median is 13 colours. `d.max_colours` sets the limit.
- Every GBA colour is 5 bits per channel. spritekit snaps colours, so two tones that are too
  close can merge into one.
- The icon is generated by shrinking the front onto one of the six shared icon palettes. It is a
  placeholder: check it in the party screen, and hand-touch the face if it reads as mush.
- Follower (overworld) sprites are not made by this skill. New species use the substitute doll
  until one is drawn.
