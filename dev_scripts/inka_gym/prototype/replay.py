# plays the solver's whole solution in the emulator and compares the machines after every press
from t_boot import *
import json,subprocess,sys
def replay(world, full=False, warp=(8,83,0), record=False):
    W=[l.split() for l in open(world)]; j=json.loads(subprocess.run([S+'/yard','json',world],capture_output=True,text=True).stdout)
    nCr=sum(l[:1]==['cr'] for l in W); nLo=sum(l[:1]==['loose'] for l in W); nPl=sum(l[:1]==['pl'] for l in W)
    e=start(); bad=0
    try:
        boot.warp(e,*warp)
        def st():
            b=e.read(e.sym('sYardState'),27); return dict(belts=b[26],pose=list(b[:nCr]),loose=[list(b[8+3*i:11+3*i]) for i in range(nLo)],pl=[list(b[17+3*i:20+3*i]) for i in range(nPl)])
        def pos(): p=boot.pos(e); return p[0],p[1]
        def walk(cells):
            nonlocal bad
            for a,b in zip(cells,cells[1:]):
                t=(b[0],b[1]-b[2]+5); dx,dy=b[0]-a[0],t[1]-(a[1]-a[2]+5)
                d='RIGHT' if dx>0 else 'LEFT' if dx<0 else 'DOWN' if dy>0 else 'UP'
                for k in range(12):
                    if pos()==t: break
                    e.press(d,hold=8,after=8 if record else 20)
                    if abs(dx)+abs(dy)>2: e.frames(60)
                if pos()!=t: bad+=1; print('   WANTED',t,'GOT',pos(),'going',d,a,b); e.shot(S+'/shots/bad%d.png'%bad); return False
            return True
        e.press('UP',hold=8,after=20)            # off the exit mat
        if record: e.record()
        n=0
        for s in j['steps'][1:]+[dict(how=j['end'],end=1)]:
            how,_,c=s['how'].partition('|'); cells=[tuple(map(int,q.split(','))) for q in c.split()]
            if 'ride' in how:
                if not walk(cells[:-1]): break
                a,b=cells[-2:]; was=pos()
                while pos()==was: e.press('RIGHT' if b[0]>a[0] else 'LEFT' if b[0]<a[0] else 'DOWN' if b[1]>a[1] else 'UP',hold=8,after=20)
            elif not walk(cells): break
            if 'end' in s: print('REACHED THE END at',pos(),'after',n,'actions'); e.shot(S+'/shots/end.png'); break
            if 'ride' in how:
                e.frames(100 if record else 260); at=s['at']; ok=pos()==(at[0],at[1]-at[2]+5); bad+=not ok; print('   rider', 'OK' if ok else 'at %s wanted %s'%(pos(),at))
            else: e.press('UP',hold=10,after=14); e.press('A',after=16)
            if 'ride' not in how:
                while record and e.read(e.sym('sLockFieldControls'),1)[0]: e.frames(3)          # until the machine has stopped
                e.frames(12 if record else 174)
            print('step',n+1,how,flush=True) if record else None
            n+=1; g=st(); w={k:s[k] for k in g}; ok=g==w; bad+=not ok
            print(n,how,'OK' if ok else 'DIFFERENT %s wanted %s'%(g,w)); e.shot(S+'/shots/r%02d.png'%n)
            if not ok: break
        print('problems:',bad)
    finally: e.close()


if __name__ == "__main__":                                 # WORK=... python replay.py world.txt
    replay(sys.argv[1])
