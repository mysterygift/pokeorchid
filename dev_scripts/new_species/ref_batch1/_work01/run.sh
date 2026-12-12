#!/bin/sh
# run.sh slug NN : render, compare, zoom
cd /Users/arandavies/Documents/pokedev
B=dev_scripts/new_species/ref_batch1
SK=.claude/skills/gen3-pokemon-sprites/scripts
.venv/bin/python $B/$1_3d.py > /dev/null || exit 1
.venv/bin/python $SK/refmatch.py compare $B/refs/$2_$1.png $B/$1 $B/_work01/cmp_$1.png | head -1
.venv/bin/python -c "
from PIL import Image
import sys
d='$B/$1'
ims=[Image.open(d+'/front.png').convert('RGBA'),Image.open(d+'/back.png').convert('RGBA')]
o=Image.new('RGBA',(64*2+4,64),(240,240,232,255))
for i,im in enumerate(ims): o.alpha_composite(im,(i*68,0))
o.resize((o.size[0]*6,o.size[1]*6),Image.NEAREST).save('$B/_work01/z_$1.png')
"
