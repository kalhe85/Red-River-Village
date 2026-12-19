# Vẽ toàn bộ hình ảnh của game -> build/gfx.h, build/gfx.bin
import numpy as np, random, math, sys, os
from PIL import Image, ImageDraw, ImageFont
random.seed(7); rng=np.random.RandomState(7)
PAL=[(255,0,255)]; IDX={}
def ramp(n,cols):
    for i,c in enumerate(cols):
        IDX[n+str(i)]=len(PAL); PAL.append(tuple(int(c[j:j+2],16) for j in(0,2,4)))
ramp('G','3f6b2c 558a35 6fa843 8cc152 aed66a'.split())      # cỏ (đổi theo mùa)
ramp('F','1f3f24 2f5c2e 437c38 5f9c45 86bd58'.split())      # lá cây, tre
ramp('W','2b5d74 3a7a8c 4f97a3 77b9b8'.split())             # nước
ramp('Y','4a8c9b 5aa0a9 77b9b8 5aa0a9'.split())             # nước lấp lánh (xoay màu)
ramp('D','6b4a2f 8c6541 ab8156 c69c6d dab988'.split())      # đất
ramp('M','3e2c20 553c2a 6d4e36 866346'.split())             # đất cày
ramp('B','8e4a36 aa5f45 c27a5a d4967a'.split())             # gạch sân
ramp('R','5c2822 7d3628 9c4a32 b9623f d08455'.split())      # ngói
ramp('K','3b2418 5a3823 7c5233 a0724a c29566'.split())      # gỗ
ramp('S','8f6b2c b58d3c d6b255 ecd27c f8eaa8'.split())      # rơm, nón, lúa chín
ramp('N','a86a48 cf9468 ecbb8c f8d6ac'.split())             # da
ramp('C','4b3026 6b4534 8a5d45'.split())                    # áo nâu
ramp('U','1f2f52 33497a 4f6ba3 86a3d0'.split())             # chàm
ramp('E','7a1f24 b3322f db5a43 f39a7a'.split())             # đỏ
ramp('P','6b3564 9b5790 cf8fc0 f2c9e0'.split())             # tím, hồng
ramp('A','2b2b33 4b4b57 737382 9c9ca8 c6c6cc e6e6e6'.split())  # xám
ramp('L','cfc2a0 e6dbbd f5eed8 fffaf0'.split())             # vôi, giấy
ramp('V','4d7a1e 79a82c a9d04a d5ec85'.split())             # mạ non, rau
ramp('T','241f3d 3f2f5c 6b3f6e a1546c d4735c ee9c5a f8c46c fde59a'.split()) # trời chiều
ramp('O',['20161a','000000'])
ramp('Z',['ffffff','ffd84a','e8a020'])
I=IDX
def ci(n): return I[n] if isinstance(n,str) else n
SPR=[]; BLOB=bytearray()
def new(w,h): return Image.new('L',(w,h),0)
def dr(im): return ImageDraw.Draw(im)
def arr(im): return np.array(im,dtype=np.uint8)
def outline(im,c='O0'):
    a=arr(im); m=a>0; n=np.zeros_like(m)
    n[1:]|=m[:-1]; n[:-1]|=m[1:]; n[:,1:]|=m[:,:-1]; n[:,:-1]|=m[:,1:]
    a[n&~m]=ci(c); return Image.fromarray(a)
def add(name,im,ox=0,oy=0):
    a=arr(im)
    if a.shape[1]%4: a=np.pad(a,((0,0),(0,4-a.shape[1]%4)))
    SPR.append((name,a.shape[1],a.shape[0],ox,oy,len(BLOB))); BLOB.extend(a.tobytes())
    while len(BLOB)%4: BLOB.append(0)
def rows(s,m,flip=False):
    r=[l for l in s.strip('\n').split('\n')]; w=max(map(len,r)); a=np.zeros((len(r),w),np.uint8)
    for y,l in enumerate(r):
        for x,c in enumerate(l):
            if c not in '. ': a[y,x]=ci(m[c])
    if flip:a=a[:,::-1]
    return Image.fromarray(a)
def noise(h,w,s):
    g=rng.rand(h//s+3,w//s+3); ys=np.arange(h)/s; xs=np.arange(w)/s
    y0=ys.astype(int);x0=xs.astype(int);fy=(ys-y0)[:,None];fx=(xs-x0)[None]
    fy=fy*fy*(3-2*fy);fx=fx*fx*(3-2*fx)
    a=g[y0][:,x0];b=g[y0][:,x0+1];c=g[y0+1][:,x0];d=g[y0+1][:,x0+1]
    return (a*(1-fx)+b*fx)*(1-fy)+(c*(1-fx)+d*fx)*fy
def foliage(im,cx,cy,r,n,cols=('F0','F1','F2','F3','F4'),sq=.8):
    """tán lá: nhiều cụm nhỏ, sáng ở trên trái"""
    d=dr(im); pts=[]
    for _ in range(n):
        a=random.random()*6.283; q=math.sqrt(random.random())*r
        pts.append((cx+q*math.cos(a),cy+q*math.sin(a)*sq))
    for k,(off,cr) in enumerate([(2,5),(1,5),(0,4),(-2,3),(-3,1.6)]):
        for x,y in pts:
            rel=((x-cx)+(y-cy)*1.4)/r
            if k>=3 and rel>-.1+(.3 if k==3 else -.2): continue
            x1=x+off*.6;y1=y+off; d.ellipse([x1-cr,y1-cr*.8,x1+cr,y1+cr*.8],fill=ci(cols[k]))
# ---------------------------------------------------------------- bản đồ
MW,MH=40,30; T=[['g']*MW for _ in range(MH)]
def rect(c,x0,y0,x1,y1):
    for y in range(y0,y1+1):
        for x in range(x0,x1+1): T[y][x]=c
rect('~',0,0,39,1); rect('d',0,2,39,2)
rect('b',2,8,9,10)                     # sân gạch
rect('p',10,10,20,10); rect('p',19,3,20,27); rect('p',21,11,37,11); rect('p',11,19,19,19)
rect('p',5,11,5,12); rect('p',2,18,11,18); rect('p',10,11,10,18)
rect('x',27,8,36,10)                   # sân đình
rect('m',24,13,36,18)                  # chợ
rect('p',20,26,38,26)
rect('v',3,13,8,16)                    # vườn 6x4
rect('w',12,12,17,16)                  # ao
T[12][14]='k'; T[13][14]='k'; T[11][14]='p'
rect('o',2,20,11,26); rect('r',3,21,6,25); rect('r',7,21,10,25)
rect('o',12,20,18,26); rect('q',13,21,17,25)
rect('o',22,20,37,25); rect('q',23,21,29,24); rect('q',31,21,36,24)
H,W=MH*16,MW*16
TT=np.array([[ord(c) for c in r] for r in T])
nx=((noise(H,W,6)-.5)*9).astype(int); ny=((noise(H,W,6)-.5)*9).astype(int)
yy,xx=np.mgrid[0:H,0:W]
soft=TT[np.clip((yy+ny)//16,0,MH-1),np.clip((xx+nx)//16,0,MW-1)]
hard=TT[yy//16,xx//16]
def isin(a,s): return np.isin(a,[ord(c) for c in s])
M=np.zeros((H,W),np.uint8)
n1=noise(H,W,20);n2=noise(H,W,5);n3=rng.rand(H,W)
def shade(mask,cols,v,th):
    out=np.full(mask.shape,ci(cols[0]),np.uint8)
    for c,t in zip(cols[1:],th): out[v>t]=ci(c)
    M[mask]=out[mask]
gv=n1*.6+n2*.4+(n3-.5)*.16
shade(np.ones((H,W),bool),['G1','G2','G3'],gv,[.36,.66])
for _ in range(1500):                  # khóm cỏ
    x,y=random.randrange(2,W-3),random.randrange(3,H-2); c=random.choice(['G0','G0','G4'])
    for dx,dy in((0,0),(0,-1),(-1,-2),(1,-2),(2,-1)): M[y+dy,x+dx]=ci(c)
for _ in range(130):                   # hoa dại
    x,y=random.randrange(2,W-3),random.randrange(3,H-3); c=random.choice(['Z0','Z1','P3'])
    for dx,dy in((0,-1),(0,1),(-1,0),(1,0)): M[y+dy,x+dx]=ci(c)
    M[y,x]=ci('Z2')
pm=isin(soft,'pdmk')&~isin(hard,'bxvrqow~')
pe=pm&~(np.roll(pm,2,0)&np.roll(pm,-1,0)&np.roll(pm,1,1)&np.roll(pm,-1,1))
shade(pm,['D2','D3','D4'],n1*.4+n2*.4+n3*.2,[.36,.7]); M[pe]=ci('D1')
peb=pm&~pe&(n3>.993); M[peb]=ci('D1'); M[np.roll(peb,1,0)&pm]=ci('D4')
# sông
rv=yy<30+nx//2
shade(rv,['W0','W1','W2'],n1*.5+noise(H,W,9)*.5,[.4,.62])
M[(yy>=30+nx//2)&(yy<33+nx//2)]=ci('D1'); M[(yy>=33+nx//2)&(yy<35+nx//2)]=ci('D4')
for _ in range(90):
    x,y=random.randrange(0,W-10),random.randrange(1,27); M[y,x:x+random.randrange(3,9)]=ci('Y%d'%random.randrange(4))
# chân đê
for x in range(W):
    y0=48+int((noise_row:=nx[40,x])//3)
    M[y0:y0+2,x]=ci('G0'); M[y0+2:y0+4,x]=np.where(n3[y0+2:y0+4,x]>.5,ci('G1'),M[y0+2:y0+4,x])
# sân gạch Bát Tràng
def brick(mask):
    r=yy//6; bx=(xx+(r%2)*6)//12; h=((bx*73+r*151)%7)
    out=np.where(h<2,ci('B1'),np.where(h<5,ci('B2'),ci('B3'))).astype(np.uint8)
    out[(yy%6==5)|((xx+(r%2)*6)%12==11)]=ci('B0'); M[mask]=out[mask]
bm=isin(hard,'bx'); brick(bm)
be=bm&~(np.roll(bm,2,0)&np.roll(bm,-2,0)&np.roll(bm,2,1)&np.roll(bm,-2,1)); M[be]=ci('A3'); 
be=bm&~(np.roll(bm,1,0)&np.roll(bm,-1,0)&np.roll(bm,1,1)&np.roll(bm,-1,1)); M[be]=ci('A2')
# vườn
vm=isin(hard,'v'); shade(vm,['D1','D2'],n2*.6+n3*.4,[.52])
M[vm&((yy%16==15)|(xx%16==15))&(n3>.25)]=ci('D0')
# ao
wm=isin(TT[np.clip((yy+ny//2)//16,0,MH-1),np.clip((xx+nx//2)//16,0,MW-1)],'w')|(isin(hard,'k'))
wy=wm&isin(hard,'wkgpo')
shade(wy,['W0','W1','W2'],n1*.5+n2*.3+n3*.06+.1,[.42,.64])
top=wy&~np.roll(wy,5,0); M[top]=ci('D1'); M[wy&~np.roll(wy,2,0)]=ci('D0'); M[top&~(wy&~np.roll(wy,4,0))]=ci('W0')
ed=~wy&(np.roll(wy,1,0)|np.roll(wy,-1,0)|np.roll(wy,1,1)|np.roll(wy,-1,1)); M[ed]=ci('G0')
for _ in range(60):
    x,y=random.randrange(12*16,18*16-8),random.randrange(12*16+8,17*16-2)
    if wy[y,x:x+7].all(): M[y,x:x+random.randrange(3,7)]=ci('Y%d'%random.randrange(4))
im=Image.fromarray(M);d=dr(im)
def lotus(x,y,fl):
    d.ellipse([x-6,y-3,x+6,y+3],fill=ci('F1'));d.ellipse([x-5,y-3,x+5,y+2],fill=ci('F3'));d.line([x,y,x+5,y-1],fill=ci('F1'))
    if fl:
        d.polygon([(x-5,y-5),(x,y-1),(x+5,y-5),(x+2,y-7),(x,y-11),(x-2,y-7)],fill=ci('P2'));d.line([x,y-10,x,y-3],fill=ci('P3'));d.point([x-3,y-5],fill=ci('P3'))
for p in[(204,246,1),(220,256,0),(212,264,0),(262,240,1),(274,250,0),(252,262,1),(270,264,0),(266,212,0)]: lotus(*p)
# cầu ao
for i in range(5):
    y=193+i*6; d.rectangle([225,y,238,y+4],fill=ci('K3'));d.line([225,y,238,y],fill=ci('K4'));d.line([225,y+5,238,y+5],fill=ci('K1'))
d.rectangle([224,193,225,224],fill=ci('K1'));d.rectangle([238,193,239,224],fill=ci('K1'))
M=arr(im).copy()
# ruộng
om=isin(hard,'o'); shade(om,['G1','G2','D2'],n2*.6+n3*.4,[.45,.68])
for c in 'rq':
    rm=isin(hard,c); shade(rm,['M1','M2','W1'],n2*.5+n3*.2+n1*.3,[.42,.6])
    rt=rm&~np.roll(rm,3,0); M[rt]=ci('M0'); rl=rm&~np.roll(rm,1,1); M[rl]=ci('M0')
rm=isin(hard,'r')
M[(xx//16==6)&(xx%16>=14)&rm]=ci('G1'); M[(xx//16==7)&(xx%16<2)&rm]=ci('G2')   # bờ giữa
# ruộng láng giềng: lúa xanh (dùng màu cỏ theo mùa)
for y in range(MH*16):
    if y%5: continue
    for x in range(0,W,5):
        xx0=x+(y//5%2)*2
        if xx0<W-3 and T[y//16][min(MW-1,(xx0)//16)]=='q' and y%16 not in(0,):
            for dx,h in((-1,4),(0,6),(1,4)):
                for k in range(h):
                    if y-k>0: M[y-k,xx0+dx]=ci(['G0','G1','G2','G3','G3','G4'][k])
np.save('build/map.npy',M)
# ------------------------------------------------ va chạm và vật thể
SOL=np.zeros((MH,MW),np.uint8)
for y in range(MH):
    for x in range(MW):
        if T[y][x] in '~w': SOL[y,x]=2
        if T[y][x]=='q': SOL[y,x]=1
OBJ=[]
def obj(s,x,y,sol=None):      # x,y: tâm chân (pixel); sol: danh sách ô chắn
    OBJ.append((s,x,y))
    for (a,b,c,e) in (sol or []): SOL[b:e+1,a:c+1]=1
def roof(im,x0,y0,x1,y1,inset,curl=0):
    """mái ngói: thang, hàng ngói vảy"""
    a=arr(im).copy()
    for y in range(y0,y1+1):
        t=(y-y0)/(y1-y0); ins=int(inset*(1-t)**1.2)
        for x in range(x0+ins,x1-ins+1):
            r=(y-y0)//4; px=(x+(r%2)*3)%6; py=(y-y0)%4
            s=2+(1 if t<.35 else 0)+(1 if t<.12 else 0)
            k=s
            if py==3: k=s-1 if px not in(2,3) else s-2
            if px==0: k=s-2
            h=((x+(r%2)*3)//6*31+r*17)%11
            if h==0:k+=1
            if h==1:k-=1
            a[y,x]=ci('R%d'%max(0,min(4,k)))
    im=Image.fromarray(a);d=dr(im)
    d.rectangle([x0+inset-2,y0-3,x1-inset+2,y0],fill=ci('R1'));d.line([x0+inset-2,y0-3,x1-inset+2,y0-3],fill=ci('R4'))
    d.line([x0,y1,x1,y1],fill=ci('R0'))
    if curl:
        for sx,xe in((1,x1),(-1,x0)):
            for k in range(curl):
                yv=y1-k*k//curl; d.rectangle([min(xe+sx*k,xe+sx*(k+1)),yv-2,max(xe+sx*k,xe+sx*(k+1)),yv],fill=ci('R1'))
                d.point([xe+sx*k,yv-3],fill=ci('R4'))
            xr=x1-inset if sx>0 else x0+inset
            d.polygon([(xr,y0-3),(xr+sx*6,y0-8),(xr+sx*4,y0-2)],fill=ci('R2'))
    return im
# nhà ngói ba gian
im=new(116,78);d=dr(im)
d.rectangle([8,40,107,74],fill=ci('L1'));d.rectangle([8,40,107,45],fill=ci('L0'))
d.rectangle([4,72,111,77],fill=ci('A3'));d.line([4,72,111,72],fill=ci('A4'));d.line([4,77,111,77],fill=ci('A1'))
for x in(9,38,74,104): d.rectangle([x,40,x+3,71],fill=ci('K2'));d.line([x,40,x,71],fill=ci('K3'));d.line([x+3,40,x+3,71],fill=ci('K1'))
for a,b in((14,36),(79,101)):
    d.rectangle([a+3,50,b-3,64],fill=ci('K0'))
    for x in range(a+4,b-3,3): d.line([x,50,x,64],fill=ci('K3'))
    d.rectangle([a+2,49,b-2,49],fill=ci('K2'));d.rectangle([a+2,65,b-2,65],fill=ci('K2'))
d.rectangle([43,47,72,71],fill=ci('K1'))
for x in(43,50,58,65): d.rectangle([x,48,x+6,71],fill=ci('K2'));d.rectangle([x+1,50,x+5,57],fill=ci('K3'));d.rectangle([x+1,60,x+5,69],fill=ci('K3'));d.line([x+6,48,x+6,71],fill=ci('K0'))
d.rectangle([54,47,61,71],fill=ci('O0'))
for x in(41,74): d.rectangle([x-1,50,x+1,60],fill=ci('E1'));d.line([x-1,52,x-1,52],fill=ci('Z1'));d.line([x+1,57,x+1,57],fill=ci('Z1'))
im=roof(im,2,8,113,44,14); im=outline(im); add('HOUSE',im,58,76)
obj('HOUSE',92,142,[(3,5,8,8)]); SOL[8,5]=0; SOL[8,5]=1
# đình làng
im=new(168,96);d=dr(im)
d.rectangle([14,88,153,95],fill=ci('A3'));d.line([14,88,153,88],fill=ci('A5'));d.line([14,92,153,92],fill=ci('A2'))
d.rectangle([20,52,147,88],fill=ci('K1'))
for i in range(8):
    x=20+i*18; d.rectangle([x,50,x+4,88],fill=ci('E1'));d.line([x,50,x,88],fill=ci('E2'));d.line([x+4,50,x+4,88],fill=ci('E0'));d.rectangle([x-1,85,x+5,88],fill=ci('A3'))
for i in range(7):
    x=25+i*18
    if i==3: d.rectangle([x,58,x+12,87],fill=ci('O0'));d.rectangle([x+3,74,x+9,87],fill=ci('E0'));d.rectangle([x+4,70,x+8,74],fill=ci('Z2'));d.point([x+6,68],fill=ci('Z1'))
    else:
        d.rectangle([x+1,60,x+11,86],fill=ci('K2'))
        for k in range(x+2,x+12,3): d.line([k,61,k,74],fill=ci('K4'))
        d.rectangle([x+2,77,x+10,84],fill=ci('K3'))
d.rectangle([66,50,101,57],fill=ci('E0'));d.rectangle([67,51,100,56],outline=ci('Z2'))
for x in range(72,98,6): d.rectangle([x,53,x+2,54],fill=ci('Z1'))
im=roof(im,12,16,155,54,26,9);d=dr(im)
# lưỡng long chầu nguyệt
d.ellipse([79,2,88,11],fill=ci('Z2'));d.ellipse([81,4,86,9],fill=ci('Z1'))
for s in(1,-1):
    for k in range(26):
        x=84+s*(10+k);y=9+round(1.6*math.sin(k*.75)); d.rectangle([x,y,x+1,y+2],fill=ci('R3'));d.point([x,y],fill=ci('Z2'))
    d.rectangle([min(84+s*8,84+s*11),6,max(84+s*8,84+s*11),9],fill=ci('R4'))
im=outline(im); add('DINH',im,84,94); obj('DINH',512,142,[(28,5,35,8)])
# quán tranh của bà Cả
im=new(76,62);d=dr(im)
d.rectangle([8,30,67,60],fill=ci('D3'))
for _ in range(70): x,y=random.randrange(9,67),random.randrange(31,60); d.line([x,y,x+2,y],fill=ci(random.choice(['D2','D4'])))
d.rectangle([14,38,46,50],fill=ci('O0'));d.rectangle([12,50,48,54],fill=ci('K3'));d.line([12,50,48,50],fill=ci('K4'));d.rectangle([12,54,48,60],fill=ci('K2'))
for x,c in((17,'E2'),(23,'V2'),(29,'S3'),(35,'P2'),(41,'V1')): d.ellipse([x-2,45,x+3,50],fill=ci(c));d.point([x,46],fill=ci('Z0'))
d.rectangle([52,38,63,60],fill=ci('K1'));d.rectangle([53,39,62,60],fill=ci('K2'))
a=arr(im).copy()
for y in range(3,36):
    t=(y-3)/33; ins=int(13*(1-t))
    for x in range(2+ins,74-ins):
        k=2+(x*7+ (y//6)*5)%3-(1 if y%6==5 else 0)-(1 if t>.8 else 0)+(1 if t<.2 else 0); a[y,x]=ci('S%d'%max(0,min(4,k)))
        if y==35 and x%3==0:a[y,x]=0
im=outline(Image.fromarray(a)); add('SHOP',im,38,60); obj('SHOP',382,166,[(22,7,25,9)])
# lều chợ
def stall(c1,c2,goods):
    im=new(52,46);d=dr(im)
    for x in(4,45): d.rectangle([x,14,x+2,44],fill=ci('K2'));d.line([x,14,x,44],fill=ci('K4'))
    d.rectangle([3,30,48,35],fill=ci('K3'));d.line([3,30,48,30],fill=ci('K4'));d.rectangle([5,36,46,42],fill=ci('K1'))
    for i,g in enumerate(goods):
        x=6+i*10; d.ellipse([x,25,x+9,33],fill=ci('S1'))
        for k in range(5): d.ellipse([x+1+k%3*2,24+k//3*2,x+4+k%3*2,27+k//3*2],fill=ci(g))
        d.line([x,31,x+9,31],fill=ci('S2'))
    for i in range(8):
        x=1+i*6.25; d.polygon([(6+i*5,3),(11+i*5,3),(x+6.25,15),(x,15)],fill=ci(c1 if i%2 else c2)); d.pieslice([x,11,x+6,18],0,180,fill=ci(c1 if i%2 else c2))
    return outline(im)
add('STALL1',stall('E2','L2',['E2','V2','S3','P1']),26,44); add('STALL2',stall('U2','L2',['A4','U3','A3','S2']),26,44); add('STALL3',stall('V1','L2',['V2','Z2','E1','V1']),26,44)
# cây đa
im=new(92,100);d=dr(im)
for x0,x1,w in((46,46,9),(39,30,3),(53,62,3),(42,36,4),(51,57,4),(34,25,2),(59,68,2)):
    d.line([x0,50,x1,96],fill=ci('K1'),width=w); d.line([x0-1,50,x1-1,96],fill=ci('K3'),width=max(1,w//3))
for k in range(8): d.line([38+k*2,94,30+k*4,97],fill=ci('K1'))
d.rectangle([43,84,49,92],fill=ci('E1'));d.rectangle([44,86,48,91],fill=ci('O0'));d.point([46,90],fill=ci('Z1'))
foliage(im,46,36,36,130); d=dr(im)
for x in(20,28,64,72,56): d.line([x,56,x,random.randrange(66,78)],fill=ci('K2'))
add('BANYAN',outline(im,'F0'),46,96); obj('BANYAN',424,120,[(25,6,27,7)])
# bụi tre
for k in range(2):
    im=new(44,66);d=dr(im)
    for i in (0,8,2,6,4,1,7,3,5):
        x=12+i*2.4; lean=(i-4)*2.2+random.uniform(-2,2); jo=random.randrange(9); bot=64-abs(i-4)//2-random.randrange(3); top=random.randrange(48,58)
        for t in range(0,top):
            px=x+lean*(t/55)**1.5; jt=(t+jo)%9==0
            d.point([px,bot-t],fill=ci('F4' if jt else 'F3')); d.point([px+1,bot-t],fill=ci('F0' if jt else 'F1'))
            if t>14 and random.random()<min(.5,(t-12)/40):
                s=random.choice((-1,1)); L=random.randrange(4,8); c=random.choice(['F1','F2','F3','F4','F2'])
                d.line([px,bot-t,px+s*L,bot-t+L//2],fill=ci(c)); d.line([px,bot-1-t,px+s*(L-2),bot-1-t+L//3],fill=ci(c))
    for x in range(8,36): 
        for q in range(random.randrange(1,5)): d.point([x,64-q],fill=ci(random.choice(['G0','G1','F1'])))
    add('BAMBOO%d'%k,outline(im,'F0'),22,64)
# chuối
im=new(40,46);d=dr(im)
d.rectangle([17,18,22,44],fill=ci('V1'));d.line([17,18,17,44],fill=ci('V2'));d.line([22,18,22,44],fill=ci('V0'))
for ang,L in((200,17),(235,15),(305,15),(340,17),(160,14),(20,14),(270,12)):
    for t in range(L):
        a=math.radians(ang); x=20+math.cos(a)*t;y=17+math.sin(a)*t+(t*t)/26; w=3.2*math.sin(min(3.0,t/L*3+.25))
        d.line([x,y-w,x,y+w],fill=ci('F2' if t%3 else 'F1')); d.point([x,y],fill=ci('F4')); d.point([x,y-w],fill=ci('F3'))
d.ellipse([23,22,28,29],fill=ci('Z1'));d.line([24,23,27,28],fill=ci('Z2'));d.ellipse([24,30,27,35],fill=ci('P0'))
add('BANANA',outline(im,'F0'),20,44)
# cau
im=new(36,84);d=dr(im)
for y in range(24,82): d.line([16,y,19,y],fill=ci('A3' if y%6 else 'A1'));d.point([19,y],fill=ci('A2'));
d.rectangle([16,18,19,25],fill=ci('V1'))
for ang in(180,205,235,270,305,335,0):
    a=math.radians(ang)
    for t in range(16):
        x=18+math.cos(a)*t;y=17+math.sin(a)*t*.9+t*t/17
        d.line([x,y,x+math.cos(a+1.3)*4,y+3],fill=ci('F2')); d.line([x,y,x+math.cos(a-1.3)*4,y+2],fill=ci('F3')); d.point([x,y],fill=ci('F4'))
for x,y in((14,24),(21,24),(13,27),(22,27),(15,28)): d.ellipse([x-1,y-1,x+1,y+1],fill=ci('Z2'))
add('CAU',outline(im,'F0'),18,81)
# giếng, chum, đống rơm, cổng làng, rào, biển
im=new(30,28);d=dr(im);d.ellipse([1,8,28,26],fill=ci('A2'));d.ellipse([1,4,28,20],fill=ci('A4'));d.ellipse([5,7,24,17],fill=ci('W0'));d.arc([5,7,24,17],180,360,fill=ci('A1'));d.line([10,13,15,13],fill=ci('W3'))
for x,y in((4,20),(11,23),(19,22),(25,18)): d.line([x,y,x+3,y],fill=ci('A1'))
add('WELL',outline(im),15,24)
im=new(16,20);d=dr(im);d.ellipse([1,4,14,18],fill=ci('B0'));d.ellipse([2,4,10,14],fill=ci('B1'));d.ellipse([3,5,6,10],fill=ci('B3'));d.ellipse([3,1,12,6],fill=ci('K0'));d.arc([3,1,12,6],0,360,fill=ci('B2'));add('JAR',outline(im),8,18)
im=new(40,46);d=dr(im);d.line([20,1,20,12],fill=ci('K2'),width=2);d.polygon([(20,5),(32,20),(38,38),(34,44),(6,44),(2,38),(8,20)],fill=ci('S2'))
for _ in range(170):
    x,y=random.randrange(4,36),random.randrange(8,43)
    if im.getpixel((x,y)): d.line([x,y,x+(x-20)//9,min(44,y+4)],fill=ci(random.choice(['S1','S3','S3','S0' if x>24 else 'S4'])))
add('STRAW',outline(im),20,43)
im=new(72,70);d=dr(im)
for x in(4,54): d.rectangle([x,18,x+13,68],fill=ci('L0'));d.rectangle([x,18,x+4,68],fill=ci('L1'));d.line([x+13,18,x+13,68],fill=ci('A3'));d.rectangle([x-1,62,x+14,68],fill=ci('A3'));d.rectangle([x+5,28,x+8,56],fill=ci('E1'))
d.rectangle([4,18,67,32],fill=ci('L1'));d.rectangle([18,21,53,29],fill=ci('E0'));d.rectangle([19,22,52,28],outline=ci('Z2'))
for x in range(24,50,6): d.rectangle([x,24,x+3,26],fill=ci('Z1'))
im=roof(im,0,6,71,18,10); add('GATE',outline(im),36,67)
im=new(16,16);d=dr(im);[ (d.rectangle([x,3,x+2,14],fill=ci('K3')),d.line([x+2,3,x+2,14],fill=ci('K1')),d.point([x+1,2],fill=ci('K4'))) for x in(2,7,12)];d.rectangle([0,6,15,7],fill=ci('K4'));d.rectangle([0,11,15,12],fill=ci('K2'));add('FENCE',im,8,15)
# vật thể phụ
for x,k in((8,0),(40,1),(120,0),(168,1),(248,0),(280,1),(360,1),(470,0),(560,1),(600,0),(632,1)): obj('BAMBOO%d'%k,x,62 if 300<x or x<30 else 58); SOL[3,min(39,x//16)]=1
for y in range(100,480,44): obj('BAMBOO%d'%(y//44%2),8,y); obj('BAMBOO%d'%(y//44%2),632,y+10)
for x in range(30,640,40):
    if not(17*16<x<22*16): obj('BAMBOO%d'%(x//40%2),x,474)
SOL[:,0]=1; SOL[:,39]=1; SOL[28:,:]=1
obj('GATE',320,452); SOL[27,18]=1; SOL[27,21]=1
for x,y in((34,146),(26,180),(196,96),(214,104)): obj('BANANA',x,y); SOL[(y-4)//16,x//16]=1
for x,y in((158,92),(170,128),(444,168),(584,164)): obj('CAU',x,y); SOL[(y-4)//16,x//16]=1
obj('WELL',184,152,[(11,8,11,9)]); obj('JAR',40,152); SOL[9,2]=1
obj('STRAW',232,150,[(13,8,15,9)])
for x in range(3,9):
    if x!=5: obj('FENCE',x*16+8,12*16+14); SOL[12,x]=1
for y in range(12,17): SOL[y,2]=1; obj('FENCE',2*16+8,y*16+14)
STALLS=[(432,262,27),(496,262,31),(560,262,35)]
# ------------------------------------------------ nhân vật
FR='''
................
.......OO.......
......OHHO......
.....OHHHhO.....
....OHHHHhhO....
...OHHHHHHhhO...
..OHHHHHHHHhhO..
.OOhhhhhhhhhhOO.
...OBSSSSSSBO...
...OSSESSESSO...
...OSSESSESSO...
...OsQSSSSQsO...
....OsSssSsO....
...OCCCssCCCO...
..OCCCCCCCCCcO..
..OCOCCCCCCOcO..
..OSOCCCCCcOSO..
...OOcCCCccOO...
....OPPPPPpO....
'''.strip('\n').split('\n')
BK=FR[:8]+['...OBBBBBBBBO...']*4+['....OBBBBBBO....']+['...OCCCBBCCCO...']+FR[14:]
SD='''
................
.......OO.......
......OHHO......
.....OHHHhO.....
....OHHHHhhO....
...OHHHHHHhhO...
..OHHHHHHHHhhO..
.OOhhhhhhhhhhOO.
....OSSSSSBBO...
....OESSSSBBO...
....OESSSSBBO...
....OSQSSsBBO...
.....OSSSssO....
.....OCCCCcO....
....OCCCCCcO....
....OCCcCCcO....
....OCCcCCcO....
....OcCSCccO....
....OPPPPPpO....
'''.strip('\n').split('\n')
HAIR='''
................
................
................
................
.....OOOOOO.....
....OKKKKKKO....
...OKKKKKKKKO...
...OBBBBBBBBO...
'''.strip('\n').split('\n')
LF=[['....OPPOOPpO....','....OPPOOPpO....','....OSSOOSSO....','.....OO..OO.....'],
    ['....OPPOOPpO....','....OSSOOPpO....','.....OO.OSSO....','.........OO.....'],
    ['....OPPOOPpO....','....OPPOOSSO....','....OSSO.OO.....','.....OO.........']]
LS=[['.....OPPPpO.....','.....OPPPpO.....','.....OSSSsO.....','......OOOO......'],
    ['....OPPPPPpO....','...OPPOOOPpO....','...OSSO..OSSO...','....OO....OO....'],
    ['.....OPPPpO.....','.....OPPpO......','.....OSSSO......','......OOO.......']]
def person(name,hat=None,hair='O0',cl=('C1','C0'),pt=('A0','O0'),skin=('N2','N1'),kerchief=None):
    m=dict(O='O0',S=skin[0],s=skin[1],Q='E3',E='O1',B=hair,K=kerchief or hair,C=cl[0],c=cl[1],P=pt[0],p=pt[1],H='S3',h='S1')
    for dn,b,l in(('D',FR,LF),('U',BK,LF),('L',SD,LS)):
        bb=b if hat else HAIR+b[8:]
        for f in range(3): add(f'{name}_{dn}{f}',rows('\n'.join(bb+l[f]),m),8,22)
person('HERO',hat=1)
person('CHIEF',hair='A4',cl=('U1','U0'),pt=('L2','L0'),kerchief='A0')
person('BACA',hair='A1',cl=('P1','P0'),pt=('O0','O1'),kerchief='K1')
person('LUA',hat=1,hair='O0',cl=('V1','V0'),pt=('A0','O0'))
person('CUDO',hair='A5',cl=('L2','L0'),pt=('L1','L0'),kerchief='O0')
person('TI',hair='O0',cl=('E2','E1'),pt=('U2','U1'))
# trâu
def buff(f):
    im=new(40,28);d=dr(im)
    for i,x in enumerate((10,15,27,32)): o=(1 if (i+f)%2 else -1) if f else 0; d.rectangle([x+o,18,x+o+3,26],fill=ci('A1' if i%2 else 'A0'));
    d.ellipse([7,6,36,22],fill=ci('A1'));d.ellipse([9,6,33,16],fill=ci('A2'));d.line([35,10,37,20],fill=ci('A0'))
    d.ellipse([1,8,13,19],fill=ci('A1'));d.ellipse([0,14,7,20],fill=ci('A2'));d.point([2,16],fill=ci('O1'));d.point([6,12],fill=ci('O1'))
    d.line([10,8,15,3],fill=ci('L0'),width=2);d.line([4,8,3,3],fill=ci('L0'),width=2);d.line([15,3,13,1],fill=ci('L1'));d.line([3,3,5,1],fill=ci('L1'))
    d.ellipse([11,10,16,13],fill=ci('A0'));return outline(im)
add('BUFF0',buff(0),20,26);add('BUFF1',buff(1),20,26)
CH=['''
...EE.....
..LLL.....
.YLOL...L.
..LLL..LL.
...LLLLLL.
...LLlLLl.
....llll..
.....%s.
....YY.YY.
''']
for f,g in((0,'Y..Y'),(1,'.YY.')): add('HEN%d'%f,outline(rows(CH[0]%g,dict(E='E1',L='S1',l='K2',Y='Z2',O='O1')),'O0'),5,8)
for f in(0,1):
    im=new(24,18);d=dr(im)
    d.ellipse([6,6,19,13],fill=ci('S2'));d.ellipse([1,2,9,10],fill=ci('S2'));d.polygon([(3,3),(2,0),(6,2)],fill=ci('S0'));d.rectangle([0,7,3,9],fill=ci('S3'));d.point([0,7],fill=ci('O1'));d.point([4,5],fill=ci('O1'))
    d.line([18,7,21,3 if f else 5],fill=ci('S1'),width=2)
    for x in(7,10,15,18): d.rectangle([x,12,x+1,16],fill=ci('S1'))
    add('DOG%d'%f,outline(im),11,16)
# ------------------------------------------------ đất & cây trồng
def soil(wet,):
    b=('M0','M1','M2') if wet else ('M1','M2','M3')
    im=new(16,16);d=dr(im);d.rounded_rectangle([0,0,15,15],3,fill=ci(b[1]))
    for y in(1,5,9,13): d.line([1,y,14,y],fill=ci(b[2]));d.line([1,y+2,14,y+2],fill=ci(b[0]))
    for _ in range(5): d.point([random.randrange(2,14),random.randrange(2,14)],fill=ci(b[2]))
    return im
add('SOIL0',soil(0),0,0);add('SOIL1',soil(1),0,0)
im=new(16,16);d=dr(im);d.rectangle([0,0,15,15],fill=ci('W1'))
for y in(2,7,12): d.line([0,y,15,y],fill=ci('W2')); d.line([2,y+2,7,y+2],fill=ci('M2'));d.line([10,y+1,14,y+1],fill=ci('W0'))
d.line([4,4,8,4],fill=ci('Y0'));d.line([9,10,13,10],fill=ci('Y2'));add('PADDY',im)
def crop(n,f,h=24):
    for s in range(4):
        im=new(18,h);f(dr(im),s,h); add(f'{n}{s}',im,1,h-16)
def tuft(d,x,y,h,cols,sp=2):
    for dx in range(-sp,sp+1):
        H_=h-abs(dx)*h//(sp*3+1)
        for k in range(H_):
            X=x+dx*(k/h)*1.6; d.point([X,y-k],fill=ci(cols[min(len(cols)-1,k*len(cols)//H_)]))
def rice(d,s,h):
    for x,y in((4,h-9),(9,h-9),(14,h-9),(4,h-2),(9,h-2),(14,h-2)):
        if s==0: tuft(d,x,y,5,['V0','V1','V2'],1)
        elif s==1: tuft(d,x,y,9,['V0','V1','V1','V2'],2)
        elif s==2: tuft(d,x,y,12,['V0','V1','V2','V2'],2)
        else:
            tuft(d,x,y,11,['V0','V1','S2','S2'],2)
            for dx in(-3,0,3): d.line([x+dx,y-10,x+dx+1,y-6],fill=ci('S3'));d.point([x+dx+1,y-6],fill=ci('S4'));d.point([x+dx,y-8],fill=ci('S1'))
crop('RICE',rice)
def sprout(d,h): 
    for x,y in((5,h-4),(12,h-9)): d.line([x,y,x,y-2],fill=ci('V1'));d.point([x-1,y-3],fill=ci('V2'));d.point([x+1,y-3],fill=ci('V3'))
def rau(d,s,h):
    if s==0: return sprout(d,h)
    r=[0,4,7,9][s]
    for i in range([0,9,20,34][s]):
        a=i*2.4;q=r*math.sqrt(i/[1,9,20,34][s]);x=9+q*math.cos(a)*.85;y=h-7+q*math.sin(a)*.6
        d.line([x,y,x,y+3],fill=ci('V0'));d.polygon([(x-2,y),(x,y-3),(x+2,y)],fill=ci(['V1','V2','V1','F3'][i%4]));d.point([x,y-2],fill=ci('V3'))
crop('RAU',rau)
def khoai(d,s,h):
    if s==0: return sprout(d,h)
    for i in range([0,6,13,18][s]):
        a=i*2.4;q=[0,4,6,7][s]*math.sqrt(i/18*1.6);x=9+q*math.cos(a);y=h-7+q*math.sin(a)*.7
        d.ellipse([x-2,y-2,x+2,y+1],fill=ci(['F2','F3','F1'][i%3]));d.point([x,y-1],fill=ci('P1'))
    if s==3:
        for x,y in((4,h-4),(12,h-3)): d.ellipse([x-2,y-1,x+3,y+2],fill=ci('P0'));d.line([x-1,y,x+1,y],fill=ci('P2'))
crop('KHOAI',khoai)
def do(d,s,h):
    if s==0: return sprout(d,h)
    H_=[0,7,12,14][s]; d.line([9,h-2,9,h-2-H_],fill=ci('V0'))
    for i in range([0,4,8,9][s]):
        y=h-4-i*H_//9; x=9+(-1)**i*(3+i%3); d.ellipse([x-2,y-2,x+2,y+1],fill=ci(['F3','F2','V1'][i%3]));d.point([x,y-1],fill=ci('V2'))
    if s==2: [d.point([x,y],fill=ci('Z0')) for x,y in((6,h-9),(12,h-12),(8,h-14))]
    if s==3: [(d.line([x,y,x+1,y+4],fill=ci('S2')),d.point([x,y+1],fill=ci('S4'))) for x,y in((5,h-9),(12,h-11),(8,h-14),(11,h-6),(6,h-5))]
crop('DO',do)
def ca(d,s,h):
    if s==0: return sprout(d,h)
    H_=[0,6,11,12][s]; d.line([9,h-2,9,h-2-H_],fill=ci('V0'),width=2)
    for i in range([0,4,8,9][s]):
        y=h-4-i*H_//8; x=9+(-1)**i*(4+i%2); d.ellipse([x-3,y-2,x+3,y+2],fill=ci(['F2','F3','F1'][i%3]));d.line([x-1,y,x+1,y],fill=ci('F4'))
    if s==2: [d.rectangle([x,y,x+1,y+1],fill=ci('P2')) for x,y in((5,h-10),(12,h-8),(9,h-13))]
    if s==3: [(d.ellipse([x,y,x+4,y+4],fill=ci('L2')),d.line([x+1,y,x+3,y],fill=ci('V1')),d.point([x+4,y+3],fill=ci('L0'))) for x,y in((3,h-9),(11,h-8),(7,h-14),(7,h-5))]
crop('CA',ca)
def ngo(d,s,h):
    if s==0: return sprout(d,h)
    for x0 in(5,12):
        H_=[0,9,16,19][s]; d.line([x0,h-2,x0,h-2-H_],fill=ci('V1'),width=2)
        for i in range([0,3,5,6][s]):
            y=h-4-i*H_//6; sg=(-1)**i; d.line([x0,y,x0+sg*3,y-3],fill=ci('F3'));d.line([x0+sg*3,y-3,x0+sg*5,y-1],fill=ci('V2'))
        if s>=2: d.line([x0,h-2-H_,x0,h-5-H_],fill=ci('S2'));d.line([x0-1,h-4-H_,x0+1,h-4-H_],fill=ci('S3'))
        if s==3: d.ellipse([x0,h-13,x0+3,h-7],fill=ci('Z1'));d.line([x0+3,h-12,x0+3,h-8],fill=ci('Z2'));d.point([x0+1,h-14],fill=ci('E2'))
crop('NGO',ngo)
def suhao(d,s,h):
    if s==0: return sprout(d,h)
    r=[0,2,4,5][s]; cy=h-3-r
    for a in([200,270,340] if s==1 else [185,215,250,290,325,355]):
        L=[0,5,8,10][s];x=9+math.cos(math.radians(a))*L;y=cy+math.sin(math.radians(a))*L*.9; d.line([9,cy,x,y],fill=ci('V2')); d.ellipse([x-2,y-2,x+2,y+2],fill=ci('F3'));d.point([x,y],fill=ci('F4'))
    d.ellipse([9-r,cy-r+1,9+r,cy+r],fill=ci('V2'));d.ellipse([9-r+1,cy-r+2,9,cy],fill=ci('V3'));d.arc([9-r,cy-r+1,9+r,cy+r],20,130,fill=ci('V0'))
crop('SUHAO',suhao)
# ------------------------------------------------ biểu tượng 16x16
def icon(n,f):
    im=new(16,16);f(dr(im)); add(n,outline(im),0,0)
icon('I_HOE',lambda d:(d.line([3,13,11,4],fill=ci('K3'),width=2),d.polygon([(8,2),(14,4),(13,9),(10,6)],fill=ci('A4')),d.line([13,9,14,4],fill=ci('A2'))))
icon('I_CAN',lambda d:(d.polygon([(2,6),(11,6),(10,14),(3,14)],fill=ci('K3')),d.line([2,8,11,8],fill=ci('S3')),d.line([3,12,10,12],fill=ci('S3')),d.rectangle([3,5,10,6],fill=ci('W3')),d.arc([2,1,11,11],180,360,fill=ci('K1')),d.line([13,9,13,11],fill=ci('W2'))))
icon('I_ROD',lambda d:(d.line([2,14,12,2],fill=ci('S2'),width=2),d.line([12,2,13,10],fill=ci('A5')),d.ellipse([12,10,14,13],fill=ci('E2'))))
cc={'RICE':('S3','S1'),'RAU':('V2','V0'),'KHOAI':('P1','P0'),'DO':('S2','K3'),'CA':('L2','V1'),'NGO':('Z1','Z2'),'SUHAO':('V3','V1')}
for n,(a,b) in cc.items():
    icon('S_'+n,lambda d:(d.polygon([(4,5),(11,5),(13,12),(11,14),(4,14),(2,12)],fill=ci('D4')),d.line([4,5,11,5],fill=ci('E1')),d.polygon([(5,4),(7,1),(9,1),(10,4)],fill=ci('D3')),d.ellipse([5,7,10,12],fill=ci(a)),d.arc([5,7,10,12],0,120,fill=ci(b))))
def p_rice(d):
    d.line([4,14,9,6],fill=ci('V1'),width=2)
    for x,y in((9,5),(11,3),(12,6),(8,2),(6,5),(10,8),(13,9),(7,8)): d.ellipse([x-1,y-1,x+1,y+2],fill=ci('S3'));d.point([x+1,y+2],fill=ci('S1'))
icon('P_RICE',p_rice)
icon('P_RAU',lambda d:([ (d.line([8,14,x,5],fill=ci('V1')),d.polygon([(x-2,6),(x,1),(x+2,6)],fill=ci(c))) for x,c in((3,'F3'),(6,'V1'),(9,'F3'),(12,'V1'))],d.rectangle([6,10,10,11],fill=ci('S2'))))
icon('P_KHOAI',lambda d:(d.ellipse([2,5,14,12],fill=ci('P1')),d.ellipse([3,5,10,9],fill=ci('P2')),d.point([11,9],fill=ci('P0')),d.point([6,10],fill=ci('P0'))))
icon('P_DO',lambda d:[(d.ellipse([x,y,x+5,y+4],fill=ci('S3')),d.line([x+1,y+3,x+4,y+3],fill=ci('S1'))) for x,y in((1,9),(6,10),(10,8),(4,5),(8,4))])
icon('P_CA',lambda d:(d.ellipse([3,5,13,14],fill=ci('L2')),d.arc([3,5,13,14],10,120,fill=ci('L0')),d.polygon([(4,6),(8,3),(12,6),(8,8)],fill=ci('V1')),d.line([8,1,8,4],fill=ci('V0'))))
icon('P_NGO',lambda d:(d.ellipse([5,1,11,13],fill=ci('Z1')),[d.point([x,y],fill=ci('Z2')) for x in(6,8,10) for y in range(3,12,2)],d.polygon([(3,7),(6,14),(8,14),(5,9)],fill=ci('V1')),d.polygon([(13,7),(10,14),(8,14),(11,9)],fill=ci('V2'))))
icon('P_SUHAO',lambda d:(d.line([8,8,4,2],fill=ci('V1')),d.line([8,8,8,1],fill=ci('V1')),d.line([8,8,12,2],fill=ci('V1')),d.ellipse([3,1,5,4],fill=ci('F3')),d.ellipse([11,1,13,4],fill=ci('F3')),d.ellipse([3,5,13,14],fill=ci('V2')),d.ellipse([4,6,9,10],fill=ci('V3'))))
def fish(a,b,c,long=0):
    def f(d):
        d.ellipse([1,5-(0 if long else 1),11,11+(0 if long else 1)],fill=ci(a));d.polygon([(10,8),(14,4),(14,12)],fill=ci(b));d.line([3,10,9,10],fill=ci(c));d.point([3,7],fill=ci('O1'));d.line([5,6,5,9],fill=ci(b))
        if long: d.line([1,9,0,12],fill=ci(b)); d.line([2,10,2,13],fill=ci(b))
    return f
icon('P_RO',fish('F3','F1','S3'));icon('P_CHEP',fish('E2','E1','S3'));icon('P_TRE',fish('A2','A1','L0',1));icon('P_TRAM',fish('A4','A2','L2'))
icon('I_TRAU',lambda d:(d.ellipse([3,5,12,14],fill=ci('A2')),d.ellipse([4,10,11,15],fill=ci('A3')),d.line([4,6,1,2],fill=ci('L1'),width=2),d.line([11,6,14,2],fill=ci('L1'),width=2),d.point([6,8],fill=ci('O1')),d.point([9,8],fill=ci('O1'))))
im=new(18,18);d=dr(im)
for (x,y,a,b) in((0,0,1,1),(17,0,-1,1),(0,17,1,-1),(17,17,-1,-1)): d.line([x,y,x+a*4,y],fill=ci('Z0'));d.line([x,y,x,y+b*4],fill=ci('Z0'))
add('CURSOR',im,1,1)
im=new(12,14);d=dr(im);d.rounded_rectangle([0,0,11,10],3,fill=ci('Z0'));d.polygon([(4,10),(8,10),(6,13)],fill=ci('Z0'));d.rectangle([5,2,6,6],fill=ci('E1'));d.rectangle([5,8,6,9],fill=ci('E1'));add('BANG',outline(im),6,13)
im=new(8,12);d=dr(im);d.ellipse([1,3,6,9],fill=ci('E2'));d.rectangle([1,6,6,9],fill=ci('Z0'));d.ellipse([1,5,6,10],outline=ci('E1'));add('FLOAT',im,4,8)
# mặt trăng 24x24, 8 pha
for k in range(8):
    im=new(26,26);a=arr(im).copy()
    for y in range(26):
        for x in range(26):
            dx,dy=x-12.5,y-12.5
            if dx*dx+dy*dy<=132:
                w=math.sqrt(max(0,132-dy*dy)); p=k/8*2*math.pi; 
                lit=(dx>w*math.cos(p)) if k<=4 else (dx< -w*math.cos(p))
                if k==0: lit=False
                cr=((x-9)**2+(y-9)**2<9)or((x-16)**2+(y-15)**2<7)or((x-10)**2+(y-18)**2<4)
                a[y,x]=ci('S4' if not cr else 'S3') if lit else ci('U0')
    add('MOON%d'%k,outline(Image.fromarray(a),'S1'))
# ------------------------------------------------ màn hình dưới: nền giấy khung tre
a=np.full((192,256),ci('L2'),np.uint8); nn=noise(192,256,12)*.6+rng.rand(192,256)*.4; a[nn>.72]=ci('L3'); a[nn<.27]=ci('L1')
im=Image.fromarray(a);d=dr(im)
def bam(x0,y0,x1,y1,hz):
    for k,c in enumerate(['V0','V2','V2','V1','V0'] if 0 else ['K1','S3','S2','S1','K1']):
        d.line([x0,y0+k,x1,y0+k] if hz else [x0+k,y0,x0+k,y1],fill=ci(c))
    for t in range(x0+18 if hz else y0+18,x1 if hz else y1,38):
        if hz:d.line([t,y0,t,y0+4],fill=ci('K2'));d.line([t+1,y0+1,t+1,y0+3],fill=ci('S4'))
        else:d.line([x0,t,x0+4,t],fill=ci('K2'));d.line([x0+1,t+1,x0+3,t+1],fill=ci('S4'))
bam(0,0,255,4,1);bam(0,187,255,191,1);bam(0,0,4,191,0);bam(251,0,255,191,0)
for x in(0,251):
    for y in(0,187): d.rectangle([x,y,x+4,y+4],fill=ci('E1'))
add('PAPER',im)
# bản đồ nhỏ 120x90: 3px/ô
COL={'~':'W1','d':'D3','g':'G2','p':'D4','b':'B2','x':'B2','m':'D3','v':'M2','w':'W2','k':'K3','o':'G1','r':'W3','q':'G3'}
a=np.zeros((90,120),np.uint8)
for y in range(MH):
    for x in range(MW): a[y*3:y*3+3,x*3:x*3+3]=ci(COL[T[y][x]])
im=Image.fromarray(a);d=dr(im)
def mh(x,y,w,h,c): d.rectangle([x,y,x+w,y+h],fill=ci(c));d.line([x,y+h//2,x+w,y+h//2],fill=ci('R1'));d.rectangle([x,y+h,x+w,y+h+1],fill=ci('K1'))
mh(9,15,17,8,'R3');mh(84,14,23,9,'R3');mh(66,20,11,7,'S3')
for x,y in((8,22),(80,18)): pass
d.ellipse([74,12,83,20],fill=ci('F2'))
for s,x,y in OBJ:
    if s.startswith('BAMBOO'): d.rectangle([x*3/16-1,y*3/16-2,x*3/16+1,y*3/16],fill=ci('F1'))
add('MINIMAP',im)
# ------------------------------------------------ màn tiêu đề
a=np.zeros((192,256),np.uint8); bay=np.array([[0,8,2,10],[12,4,14,6],[3,11,1,9],[15,7,13,5]])/16.
Y,X=np.mgrid[0:192,0:256]; v=(Y/112.)**.9*7; a=np.clip((v+bay[Y%4,X%4]).astype(int),0,7)+I['T0']; a=a.astype(np.uint8)
sun=(X-182)**2+(Y-92)**2; a[sun<24**2]=ci('T7'); a[(sun<21**2)]=ci('S4')
for cy,cx,w in((30,50,40),(38,66,30),(52,200,46),(22,168,26),(64,30,34)):
    for k in range(4):
        hw=w-k*9 if k<3 else w-12; 
        if hw>0: a[cy-k,max(0,cx-hw+k*3):cx+hw]=ci('T4' if cy<45 else 'T6')
def ridge(base,amp,s,seed,c):
    r=np.random.RandomState(seed); p=r.rand(40)
    for x in range(256):
        f=x/s;i=int(f);t=f-i;t=t*t*(3-2*t); h=int(base-amp*(p[i]*(1-t)+p[i+1]*t)); a[h:114,x]=ci(c)
ridge(112,26,30,3,'T3');ridge(113,14,18,5,'T2');ridge(114,10,7,8,'F0')
a[112:]=ci('F1')
for y in range(112,192):      # ruộng lúa phối cảnh
    z=(y-108); 
    for x in range(256):
        wx=(x-150)/z*18
        bo=(abs((wx+400)%26)<26*.045*2) or (abs(((600/z)*5)%9)<.9)
        refl=(abs(x-182)<10+z*.35) and ((y*7+x//5)%5<3)
        if bo: c='F0'
        elif refl: c='T6' if (y+x//7)%3 else 'T7'
        else: c=['V0','F2','F1','V0'][(int(wx*3)+y)%4]
        a[y,x]=ci(c)
im=Image.fromarray(a);d=dr(im)
b=SPR; 
def paste(name,x,y,sil=None,scale=1):
    n,w,h,ox,oy,o=[s for s in SPR if s[0]==name][0]; q=np.frombuffer(bytes(BLOB[o:o+w*h]),np.uint8).reshape(h,w)
    q=q.repeat(scale,0).repeat(scale,1); g=arr(im).copy()
    for yy_ in range(q.shape[0]):
        for xx_ in range(q.shape[1]):
            if q[yy_,xx_] and 0<=y+yy_<192 and 0<=x+xx_<256: g[y+yy_,x+xx_]=ci(sil) if sil else q[yy_,xx_]
    return Image.fromarray(g)
im=paste('BAMBOO0',-12,70,scale=2);im=paste('BAMBOO1',8,96,scale=1);im=paste('BUFF0',92,133);im=paste('TI_L0',104,118);im=paste('CAU',214,52)
d=dr(im)
d.polygon([(112,66),(122,56),(132,66),(122,72)],fill=ci('E2'));d.line([122,56,122,72],fill=ci('Z1'));d.line([112,66,132,66],fill=ci('Z1'))   # diều
for k in range(41): d.point([122-k*.29,72+k*1.2],fill=ci('L0'))
FS='/usr/share/fonts/truetype/dejavu/DejaVuSerif-Bold.ttf'
f=ImageFont.truetype(FS,30); t='Làng Ven Đê'; d.fontmode='1'; w=d.textlength(t,font=f); tx=int(128-w/2)
for dx in range(-2,3):
    for dy in range(-2,4): d.text((tx+dx,2+dy),t,font=f,fill=ci('O0'))
d.text((tx,3),t,font=f,fill=ci('Z2'));d.text((tx,2),t,font=f,fill=ci('S4'))
f2=ImageFont.truetype(FS,12);t2='Red River Village';x2=int(128-d.textlength(t2,font=f2)/2)
for dx in(-1,0,1):
    for dy in(-1,0,1): d.text((x2+dx,39+dy),t2,font=f2,fill=ci('O0'))
d.text((x2,39),t2,font=f2,fill=ci('T7'))
add('TITLE',im)
# ------------------------------------------------ chữ
import re
src=open('src/game.c',encoding='utf8').read() if os.path.exists('src/game.c') else ''
al="aăâeêioôơuưyAĂÂEÊIOÔƠUƯY"; import unicodedata
chars=set(chr(c) for c in range(32,127))|set('đĐ–…·×“”’→←↑↓►▼●')|set(al)
for c in al:
    for t in '\u0300\u0301\u0303\u0309\u0323': chars.add(unicodedata.normalize('NFC',c+t))
chars=sorted(chars)
ft=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',11); G=[]
for c in chars:
    im=Image.new('1',(16,17),0);d=ImageDraw.Draw(im);d.fontmode='1';d.text((2 if c in 'vV' else 1,2),c,font=ft,fill=1)
    q=np.array(im); w=5 if c==' ' else max(3,round(ft.getlength(c)))
    G.append((ord(c),w,[int(sum(1<<x for x in range(16) if q[y,x])) for y in range(17)]))
# ------------------------------------------------ bảng màu theo mùa
def seas(g,f): 
    p=list(PAL)
    for i,c in enumerate(g.split()): p[I['G%d'%i]]=tuple(int(c[j:j+2],16) for j in(0,2,4))
    for i,c in enumerate(f.split()): p[I['F%d'%i]]=tuple(int(c[j:j+2],16) for j in(0,2,4))
    return p
SE=[PAL,seas('2f6330 418238 559c40 71b44a 9ccf60','173a22 245630 35753a 4d9442 78b552'),
    seas('6b6a2a 8c8835 a9a043 c4b654 dccf78','33401f 4f5c2a 6d7a34 8f9645 b5b45c'),
    seas('5a5c3a 74744a 8b8858 a39c69 bdb685','29382a 3b4e36 4f6542 6a7c52 8c976a')]
c15=lambda c:(c[0]>>3)|((c[1]>>3)<<5)|((c[2]>>3)<<10)
mo=len(BLOB);BLOB.extend(M.tobytes())
with open('build/gfx.h','w') as o:
    o.write('#pragma once\ntypedef struct{unsigned short w,h;short ox,oy;unsigned off;}Spr;\nextern const unsigned char gfx_bin[];\nenum{%s,SPR_N};\n'%','.join('SP_'+s[0] for s in SPR))
    o.write('static const Spr sprs[]={%s};\n'%','.join('{%d,%d,%d,%d,%d}'%s[1:] for s in SPR))
    o.write('#define MAPW %d\n#define MAPH %d\n#define MAP_OFF %d\n'%(MW,MH,mo))
    o.write('static const unsigned char solid0[MAPH][MAPW]={%s};\n'%','.join('{'+','.join(map(str,r))+'}' for r in SOL))
    o.write('static const char tiles[MAPH][MAPW+1]={%s};\n'%','.join('"'+''.join(r)+'"' for r in T))
    o.write('static const struct{short s,x,y;}objs[]={%s};\n#define NOBJ %d\n'%(','.join('{SP_%s,%d,%d}'%q for q in sorted(OBJ,key=lambda q:q[2])),len(OBJ)))
    o.write('static const unsigned short pals[4][256]={%s};\n'%','.join('{'+','.join(str(c15(c)) for c in p)+'}' for p in SE))
    for k,v in I.items(): o.write('#define C_%s %d\n'%(k,v))
    o.write('typedef struct{unsigned short cp;unsigned char w;unsigned short r[17];}Glyph;\nstatic const Glyph font[]={%s};\n#define NGLYPH %d\n'%(','.join('{%d,%d,{%s}}'%(a,w,','.join(map(str,r))) for a,w,r in G),len(G)))
open('build/gfx.bin','wb').write(BLOB)
print('palette',len(PAL),'sprites',len(SPR),'blob',len(BLOB),'missing',[c for c in set(src) if ord(c)>126 and c not in chars])
if len(sys.argv)>1:   # ảnh xem trước
    P=[v for c in PAL for v in c]
    a=M.copy()
    S={s[0]:s for s in SPR}
    for s,x,y in sorted(OBJ+[('STALL%d'%(i+1),q[0],q[1]) for i,q in enumerate(STALLS)]+[('HERO_D0',120,160),('CHIEF_D0',500,160),('BACA_D0',370,180),('BUFF0',250,300)],key=lambda q:q[2]):
        n,w,h,ox,oy,o=S[s]; q=np.frombuffer(bytes(BLOB[o:o+w*h]),np.uint8).reshape(h,w)
        for yy_ in range(h):
            for xx_ in range(w):
                Y_,X_=y-oy+yy_,x-ox+xx_
                if q[yy_,xx_] and 0<=Y_<H and 0<=X_<W:a[Y_,X_]=q[yy_,xx_]
    im=Image.fromarray(a);im.putpalette(P);im=im.convert('RGB');im.resize((1280,960),0).save('build/map.png')
    sh=Image.new('RGB',(512,400),(110,140,90));x=y=0;rh=0
    for n,w,h,ox,oy,o in SPR:
        if w>60:continue
        q=Image.frombytes('L',(w,h),bytes(BLOB[o:o+w*h]));mk=q.point(lambda v:255 if v else 0);q.putpalette(P)
        if x+w>510:x=0;y+=rh+2;rh=0
        sh.paste(q.convert('RGB'),(x,y),mk);x+=w+2;rh=max(rh,h)
    sh.resize((1536,1200),0).save('build/sheet.png')
    for n in('TITLE','PAPER'):
        s=S[n];q=Image.frombytes('L',(256,192),bytes(BLOB[s[5]:s[5]+256*192]));q.putpalette(P);q.convert('RGB').resize((768,576),0).save(f'build/{n}.png')
