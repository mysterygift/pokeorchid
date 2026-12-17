"""walk the installed maps by the game's own rules: collision, one-way edges, ledges, handholds"""
import json,struct,collections,sys,glob,os
J=[l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if l]
def attrs(t):
    n=t[len('gTileset_'):]; import re; s=open('src/data/tilesets/metatiles.h').read(); m=re.search(r'gMetatileAttributes_%s\[\] = INCBIN_U(?:16|32)\("([^"]+)"'%n,s)
    if not m: h=open('src/data/tilesets/headers.h').read(); i=h.index('gTileset_%s ='%n); k=re.search(r'gMetatileAttributes_(\w+)',h[i:i+700])[1]; m=re.search(r'gMetatileAttributes_%s\[\] = INCBIN_U(?:16|32)\("([^"]+)"'%k,s)
    return open(m[1],'rb').read()
E_,W_,N_,S_=0x30,0x31,0x32,0x33; BLOCK={(0,-1):{N_,0x34,0x35},(0,1):{S_,0x36,0x37},(1,0):{E_,0x34,0x36},(-1,0):{W_,0x35,0x37}}
def load(m):
    d=json.load(open(f'data/maps/{m}/map.json')); l=next(l for l in J if l['id']==d['layout']); w,h=l['width'],l['height']; b=open(l['blockdata_filepath'],'rb').read(); A=[attrs(l[k]) for k in ('primary_tileset','secondary_tileset')]
    v=struct.unpack('<%dH'%(w*h),b[:2*w*h]); c={}
    for i,q in enumerate(v): m_=q&1023; c[i%w,i//w]=(q>>10&3,q>>12,struct.unpack_from('<H',A[m_>>9],2*(m_&511))[0]&255)
    return d,c
def walk(m,start,swim=True,climb=True,solid=()):
    d,c=load(m); seen={start}; q=[start]
    while q:
        x,y=q.pop()
        for k in BLOCK:
            a=(x+k[0],y+k[1])
            if a not in c: continue
            col,el,b=c[a]
            if climb and b==0xEF:
                z=a
                while c.get(z,(0,0,0))[2]==0xEF: z=(z[0]+k[0],z[1]+k[1])
                if c.get(z,(1,))[0]==0: a=z; col,el,b=c[a]
                else: continue
            if b in (0x38,0x39,0x3A,0x3B) and {0x38:(1,0),0x39:(-1,0),0x3A:(0,-1),0x3B:(0,1)}[b]==k: a=(a[0]+k[0],a[1]+k[1]); col=0; b=c[a][2]
            elif col: continue
            if a in solid or b in BLOCK[-k[0],-k[1]] or c[x,y][2] in BLOCK[k]: continue
            e0=c[x,y][1]
            if not swim and el==1: continue
            if e0 not in (0,15) and el not in (0,15) and e0!=el and not (swim and 1 in (e0,el)): continue
            if a not in seen: seen.add(a); q.append(a)
    return d,c,seen
if __name__=='__main__':
    for m,w in [a.split(':') for a in sys.argv[1:]]:
        d=json.load(open(f'data/maps/{m}/map.json')); s=d['warp_events'][int(w)]; d,c,seen=walk(m,(s['x'],s['y']))
        bad=[]
        for k in ('object_events','warp_events','bg_events'):
            for o in d[k]:
                p=(o['x'],o['y']); near=[(p[0]+a,p[1]+b) for a,b in BLOCK]
                if p not in seen and not (k!='warp_events' and any(n in seen for n in near)): bad.append((k[:5],p,o.get('script') or o.get('dest_map')))
        print(m,'reached',len(seen),'of',sum(1 for q in c.values() if q[0]==0),'not reached:',bad)
