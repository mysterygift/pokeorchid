"""Draw Route 403 and the West Face back out of the installed files and compare them, pixel for pixel, with the mockups' drawing
(the commit before the install plus the cacti packed in memory). Writes 04_installed.png (both maps, installed, at 2x).

usage: .venv/bin/python -B dev_scripts/tiksi_cacti/check_install.py
"""
import os, sys
os.environ['TIKSI_CACTI_REV'] = 'HEAD~1' if '--committed' in sys.argv else 'HEAD'
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cacti as C
import mock_maps as M
from install import MAPS
from PIL import Image, ImageChops

art = C.cut()
m, _ = C.remap(art, C.SAND_SHADE)
cache_d = lambda *p: os.path.join(C.CACHE, *p)        # (importing install points C.D at the checkout)
live_d = lambda *p: os.path.join(C.CACHE if p[0] == 'vanilla' else C.REPO, *p)
shots = []
ok = True
for name, sec, seed, clusters, lay in MAPS:
    C.D = cache_d                                        # the mockup: files before the install + the kit in memory
    kit = C.Kit(sec, art, m)
    mp = M.Map(name, sec)
    mp.scatter(kit, seed, clusters)
    want = mp.render(kit.pair, mp.after)
    C.D = live_d                                         # what is installed now
    pair = C.Pair(sec)
    live = M.Map(name, sec)
    got = live.render(pair, live.cells)
    same_cells = live.cells == mp.after
    diff = ImageChops.difference(want.convert('RGB'), got.convert('RGB')).getbbox()
    print('%-17s cells as mockup: %s, picture as mockup: %s' % (name, same_cells, diff is None))
    ok &= same_cells and diff is None
    shots.append(got.convert('RGB').resize((got.width * 2, got.height * 2), Image.NEAREST))
W = sum(s.width for s in shots) + 20 * (len(shots) + 1)
H = max(s.height for s in shots) + 40
out = Image.new('RGB', (W, H), (250, 250, 247))
x = 20
for s in shots:
    out.paste(s, (x, 20))
    x += s.width + 20
out.save(os.path.join(C.HERE, '04_installed.png'))
sys.exit(0 if ok else 1)
