"""Kantu Peak mockup: the map above Kantu Falls (58 wide, joins at its top edge, offset 0). Writes mockups/peak*.png.

usage: .venv/bin/python dev_scripts/kantu_falls/kantu_peak.py [--install]   (close Porymap first)
--install writes gTileset_KantuPeak, the KantuPeak layout and (first time only) the map and its placeholder Kantu Cave, and links it to Kantu Falls. It
overwrites the layout, so edits made to Kantu Peak in Porymap are lost.
Rock and grass at the bottom are plain General, so the seven rows Kantu Falls can see never need this map's secondary.
"""
from cliffs import *
from peak_tileset import Peak
import sys
H=60; OUT=os.path.join(os.path.dirname(os.path.abspath(__file__)),'mockups','')
N=-9                                                   # "never": this layer does not reach this column
ts=Peak(); S=lambda v: ts.snow.get(v,v)
P=prof
LV=[
 # 1-5: the step up from the valley to the tarn; stair at x50-51
 P((0,70),(18,50),(28,49),(41,50)),
 P((0,61),(8,59),(17,49),(28,48),(41,49)),
 P((0,58),(7,55),(12,52),(16,48),(28,47),(41,48)),
 P((0,57),(6,54),(11,51),(15,47),(28,46),(41,47)),
 P((0,54),(5,52),(10,49),(14,46),(28,45),(41,46)),
 # 6-8, 9-11, 12-14: three drops of three on the right, one tall wall of nine in the middle
 P((0,53),(4,51),(9,48),(13,42),(15,34),(35,41)),
 P((0,50),(3,48),(8,44),(12,40),(15,33),(36,40)),
 P((0,49),(2,47),(7,43),(11,38),(15,32),(37,39)),
 P((0,46),(6,41),(10,36),(15,31),(38,33)),
 P((0,45),(5,40),(9,35),(15,30),(39,32)),
 P((0,42),(4,38),(8,33),(15,29),(40,31)),
 P((0,41),(3,37),(7,31),(14,28),(41,25)),
 P((0,40),(2,36),(6,29),(13,27),(42,24)),
 P((0,39),(1,35),(5,27),(12,26),(43,23)),
 # 15+: the peak. Its middle stands forward and the shoulders fall back
 P((0,36),(4,25),(9,21),(13,18)),
 P((0,34),(3,23),(8,19),(14,17)),
 P((0,31),(2,21),(7,17),(15,16)),
 P((0,28),(6,15),(16,15)),
 P((0,19),(5,14),(17,14),(37,12),(47,14)),
 P((0,18),(4,13),(10,12),(18,13),(38,11),(48,13)),
 P((0,17),(3,12),(9,9),(19,10),(39,10),(49,12)),
 P((0,16),(2,10),(8,8),(20,9),(38,8),(57,7)),
 P((0,15),(1,9),(7,5),(21,8),(37,7),(56,6)),
 P((0,8),(6,4),(22,7),(36,6),(45,5),(55,4)),
 P((0,7),(5,3),(16,2),(23,6),(35,3),(44,4),(54,2)),
 P((0,4),(4,2),(15,1),(24,3),(34,2),(43,1),(53,1)),
 P((0,3),(3,1),(14,0),(25,2),(33,1),(42,0),(52,0)),
 P((0,0),(13,N),(26,1),(32,0),(41,N)),
 P((0,N),(27,0),(31,N)),
]
# the last column is a bank one step above each terrace, so the east edge closes with rock (the border is General's rock)
for k,b in((1,70),(6,45),(9,38),(12,30),(15,22)): LV[k-1][W-1]=b
SNOW=6                                                 # layers from here up are dusted (8 on the west wall, which starts lower down)
def dusted(m,x,y): return m.h[y][x]>=(SNOW if x>16 else 8)
def field(m,depth,outside,x0,y0,x1,y1,cut=()):
    """SnowRoute field, 9-slice with inner corners; cut = cells left out (keep every part at least 2x2)"""
    c={(x,y) for x in range(x0,x1+1) for y in range(y0,y1+1)}-{(x,y) for a,b,d,e in cut for x in range(a,d+1) for y in range(b,e+1)}
    draw(m,depth,outside,c)
def draw(m,depth,outside,c):
    I=lambda x,y:(x,y) in c
    for x,y in c:
        n,s,e,w=I(x,y-1),I(x,y+1),I(x+1,y),I(x-1,y); p='centre'
        for ok,q in((n or w,'nw'),(n or e,'ne'),(s or w,'sw'),(s or e,'se'),(n,'n'),(s,'s'),(e,'e'),(w,'w')):
            if not ok: p=q; break
        else:
            for dx,dy,q in((-1,-1,'inner_nw'),(1,-1,'inner_ne'),(-1,1,'inner_sw'),(1,1,'inner_se')):
                if not I(x+dx,y+dy): p=q; break
        if m.kind(x,y) not in 'rg': m.warn.append(('snow off ground',x,y,m.kind(x,y)))
        m.snow[x,y]=ts.drift[outside,p] if outside in('rock','grass','dust') else ts.deep[depth,outside,p]
POND={0x188:0xb0,0x189:0xb1,0x18a:0xb2,0x180:0xc3,0x181:0xc4,0x190:0xb8,0x192:0xba,0x198:0xc0,0x19a:0xc2,0x170:0xa1}
def pool(m,x0,y0,x1,y1,k):                             # pale mountain pool in a rock or snow hollow
    m.paint(x0,y0,x1,y1,'w',k); m.ponds|={(x,y) for x in range(x0,x1+1) for y in range(y0,y1+1)}
def puddle(m,x,y,w,h):                                 # snow-rimmed shallow pool, ankle deep
    for j in range(h):
        for i in range(w):
            if m.kind(x+i,y+j)!='g': m.warn.append(('puddle off snow',x+i,y+j))
            m.snow[x+i,y+j]=S((0xc8,0xd0,0xd8)[(j>0)+(j==h-1)]+(i>0)+(i==w-1))
def cave(m,x,y):
    for yy in(y-1,y):
        if m.kind(x,yy)!='c': m.warn.append(('cave off cliff',x,yy))
    put(m,0x9f,(x,y-1)); put(m,0xa7,(x,y))
def peak():
    m=M(H,LV,[[GRASS]*W for _ in range(H)]); m.snow={}; m.ponds=set()
    for y in range(H):
        for x in range(W):
            if m.h[y][x]==0: m.surf[x,y]='r'
    # river: source pool under the peak, falls to the tarn, falls to the valley, on into Kantu Falls
    m.paint(22,55,24,59,'w',0); m.paint(19,51,27,53,'w',0); m.paint(21,54,26,54,'w',0); m.paint(19,51,19,51,'r',0); m.fall(21,25,46,50)
    m.paint(17,36,32,42,'w',5); m.paint(20,43,27,44,'w',5); m.paint(21,45,25,45,'w',5); m.paint(28,35,33,35,'r',5)
    m.paint(20,35,27,35,'w',5); m.paint(17,36,18,36,'r',5); m.paint(31,36,32,37,'r',5); m.paint(17,41,18,42,'r',5); m.paint(31,42,32,42,'r',5)
    m.fall(22,25,26,34)
    for x,y in((30,20),(45,28),(42,36)): grass(m,(x,y))
    m.paint(18,21,28,23,'w',14); m.paint(20,24,27,25,'w',14); m.paint(18,21,19,21,'g',14); m.paint(28,21,28,21,'g',14); m.paint(18,23,18,23,'g',14)
    # the right-hand falls: spring ledge, then a pool on every terrace, then the stream down to Kantu Falls' side fall
    m.paint(50,9,55,11,'w',21); m.paint(50,9,50,9,'r',21); m.paint(55,9,55,10,'r',21); m.fall(51,53,12,18)
    m.paint(47,19,56,22,'w',14); m.paint(47,19,48,19,'g',14); m.paint(56,19,56,19,'g',14); m.paint(47,22,47,22,'g',14)
    m.fall(48,50,23,25); m.fall(53,55,23,25)
    m.paint(46,26,56,30,'w',11); m.paint(46,26,46,27,'g',11); m.paint(46,30,47,30,'g',11); m.paint(56,29,56,30,'g',11)
    m.fall(49,54,31,33)
    m.paint(45,34,56,38,'w',8); m.paint(45,34,46,34,'g',8); m.paint(45,35,45,35,'g',8); m.paint(56,34,56,34,'g',8); m.paint(45,38,45,38,'g',8)
    m.fall(46,48,39,41); m.fall(52,55,39,41)
    m.paint(43,42,56,45,'w',5); m.paint(43,42,44,42,'r',5); m.paint(43,45,43,45,'r',5); m.paint(56,45,56,45,'r',5)
    m.fall(44,51,46,50)
    m.paint(42,51,53,53,'w',0); m.paint(44,54,50,54,'w',0); m.paint(45,55,47,59,'w',0); m.paint(42,51,42,51,'r',0); m.paint(53,51,53,51,'r',0)
    stairs(m,36,37,45,49); stairs(m,39,40,39,41); stairs(m,42,43,31,33); stairs(m,45,46,23,25)
    cave(m,34,18)
    def drift(outside,y,*rows,depth='shallow'):  # one (x0,x1) span per row, from row y down
        draw(m,depth,outside,{(x,y+j) for j,(p,q) in enumerate(rows) for x in range(p,q+1)})
    drift('rock',50,(29,34),(28,35),(30,34)); drift('rock',51,(55,56),(55,56))
    drift('rock',40,(33,34),(33,34),(33,38),(33,40),(35,39)); drift('rock',43,(28,30),(28,31))
    drift('rock',35,(15,17),(15,16),(15,16),(15,16),(15,16),(15,16),(15,16),(15,16))
    drift(None,20,(13,16),(13,17),(11,17),(11,16),(12,17),(13,17)); drift(None,21,(30,33),(30,35),(31,35),depth='deep')
    drift(None,20,(37,42),(37,44),(39,41),depth='shallow')
    put(m,0x0d,*[(x,y) for x in(41,42,43,44) for y in(35,36)],*[(x,y) for x in(43,44) for y in(28,29,30)])
    trees(m,(31,19,20),(36,19,20),(42,26,27),(43,26,27),(45,26,27),(39,34,35),(40,34,35),(10,24,25),(46,19,20),(44,19,20))
    m.stamp(29,38,SP); m.stamp(18,39,SW); m.stamp(22,22,SP); m.stamp(48,43,SP); m.stamp(50,35,SP); m.stamp(51,28,SW)
    put(m,0xe0,(33,19),(35,19),(42,38),(8,27),(18,20),(44,38)); put(m,0xe1,(29,55),(42,56),(38,53),(35,54),(52,56),(27,56),(19,56),(41,44))
    return m
def finish(m):
    g=m.build(); g=[[S(v) if dusted(m,x,y) else v for x,v in enumerate(r)] for y,r in enumerate(g)]
    for(x,y) in m.ponds:
        v=next((k for k in POND if g[y][x] in(k,S(k))),None)
        if v: g[y][x]=S(POND[v]) if dusted(m,x,y) else POND[v]
    for (x,y),v in m.snow.items(): g[y][x]=v
    return g
def people(im,who):
    D=R+'graphics/object_events/pics/people/'
    for n,x,y,f in who:
        s=Image.open(D+n+'.png'); h=s.height; s=s.crop((f*16,0,f*16+16,h)); a=s.convert('RGBA'); q=list(s.getdata()); z=Image.new('L',s.size); z.putdata([255 if v else 0 for v in q]); a.putalpha(z); im.paste(a,(x*16,y*16+16-h),a)
def walk(g):
    """what a player with Surf and Waterfall can reach from the river's south end, and what is open ground but cut off"""
    from install import passable
    back={v:k for k,v in ts.snow.items()}; flat={*ts.drift.values(),*ts.deep.values()}
    q=[[1 if v in flat else back.get(v,v) for v in r] for r in g]
    return passable(ts,q,[(23,H-1)])
if __name__=='__main__':
    m=peak(); g=finish(m); print('warnings',[w for w in sorted(set(m.warn),key=str) if w[0]!='clamp'],'layers',len(LV))
    print('secondary metatiles in the 7 rows Kantu Falls can see:',sum(v>=512 for r in g[H-7:] for v in r))
    c,seen=walk(g); print('reach: cave door',(34,18) in seen,'| top snowfield',(40,21) in seen,'| terraces',(43,28) in seen,(42,36) in seen,'| source pool',(24,24) in seen,'| spring ledge',(52,11) in seen,'| cells',len(seen))
    wet=lambda v: ts.at[v]&255 in(0x10,0x11,0x12,0x13,0x15)
    print('falls with water above and below:',all(wet(g[a-1][x]) and wet(g[b+1][x]) and wet(g[b+2][x]) for p,q,a,b,_ in m.falls for x in range(p,q+1)),len(m.falls))
    im=render(ts,g); im.save(OUT+'peak.png')
    import kantu_falls as K
    f=Image.open(OUT+'v3.png'); both=Image.new('RGB',(W*16,im.height+f.height)); both.paste(im,(0,0)); both.paste(f,(0,im.height))
    people(both,[('brendan/walking',34,20,1),('hiker',44,37,0),('sage',30,19,0)]); both.save(OUT+'peak_and_falls.png')
    from PIL import ImageFont
    F=lambda n:ImageFont.truetype('/System/Library/Fonts/Helvetica.ttc',n)
    top=both.crop((0,0,W*16,(H+42)*16)); o=Image.new('RGB',(W*16+40+20+480,top.height+90),(24,26,34)); d=ImageDraw.Draw(o)
    d.text((20,18),'Kantu Peak (58 x 60), joined to the top of Kantu Falls',font=F(30),fill='white'); o.paste(top,(20,70))
    d.line((6,70+H*16,18,70+H*16),fill=(255,210,90),width=3); d.line((W*16+22,70+H*16,W*16+34,70+H*16),fill=(255,210,90),width=3)
    X=W*16+40
    for i,(n,x,y) in enumerate((('The cave at the foot of the summit',34,20),('Falls between the snowy terraces',50,28),('Where bare rock turns to snow',43,43))):
        a=min(max(x*16+8-120,0),W*16-240); b=y*16-72; d.text((X,74+i*380),n,font=F(20),fill=(200,210,230)); o.paste(both.crop((a,b,a+240,b+160)).resize((480,320),0),(X,102+i*380))
    d.text((X,1210),'Yellow ticks: where Kantu Falls starts',font=F(18),fill=(255,210,90)); o.save(OUT+'peak_sheet.png'); print(o.size)
    if '--install' in sys.argv:
        import install
        install.kantu_peak(ts,g,c); install.kantu_falls_v3(K.ts,K.g3)
