"""Render a layout from the tilesets on disk (read only)."""
import json,struct,os,re
from PIL import Image,ImageDraw
from functools import lru_cache
R=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..'))+'/'
L={l.get('id'):l for l in json.load(open(R+'data/layouts/layouts.json'))['layouts']}
def rel(name,kind):
    txt=open(R+'src/data/tilesets/metatiles.h').read()
    m=re.search(r'gMetatiles_%s\[\] = INCBIN_U16\("(.*)/metatiles.bin"'%name.replace('gTileset_',''),txt); return R+m[1]
def pals(d):
    o=[]
    for i in range(16):
        v=open(f'{d}/palettes/{i:02d}.pal').read().split()[3:]; o.append([tuple(int(v[j*3+k]) for k in range(3)) for j in range(16)])
    return o
class TS:
    def __init__(s,sec,pri='gTileset_General'):
        p,q=rel(pri.replace('_Snow',''),0),rel(sec,1); s.pd,s.sd=p,q
        art=p+'_snow' if pri.endswith('_Snow') else p    # General_Snow is General's metatiles with its own art
        a,b=pals(art),pals(q); s.pal=a[:6]+b[6:13]+[[(0,0,0)]*16]*3
        s.tiles={}
        for base,d in ((0,art),(512,q)):
            im=Image.open(d+'/tiles.png'); w,h=im.size; px=im.load()
            for t in range(w//8*(h//8)):
                x,y=t%(w//8)*8,t//(w//8)*8; s.tiles[base+t]=[[px[x+i,y+j]&15 for i in range(8)] for j in range(8)]
        s.mt=[];s.at=[]
        for d in (p,q):
            b=open(d+'/metatiles.bin','rb').read(); v=struct.unpack('<%dH'%(len(b)//2),b); m=[v[i:i+8] for i in range(0,len(v),8)]; s.mt+=m+[(0,)*8]*(512-len(m))
            b=open(d+'/metatile_attributes.bin','rb').read(); v=list(struct.unpack('<%dH'%(len(b)//2),b)); s.at+=v+[0]*(512-len(v))
        s.c={}
    def img(s,m):
        if m in s.c: return s.c[m]
        im=Image.new('RGB',(16,16),s.pal[0][0]); px=im.load()
        for i,e in enumerate(s.mt[m]):
            t=s.tiles.get(e&1023); p=s.pal[e>>12]
            if not t: continue
            for y in range(8):
                for x in range(8):
                    v=t[7-y if e&2048 else y][7-x if e&1024 else x]
                    if v: px[(i&1)*8+x,(i>>1&1)*8+y]=p[v]
        s.c[m]=im; return im
def load(lid,path=None):
    l=L[lid]; b=open(path or R+l['blockdata_filepath'],'rb').read(); w=l['width']; h=len(b)//2//w
    v=struct.unpack('<%dH'%(w*h),b[:w*h*2]); return [list(v[y*w:y*w+w]) for y in range(h)]
def render(ts,g,ids=False,scale=1,ruler=False,coll=False):
    h,w=len(g),len(g[0]); im=Image.new('RGB',(w*16,h*16))
    for y in range(h):
        for x in range(w): im.paste(ts.img(g[y][x]&1023),(x*16,y*16))
    if scale!=1: im=im.resize((im.width*scale,im.height*scale),0)
    k=16*scale; d=ImageDraw.Draw(im)
    if ids:
        for y in range(h):
            for x in range(w): d.text((x*k+1,y*k+1),'%03X'%(g[y][x]&1023),fill=(255,255,0),stroke_width=1,stroke_fill=(0,0,0))
    if ruler:
        o=Image.new('RGB',(im.width+24,im.height+14)); o.paste(im,(24,14)); d=ImageDraw.Draw(o)
        for x in range(0,w,2): d.text((24+x*k,1),str(x),fill=(255,255,255))
        for y in range(0,h,2): d.text((2,14+y*k),str(y),fill=(255,255,255))
        im=o
    return im
def sheet(ts,a,b,cols=16,scale=3):
    ids=list(range(a,b)); k=16*scale; rows=(len(ids)+cols-1)//cols; im=Image.new('RGB',(cols*(k+2),rows*(k+12)),(30,30,30)); d=ImageDraw.Draw(im)
    for i,m in enumerate(ids):
        x,y=i%cols*(k+2),i//cols*(k+12); im.paste(ts.img(m).resize((k,k),0),(x,y+11)); d.text((x+1,y),'%03X'%m,fill=(255,255,0))
    return im
