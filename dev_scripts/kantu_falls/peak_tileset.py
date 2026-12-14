"""gTileset_KantuPeak (mockup stage, in memory): a secondary for gTileset_General that carries its snowy twin.

No new art. Snowy metatiles come from gTileset_General_Snow, deep snow from gTileset_SnowRoute, and the snow drifts on bare
ground are SnowRoute's shallow field laid over General's own rock and grass. With General as the primary, Kantu Falls and
Kantu Peak join seamlessly and the bare rock can turn to snow part way up. Tiles General already has are reused from the
primary, so the water stays animated.
"""
from render import *
PIECES=['centre','n','s','e','w','nw','ne','sw','se','inner_nw','inner_ne','inner_sw','inner_se']
NATURE=[1,2,3,4,0xd,0xe,0xf,0x16,0x17,0x1b,0x1d,0x1f,*range(0x68,0x76),*range(0x78,0x7e),*range(0x80,0x85),*range(0x87,0x8f),
 *range(0x90,0x95),0x9b,0x9c,0x9f,0xa1,0xa7,*range(0xa8,0xad),0xaf,0xcf,*range(0xb0,0xb3),0xb8,0xba,0xc0,0xc2,0xc3,0xc4,0xc6,0xc7,0xce,
 *range(0xc8,0xcb),*range(0xd0,0xd3),*range(0xd8,0xdb),*range(0xe0,0xe3),0x118,0x119,0x11a,0x120,0x121,0x122,0x128,0x129,0x12a,
 *range(0x172,0x178),0x17a,0x17b,0x17c,0x17d,0x17e,*range(0x180,0x185),*range(0x188,0x193),0x193,0x198,0x19a,
 *range(0x1d4,0x1d8),*range(0x1dc,0x1e0),*range(0x1e4,0x1e8),0x1ec,0x1ed,0x1ce,0x1cf]
class Peak(TS):
    def __init__(s):
        super().__init__('gTileset_SnowRoute'); A=s; B=TS('gTileset_SnowRoute','gTileset_General_Snow')
        route=(dict(s.tiles),list(s.mt),list(s.at)); s.slots=[('snow',2),('snow',3),('route',6)]
        s.pal=s.pal[:6]+[B.pal[2],B.pal[3],route and A.pal[6]]+[[(0,0,0)]*16]*7
        for t in range(512,1024): s.tiles.pop(t,None)
        s.mt=s.mt[:512]; s.at=s.at[:512]; s.c={}; s.n=0; seen={}
        def tile(px):
            key=str(px)
            if key not in seen: seen[key]=512+s.n; s.tiles[512+s.n]=px; s.n+=1
            return seen[key]
        col=lambda ts,e:[[ts.pal[e>>12][v] if v else 0 for v in r] for r in ts.tiles[e&1023]]
        def entry(e):
            t,p=e&1023,e>>12; same=A.tiles[t]==B.tiles[t]
            if same and col(A,e)==col(B,e): return e
            q={2:6,3:7}[p]; return (e&0xc00)|q<<12|(t if same else tile(B.tiles[t]))
        s.snow={}; s.drift={}; s.deep={}; s.skipped=[]
        def add(mt,at): s.mt.append(tuple(mt)); s.at.append(at); return len(s.mt)-1
        for m in NATURE:
            if not any(A.mt[m]): continue
            try: e=[entry(i) for i in A.mt[m]]
            except KeyError: s.skipped.append(m); continue
            if tuple(e)!=tuple(A.mt[m]): s.snow[m]=add(e,A.at[m])
        # SnowRoute fields as they are: shallow, deep, very deep, deep in shallow, very deep in deep
        rt,rm,ra=route
        def r(e): return e if e==0 else (e&0xc00)|8<<12|tile(rt[e&1023]) if e&1023>=512 else entry(e)
        for f,(d,o) in enumerate((('shallow',None),('deep',None),('very_deep',None),('deep','shallow'),('very_deep','deep'))):
            for k,n in enumerate(PIECES):
                i=512+f*13+k; s.deep[d,o,n]=add([r(e) for e in rm[i]],ra[i])
        for g,under in (('rock',A.mt[0x71]),('grass',A.mt[1]),('dust',s.mt[s.snow[0x71]])):
            for k,n in enumerate(PIECES):
                i=512+k; s.drift[g,n]=add(list(under[:4])+[r(e) for e in rm[i][4:]],ra[i])
        s.mt+=[(0,)*8]*(1024-len(s.mt)); s.at+=[0]*(1024-len(s.at))
if __name__=='__main__':
    t=Peak(); print('tiles',t.n,'of 512; metatiles',len(t.snow)+len(t.drift)+len(t.deep),'; palettes 3 of 7; skipped',['%X'%m for m in t.skipped])
    sheet(t,512,512+len(t.snow)+len(t.drift)+len(t.deep)).save(os.path.join(os.path.dirname(os.path.abspath(__file__)),'mockups','peak_tileset.png'))
