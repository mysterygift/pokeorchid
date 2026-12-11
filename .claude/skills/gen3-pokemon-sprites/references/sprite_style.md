# Gen 3 sprite style: measured

These numbers come from `scripts/study_corpus.py`, run over the original GBA sprites of all 385
species from #1 to #386 (the `*_gba.png` files; the expansion's `anim_front.png` is the Gen 4/5
art, so never study that). Percentiles are given as 10 / 25 / 50 / 75 / 90. Re-run the script to
refresh them. The per-species numbers are in `corpus_metrics.json`.

## Canvas, size and placement

| Measure | 10 | 25 | 50 | 75 | 90 |
|---|---|---|---|---|---|
| Front width (px) | 32 | 39 | 48 | 57 | 63 |
| Front height (px) | 33 | 40 | 48 | 56 | 62 |
| Front opaque area (px) | 658 | 852 | 1209 | 1684 | 2119 |
| Fill (area / bbox) | .45 | .51 | .57 | .63 | .68 |
| Front mass centre x | 29.5 | 30.8 | 31.7 | 32.8 | 33.9 |
| Back width | 42 | 47 | 52 | 60 | 64 |
| Back height | 35 | 41 | 46 | 52 | 56 |
| Back area | 1006 | 1202 | 1417 | 1693 | 1988 |
| Back bottom row | 49 | 52 | 54 | 57 | 59 |
| Back / front area | .77 | .97 | 1.22 | 1.50 | 1.73 |

### Front height by evolution stage (25 / 50 / 75)

| Line | Stage 1 | Stage 2 | Stage 3 |
|---|---|---|---|
| 3-stage | 33 / **37** / 40 | 44 / **48** / 54 | 51 / **59** / 62 |
| 2-stage | 33 / **39** / 43 | 48 / **54** / 59 | |
| Single stage | 45 / **53** / 61 | | |

### Front area by stage (median)

| Line | Stage 1 | Stage 2 | Stage 3 |
|---|---|---|---|
| 3-stage | 773 | 1306 | 2016 |
| 2-stage | 827 | 1470 | |
| Single stage | 1421 | | |

### Placement

- The game places a front sprite by `frontPicYOffset = 63 - bottom row`, so the lowest pixel
  always lands on the ground line. The same applies to the back.
- Floating and flying species add `enemyMonElevation` (vanilla 4-16).

## Palette

- **Colours used:** 10 / 12 / **13** / 15 / 15 of the 15 available. The front and back share one
  palette; the back alone often uses fewer (median 11).
- **Darkest colour** is (16,16,16) in 247 species, (0,0,0) in 81 and (24,24,24) in 26. Use
  (16,16,16).
- **Hue families:** a median of 3 materials per design (2-5), plus 4 neutrals (greys, white,
  black).
- **White** (≥ 232 in every channel) appears in more than 75% of sprites, as eye glints, teeth and
  claws.

### Ramps

Over the 620 materials with 3 or more tones:

- **Length:** 3 / 3 / **4** / 4 / 6 tones.
- **Luminance step** between neighbouring tones: 9 / 21 / **33** / 42 / 55.
- **Saturation**, dark end vs light end: the dark end is around 0.7 and the light end around
  0.45. The highlight is a paler, slightly warmer version of the colour; it is not white.
- **Hue drift**, dark to light: -10° / -2° / **+3°** / +10° / +15°. Lights lean warm (towards
  yellow); darks lean cool (towards blue or purple). Keep it subtle.
- The darkest tone of a material doubles as its **outline tone**: very dark and saturated (for
  example, a dark brown for orange fur).

## Edge shading (feathering), measured on all vanilla fronts

The edge pixel is compared with the pixel 2 px inside it. The ratio is the edge's luminance
divided by the inside pixel's.

| Edge faces | Black | Ratio < 0.45 | 0.45–0.65 | 0.65–0.85 | 0.85–1.05 | Lighter |
|---|---|---|---|---|---|---|
| Up-left | 9% | 20% | 31% | 18% | 12% | 9% |
| Up | 14% | 20% | 29% | 16% | 11% | 8% |
| Left | 15% | 22% | 28% | 15% | 11% | 9% |
| Up-right | 40% | 17% | 23% | 7% | 8% | 4% |
| Down-left | 41% | 19% | 20% | 7% | 8% | 6% |
| Right | 61% | 12% | 14% | 4% | 5% | 3% |
| Down | 67% | 10% | 11% | 4% | 5% | 3% |
| Down-right | 72% | 8% | 9% | 3% | 5% | 2% |

What this means:

- The outline is **not a line colour**. On the lit side it is the next darker shade or two of
  whatever is just inside: a highlight gets a mid-tone edge, a base tone gets a shadow-tone
  edge. That gives the contour depth.
- On the shadow side it is black.
- Edges also go black (on any side) next to dark interiors.

spritekit's `outline="feather"` (the default) and the feathered overlap lines implement this.

## Outline: selective, measured on edge pixels

- **Mean luminance of outline pixels, by the side of the sprite they face:**

  | Side | Luminance |
  |---|---|
  | Top | **82** |
  | Left | **83** |
  | Bottom | **40** |
  | Right | **42** |

  Edges facing the light use the material's dark tone; shadow edges use near-black.
- **Edge pixels that are the single darkest colour:** 25% / 34% / **41%** / 50% / 56%. So more
  than half of the outline is *not* black.
- **Outline saturation:** a median of 0.10, with the 75th percentile at 0.24. Most are near-neutral
  dark; coloured dark outlines are common on bright, cute designs.
- **Inner lines** (dark pixels inside the silhouette): 3% / 5% / **9%** / 15% / 21%. These are
  lines where parts overlap, the creases of limbs against the body, and the eyes and mouth.

## Light and shading

- **Brightness of the inside of the form by quadrant** (luminance, median):

  | Top-left | Top-right | Bottom-left | Bottom-right |
  |---|---|---|---|
  | 174 | 163 | 166 | 157 |

  Light comes from the top-left in about 85% of sprites. The left-right difference is a median
  of 11 and the top-bottom difference a median of 9.
- **Shading is form shading,** not a fixed bevel. A big round body gets:
  - a shadow band about a third of its width along the lower right;
  - a lighter area on the upper left;
  - a few highlight pixels.

  Limbs get their own small form shading.
- **Cast shadow:** a part directly below or right of a nearer part (the body under the head, or
  a far leg behind the body) is a tone darker for 1-2 px. spritekit does this automatically.
- **Dithering** (2x2 checker blocks): 5 / 10 / **19** / 32 / 50 per sprite. Use it only on big
  surfaces, and only as a thin band between two tones. Never use it as a texture, except for
  smoke, fur, sand and stone on purpose.
- **Lone single pixels:** a median of 53, mostly in eyes, claws, glints and spots. Elsewhere
  bands are clean, with no salt-and-pepper noise.

## Frames and animation

- The vanilla front file holds 2 frames (64x128). The second frame differs by a median of 1032
  px: it is a real pose change. The Orchid species ship with one frame (`front.png` at 64x64) and
  `ANIMCMD_FRAME(0, 1)`, and that is fine for placeholders.
- **Common front animations:**
  - `ANIM_V_SQUISH_AND_BOUNCE` (42)
  - `ANIM_V_STRETCH` (23)
  - `ANIM_V_SHAKE` (20)
  - `ANIM_GROW_VIBRATE` (17)
  - `ANIM_H_SHAKE` (15)
- **Common back animations:**
  - `BACK_ANIM_DIP_RIGHT_SIDE`
  - `BACK_ANIM_V_SHAKE`
  - `BACK_ANIM_JOLT_RIGHT`
  - `BACK_ANIM_H_SLIDE`
  - `BACK_ANIM_CONCAVE_ARC_SMALL`
