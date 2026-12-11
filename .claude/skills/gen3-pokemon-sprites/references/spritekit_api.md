# spritekit API

`scripts/spritekit.py`. Import it from a design script with:

```python
sys.path.insert(0, ".claude/skills/gen3-pokemon-sprites/scripts")
from spritekit import Design, Transform, blob, spiky, ellipse, poly, tube, rect, ascii_mask
```

The canvas is 64x64. x runs right and y runs down; coordinates may be floats.

## Design

| Call | Purpose |
|---|---|
| `d = Design("Name")` | One species. It holds the shared ramps, the front pose and the back pose. |
| `d.ramp(name, "#rrggbb", n=4, outline=True)` | An automatic ramp built around the base (mid) tone. `n` body tones: 3 = shadow / base / light, 4 adds a highlight, 5 adds a deep shadow. With `outline=True`, a dark saturated tone is prepended; it is used as the line and outline colour on lit edges. Use `outline=False` for small accent materials (bellies, cheeks), which then take black lines. |
| `d.ramp(name, tones=[...dark→light], has_outline=True)` | Hand-picked tones. |
| `d.color(name, "#rrggbb")` | A single colour for details (nose, gem, tongue). `"black"` (16,16,16) and `"white"` (248,248,248) already exist. |
| `d.shiny_ramp(name, "#base")` / `d.shiny_ramp(name, tones=[...])` / `d.shiny_color(name, c)` | Shiny recolours. They keep the same tone count, because indices are shared. |
| `d.meta = {...}` | Species data, written to `species.json`. See `balance.md`. |
| `d.refs = ["folder", ...]` | Vanilla species shown beside the design in `preview.png`, at the same scale. Use folder names from `graphics/pokemon/`. |
| `d.footprint` | `"paw"`, `"hoof"`, `"claw"`, `"webbed"` or `"none"`. |
| `d.elevation` | Pixels the front floats above the ground. Use it for flyers and floaters. |
| `d.save(outdir)` | Writes `front.png`, `back.png`, `normal.pal`, `shiny.pal`, `icon.png`, `footprint.png`, `species.json` and `preview.png`. Over 15 colours it merges the closest colours until it fits and prints what merged (`d.max_colours`). |

## Poses

`f = d.front()` and `b = d.back()`. Parts are drawn in call order; **later calls are nearer the
viewer**. Pass `z=` to override.

| Call | Shape |
|---|---|
| `f.ellipse(name, cx, cy, rx, ry, ramp, rot=0, **o)` | An ellipse |
| `f.poly(name, [(x,y),...], ramp, **o)` | A hard-edged polygon (claws, spikes, crystal facets) |
| `f.tube(name, [(x,y),...], radii, ramp, **o)` | A smooth tapered tube along a curve (legs, tails, necks, tentacles, horns). `radii` is a single number, or one per point. |
| `f.shape(name, mask, ramp, **o)` | Any mask: `blob([...])` (a smooth closed curve through points, the main tool for organic forms), `spiky(cx,cy,rx,ry,spikes,depth,start,end)` (a tufted or flame or leaf rim between two angles, where 0° = right and 90° = down), `rect`, `ascii_mask`, or combinations made with the operators `\|`, `&` and `-` |
| `f.mark(name, on, mask, ramp, **o)` | A marking (belly patch, stripe, spot, ear inside, tail tip) clipped to part `on` and lit by that part's form |

### Part options (`**o`)

| Option | Values | Effect |
|---|---|---|
| `light` | `-1` / `+1` | Shifts every tone one step. Use `-1` for far limbs and far ears. |
| `line` | `"tone"` (default), `"black"`, `"soft"`, `"none"` | The line where this part overlaps parts behind it. `"tone"` is the part's own dark tone on lit sides and black on shadow sides; `"soft"` is the part's shadow tone (for same-material folds). |
| `outline` | `"feather"` / `"selective"` (default, the same thing), `"hard"`, `"tone"`, `"black"` | The outer edge. feather: lit edges take a darker tone of the pixel just inside (about 0.58x luminance, `Design.FEATHER_RATIO`); shadow edges go black; mixed on the diagonals. hard: the old rule (outline tone on lit edges, else black). |
| `profile` | `"round"` (default), `"flat"`, `"cyl_h"`, `"cyl_v"` | `"flat"` gives a thin rim only: plates, leaves, fins. `"cyl_h"` and `"cyl_v"` give bands, for horizontal or vertical cylinders. |
| `bulge` | px | Rounding depth; defaults to the whole part |
| `shadow`, `lightfrac`, `hi`, `deep` | shares of the form | Defaults are .36, .20, .04 and .10. Raise `shadow` for a moodier, heavier form. |
| `shade` | `False` | A flat mid tone |
| `tone` | `i` | Forces one ramp index (for example, a dark mouth interior) |
| `cast` | `False` | This part throws no shadow on the parts behind it |
| `cast_on` | `False` | This part receives no cast shadow |
| `dither` | `True` / `False` | Force the shadow-band checker on or off. By default it is on only for parts over 380 px. |

## Details (exact pixels, drawn last)

| Call | Purpose |
|---|---|
| `f.px(x, y, colour)` | One pixel |
| `f.line([(x,y),...], colour)` | A 1 px Bresenham polyline (mouths, brows, cracks, whiskers) |
| `f.patch(x, y, ["row", ...], {"K": "black", "W": "white", "I": "fur:2"})` | ASCII art. `.` and space are skipped. |
| `f.eye(x, y, style, iris=None, mirror=False)` | Stock eyes, with the glint at the top-left. Styles: `dot`, `bead`, `bead_s`, `round`, `big`, `angry`, `sleepy`, `slit`. |

Colour references can be a named colour (`"black"`, `"eye"`), `"ramp:index"` (`"fur:0"` is fur's
outline tone), or a tuple `("fur", 2)`.

## Transform

`T = Transform(scale, anchor=(x, y), dx=0, dy=0, mirror=False)`. It provides `T.pt(x, y)`,
`T.ipt(x, y)` (rounded), `T.pts([...])` and `T.r(radius or [radii])`.

Use it to:
- sketch at a comfortable size and shrink to the stage's size;
- draw an evolution from its pre-evolution's coordinates;
- shrink the back pose.

Re-place eye and mouth patches by hand after scaling.

## Typical order for a front quadruped

```
tail -> far legs (light=-1) -> body -> body markings -> near haunch -> near front leg
     -> chest ruff -> head -> far ear (light=-1) -> near ear -> ear inside -> muzzle
     -> nose / eyes / mouth patches
```

See `examples/quadruped_basic.py`.

## 3D poses (`model3d.py`; see `references/model3d.md`)

| Call | |
|---|---|
| `d.front3d(m, height, plan="quadruped", turns=None, yaw=None, elev=None)` | Front pic from a Model. Plans: quadruped, biped, bird, swimmer, serpent, floater (camera angles and joint turns per plan). `turns={"head": 30}` overrides a joint turn: + is towards the viewer in the front. |
| `d.back3d(m, plan=..., back_ratio=1.22, turns=None)` | Back pic, scaled from the front. |
| Overlap lines (`line` default) | Feathered like the outline. `line="tone"` is the old outline-tone/black rule. |
