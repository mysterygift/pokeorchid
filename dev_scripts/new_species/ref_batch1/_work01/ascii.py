import sys
from PIL import Image
im=Image.open(sys.argv[1]).convert('RGBA'); w,h=im.size
cols={}
codes="KWgdbBnpPrRcCeEfFhHiIjJ"
out=[]
for y in range(h):
    row=''
    for x in range(w):
        c=im.getpixel((x,y))
        if c[3]==0: row+='.'; continue
        k=c[:3]
        if k not in cols: cols[k]=codes[len(cols)] if len(cols)<len(codes) else '?'
        row+=cols[k]
    out.append('%2d %s'%(y,row))
print('   '+''.join(str(x%10) for x in range(w)))
print('\n'.join(out))
print({v:'#%02x%02x%02x'%k for k,v in cols.items()})
