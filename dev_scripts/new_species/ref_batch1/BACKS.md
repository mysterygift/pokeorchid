# Drawing the back sprites by hand (2D)

The owner rejected the 3D route. The fronts are now the owner's own pixel art, shrunk 0.8x to
Gen 3 size (`gen3/<slug>/front.png`, palette `gen3/<slug>/normal.pal`). Each species needs a
matching **back sprite drawn in 2D from its front**, in the same pixel style and with the same
palette.

Tool: `.claude/skills/gen3-pokemon-sprites/scripts/backkit.py`. Read its docstrings first.
Worked example: `backs/tigercub_back.py`; open `gen3/tigercub/front.png` and `back.png` at 6x to
see the result.

## Method, per species

1. Open the front at 6x and the original reference (`refs/NN_slug.png`). Decide what the
   creature looks like from behind:
   - **Hidden from behind:** face, eyes, mouth, belly, chest marks.
   - **Showing from behind:** back of the head, backs of the ears, spine, back markings, the
     tail (it is now on the camera's side), mane, shell, hat brim and crown, wings.
   - If unsure, think how vanilla Gen 3 backs of a similar species look (Growlithe, Spheal,
     Chansey, Murkrow and so on).
2. `b.mirror().grow(~1.1).place(cx=32, bottom=60-63)`:
   - Gen 3 backs face up-right, are a bit bigger than the front, and sit low.
   - A wide sprite may grow less, or be cut by the bottom or side edge, as big vanilla backs are.
   - Some designs read better NOT mirrored, for example when an asymmetric feature must stay
     on one side. Your call; say so in the report.
3. Repaint what's hidden:
   - Use `b.paint(b.inner(region), ramp, keep_outline=False)`, with regions from
     `b.ellipse / b.box / b.flood / b.of(colours...)`.
   - Use the species' own ramps, light to dark, from the front's colours.
   - Run `b.colours()` to list them.
4. Hand-draw what shows only from behind with `b.patch(x, y, ascii, K=..., ...)`:
   - stripes, spots, spines, the backs of ears, hair tufts, tail details, and inner outlines
     where a part now overlaps another (`b.edge(region)`).
   - Keep Gen 3 conventions: 1 px dark outlines (near-black, or a dark shade of the adjacent
     colour on lit edges), light from the top-left, mostly mid-tone.
5. Iterate:
   - Run `b.preview(path)` and open the PNG; dotted lines mark every 8 px. Repeat until it
     reads as the same creature from behind.
   - Then `b.check()` must print OK: area 1.1-1.6x the front, bottom at least y=54,
     centred, 15 colours at most.
   - Then `b.save()`.

## Rules

- Write ONLY `backs/<slug>_back.py`, and save through it (it writes `gen3/<slug>/back.png`, and
  `normal.pal` if you add a colour).
  - Never change `front.png`'s pixels.
  - Don't edit `backkit.py` (shared): report problems with it instead.
- Only the front's colours, plus new ones via `b.add_colour` while the palette has room
  (15 max).
- Scratch previews go in `/private/tmp/claude-501/s/205438372216/scratchpad/backs/`.
- Report per species, in 1-3 lines: what shows from behind, mirrored or not, scale, the
  `check()` line, and anything you're unsure of.

## What each back should show (from the references)

| # | slug | from behind |
|---|---|---|
| 01 | seadragon | back of the blue neck and head with its head fins and horn (no eye, mouth or white muzzle), blue back (no white belly), flippers, and the white leaf tail fin |
| 02 | fawn | brown back, cream curly mane over the head and neck, cream curly tail prominent, backs of the ears, legs |
| 03 | starblob | pink star from behind, all points, no face |
| 04 | ghostblob | pink tapering blob, no mouth or eyes; base lobes |
| 05 | giraffe | yellow neck back with the pink spiky mane down the spine, spots, ossicones, dark brown hind half, tail |
| 06 | bellcat | navy cat back (no cream face or chest), backs of the ears with gold cuffs, tail with the gold bell |
| 07 | spikeshell | grey dome shell from behind: holes, crown spikes, side spikes; no fangs or face |
| 08 | fish | pale blue back, dorsal fin, round tail-ball; no mouth or eye |
| 09 | leafcat | dark green back of the round cat, backs of the ears, the leaves on top, the tail |
| 10 | sunblob | green back of the head, the back of the flower (petal ring from behind), ears, leaf tail |
| 11 | cauliflower | pink back of the head, the leaf collar and cream curd from behind, ears, curled tail |
| 13 | tiger | big yellow striped back and back of the head (no white chest or face), ears, zigzag tail; width may need cutting |
| 14 | micdoll | back of the tan doll's head (no eye or grin), ears, tuft, the arm with the mic, legs |
| 15 | panda | dark back, back of the white head with dark ears, the striped hat from behind, white pompom hands |
| 16 | witchcrow | the witch hat from behind (brim, purple crown, red band, curled tip), navy back, wing, tail fan |
| 17 | pinkegg | pink egg back (no cream belly or face), frilled ears, stubby arms |
| 18 | fluffball | grey fur ball from behind with its spiky fringe, dark patches, little horns; no face |
| 19 | yeti | shaggy blue back, bushy tail, backs of the arms; no face or fangs; very wide, so it may be cut |
| 20 | bubblemonkey | the ring of blue bubbles round the pink back of the head, the back of the body, tail and bubble |
