# Merapura: design notes

Merapura, the Lion Fish Pokémon (Water/Steel), is the legendary Matt had in his net at the top of the
Tiksi Temple. Ancient Tosa worshipped it as a herald of good fishing harvests, and it surfaces once
every 500 years. The design (`design.png`) is by Boncielart (credited in CREDITS.md). The sprites are
a stand-in drawn from it, until the owner's commissioned sprite arrives.

## Installed (2026-12-25)

- Sprites: `graphics/pokemon/merapura/`, from `out/v2` by `install_art.py` (gold shiny).
- Cry: the owner's own recording, `merlion_cry_source.wav`. `convert_cry.py --install` turns it into
  `sound/direct_sound_samples/cries/merapura.wav` (8-bit mono, 10512 Hz, trailing silence cut, 1.23 s).
- Encounter: a one-time Lv 75 battle at the pool in `TiksiTemple_Hall`. It is armed on any visit after
  Matt is taken away (`FLAG_SYS_TIKSI_STORY_CLEAR`) until it is caught (`FLAG_CAUGHT_MERAPURA`, was
  FLAG_DECLINED_BIKE 0x59). If it faints or you run, it comes back on the next visit. There is no
  overworld figure: the water stirs, and it rises when you look in the pool.
- `test_encounter.py`: the headless check (run it from `dev_scripts/mgba_headless` with a harness ROM).

## Replacing the sprite

Put the new `front.png`, `back.png`, `normal.pal`, `shiny.pal`, `icon.png` and `footprint.png` in one
folder and run `python3 dev_scripts/merapura/install_art.py <folder>`. It copies them and remakes
`anim_front.png` (frame B, see `dev_scripts/new_species/anim_frames.py`). Then check the pic sizes and
y-offsets in the `SPECIES_MERAPURA` block of `src/data/pokemon/species_info/orchid_families.h`.
Rerunning `merapura.py` can move a few pixels between runs, so compare before reinstalling from it.

## Files

- `cutout.py`: cuts the creature out of the design sheet. It writes `cutout.png`, which is used for checks side by side with the design.
- `merapura.py`: the sprites. `--v1` writes `out/v1` (the first pass). With no flag it writes `out/v2`
  (the shape, shading and colour pass).
- `convert_cry.py`: the owner's cry, converted for the game (the one installed).
- `cry.py`: the first, synthesised stand-in cry (not used any more). It writes `out/merapura_cry.wav`; `convert_cry.py` overwrites that file with the owner's.
- `out/mockup_v1_v2.png`: the design, V1, V2 and the V2 shiny, side by side.

## How the sprites were made

The design is a painted illustration, not pixel art, so it can't be shrunk as it is. At 64 px the
painting turned to mush. The sprite is traced from it part by part instead: mane locks, head, sleeves,
paws, chest tuft, tail and fin. It is mirrored so it faces left like every Gen 3 front, and drawn with
the repo's spritekit (ramps, form shading, dither bands, feathered outline).

Gen 3 legendaries were the reference for pose and shading: Suicune, Entei, Lugia, Kyogre, Groudon, Latios
and Registeel.
- They fill the box.
- Light comes from the top-left.
- White bodies take cool grey shadows, as on Lugia.
- The mane is built from separate locks, the way Suicune's is.

V2 adds a 3/4 turn: the far (right-hand) arm and paw are smaller, a tone darker and tucked behind the
mane. V2 also brightens the locks and sleeves, and the back shows more of the roaring snout.

## Proposed data

| | |
|---|---|
| Types | Water / Steel |
| Stats | HP 100, Atk 125, Def 115, SpA 80, SpD 105, Spe 75 (600) |
| Role | bulky physical guardian; like Entei/Suicune in spread, nearer Lugia in total |
| Abilities | Intimidate / none / Storm Drain (hidden) |
| Catch rate, EXP, growth | 3, 300, Slow; genderless, Undiscovered egg group |
| Category, size | "Lion Fish" Pokémon; 3.0 m, 380.0 kg; body colour White |
| Encounter | Lv 75 (Matt is up to 72, Heatran 72, the lake trio 70, Kyogre/Groudon 80) |
| Shiny | gold fur, sea-teal pads, red eye |

The level-up moves are Leer, Water Gun, Metal Claw and Bite at Lv 1, then:

| Lv | Move |
|---|---|
| 8 | Aqua Jet |
| 16 | Iron Defense |
| 24 | Scary Face |
| 32 | Waterfall |
| 40 | Metal Sound |
| 48 | Iron Head |
| 56 | Crunch |
| 64 | Liquidation |
| 72 | Noble Roar |
| 80 | Wave Crash |
| 88 | Steel Beam |

At Lv 75 it knows Iron Head, Crunch, Liquidation and Noble Roar. That set has no Roar and no recoil, so
the wild one can't end the battle itself or knock itself out.

Dex entry (4 lines, 42 characters at most):

    Ancient Tosa worshipped it as a herald
    of good fishing harvests. It is said to
    surface from the deep only once every
    500 years. Then the nets come up full.

## Decisions

- V2 sprites with the gold shiny (default taken; the sprite is a stand-in anyway).
- No overworld figure in the pool: the water stirs and it rises when you look in.
- Credit: Boncielart in CREDITS.md, beside misusin, for now (owner, 2026-12-25).
- Name, category and lore from the owner: Merapura, the Lion Fish Pokémon (2026-12-25).
- Cry: the owner's own recording (2026-12-25).
