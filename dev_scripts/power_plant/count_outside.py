"""Counts the tiles the outdoor map needs in the game: ground and props (flips merged), new pieces, the Hall, and the turbines (338, from the gym's own count)."""
import os, sys; os.path and sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import exterior as E, ppkit as K, kit as gym
from collections import defaultdict
E.render(people=False)
def key(t):
    a=tuple(map(tuple,t)); h=tuple(r[::-1] for r in a); return min(a,h,a[::-1],h[::-1])
seen={}; per=defaultdict(set); pals=defaultdict(set)
for k in E.used:
    if k[0]=="BattleFrontierOutsideWest": continue
    sec,m=k; p=K.P("gTileset_"+sec)
    for e in p.meta(m)[:8]:
        t=p.tile(e&1023)
        if not any(map(any,t)): continue
        kk=key(t)
        if kk not in seen: per[sec,(e&1023)<512].add(kk)
        seen[kk]=1; pals[sec].add(e>>12)
print({k:len(v) for k,v in per.items()}, "ground and props", len(seen)); print(dict(pals))
new=defaultdict(dict); allnew={}
for n,a in E.new_art:
  if a is None: continue
  gym.tiles_of(a.image(),allnew); gym.tiles_of(a.image(),new[n])
print({k:len(v) for k,v in new.items()}, "new", len(allnew))
h={}; gym.tiles_of(E.hall_image(False),h); a=len(h); gym.tiles_of(E.hall_image(True),h); print("hall unlit",a,"with lit",len(h))
cols={c for v in h.values() for c in v}; print("hall colours",len(cols))
print("total", len(seen) + len(allnew) + 4 + len(h) + 338, "of 1,008 (4 = the basin corners)")
