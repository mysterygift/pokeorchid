"""Kantu Falls cascade mockups. Existing metatiles only; writes mockups/*.png; --install also writes V2 into the map.

usage: .venv/bin/python dev_scripts/kantu_falls/kantu_falls.py [--install]   (close Porymap first)
wip_map.bin is the 58x60 map these were drawn over (2026-12-14). V1 keeps its size; V2 (picked) adds 24 rows on top.
--install refuses to run twice: it moves the map's events and connections down by those 24 rows.
"""
from cliffs import *
import sys
ts=TS('gTileset_TosaReserveShrines'); wip=[[v&1023 for v in r] for r in load('LAYOUT_KANTU_FALLS',os.path.join(os.path.dirname(os.path.abspath(__file__)),'wip_map.bin'))]
MT=set(range(0x68,0x7e))|{0xb3,0xb9,0xbb,0xbc,0xc1}
base0=[[ (GRASS if x>=41 else WATER) if (v in MT) else v for x,v in enumerate(r)] for r in wip]
P=prof
LOW=[
 P((0,42),(3,39),(5,36),(7,33),(9,28),(11,25),(14,23),(16,22),(33,25),(41,14)),
 P((0,41),(2,38),(4,35),(6,32),(8,27),(10,24),(13,22),(16,21),(34,24),(40,13)),
 P((0,37),(3,34),(5,31),(7,26),(9,23),(12,21),(16,20),(35,21),(39,12)),
 P((0,33),(2,30),(4,25),(6,22),(9,20),(16,19),(38,11)),
 P((0,32),(1,29),(3,24),(5,21),(8,19),(16,18),(37,10)),
 P((0,23),(4,20),(7,18),(15,17),(36,9)),
 P((0,18),(3,16),(6,14),(13,12),(19,13),(22,12),(32,4)),
 P((0,17),(2,15),(5,13),(12,11),(31,3)),
 P((0,14),(4,12),(11,10),(30,2)),
 P((0,13),(3,11),(10,9),(29,1)),
 P((0,9),(5,7),(12,5),(28,0)),
 P((0,8),(4,6),(11,4),(27,-1)),
 P((0,5),(7,3),(26,-2)),
 P((0,4),(6,2),(25,-3)),
]
def design(oy,extra=()):
    lv=[[b+oy for b in p] for p in LOW]+list(extra); H=60+oy
    base=[[WATER]*W for _ in range(oy)]+base0
    m=M(H,lv,base); o=oy
    m.paint(13,o+6,25,o+8,'w',10); m.paint(13,o+6,15,o+6,'r',10); m.paint(13,o+7,14,o+7,'r',10)
    m.paint(15,o+13,31,o+16,'w',6); m.paint(15,o+15,15,o+16,'r',6); m.paint(30,o+13,31,o+13,'r',6)
    m.fall(18,21,o+2,o+5); m.fall(15,17,o+9,o+12); m.fall(22,25,o+9,o+12); m.fall(19,30,o+17,o+22)
    # east: the side fall, its stream across the ledge, and the plunge pool on the meadow
    m.paint(45,o+5,47,o+8,'w',6); m.fall(45,47,o+9,o+14)
    m.paint(43,o+15,49,o+17,'w',0); m.paint(43,o+15,43,o+15,'g',0); m.paint(49,o+15,49,o+15,'g',0); m.paint(49,o+17,49,o+17,'g',0); m.paint(43,o+17,43,o+17,'g',0)
    grass(m,(33,o+14),(36,o+22),(9,o+22),(6,o+23))
    return m,o
def dress(m,o):
    T=lambda *c: trees(m,*[(x,a+o,b+o) for x,a,b in c])
    T((36,5,6),(37,5,6),(38,5,6),(40,5,6),(41,5,6),(42,5,6),(50,5,6),(51,5,6),(52,5,6),(56,5,6),(57,5,6))
    T((34,9,11),(32,11,12))
    T((9,15,16),(10,15,16),(11,14+1,17),(13,15,16),(7,16,17),(8,16,17))
    T((36,22,23),(38,22,23))
    T((41,15,17),(42,15,16),(51,15,16),(50,15,17))
    put(m,0xd,(0,o+18),(1,o+18),(2,o+18),(0,o+19),(1,o+19),(2,o+19),(6,o+22),(7,o+22),(6,o+23),(7,o+23),(12,o+14),(13,o+14))
    stairs(m,53,54,o+9,o+14)
    m.stamp(45,o+7,[[0x318,0x319,0x31a]])
    # no lanterns here: Route 304 swaps the secondary tileset, so shrine metatiles within 8 columns of the edge break up
    put(m,4,(52,o+15),(55,o+15),(52,o+8),(55,o+8))
    put(m,0x202,(18,o+16),(29,o+14),(16,o+8)); put(m,0x203,(26,o+15),(17,o+15),(24,o+7),(48,o+16))
    for x,y in ((22,25),(31,25)): m.stamp(x,o+y,SW)
    for x,y in ((17,24),(27,26)): m.stamp(x,o+y,SP)
    put(m,4,(34,o+14),(34,o+15),(33,o+8),(39,o+6),(43,o+6),(49,o+6),(12,o+16),(14,o+17),(37,o+22))
def sprites(im,o,extra=()):
    MV={(38,20):(33,29)}; done=24 if L['LAYOUT_KANTU_FALLS']['height']==84 else 0   # V2 already installed
    J=json.load(open(R+'data/maps/KantuFalls/map.json'))['object_events']; D=R+'graphics/object_events/pics/people/'
    N={'OLD_WOMAN':'old_woman','TUBER_M':'tuber_m','HIKER':'hiker','EXPERT_M':'expert_m','TUBER_M_SWIMMING':'tuber_m_swimming','SWIMMER_F':'swimmer_f','SWIMMER_M':'swimmer_m','SAGE':'sage','BRENDAN_NORMAL':'brendan/walking'}
    for n,x,y,f in [(a['graphics_id'][14:],MV.get((a['x'],a['y']),(a['x'],a['y']))[0],MV.get((a['x'],a['y']),(a['x'],a['y']))[1]+o-done,1 if a['movement_type'].endswith('FACE_UP') else 0) for a in J]+list(extra):
        p=D+N[n]+'.png'
        if not os.path.exists(p): print('no pic',n); continue
        s=Image.open(p); h=s.height; s=s.crop((f*16,0,f*16+16,h)); t=s.info.get('transparency'); a=s.convert('RGBA'); px=s.load(); q=a.load()
        for j in range(h):
            for i in range(16):
                if px[i,j]==0: q[i,j]=(0,0,0,0)
        im.paste(a,(x*16,y*16+16-h),a)

OUT=os.path.join(os.path.dirname(os.path.abspath(__file__)),'mockups','')
def chk(n,m,g):
    H=m.H; o=H-60; print(n,'warnings',set(m.warn),'size',W,H,'levels',len(m.B)-1)
    wet=lambda v: ts.at[v]&0xff in (0x10,0x11,0x12,0x13,0x15)
    for a,b,c,d,_ in m.falls: print('  fall x%d-%d rows %d-%d'%(a,b,c,d),d-c+1,'high; water above',c==0 or all(wet(g[c-1][x]) for x in range(a,b+1)),'below',all(wet(g[d+1][x]) and (wet(g[d+2][x]) or g[d+2][x]>=0x318) for x in range(a,b+1)))
    print('  ids used: all defined',all(any(ts.mt[v]) for r in g for v in r),'max %X'%max(max(r) for r in g))
    print('  east exit rows',[y for y in range(H) if g[y][W-1]==1][:40]); print('  south of row 43, changed from WIP:',[(x,y,'%X'%wip[y][x]) for y in range(43,60) for x in range(W) if g[y+o][x]!=wip[y][x]])
who=[('HIKER',33,13,0),('OLD_WOMAN',54,11,1)]
m,o=design(0); m.paint(18,0,21,1,'w',14); dress(m,o); g=m.build(); chk('V1',m,g); im=render(ts,g); sprites(im,o,who); im.save(OUT+'v1.png')
X=[
 P((0,26),(5,23),(11,19),(27,20)),
 P((0,25),(4,22),(10,18),(28,19)),
 P((0,21),(3,19),(9,17),(36,14)),
 P((0,20),(2,18),(8,16),(35,13)),
 P((0,16),(7,15),(34,12)),
 P((0,15),(6,14),(33,11)),
 P((0,14),(5,13),(32,10)),
 P((0,13),(4,12),(31,9),(44,8)),
 P((0,12),(3,11),(30,8),(43,7)),
 P((0,10),(7,9),(15,7),(42,6)),
 P((0,9),(6,8),(14,6),(41,4),(50,5)),
 P((0,6),(13,5),(40,3)),
 P((0,5),(12,4),(39,2)),
 P((0,4),(11,3),(38,1)),
 P((0,1),(9,0),(18,-1)),
 P((0,0),(8,-1)),
]
m,o=design(24,X)
m.paint(18,24,21,25,'w',14); m.paint(14,20,24,25,'w',14); m.paint(14,20,15,21,'r',14); m.paint(14,22,14,22,'r',14); m.paint(23,20,24,20,'r',14); m.paint(24,24,24,25,'r',14); m.paint(14,25,15,25,'r',14)
m.paint(16,8,27,10,'w',23); m.paint(16,8,17,8,'r',23); m.paint(26,8,27,9,'r',23)
m.paint(22,0,24,2,'w',28)
m.fall(17,21,11,19); m.fall(22,24,3,7)
m.paint(43,15,48,18,'w',16); m.paint(43,15,44,16,'g',16); m.paint(43,17,44,18,'g',16); m.paint(48,15,48,15,'g',16); m.paint(48,18,48,18,'g',16)
m.paint(45,18,47,18,'w',16); m.fall(45,47,19,28)
grass(m,(50,16))
dress(m,o)
trees(m,(39,15,16),(40,15,16),(42,16,17),(50,15,16),(51,15,16),(53,15,17),(54,15,16),(56,15,16)); put(m,4,(41,17),(49,17),(52,16)); put(m,0x202,(17,23),(22,23),(19,9)); put(m,0x203,(19,24),(25,10),(16,24))
g=m.build(); chk('V2',m,g); im=render(ts,g); sprites(im,o,[(a,x,y+24,f) for a,x,y,f in who]); im.save(OUT+'v2.png')

if __name__=='__main__' and '--install' in sys.argv:
    import install
    install.kantu_falls(ts,m,g,[(16,83)])   # V2; kantu_peak.py --install then takes the side fall up to the top edge (V3)

# V3 = V2 with the side fall carried up to the map's top edge, where Kantu Peak's right-hand stream runs in
def v3():
    m.paint(45,0,47,0,'w',28); m.paint(44,5,49,5,'w',24); m.paint(45,9,50,9,'w',21)
    m.fall(45,47,1,4); m.fall(47,49,6,8); m.fall(45,47,10,14)
    return m.build()
g3=v3(); chk('V3',m,g3); im=render(ts,g3); sprites(im,o); im.save(OUT+'v3.png')
