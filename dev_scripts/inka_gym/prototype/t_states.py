from t_boot import *
import re,glob,os
n=[0]
for f in glob.glob(S+'/shots/g*'): os.remove(f)
def cb(): return (e.r32(e.sym('gMain')+4)&~1)==e.sym('CB2_Overworld')
def st(e):
    b=e.read(e.sym('sYardState'),27); p=boot.pos(e); el=e.read(e.sym('gObjectEvents'),0x24)[11]&15
    h={3:0,4:1,6:2,8:3}.get(el,'lad')
    return dict(pos=(p[0],p[1]-5+(h if h!='lad' else 0),h),pose=list(b[:2]),loose=list(b[8:11]),pl=list(b[17:20]),belts=b[26])
def sh(t): e.shot(f'{S}/shots/g{n[0]:02d}.png'); x=st(e); print(n[0],t,x,boot.pos(e)[2:]); n[0]+=1
def to(path):
    for d,k in re.findall(r'([UDLR])(\d+)',path):
        for _ in range(int(k)):
            a=boot.pos(e)[:2]
            for t in range(3):
                e.press(D[d],hold=10,after=16)
                if boot.pos(e)[:2]!=a: break
            else: print('   blocked',d,'of',path)
def A(): e.press('UP',hold=10,after=10); e.press('A',after=200)
def objs(): 
    sp=e.read(e.sym('gSprites'),64*0x44); return 'sprites in use %d, objects %d'%(sum(sp[i*0x44+0x3e]&1 for i in range(64)), sum(e.read(e.sym('gObjectEvents')+i*0x24,1)[0]&1 for i in range(16)))
e=start()
try:
    boot.warp(e,8,83,0); sh('arrive'); to('U3L1U5'); A(); sh('raised'); A(); sh('bridge down'); print(objs())
    to('D5R1'); A(); sh('reefer lifted away, pool thawed'); A(); sh('reefer raised'); to('R9U2'); sh('by platform')
    to('R1'); e.frames(30); sh('riding'); e.frames(120); sh('rode'); to('R2D3L1'); sh('belt panel'); A(); sh('belt W, box went with it'); A(); sh('belt E')
    A(); to('L2U1L3D1'); sh('beside Frea')
    inb=False
    for i in range(200):
        e.press('LEFT' if i==0 else 'A',after=20)
        if not cb(): inb=True
        elif inb: break
    print('battle',inb,i)
    for i in range(45): e.press('B',after=25)
    e.frames(60); sh('after battle')
    to('U1R4'); sh('walked'); 
    # save
    before=st(e)
    e.press('START',after=40)
    for i in range(3): e.press('DOWN',after=12)
    e.press('A',after=90); sh('save?')
    for i in range(6): e.press('A',after=90)
    e.frames(200); sh('saved'); 
    e.press('A','B','START','SELECT',hold=10,after=500); sh('reset')
    for i in range(30):
        e.press('START' if i<3 else 'A',after=90)
        if cb(): break
    e.frames(120); sh('reloaded'); print('same after reload:',st(e)==before, st(e))
    to('L2'); sh('walks')
    print(objs())
    boot.warp(e,0,0,0); e.frames(60); sh('outside'); boot.warp(e,8,83,0); sh('back in: machines at their start'); print(st(e))
finally: e.close()
