# Biểu tượng 32x32 (16 màu) cho file .nds, lấy từ hình nhân vật: build/icon.gif
import re
from PIL import Image
h=open('build/gfx.h').read();blob=open('build/gfx.bin','rb').read()
names=re.search(r'enum\{(.*?),SPR_N',h).group(1).split(',');sp=[tuple(map(int,x.split(','))) for x in re.findall(r'\{([-\d,]+)\}',re.search(r'sprs\[\]=\{(.*)\};',h).group(1))]
w,hh,_,_,off=sp[names.index('SP_HEROF_D0')];pal=list(map(int,re.search(r'pals\[4\]\[256\]=\{\{([\d,]+)\}',h).group(1).split(',')))
px=[[blob[off+(y//2+1)*w+x//2] for x in range(32)] for y in range(32)]
us=sorted({p for r in px for p in r if p});assert len(us)<14
rgb=lambda c:((c&31)*255//31,(c>>5&31)*255//31,(c>>10&31)*255//31)
P=[(255,0,255),(104,176,72)]+[rgb(pal[p]) for p in us];ix={p:i+2 for i,p in enumerate(us)}
im=Image.new('P',(32,32));im.putpalette([v for c in P for v in c]+[0]*(768-3*len(P)))
for y in range(32):
    for x in range(32):
        v=px[y][x];im.putpixel((x,y),ix[v] if v else (1 if 1<=x<=30 and 1<=y<=30 else 0))
im.save('build/icon.gif',transparency=0)
