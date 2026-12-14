"""Heightmap -> General's rock metatiles, following Ever Grande City's cliffs. prof() gives each layer's southmost row per column."""
from render import *
W=58
WATER=0x170; GRASS=1; ROCK=0x71
def prof(*steps):
    o=[]; 
    for i,(x,b) in enumerate(steps):
        e=steps[i+1][0] if i+1<len(steps) else W
        o+=[b]*(e-x)
    return o
class M:
    def __init__(s,H,levels,base):
        s.H=H; s.B=[[10**6]*W]; s.warn=[]
        for k,p in enumerate(levels,1):
            q=s.B[-1]; b=[min(p[x], q[x]-1 if k>1 else p[x], q[max(x-1,0)] , q[min(x+1,W-1)]) for x in range(W)]
            ch=[x for x in range(W) if b[x]!=p[x]]
            if ch: s.warn.append(('clamp',k,ch[0],ch[-1]))
            s.B.append(b)
        s.h=[[max([k for k in range(len(s.B)) if s.B[k][x]>=y]) for x in range(W)] for y in range(H)]
        s.surf={}            # (x,y)->'w','g','r' for flat cells
        s.base=base; s.over={}; s.falls=[]
    def at(s,x,y): return s.h[min(max(y,0),s.H-1)][min(max(x,0),W-1)]
    def kind(s,x,y):
        """c=cliff cell, else surface letter"""
        k=s.at(x,y)
        if k==0: 
            if not(0<=x<W and 0<=y<s.H): return 'r'
            return {'w':'w','g':'g','r':'r'}.get(s.surf.get((x,y)),s.basekind(x,y))
        L,R,D=s.at(x-1,y)<k,s.at(x+1,y)<k,s.at(x,y+1)<k; DL,DR=s.at(x-1,y+1)<k,s.at(x+1,y+1)<k
        if L or R or D or DL or DR: return 'c'
        return s.surf.get((x,y),'r')
    def basekind(s,x,y):
        v=s.base[y][x]
        return 'w' if v==WATER else 'g'
    def paint(s,x0,y0,x1,y1,t,level=None):
        for y in range(y0,y1+1):
            for x in range(x0,x1+1):
                if 0<=x<W and 0<=y<s.H and (level is None or s.h[y][x]==level): s.surf[x,y]=t
    def fall(s,x0,x1,r0,r1,foam=True): s.falls.append((x0,x1,r0,r1,foam))
    def tile(s,x,y):
        k=s.at(x,y); K=s.kind; t=K(x,y)
        if t=='c':
            L,R,D=s.at(x-1,y)<k,s.at(x+1,y)<k,s.at(x,y+1)<k; DL,DR=s.at(x-1,y+1)<k,s.at(x+1,y+1)<k
            l,r,d,u=K(x-1,y),K(x+1,y),K(x,y+1),K(x,y-1)
            # water in a pool is recessed behind a bank, so cliffs above it count as standing on rock
            f=lambda q,xx,yy: 'r' if q=='w' and (s.at(xx,yy)>0 or s.surf.get((xx,yy))=='w') else q
            l,r,d=f(l,x-1,y),f(r,x+1,y),f(d,x,y+1)
            if L and R: s.warn.append(('thin',x,y,k))
            if D and L: return 0x182 if 'w' in l+d else 0x78 if 'g' in l+d else 0x7b
            if D and R: return 0x184 if 'w' in r+d else 0x7a if 'g' in r+d else 0x7d
            if D:
                up=u=='c' and s.at(x,y-1)>k-0 and s.at(x,y-1)!=k
                if d in'gw': return 0x91 if up else 0x79
                return 0xa9 if up else 0x7c
            if L: return 0x17a if l=='w' else 0x70 if l=='g' else 0x73
            if R: return 0x17c if r=='w' else 0x72 if r=='g' else 0x75
            if DL and DR: s.warn.append(('both',x,y,k))
            return 0x89 if DL else 0x74
        if t=='w':
            if k==0 and (x,y) not in s.surf: return s.base[y][x]
            g0=k==0
            n=lambda xx,yy: s.kind(xx,yy)!='w' and not s.isfall(xx,yy)
            U,Lf,Rt=n(x,y-1),n(x-1,y),n(x+1,y)
            if y==0: U=False
            if U and Lf: return 0x188 if s.kind(x-1,y)=='g' else 0x180
            if U and Rt: return 0x18a if s.kind(x+1,y)=='g' else 0x181
            if U: return 0x189
            if Lf: return 0x190
            if Rt: return 0x192
            if n(x-1,y-1) and y>0: return 0x198
            if n(x+1,y-1) and y>0: return 0x19a
            return WATER
        if k==0 and (x,y) not in s.surf: return s.base[y][x]
        return GRASS if t=='g' else ROCK
    def isfall(s,x,y): return any(a<=x<=b and c<=y<=d for a,b,c,d,_ in s.falls)
    def build(s):
        g=[[s.tile(x,y) for x in range(W)] for y in range(s.H)]
        for a,b,c,d,foam in s.falls:
            for y in range(c,d+1):
                for x in range(a,b+1):
                    if s.kind(x,y)!='c': s.warn.append(('fall not on cliff',x,y))
                    g[y][x]=(0xbb if x==a else 0xbc if x==b else 0xb3) if y==c else 0xb9
            if foam:
                for x in range(a,b+1):
                    if s.kind(x,d+1)!='w': s.warn.append(('foam on land',x,d+1))
                    g[d+1][x]=0xc1
        for (x,y),v in s.over.items():
            if 0<=x<W and 0<=y<s.H: g[y][x]=v
        return g
    def stamp(s,x,y,rows):
        for j,r in enumerate(rows):
            for i,v in enumerate(r):
                if v is not None: s.over[x+i,y+j]=v
def comp(m,x,y):
    k=m.h[y][x]; seen=set(); q=[(x,y)]
    while q:
        a,b=q.pop()
        if (a,b) in seen or not(0<=a<W and 0<=b<m.H) or m.h[b][a]!=k: continue
        if m.kind(a,b)=='c': continue
        seen.add((a,b)); q+=[(a+1,b),(a-1,b),(a,b+1),(a,b-1)]
    return seen
def grass(m,*pts):
    for x,y in pts:
        if m.kind(x,y)=='c': m.warn.append(('grass on cliff',x,y)); continue
        for c in comp(m,x,y):
            if m.surf.get(c)!='w': m.surf[c]='g'
def trees(m,*cols):
    """(x,y0,y1): one tree column; needs grass all the way"""
    for x,y0,y1 in cols:
        for y in range(y0,y1+1):
            if m.kind(x,y)!='g': m.warn.append(('tree off grass',x,y))
            m.over[x,y]=(0xce if m.kind(x,y-1)=='c' else 0x0e) if y==y0 else 0x16+((x)&1) if y==y1 else 0xc6
def put(m,v,*pts):
    for x,y in pts: m.over[x,y]=v
SW=[[0x150,0x151],[0x158,0x159]]; SP=[[0x175,0x176],[0x17d,0x17e]]; BIG=[[0x172,0x17b,0x174],[0x17a,0x71,0x17c],[0x182,0x79,0x184]]
def stairs(m,x0,x1,y0,y1):
    for y in range(y0,y1+1):
        for x in range(x0,x1+1):
            if m.kind(x,y)!='c': m.warn.append(('stairs off cliff',x,y))
            m.over[x,y]=0xaf if x==x0 else 0xcf
