#!/bin/bash
# gif.sh <folder of play.py film pictures> <first> <last> <frames per second shown> <keep every nth> <scale> <out.gif>      60 game frames = 20 pictures
sel="select='between(n,$2,$3)*not(mod(n-$2,$5))',setpts=N/$4/TB,scale=iw*$6:ih*$6:flags=neighbor"
ffmpeg -v error -y -pattern_type glob -framerate 20 -i "$1/*.png" -vf "$sel,split[a][b];[a]palettegen=max_colors=128:stats_mode=full[p];[b][p]paletteuse=dither=none:diff_mode=rectangle" -r "$4" -loop 0 "$7"
