# Modelling in 3D (the default way to make a sprite)

Build the Pokémon as a small 3D model with `scripts/model3d.py`, then let the two fixed Gen 3
cameras render the front and back. spritekit's stylizer then turns the render into Gen 3
pixels, with ramps, selective outline, overlap lines, cast shadow and the shared palette.

The owner chose this route after 2D drawings kept coming out side-on, with inconsistent
front/back views and oversized heads. The cameras fix perspective and front/back agreement for
free. **Your job is proportions, silhouette, colour and face.**

Start from `examples/quadruped_3d.py`, `examples/biped_3d.py` or `examples/bird_3d.py`.
Use `plan=` to match: quadruped / biped / bird / swimmer / serpent / floater.

## Space and cameras

- **Axes:** +x is forward (the nose), +y is up, +z is the creature's **left**. The ground is
  y = 0. Model facing +x, centred on z = 0.
- **Mirrored parts:** define the left one (z > 0) with `mirror=True`.
- **Units are arbitrary;** only proportions matter. `d.front3d(m, height=H)` scales the model
  so the front is H px tall. Pick H by stage (below). `d.back3d(m)` reuses that scale × ~1.2,
  sits the back low, and crops big backs at the bottom edge, like vanilla.
- **Never isometric.** In Gen 3, bodies stay fairly side-on and are seen near eye level, and
  the **head twists round towards the viewer**. A rigid body turned 40° and seen from 14° above
  (this skill's first 3D attempt) reads as isometric; the owner rejected it.
- **Joints** do the twist. Build the head (and a long neck) inside
  `with m.joint("head", pivot):`, with the pivot at the neck. Every prim, paint, eye, mouth and
  dot inside it turns with it. Nest `head` inside `neck` for long necks.
- **View presets** (`plan=` on `front3d` / `back3d`). yaw 0 = facing the viewer, 90 = profile
  facing left; head turn + = towards the viewer.

  | plan | front yaw / elev | front turns | back yaw / elev | back turns |
  |---|---|---|---|---|
  | quadruped | 60 / 5 | neck 10, head 24 | 234 / 15 | neck 0, head 2 |
  | biped | 30 / 4 | head 8 | 212 / 13 | head 0 |
  | bird | 54 / 5 | neck 8, head 20 | 230 / 15 | head 0 |
  | swimmer | 58 / 6 | head 14 | 232 / 16 | head 0 |
  | serpent | 50 / 6 | neck 10, head 22 | 228 / 16 | head 0 |
  | floater | 24 / 4 | (none) | 206 / 12 | (none) |

  Add to a preset per design with `turns={"head": 10}` (a cockier look round), or a tuple
  `(turn, tilt_nose_up, roll)` such as `{"head": (6, 10, -8)}` for a head-tilt. Turns are added
  to the preset's.
- **The back** faces away and to the right; a sliver of cheek, beak or eye shows at the right.
  The back presets keep the head neutral: a negative back turn swings the face into full
  profile.

## Building blocks

| Call | Use |
|---|---|
| `m.part(name, ramp, **opts)` | Declare first. Prims in one part **merge** with no line. Where two parts overlap, the nearer gets Gen 3's dark overlap line. Separate parts: head / body / near limbs / tail / ears / horns. Same part: barrel + chest, skull + muzzle. |
| `m.ellipsoid(part, c, r, rot=(yaw, pitch, roll))` | The main primitive: bodies, heads, muzzles, paws, flat ears, fins, wings (thin radius) |
| `m.tube(part, points, radii, squash=(side, up))` | Legs, tails, necks, arms, tentacles, horns. A smooth spline with tapering radius. `squash` flattens it, for a fish tail or a blade horn. |
| `m.cone(part, base, tip, r, flat=)` | A pointed ear, horn, spike, claw or beak. `flat=0.5` makes a flat ear or blade horn. |
| `m.tube(..., radii=[...], flat=[...], flat_axis=)` | Thickness varies **along** the shape. Use per-point `radii` (0 gives a sharp point) and per-point `flat` (thickness / width). `flat_axis` sets which way is thin: `"side"` for a folded wing, ear or dorsal fin; `"up"` for a tail fan lying flat; `"fwd"` for a wing or membrane spread out facing the camera. |
| `m.blade(part, points, width, thick=0.25, profile=)` | A flat tapering leaf: a feather, fin, leaf, crest, flat ear or flat tail. `profile` = half-width from root to tip. |
| `m.feathers(part, root, tips, width)` | Stepped feathers (wing primaries, a tail fan, a crest), one blade per tip. Alternate blades go into a twin part, so a line separates them, which gives vanilla's stepped wing edge. |
| `m.stroke(part, points, px=1)` | A limb 1–2 px wide at any scale: bird legs and toes, whiskers, antennae, stalks, a whip tail. |
| `m.part(..., cover=0.3)` | Lets thin parts survive rasterising. The default 0.45 drops slivers. |
| `m.paint(mark, host, ramp, c, r)` | A marking: the host's surface inside this ellipsoid takes the mark's ramp. Use it for a belly, face mask, stripes (several thin ones), spots, a tail tip, ear insides or socks. Markings follow the form and are lit by it. |
| `m.on(c, r, az, el)` | A point on an ellipsoid's surface. az is degrees from forward, + towards the creature's left; el is degrees up. Use it to put eyes and noses on the head. |
| `m.eye(point, h, w, style, iris, brow, mirror=True)` | Eye pixels stamped at the projected point. They stay crisp: h and w are in sprite **pixels**, not model units. The eye narrows automatically as it turns away (the far eye) and hides when occluded. Styles: `oval` (cute dark bead), `round` (white sclera + `iris`), `angry`, `closed`. `brow="angry"` adds a 1 px brow for fierce finals. |
| `m.mouth(points, colour)` / `m.dot(point, colour)` | 1 px lines and dots on the surface (mouth, nostrils, claw tips, cheek marks), drawn only where visible. |

Part options are spritekit's: `light=-1` (a darker part, rarely needed because the far side is
lit correctly anyway), `line=`, `outline=`, `shadow=`, `lightfrac=`, and so on.

## Proportions by stage (the owner flagged heads as too big: stay inside these)

Estimated by eye from vanilla fronts (pixel-counted, not an automatic measurement); treat them as bands, not targets. "Head" means the skull without ears, horns or hair.

| Stage | Front height (px) | Head height / total height | Head diameter vs body length | Eye height (px) | Legs |
|---|---|---|---|---|---|
| Basic of 3 | 37 (33-40) | 0.30-0.38 | 0.65-0.75 | 4-5 | short, stubby |
| Basic of 2 | 39 (33-43) | 0.30-0.36 | 0.6-0.7 | 4-5 | short |
| Middle of 3 | 48 (44-54) | 0.24-0.30 | 0.5-0.6 | 3-4 | medium |
| Final of 2 | 54 (48-59) | 0.20-0.28 | 0.45-0.55 | 3-4 | medium-long |
| Final of 3, single strong mons | 59 (51-62) | 0.16-0.24 | 0.35-0.5 | 2-4 (fierce: round + brow) | long, muscular |

Some vanilla basics checked against these bands:

| Species | Head / total height |
|---|---|
| Eevee | 0.36 |
| Growlithe | 0.39 |
| Poochyena | 0.32 |
| Torchic | 0.38 |

Some vanilla finals:

| Species | Head / total height |
|---|---|
| Arcanine | 0.23 |
| Mightyena | 0.22 |
| Blaziken | 0.17 |
| Swampert | 0.2 |

If your head looks like a balloon on a body, it is too big. Shrink it before anything else.

## Body-plan recipes (back to front does not matter: depth sorts itself)

- **Quadruped:**
  - Barrel ellipsoid, with a chest ellipsoid in the same part, forward and a little higher.
  - Four leg tubes (mirror the left pair) from inside the body down to y ≈ 1, each ending in a
    slightly forward paw.
  - Tail tube up and back.
  - Head ellipsoid forward and up, overlapping the chest, with a muzzle ellipsoid in the head
    part and paints for the mask and nose.
  - Ears as cones.
- **Biped:**
  - Short torso ellipsoid; legs apart (z ±2.5-4), feet forward.
  - Arms in an **action pose**: elbows out, paws up and forward, or a fist raised. Never arms
    hanging.
  - Tail for balance. Head on top, overlapping the torso.
- **Bird, perched:**
  - Teardrop body pitched forward 15-25°. Wings are thin ellipsoids along the flanks, with a
    smaller tip ellipsoid as the stepped primary feathers.
  - Tail fan: a squashed tube. Beak: a cone. Short legs with forward toes.
- **Bird, flying:** wings out sideways (wing ellipsoids at roll ≈ ±70-90, long along z), the
  body pitched up a little, and `d.elevation = 8-14`.
- **Fish or swimmer:**
  - Body ellipsoid with the tail tube `squash=(0.3, 1)` ending in a fin; dorsal and pectoral
    fins as thin ellipsoids or cones.
  - `d.elevation = 6-12` (it floats).
  - Turn yaw down to ~30 if the face hides.
- **Serpent:** one tube spiralling on the ground (y ≈ r), then rising up to the head. Coils in
  front overlap coils behind; split them into two parts to get the line between loops.
- **Floater or object:** simple solid, face on it; elevation 8-16; yaw 20-30 so it still turns
  a little.

## Legs, eyes and angles: match comparable vanilla species (owner feedback)

The owner found the demo legs bulbous, some eyes far too big, and the forms too round. These
numbers come from vanilla quadrupeds: Ponyta, Stantler, Tauros, Houndour, Mightyena,
Girafarig, Growlithe, Mareep.

- **Legs are thin.**
  - Width on screen is about 6-9% of the sprite's height for mid and final stages (Ponyta,
    Stantler: 3-5 px on 55 px). Stubby basics reach ~11% (Growlithe, Mareep).
  - The pixel width is the rule. In model units the designers landed on a thigh radius of
    about 0.07-0.10 × body length; compact bodies need the low end. Measure the result on
    screen.
  - `legs4` defaults to `radii=(1.6, 1.0, 0.8)` for a 16-unit body. Thin legs on birds: pass
    `foot_size=` so the feet don't shrink to 1 px.
- **Legs are angular.**
  - Front legs are straight with a small wrist.
  - Hind legs zigzag: stifle forward, hock back. `legs4` and `m.leg(..., hock=-1.1)` build
    them from straight segments.
  - Feet are SMALL with flat soles: `foot_kind="hoof" | "paw" | "claw" | "webbed"`.
  - Chunky species (Rhyhorn, Donphan) have short straight stumps with flat bottoms, never balls.
- **Eyes are small.** Tauros, Stantler, Houndour and Girafarig are 2 px tall. Ponyta and
  Mightyena are 3; Growlithe and Mareep 3-4; only big-eyed cute basics (Eevee, Pikachu) reach 5.
  - The renderer warns (validate shows `render:`) when `h` exceeds about 11.5% of the front
    height for small fronts, or 7.5% for finals.
  - Quadruped finals: h 2-3.
- **Sharp angles.** Vanilla silhouettes are full of straight runs and corners: wedge jaws, flat
  muzzles, pointed ears, flat-topped skulls, angular hocks.

  | Tool | Effect |
  |---|---|
  | `m.box(part, c, r, rot, bevel=0.8)` | A bevelled block: a boxy skull or snout, armour, a rock body |
  | `m.ellipsoid(..., cuts=[(point, normal)])` | Slices one prim flat; the normal points out of the kept side |
  | `m.cut(part, point, normal, mirror=)` | Slices every prim of a part so far, e.g. a flat jaw line or a squared back |
  | `m.tube(..., sharp=True)` | Straight segments, so elbows, knees and zigzags have corners |
  | `m.cone(..., flat=0.5)` | Flat pointed ears and blade horns |

- **Beaks:** a `cone(..., flat=0.6, flat_axis="side")`. With `"up"` the beak is edge-on at bird
  yaw and vanishes. End blade profiles at about 0.15 rather than 0, so no stray pixel is left
  at the tip.
- **Raised limbs:** with the head turned to the camera, a raised paw or arm can hide behind
  the head. Raise the FAR limb, or swing it forward clear of the muzzle.
- **Tail turns on bipeds:** a negative turn brings the tail round into view; a positive one
  hides it.
- **Cuts per piece:** `m.cut` cuts every prim of the part in the current joint. To cut two
  pieces differently, put them in two parts on the same ramp.
- **Compare before you finish.**
  - Set `d.refs` to 3-5 vanilla species of the same real animal or body type.
  - Open them at 5x with `contact_sheets.py --names`.
  - Count the pixels: leg width, eye height, head size. Match them.

## Detail: make it look designed, not like a balloon animal (owner feedback)

Birds and other thin forms looked too thick, and the surfaces looked bare. Give every design
**some** of the following, chosen to fit its concept:

- **Thickness variation.** Taper everything: bodies thick at the chest and thin at the tail
  (a tube with per-point radii), wings as flat blades with stepped `feathers`, legs as
  `stroke`s on birds and small critters. Thick-everywhere = wrong.
- **Tails.** `m.tail(part, kind, root, length, width, lift, alt=)`. Kinds: fluffy, whip, tuft,
  curl, leaf, flame, bolt, fan, fork, club, fluke, fin, ringed. Wrap the tail in
  `with m.joint("tail", root):` so poses can raise it.
- **Crests and horns.** `m.crest(part, kind, base, length, width, n)`. Kinds: spikes, fan, plume,
  mohawk, frill, horns, antlers.
- **Fur and spikes.** `m.tufts(part, c, r, az, el, n, length)` adds cones out of an ellipsoid:
  cheek fluff, a chest ruff, a mane, shaggy shoulders. Tufts break up the outline the way
  vanilla fur does.
- **Whiskers.** `m.whiskers(colour, base, n, length)`: true 1 px lines with no outline, running
  off the face into the air. `colour` is a colour ref such as "fur:1" or "black". The same
  `m.line(points, colour)` does antennae and feelers. `m.stroke` is an outlined limb about
  3 px wide.
- **Surface texture.** `m.texture(part, kind, size)`. Kinds: scales, feathers, fur, plates,
  stripes, spots, cracks.
  - It is drawn into the shading one ramp step darker (`tone=+1` lightens instead).
  - It is pinned to the body, so the front and back agree.
  - Use it on one or two big parts, not everywhere: vanilla texture is sparse.
- **Markings.** `m.paint(...)` for patches. Pass `tone=i` to force one tone of the mark's ramp, or
  `shade=False` for a flat colour.

## Dynamic posing

Vanilla sprites are rarely standing to attention. Give each design an attitude:

- **Posable legs.** `m.legs4(part, front_x, hind_x, z, top_y, radii)` makes joints `leg_fl`,
  `leg_fr`, `leg_hl` and `leg_hr` (front-left / front-right / hind-left / hind-right; the
  front camera sees the left side, +z). `m.leg(part, name, hip, foot)` makes a single limb or
  arm. Each one needs its own call (no mirror) so it can move.
- **Pose presets.** `d.front3d(..., pose=...)`:
  - `stride`: walking;
  - `paw_up`: a raised near forepaw with a curious head-tilt;
  - `pounce`: crouched forward, tail up;
  - `rear`: needs a `body` joint around everything;
  - `proud`: head and tail up;
  - `tilt`: head cocked;
  - `wings_up`: joints `wing_l` / `wing_r`.

  Presets add to the body plan's head turn, and `turns={...}` ADDS on top of both. For
  example, `turns={"leg_fl": (0, 40, 0)}` swings the near foreleg forward by a further 40;
  the tuple is (turn towards the viewer, tilt nose-up / swing forward, roll).
- **Leg markings:** `legs4(..., inside=fn)` calls `fn(m, name, hip, foot)` inside each leg's
  joint, so socks and stripes painted there move with the leg.
- **Groups:**
  - `with m.joint("body", pivot):` around the whole model lets `rear` and `pounce` tilt it.
  - `m.joint(name, pivot, scale=0.85)` shrinks a head group into its stage band without
    editing coordinates.
- Back views stay near neutral unless you pass `back3d(..., pose=...)`.

## Faces (what makes it read as a Pokémon)

- **Eyes:** `m.eye(m.on(HEAD_C, HEAD_R, az, el), h=..., style=..., mirror=True)`, with
  az ≈ 28-38 and el ≈ 0-10, placed inside the head joint.
  - Both eyes must show in the front. If the far one disappears, lower az or turn the head more.
  - The far eye loses columns automatically as it turns away.
- **Eye styles.** Pick deliberately, and **vary them across a batch.** These are pixel
  templates taken from vanilla face crops; `h` picks the nearest size.

  | style | Looks like | Vanilla | Use for |
  |---|---|---|---|
  | `bead` | dark oval + glint | Pikachu, Marill, Mareep | cute basics |
  | `dot` | 1-2 px dots | Phanpy, Wailmer | big, round, placid bodies |
  | `pupil` | white eye, small pupil | Psyduck, Poliwag, Gastly | goofy, dopey, surprised |
  | `iris` | coloured iris under a dark lid | Chikorita, Totodile, Umbreon | starters, mid stages, mammals (`iris=`) |
  | `fierce` | narrow, slanted, slit pupil | Treecko, Mightyena, Tyranitar | finals, predators, dark/dragon (`iris=` yellow/red) |
  | `slit` | iris with a vertical slit | Meowth, Skitty | cats, reptiles (`iris=`) |
  | `angry` | bead with a slanted flat top | Bagon, Croconaw | determined, scrappy |
  | `lidded` | half-closed | Slowpoke, Snorlax | lazy, sleepy, heavy |
  | `sleepy` | a line with a lash | Slakoth | dozing |
  | `closed` | ^ arc | Makuhita, Cyndaquil | happy, eyes shut |
  | `gem` | bright gem, no pupil | Sableye | ghosts, crystals (`iris=`) |
  | `socket` | coloured eye in a dark socket | Aron, Beldum | armour, steel, visors (`iris=`) |

  - Sizes: basics h 4-6; middles h 3-5; finals h 3-4 (fierce or iris), or `brow="angry"`.
  - `dark=` recolours the outline (for example a ramp's dark tone instead of black on pale
    faces).
- **Nose:** `m.dot` at the muzzle tip.
- **Mouth:** a 3-point `m.mouth` curve under the muzzle.
  - Basics: a smile (ends up).
  - Finals: fangs or an open mouth, with a dark paint plus white dots.
- **Look at the 4x front every render.** Check:
  - the eyes are on the face plane, low (at or below the head's middle);
  - the far eye is a bit narrower;
  - the eye style fits the character.

## Party icon (automatic)

For 3D designs, `save()` renders the model again at icon size (about 25 px tall, eyes about
2-3 px), with the same camera and pose. Outlines, eyes, markings and overlap lines stay crisp
instead of being averaged away. Textures and whiskers are left off at that size. The result
goes onto the closest of the six shared icon palettes, and the lineup shows the icon next to
the shiny.

## Edges and palette (automatic, but know what they do)

- **Feathered outline.** Lit edges take a darker tone of the pixel inside them, so a highlight
  meets a mid-tone edge and a base meets a shadow-tone edge. Shadow-side edges go black. Overlap
  lines between parts do the same. The numbers are in `sprite_style.md`, "Edge shading".
  Don't set `outline="black"`.
- **Palette.** Front and back share 15 colours. Over that, `save()` merges the closest colours
  and prints which ones. Treat the message as a design note: you have too many materials or
  tones. Vanilla median is 13.

## Checks after each render

1. Is the front side-on-ish with the head turned to us, not isometric and not a profile? Both
   eyes visible, at eye level (you barely see the top of the back).
2. Is the head inside the stage band? Count pixels on the 4x panel.
3. Does the signature feature read in silhouette, front and back?
4. Back: tail on the left, a sliver of face at the right, and big enough (validate gives the
   area ratio).
5. Do the overlap lines appear where parts overlap, and nowhere else? If a joint shows a line
   you don't want, put both prims in one part.

## Troubleshooting

| Symptom | Fix |
|---|---|
| A blotchy or lumpy surface | Too many small prims in one part. Use fewer, bigger ellipsoids; tubes are already smoothed. |
| A thin part vanishes | Below about half a pixel wide it drops out. Use `cover=0.3` on its part, or draw it with `m.stroke`. |
| validate shows `render: an eye ... is hidden` | The far eye is hidden. Turn the head more (`turns={"head": 30}`), bring its az forward, or move the snout forward. Back views show a 1-column sliver at most, by design. |
| The model clips at the sides | The fit caps the width at 60 px; long models end up shorter. Fold the tail up, or lower `height`. |
| An eye doesn't appear | It sits inside another part (the muzzle), or it faces away. Use `m.on` with a smaller az, and check the muzzle doesn't cover it. |
| The model is too big or small | Change `height=` in `front3d`, not the model. |
| The back is wrong-sized | Use `back3d(m, back_ratio=1.1-1.6)` or `scale=`. |
