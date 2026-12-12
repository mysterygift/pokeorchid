#!/bin/zsh
# usage: run.sh NN_slug slug   -> render, compare (IoU), side-by-side PNG
cd /Users/arandavies/Documents/pokedev || exit 1
P=.venv/bin/python; S=.claude/skills/gen3-pokemon-sprites/scripts; B=dev_scripts/new_species/ref_batch1
$P $B/$2_3d.py >/dev/null && $P $S/refmatch.py compare $B/refs/$1.png $B/$2 $B/_tools/cmp_$2.png | head -1 && $P $B/_tools/sbs.py $1 $2
