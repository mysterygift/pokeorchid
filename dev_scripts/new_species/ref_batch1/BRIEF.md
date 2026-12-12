# Reference batch 1: owner concepts to Gen 3 front + back

The owner supplied 20 concept sprites (`refs/NN_slug.png`). Each one becomes a Gen 3 battle sprite
pair. Use the gen3-pokemon-sprites skill and its 3D pipeline (model3d): ONE model renders both the
front and the matching back.

**This is a conversion, not a redesign.** Keep the reference's design:
- shapes, proportions and colours
- markings and accessories
- eye and mouth shapes
- pose and facing: the references face left, like Gen 3 fronts

Change only what makes it Gen 3: the 64x64 frame and sizing, ramps of 3-5 tones lit from the
top-left, feathered outlines, Gen 3 detailing, and a back view.

## Per species

1. **Palette.** Run `scripts/refmatch.py palette refs/NN_slug.png`. Build the ramps from those
   colours, add tones so each material has 3-5, and keep the hues.
2. **Model.** Write a script `ref_batch1/<slug>_3d.py` that saves to `ref_batch1/<slug>/`.
   - Front height ≈ the reference height × 0.8 (table below); width at most 62.
   - Pick the plan, turns and pose so the front shows the same view as the reference:
     the same three-quarter angle, head direction, raised limbs and tail position.
3. **Match.** Run `scripts/refmatch.py compare refs/NN_slug.png ref_batch1/<slug> OUT.png`, then
   open OUT.png.
   - Iterate until the IoU is ≥ 0.75 with no large red or blue blobs.
   - Then check by eye that the eyes, mouth, markings and accessories are in the same places
     and have the same shapes.
   - Vanilla rules still apply: thin, angular legs where the reference has them. But the
     reference wins: a round blob stays a round blob.
4. **Back.** Use the plan's back camera on the same model. It must show what the reference
   implies from behind (tail, back markings, mane, shell spikes, hat), sized and placed like
   vanilla backs. validate checks this.
5. **Validate.** Run `scripts/validate.py ref_batch1/<slug>`. Fix FAILs and `render:` warnings.
   Ignore stats, dex and meta warnings: these are sprite-only. Use a minimal `d.meta` with
   `name` set to the slug capitalised and `refs` naming 2-4 vanilla comparables.

The skill's 3D tools cover fur tufts (`m.tufts`), crests, cuts, boxes, sharp tubes, true
1 px lines (whiskers), paints and textures. Where a feature can't be modelled (a fringe of fur
spikes on a ball, a hat brim), model it roughly and add it with paints or blades. Report
anything that can't be matched instead of silently dropping it.

## The 20 references

| # | slug | ref px (w x h) | target h | notes |
|---|---|---|---|---|
| 01 | seadragon | 60x69 | 55 | blue/white sea serpent, upright neck, finned head, big curled tail behind |
| 02 | fawn | 38x42 | 34 | pink-brown fawn, cream curly mane and curly tail, standing |
| 03 | starblob | 29x32 | 26 | pink star-shaped blob, tiny limbs, point on top |
| 04 | ghostblob | 33x45 | 36 | pink tapering ghost blob, gaping mouth |
| 05 | giraffe | 57x69 | 55 | yellow giraffe, purple spots, dark brown back half, spiky mane, ossicones |
| 06 | bellcat | 51x37 | 30 | black/cream cat sitting; a long tail curling up to a gold bell or lantern |
| 07 | spikeshell | 45x49 | 39 | grey spiky dome shell with holes, fangs, crown spikes |
| 08 | fish | 36x32 | 26 | pale blue fish, round tail-ball, open mouth |
| 09 | leafcat | 40x40 | 32 | dark green cat face/body with a leaf sprout on top, yellow eyes |
| 10 | sunblob | 38x38 | 30 | green round blob, yellow-brown flower on head, leaf tail |
| 11 | cauliflower | 42x61 | 49 | pink round creature, green leaves and a cream cauliflower head, curled tail |
| 12 | tigercub | 41x37 | 30 | white/yellow round tiger cub, black stripes, red lightning mark (evolves into 13) |
| 13 | tiger | 73x66 | 53 | big yellow tiger, white chest, red mark, whiskers, zigzag tail (same line as 12) |
| 14 | micdoll | 37x43 | 34 | tan doll / mime figure holding a microphone, waving |
| 15 | panda | 50x53 | 42 | dark panda, white face, striped hat, white pompom hands |
| 16 | witchcrow | 40x43 | 34 | navy crow in a purple witch hat, yellow beak and feet |
| 17 | pinkegg | 49x53 | 42 | pink round Chansey-like egg body, cream belly, frilled ears |
| 18 | fluffball | 40x40 | 32 | grey/white fur ball, dark patches, orange eyes, little horns |
| 19 | yeti | 76x60 | 48 | blue shaggy beast, big fangs, claws, bushy tail |
| 20 | bubblemonkey | 40x45 | 36 | pink monkey face and body in a ring of blue bubble balls |
