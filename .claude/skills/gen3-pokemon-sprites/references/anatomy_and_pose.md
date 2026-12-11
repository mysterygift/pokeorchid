# Anatomy, perspective and pose

> **Superseded for posing and perspective by `model3d.md`.** Model the creature in 3D; the
> cameras and joints handle the view. Ignore this file's numbers for head size ("40-55% of
> the height"), for the head centre line, and for "nose on the far-left contour". The owner
> found that they produce side-on fronts with oversized heads. Its sections on Pokémon-ness,
> back-view rules and evolution lines still apply.

This is from studying all 386 Gen 1-3 GBA front and back sprites, zoomed in. Read it before
drawing. Every rule here exists because a test design broke it and the owner noticed.

## 1. What makes it read as a Pokémon (not just an animal)

- **Chibi proportions.**
  - On a basic, the head (with ears or crest) is 40-55% of the sprite's height.
  - The body is compact: often no wider than the head.
  - Legs are short, a third of the height or less, ending in rounded paws. No ankles, no fussy
    toes.
  - Each evolution adds body and limb length, and the head shrinks as a share of the whole.
- **A face with character.**
  - Eyes are big and dark (tall ovals, or round with a white sclera) with a clear 1-2 px white
    glint on the upper-left.
  - The eyes sit **low**: at the head's vertical middle or below, close to the muzzle.
  - The mouth is a small line or a little open smile/fang, under the muzzle.
  - Basics look friendly or mischievous; finals look confident or fierce (brows angle down,
    pupils narrow).
- **One signature feature, visible in silhouette.** Examples: Vulpix's curls, Growlithe's tufts,
  Skitty's tail ball, Mareep's wool, Lotad's lily pad, Shroomish's cap, Aron's iron face plate.
  - Design that feature first and make it big.
  - Everything else stays simple.
- **Bold graphic markings in at most 2-3 colours.** Examples: a belly patch, stripes, spots, a
  coloured tail tip or ear insides. Real animals' fiddly patterns get boiled down to 1-2 shapes.
- **Organic, slightly tufted contours.** Fur edges have 2-4 zig-zag tufts (at the cheeks, chest
  ruff and tail tip), not perfect ellipses. Use `spiky()` and `blob()`, not bare `ellipse()`,
  for anything furry.
- **Objects and plants are characters too.** Voltorb, Shroomish and Baltoy each get a face and a
  pose.

## 2. The front view: a 3/4 view facing LEFT

The camera is slightly above and in front. The Pokémon turns its chest towards the viewer and
looks left (towards the player's Pokémon).

### Quadrupeds (references: Eevee, Vulpix, Growlithe, Poochyena, Electrike, Skitty, Houndour)

The body is foreshortened. The chest is nearest, at the left, and the rump recedes up and to the
right, so it sits slightly higher and is partly hidden behind the chest.

Overlap order, from back to front:

1. **Tail**, rising behind the rump at the upper right.
2. **Far legs**, drawn darker (`light=-1`). Only the lower half shows below the body, peeking
   out between the near legs.
3. **Body.** Its lower edge **covers the tops of all the legs**. Legs never start on top of the
   body.
4. **Near hind leg**, drawn as a **haunch**: a rounded thigh bulge on the body's rear, outlined
   with an inner line, plus a short foot below it.
5. **Near front leg**: a short, stubby column coming down from under the chest, in front of the
   body. Wide paw, no visible elbow on basics.
6. **Chest fluff or ruff**, if any.
7. **Head**, which overlaps the front of the body (the neck is hidden).

**Head in 3/4 view.** The head's centre line sits about 35% from its left edge.

- The **muzzle** sticks out to the lower left, and the nose tip is on the far-left contour.
- The **far eye** (on the left) is narrower and squashed against the snout bridge. Sometimes only
  a sliver of it shows.
- The **near eye** (on the right) is full size and sits a little right of the head's centre.
- Both eyes sit on the same tilted line, at or below the head's middle.
- The **ears** are the near one (right, bigger, shows its inner colour) and the far one (left,
  partly behind the head, darker).

Legs are spaced so you can count all four: from left to right, near front, far front, near hind,
far hind. Paws sit on two slightly different baselines, near ones lower, which shows depth.

### Bipeds (references: Treecko, Torchic, Mudkip, Machop, Makuhita, Combusken, Cubone)

- Wide, planted stance with the feet apart. The near foot sits lower and further forward.
- Arms are in an action pose: raised, flexed, out to the sides, or a fist forward. Arms never
  hang straight down. The near arm overlaps the body; the far arm peeks out behind, darker.
- The torso turns 3/4 left and the head turns with it, using the same face rules as above.
- The tail, if any, sweeps out behind on the right, to balance the composition.

### Birds (references: Taillow, Swellow, Pidgey, Spearow, Natu)

- **Perched:** the body is a teardrop leaning forward to the left. The far wing is folded and
  hidden; the near wing is folded, with 2-3 feather steps at its tip. Two short legs with
  splayed feet. The beak points left, and both eyes sit just behind it.
- **Flying** (Wingull, Zubat, Crobat, Beautifly): wings spread wide to both sides, nearly filling
  the width. The near wing is bigger and lower; the far wing is higher and partly behind the body.
  Give the design some `d.elevation`.

### Fish and swimmers (references: Carvanha, Goldeen, Horsea, Wailmer, Barboach, Corphish)

- A side view turned slightly towards the viewer, facing left and floating (raised with
  elevation).
- A big eye near the front, mouth at the left tip. Fins fan out top and bottom; the tail fin is at
  the right.
- Crustaceans stand on their legs like quadrupeds, with claws raised forward.

### Serpents and worms (references: Ekans, Seviper, Dratini, Wurmple, Onix)

- The body coils in an S on the ground. The head is raised high at the left, facing the viewer,
  and the neck curves down into the coil.
- Coil segments overlap front-to-back. Nearer loops are lower and draw over farther loops, with a
  dark line between them.

### Floaters and objects (references: Voltorb, Baltoy, Castform, Shuppet, Duskull, Koffing)

- These may face the viewer almost head-on, symmetrical but still lit from the top-left, with a
  slight tilt or leaning.
- They float with elevation, and the shadow on the ground is implied by the game.

## 3. The back view: from above and behind, facing RIGHT

The player's own Pokémon, seen over its shoulder. It is closer to the camera, so it is drawn
**bigger and lower** than the front: about 1.2x the area. Large ones are cut off by the bottom
edge (the HUD covers it).

- You see the **back of the head, the back and the tail**.
- The head is turned right, so a **sliver of cheek, the near eye's outer corner and the tip of
  the snout or beak** show at the right edge. This is what makes the back view feel alive. Never
  show the full face.
- Ears and crest are seen from behind, so no inner-ear colour shows (or only a sliver on the
  near ear).
- The tail is usually on the **left**, the near side, curling up so it is clearly visible.
- Legs are mostly hidden. The near hind leg or haunch may bulge at the lower left. Paws show only
  if the body is small.
- Markings must agree with the front: the same stripes, seen from behind.
- Shading is the same light. The big back surface gets the clearest form shading, with the shadow
  band along the lower right.

## 4. Composition in the 64x64 box

- **Front.** Centre the mass at x ≈ 30-34. The design rests on its lowest pixel; the game
  aligns that row to the ground, so vertical placement does not matter. Do not squash a design
  against an edge unless it is a final or legendary that fills the box.
- **Back.** Big and low. Bottom at y ≥ 54 (median), and cropping off the bottom edge is fine.
  Leave 1-2 px of air at the top for ears.
- **Facing** must match across the two: the front looks left, the back looks right.

## 5. Evolution lines

- Keep the **palette family and the signature feature** through the line, and exaggerate the
  feature each stage. For example: a tuft becomes a mane becomes a crest.
- From stage to stage, the head share shrinks, legs and limbs lengthen, the pose becomes more
  dynamic (sitting → standing → rearing or attacking) and the expression hardens.
- Size by stage (front height, px): 37 → 48 → 59 (3-stage), 39 → 54 (2-stage).

## 6. Faces, in pixels

- **Basic eyes:** a 2-3 px wide, 4-5 px tall dark oval with a 1 px white glint at its top-left.
  See `Pose.eye(style=...)`, or draw them with `patch()`.
- **Far eye** in 3/4 view: 1-2 px narrower, tucked against the snout.
- **Fierce eyes** (finals): a white sclera with a coloured iris and a dark brow pixel row slanting
  down towards the nose.
- **Mouth:** a 1 px dark line, 3-5 px long, under the muzzle, curving up at the ends for a smile.
  An open mouth is a dark 2-3 px shape with a red tongue tone.
- **Nose:** 1-2 dark pixels at the muzzle tip.
- The **glint is the brightest pixel** in the face. Never put it on the right side of the eye.

## 7. Self-check before showing a design

1. With the refs beside it, does it look like it came from the same game?
2. Is the head big enough? Are the eyes low and on the face plane?
3. Are the legs tucked under the body, far legs darker? Is no limb top drawn over the body?
4. Is the signature feature readable as a pure silhouette (fill the sprite black in your head)?
5. Does the back view show a sliver of the face at the right, and the tail on the left?
6. Is it the right size for its stage? (`validate.py`)
