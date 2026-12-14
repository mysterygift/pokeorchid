"""Collision, elevation and map files for the Kantu Falls maps.

Collision and elevation per metatile are what the vanilla routes use (counted from Route 111-123 and Ever Grande City), and
the "Reserve:" / "Shrine:" prefabs for props. Land is 3, water 1, cliffs 0 and solid. Flat ground nobody can reach is solid.
Footbridges follow tosa_reserve_tileset/install_props.py: ground at each end 0, end decks 4, the deck between them 15.
"""
import collections,json,os,struct
from render import R

SOLID,LAND,WET=(1,0),(0,3),(0,1)
DECK={0x318,0x319,0x31a,0x320,0x321,0x322,0x323,0x324,0x325,0x32d,0x335,0x3a8,0x3b0,0x3b8,0x3c8}
SWIM=(0x10,0x11,0x12,0x13,0x15)                       # surfable behaviours, waterfall included
CLIFF={0x64,0x9f,0x89,0x8a,0x91,0xa9,0xce,0x74,*range(0x68,0x71),*range(0x72,0x7e)}-{0x6e,0x6f,0x76,0x77}
ROCKS={0xe0,0xe1,0xe2,0x150,0x151,0x158,0x159,0x15a,0x15b,0x172,0x173,0x174,0x175,0x176,0x17a,0x17b,0x17c,0x17d,0x17e,0x182,0x184}

def prefabs():
    c={}
    for p in json.load(open(R+'prefabs.json')):
        if p['primary_tileset']=='gTileset_General' and p['secondary_tileset'] in('gTileset_TosaReserve','gTileset_TosaReserveShrines'):
            for q in p['metatiles']:
                if q['metatile_id']>=0x200: c.setdefault(q['metatile_id'],(q['collision'],q['elevation']))
    return c
def passable(ts,g,starts,caves=()):
    """grid of [metatile, collision, elevation]; also returns the cells a player can reach with Surf and Waterfall"""
    H,W=len(g),len(g[0]); pre=prefabs(); out=[[None]*W for _ in range(H)]
    def one(x,y):
        v=g[y][x]
        if v in pre: return pre[v]
        if v in CLIFF or v in ROCKS: return SOLID
        if v in(0x16,0x17,0xc6,0xc7,0x1b,3): return SOLID  # tree trunks and middles, signs
        if v==0xa7: return (0,0)                            # cave mouth
        return WET if ts.at[v]&0xff in SWIM else LAND
    for y in range(H):
        for x in range(W): out[y][x]=one(x,y)
    deck=lambda x,y: 0<=x<W and 0<=y<H and g[y][x] in DECK
    for y in range(H):
        for x in range(W):
            if not deck(x,y): continue
            ew=0x318<=g[y][x]<=0x324; a,b=((x-1,y),(x+1,y)) if ew else ((x,y-1),(x,y+1))
            ends=[q for q in(a,b) if not deck(*q)]
            out[y][x]=(0,4) if ends else (0,15)
            for i,j in ends:
                if 0<=i<W and 0<=j<H and out[j][i]==LAND: out[j][i]=(0,0)
    seen=set(starts); q=collections.deque(starts)
    while q:
        x,y=q.popleft()
        for i,j in((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
            if 0<=i<W and 0<=j<H and (i,j) not in seen and out[j][i][0]==0:
                a,b=out[y][x][1],out[j][i][1]
                if {a,b}=={3,15} or ({a,b}=={1,4}): continue
                seen.add((i,j)); q.append((i,j))
    for y in range(H):
        for x in range(W):
            if out[y][x]==LAND and (x,y) not in seen: out[y][x]=SOLID
    return out,seen
def write_bin(path,g,c):
    v=[g[y][x]|c[y][x][0]<<10|c[y][x][1]<<12 for y in range(len(g)) for x in range(len(g[0]))]
    open(R+path,'wb').write(struct.pack('<%dH'%len(v),*v))
def jload(p): return json.load(open(R+p))
def jsave(p,d): open(R+p,'w').write(json.dumps(d,indent=2,ensure_ascii=False)+'\n')

def kantu_falls(ts,m,g,starts):
    L=jload('data/layouts/layouts.json'); l=next(i for i in L['layouts'] if i.get('id')=='LAYOUT_KANTU_FALLS')
    assert l['height']==60,'already installed (height %d)'%l['height']
    old=open(R+l['blockdata_filepath'],'rb').read()
    assert old==open(R+'dev_scripts/kantu_falls/wip_map.bin','rb').read(),'the map was edited after the mockup was drawn'
    c,seen=passable(ts,g,starts)
    M=jload('data/maps/KantuFalls/map.json'); N=jload('data/maps/Route304/map.json')
    for e in M['object_events']+M['warp_events']+M['coord_events']+M['bg_events']:
        if (e['x'],e['y'])==(38,20): e['x'],e['y']=33,29    # this swimmer's old spot is now cliff
        e['y']+=24
    for k in M['connections']:
        if k['direction'] in('left','right'): k['offset']+=24
    for k in N['connections']:
        if k['map']=='MAP_KANTU_FALLS': k['offset']-=24
    l['height']=len(g); write_bin(l['blockdata_filepath'],g,c)
    jsave('data/layouts/layouts.json',L); jsave('data/maps/KantuFalls/map.json',M); jsave('data/maps/Route304/map.json',N)
    for e in M['object_events']: print(e['graphics_id'],e['x'],e['y'],'%03X'%g[e['y']][e['x']],c[e['y']][e['x']])
    print('reachable cells',len(seen))

def after(path,anchor,text,key):
    """insert text after the line holding anchor, once"""
    s=open(R+path).read()
    if key in s: return
    i=s.index(anchor); i=s.index('\n',i)+1; open(R+path,'w').write(s[:i]+text+s[i:])
def tileset(ts):
    """ts = peak_tileset.Peak -> data/tilesets/secondary/kantu_peak and its C entries"""
    from PIL import Image
    d='data/tilesets/secondary/kantu_peak/'; os.makedirs(R+d+'palettes',exist_ok=True)
    h=(ts.n+15)//16*8; im=Image.new('P',(128,h)); im.putpalette([v for c in ts.pal[7] for v in c])
    for t in range(ts.n):
        for y in range(8):
            for x in range(8): im.putpixel((t%16*8+x,t//16*8+y),ts.tiles[512+t][y][x])
    im.save(R+d+'tiles.png',bits=4)
    for i in range(16): open(R+d+'palettes/%02d.pal'%i,'w',newline='').write('JASC-PAL\r\n0100\r\n16\r\n'+''.join('%d %d %d\r\n'%c for c in ts.pal[i]) if 6<=i<=8 else 'JASC-PAL\r\n0100\r\n16\r\n'+'0 0 0\r\n'*16)
    n=len(ts.snow)+len(ts.deep)+len(ts.drift)
    open(R+d+'metatiles.bin','wb').write(b''.join(struct.pack('<8H',*m) for m in ts.mt[512:512+n]))
    open(R+d+'metatile_attributes.bin','wb').write(struct.pack('<%dH'%n,*ts.at[512:512+n]))
    N='KantuPeak'; H='src/data/tilesets/'
    s=open(R+H+'graphics.h').read()
    if N not in s: open(R+H+'graphics.h','w').write(s.rstrip('\n')+'\n\nconst u32 gTilesetTiles_KantuPeak[] = INCGFX_U32("%stiles.png", ".4bpp.fastSmol");\n\nconst u16 gTilesetPalettes_KantuPeak[][16] =\n{\n'%d+''.join('    INCGFX_U16("%spalettes/%02d.pal", ".gbapal"),\n'%(d,i) for i in range(16))+'};\n')
    s=open(R+H+'metatiles.h').read()
    if N not in s: open(R+H+'metatiles.h','w').write(s.rstrip('\n')+'\n\nconst u16 gMetatiles_KantuPeak[] = INCBIN_U16("%smetatiles.bin");\nconst u16 gMetatileAttributes_KantuPeak[] = INCBIN_U16("%smetatile_attributes.bin");\n'%(d,d))
    s=open(R+H+'headers.h').read()
    if N not in s: open(R+H+'headers.h','w').write(s.rstrip('\n')+'''

// Snowy pieces for a gTileset_General map: General_Snow's terrain, SnowRoute's deep snow, and drifts over bare rock and grass,
// so Kantu Peak joins Kantu Falls without a warp and turns to snow part way up; see dev_scripts/kantu_falls/peak_tileset.py.
const struct Tileset gTileset_KantuPeak =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_KantuPeak,
    .palettes = gTilesetPalettes_KantuPeak,
    .metatiles = gMetatiles_KantuPeak,
    .metatileAttributes = gMetatileAttributes_KantuPeak,
    .callback = NULL,
};
''')
    after('include/tilesets.h','gTileset_TosaReserveShrines;','extern const struct Tileset gTileset_KantuPeak;\n','gTileset_KantuPeak')
def kantu_peak(ts,g,c):
    tileset(ts); H,W=len(g),len(g[0]); d='data/layouts/KantuPeak/'; os.makedirs(R+d,exist_ok=True)
    write_bin(d+'map.bin',g,c); b=0x71|1<<10;                            # General's rock: a snow tile here breaks up as the player crosses into Kantu Falls
    open(R+d+'border.bin','wb').write(struct.pack('<4H',b,b,b,b))
    L=jload('data/layouts/layouts.json')
    if not any(l.get('id')=='LAYOUT_KANTU_PEAK' for l in L['layouts']):
        L['layouts'].append({'id':'LAYOUT_KANTU_PEAK','name':'KantuPeak_Layout','width':W,'height':H,'primary_tileset':'gTileset_General','secondary_tileset':'gTileset_KantuPeak','border_filepath':d+'border.bin','blockdata_filepath':d+'map.bin','layout_version':'emerald'})
        jsave('data/layouts/layouts.json',L)
    S=jload('src/data/region_map/region_map_sections.json'); k=next(iter(S))
    if not any(s['id']=='MAPSEC_KANTU_PEAK' for s in S[k]):
        f=next(s for s in S[k] if s['id']=='MAPSEC_KANTU_FALLS'); S[k].append({**f,'id':'MAPSEC_KANTU_PEAK','name':'Kantu Peak'}); jsave('src/data/region_map/region_map_sections.json',S)
    m='data/maps/KantuPeak/'
    if not os.path.exists(R+m+'map.json'):
        os.makedirs(R+m); F=jload('data/maps/KantuFalls/map.json')
        P={k:F[k] for k in F}; P.update(id='MAP_KANTU_PEAK',name='KantuPeak',layout='LAYOUT_KANTU_PEAK',region_map_section='MAPSEC_KANTU_PEAK',weather='WEATHER_SNOW',connections=[{'map':'MAP_KANTU_FALLS','offset':0,'direction':'down'}],object_events=[],warp_events=[],coord_events=[],bg_events=[])
        jsave(m+'map.json',P); open(R+m+'scripts.pory','w').write('mapscripts KantuPeak_MapScripts {}\n')
    # the Tosa routes group is full (map numbers stop at 127), so the peak and its cave get their own
    G=jload('data/maps/map_groups.json')
    if 'gMapGroup_KantuPeak' not in G:
        G['group_order'].append('gMapGroup_KantuPeak'); q={}
        for k,v in G.items():
            q[k]=v
            if k=='gMapGroup_ChanguAirport': q['gMapGroup_KantuPeak']=['KantuPeak']
        jsave('data/maps/map_groups.json',q)
    after('data/event_scripts.s','data/maps/KantuFalls/scripts.inc','\t.include "data/maps/KantuPeak/scripts.inc"\n','KantuPeak')
    kantu_cave()
def kantu_cave():
    """Kantu Cave: a one-room icy placeholder behind Kantu Peak's door, from gTileset_Cave's ice (as in Frigo and Icefall Cave)"""
    if os.path.exists(R+'data/maps/KantuCave/map.json'): return
    W,H=19,16; V=0x781; FLOOR,ICE=0x3385,0x338d
    g=[[FLOOR]*W for _ in range(H)]
    for k in(0,1):                                     # two steps of wall, then the rim and the dark beyond it
        for x in range(k,W-k): g[k][x]=0x789
        g[k][k],g[k][W-1-k]=0x77b,0x77c
        for y in range(k+1,H-2): g[y][k],g[y][W-1-k]=0x782,0x780
        g[H-2][k]=g[H-2][W-1-k]=0x783
    for x in range(2,W-2): g[H-2][x]=0x779
    g[H-1]=[V]*W
    for x in range(6,13):                              # slippery ice in the middle
        g[4][x],g[10][x]=0x3387,0x338f
        for y in range(5,10): g[y][x]=ICE
    for y in range(5,10): g[y][5],g[y][13]=0x338c,0x338e
    for j,r in enumerate(((0x778,0x779,0x77a),(0x780,V,0x782),(0x788,0x789,0x78a))):
        for i,v in enumerate(r): g[10+j][2+i]=v
    for x,y,v in((8,6,0x77d),(11,8,0x77e),(3,3,0x77e),(15,3,0x77d),(16,4,0x77d),(15,11,0x77e),(16,12,0x77d),(13,12,0x77d)): g[y][x]=v
    g[H-3][9]=0x3386                                   # exit: step down off this cell
    d='data/layouts/KantuCave/'; os.makedirs(R+d,exist_ok=True)
    open(R+d+'map.bin','wb').write(struct.pack('<%dH'%(W*H),*[v for r in g for v in r])); open(R+d+'border.bin','wb').write(struct.pack('<4H',V,V,V,V))
    L=jload('data/layouts/layouts.json'); L['layouts'].append({'id':'LAYOUT_KANTU_CAVE','name':'KantuCave_Layout','width':W,'height':H,'primary_tileset':'gTileset_General','secondary_tileset':'gTileset_Cave','border_filepath':d+'border.bin','blockdata_filepath':d+'map.bin','layout_version':'emerald'}); jsave('data/layouts/layouts.json',L)
    S=jload('src/data/region_map/region_map_sections.json'); k=next(iter(S)); f=next(s for s in S[k] if s['id']=='MAPSEC_KANTU_FALLS')
    S[k].append({**f,'id':'MAPSEC_KANTU_CAVE','name':'Kantu Cave'}); jsave('src/data/region_map/region_map_sections.json',S)
    K=jload('data/maps/KantuPeak/map.json'); P=dict(K)
    P.update(id='MAP_KANTU_CAVE',name='KantuCave',layout='LAYOUT_KANTU_CAVE',music='MUS_SEALED_CHAMBER',region_map_section='MAPSEC_KANTU_CAVE',weather='WEATHER_NONE',map_type='MAP_TYPE_UNDERGROUND',allow_escaping=True,connections=None,
        warp_events=[{'x':9,'y':H-3,'elevation':3,'dest_map':'MAP_KANTU_PEAK','dest_warp_id':'0'}])
    os.makedirs(R+'data/maps/KantuCave'); jsave('data/maps/KantuCave/map.json',P); open(R+'data/maps/KantuCave/scripts.pory','w').write('mapscripts KantuCave_MapScripts {}\n')
    K['warp_events'].append({'x':34,'y':18,'elevation':0,'dest_map':'MAP_KANTU_CAVE','dest_warp_id':'0'}); jsave('data/maps/KantuPeak/map.json',K)
    G=jload('data/maps/map_groups.json'); G['gMapGroup_KantuPeak'].append('KantuCave'); jsave('data/maps/map_groups.json',G)
    after('data/event_scripts.s','data/maps/KantuPeak/scripts.inc','\t.include "data/maps/KantuCave/scripts.inc"\n','KantuCave')
def kantu_falls_v3(ts,g):
    """the installed V2 with the side fall carried to the top edge, and the join up to Kantu Peak"""
    l=next(i for i in jload('data/layouts/layouts.json')['layouts'] if i.get('id')=='LAYOUT_KANTU_FALLS'); assert l['height']==len(g)
    v=struct.unpack('<%dH'%(len(g)*len(g[0])),open(R+l['blockdata_filepath'],'rb').read()); W=len(g[0])
    far=[(i%W,i//W) for i,x in enumerate(v) if x&1023!=g[i//W][i%W] and not(44<=i%W<=50 and i//W<=15)]
    assert not far,'Kantu Falls was edited since V2 went in: %s'%far[:8]
    c,_=passable(ts,g,[(16,83)]); write_bin(l['blockdata_filepath'],g,c)
    M=jload('data/maps/KantuFalls/map.json')
    if not any(k['direction']=='up' for k in M['connections']): M['connections'].insert(0,{'map':'MAP_KANTU_PEAK','offset':0,'direction':'up'}); jsave('data/maps/KantuFalls/map.json',M)
