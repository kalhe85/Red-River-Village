# Đóng gói arm9.bin + arm7.bin thành file .nds
import struct,re,sys
from PIL import Image
def crc(b,c=0xFFFF):
    for x in b:
        c^=x
        for _ in range(8): c=(c>>1)^0xA001 if c&1 else c>>1
    return c
a9=open('build/arm9.bin','rb').read();a7=open('build/arm7.bin','rb').read()
al=lambda n:(n+0x1FF)&~0x1FF
o9=0x4000;o7=al(o9+len(a9));ofn=al(o7+len(a7));fnt=struct.pack('<IHH',8,0,1)+b'\0\0\0\0';ob=al(ofn+len(fnt))
# biểu tượng 32x32 lấy từ nhân vật
h=open('build/gfx.h').read();blob=open('build/gfx.bin','rb').read()
names=re.search(r'enum\{(.*?),SPR_N',h).group(1).split(',');sp=[tuple(map(int,x.split(','))) for x in re.findall(r'\{([-\d,]+)\}',re.search(r'sprs\[\]=\{(.*)\};',h).group(1))]
w,hh,_,_,off=sp[names.index('SP_HERO_D0')];pal=list(map(int,re.search(r'pals\[4\]\[256\]=\{\{([\d,]+)\}',h).group(1).split(',')))
px=[[blob[off+(y//2+1)*w+x//2] for x in range(32)] for y in range(32)]
us=sorted({p for r in px for p in r if p});assert len(us)<15;ix={0:0,**{p:i+1 for i,p in enumerate(us)}}
bg=15;t=bytearray()
def P(x,y):
    v=ix[px[y][x]]; return v if v else (bg if 1<=x<=30 and 1<=y<=30 else 0)
for ty in range(4):
    for tx in range(4):
        for y in range(8):
            for x in range(0,8,2): t.append(P(tx*8+x,ty*8+y)|P(tx*8+x+1,ty*8+y)<<4)
pl=[0]+[pal[p] for p in us];pl+=[0]*(15-len(pl))+[(13)|(22<<5)|(9<<10)]
ti='Làng Ven Đê\nRed River Village\nkalhe85'.encode('utf-16le').ljust(256,b'\0')
body=bytes(t)+struct.pack('<16H',*pl)+ti*6
ban=struct.pack('<HH',1,crc(body))+bytes(28)+body
end=ob+len(ban);hd=bytearray(0x4000)
hd[0:12]=b'LANGVENDE\0\0\0';hd[12:16]=b'####';hd[16:18]=b'\0\0'
cap=0
while (0x20000<<cap)<end:cap+=1
hd[0x14]=cap
struct.pack_into('<8I',hd,0x20,o9,0x02000000,0x02000000,len(a9),o7,0x037F8000,0x037F8000,len(a7))
struct.pack_into('<4I',hd,0x40,ofn,len(fnt),0,0)
struct.pack_into('<II',hd,0x60,0x00586000,0x001808F8);struct.pack_into('<I',hd,0x68,ob);struct.pack_into('<HH',hd,0x6C,0,0x051E)
struct.pack_into('<II',hd,0x80,end,0x4000);struct.pack_into('<H',hd,0x15C,crc(hd[0xC0:0x15C]));struct.pack_into('<H',hd,0x15E,crc(hd[:0x15E]))
out=bytearray(al(end));out[:0x4000]=hd
for o,b in((o9,a9),(o7,a7),(ofn,fnt),(ob,ban)):out[o:o+len(b)]=b
open(sys.argv[1],'wb').write(out);print(sys.argv[1],len(out),'byte; arm9',len(a9),'arm7',len(a7))
