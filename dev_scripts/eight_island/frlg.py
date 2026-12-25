"""FireRed's tileset pairs for the mockups. FireRed splits primary and secondary at 640 metatiles and 7 palettes, not Emerald's
512 and 6, so tsio.Pair can't draw them as it is. Read only."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'rail_tileset')); sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
import tsio                                                           # noqa: E402
from sv import Tiles                                                  # noqa: E402


class FPair(tsio.Pair):
    def tile(self, n):
        if n < 640: return self.p.tiles[n] if n < len(self.p.tiles) else [[0] * 8] * 8
        n -= 640; return self.s.tiles[n] if n < len(self.s.tiles) else [[0] * 8] * 8

    def pal(self, n): return self.p.pals[n] if n < 7 else self.s.pals[n]

    def meta(self, n): return self.p.metatiles[n] if n < 640 else self.s.metatiles[n - 640]


class FTiles(Tiles):
    def __init__(self, secondary, primary='building_frlg'):
        self.p = FPair('primary/' + primary, 'secondary/' + secondary); self.pals = {}
