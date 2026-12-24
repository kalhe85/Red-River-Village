# Vẽ toàn bộ hình ảnh của game -> build/gfx.h, build/gfx.bin
import numpy as np, random, math, sys, os
from PIL import Image, ImageDraw, ImageFont
random.seed(7); rng=np.random.RandomState(7)
# GAME: bộ hình cho game nào. 'lang' là Làng Ven Đê (mặc định), 'tan' là Trường Mây (tools/zones_tan.py). Kết quả ghi vào OUT.
GAME=os.environ.get('GAME','lang'); OUT='build' if GAME=='lang' else 'build/'+GAME; os.makedirs(OUT,exist_ok=True)
PAL=[(255,0,255)]; IDX={}
def ramp(n,cols):
    for i,c in enumerate(cols):
        IDX[n+str(i)]=len(PAL); PAL.append(tuple(int(c[j:j+2],16) for j in(0,2,4)))
ramp('G','3a6a2a 4f8a32 69aa3e 88c64c abdc64'.split())      # cỏ (đổi theo mùa)
ramp('F','1f3f24 2f5c2e 437c38 5f9c45 86bd58'.split())      # lá cây, tre
ramp('W','28567a 33719a 448fb5 7cbfd8'.split())             # nước
ramp('Y','4486ad 56a1c4 8ccbe0 56a1c4'.split())             # nước lấp lánh (xoay màu)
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
ramp('O',['20161a','000000','2c2433'])          # viền, đen, tóc đen
ramp('Z',['ffffff','ffd84a','e8a020'])
ramp('Q',['fff4c0','ffd86a','e4f27a','d6e4ff'])                 # ánh sáng ban đêm: đèn, trăng, đom đóm (đêm không bị tối đi)
if GAME=='tan':
    ramp('X','93abc6 b4c8dc d3e0ee ecf2f8'.split())             # mây, sương núi
    ramp('H','1d5454 2c837a 52b3a0 98dcc8'.split())             # ngọc, dấu phép
    ramp('J','454f5c 616e7c 8290a0 a7b3bf'.split())             # đá núi
# viền màu (kiểu tranh điểm ảnh ấm): viền đen O0 của hình đổi thành màu sẫm của chính mảng màu bên cạnh,
# sẫm hơn màu tối nhất của dải, ngả tím xanh một chút cho mềm
import colorsys
OUTC={}
for _l in sorted({k[0] for k in IDX if k[0] not in 'OQTYZ'}):
    _r,_g,_b=PAL[IDX[_l+'0']]; _h,_lv,_s=colorsys.rgb_to_hls(_r/255,_g/255,_b/255)
    _h=(_h+(0.72-_h)*0.18)%1; _lv=max(0.07,_lv*0.5); _s=min(1,_s*0.9+0.08)
    _c=tuple(int(v*255) for v in colorsys.hls_to_rgb(_h,_lv,_s)); IDX[_l+'o']=len(PAL); PAL.append(_c)
    for _k in [k for k in IDX if k[0]==_l and k[1:].isdigit()]: OUTC[IDX[_k]]=IDX[_l+'o']
for _k in('Z0','Z1','Z2'): OUTC[IDX[_k]]=IDX['So']
OUTLUT=np.arange(256,dtype=np.uint8)
for _a,_b in OUTC.items(): OUTLUT[_a]=_b
NOCOLOUT=('MINI_','TITLE','PAPER','CURSOR','ICON')
def colout(a):
    o=IDX['O0']; m=a==o
    if not m.any(): return a
    cand=np.zeros_like(a)
    for sh,ax in((1,0),(-1,0),(1,1),(-1,1)):
        n=np.roll(a,sh,ax)
        if ax==0: (n[:1] if sh==1 else n[-1:])[:]=0
        else: (n[:,:1] if sh==1 else n[:,-1:])[:]=0
        ok=(cand==0)&(n!=0)&(n!=o)&(OUTLUT[n]!=n)
        cand[ok]=n[ok]
    r=a.copy(); w=m&(cand!=0); r[w]=OUTLUT[cand[w]]; return r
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
    if not name.startswith(NOCOLOUT): a=colout(a)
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
def darker(a,ys,x0,x1,steps=1):
    """bóng mái hắt xuống tường: đổi từng điểm sang màu tối hơn cùng dải"""
    inv={v:k for k,v in IDX.items() if len(k)==2 and k[1].isdigit()}
    for y in ys:
        if not 0<=y<a.shape[0]: continue
        for x in range(max(0,x0),min(a.shape[1],x1+1)):
            k=inv.get(int(a[y,x]))
            if k and k[0] not in 'QTYZ': a[y,x]=IDX[k[0]+str(max(0,int(k[1])-steps))]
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
def clumps(im,cx,cy,rx,ry,n,rmin=6,rmax=9,cols=('F0','F1','F2','F3','F4'),sq=.85):
    """tán lá từng cụm tròn rõ khối (kiểu tranh điểm ảnh nông trại): mỗi cụm viền sẫm, thân vừa, sáng ở trên trái; cụm dưới che cụm trên"""
    d=dr(im); pts=[]
    for _ in range(n):
        a=random.random()*6.283; q=math.sqrt(random.random())
        pts.append((cx+q*rx*math.cos(a),cy+q*ry*math.sin(a),random.uniform(rmin,rmax)))
    pts.sort(key=lambda p:p[1])
    for x,y,r in pts:
        low=(y-cy)/max(1,ry)
        e=lambda k,dx=0,dy=0:[x+dx-r*k,y+dy-r*k*sq,x+dx+r*k,y+dy+r*k*sq]
        d.ellipse(e(1.0,0,1),fill=ci(cols[0]))
        d.ellipse(e(.92),fill=ci(cols[1]))
        d.ellipse(e(.72,-.6,-.8),fill=ci(cols[2]))
        if low<.55:
            d.ellipse(e(.38,-r*.32,-r*.36),fill=ci(cols[3]))
            for _ in range(2): d.point([x-r*.4+random.uniform(-1.5,1.5),y-r*.5*sq+random.uniform(-1,1)],fill=ci(cols[4]))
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
            if x<x0+ins+3 or x>x1-ins-3: k-=1
            a[y,x]=ci('R%d'%max(0,min(4,k)))
    darker(a,range(y1+1,y1+4),x0+2,x1-2); darker(a,[y1+1],x0+2,x1-2)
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
# các cấp nhà của mình: 0 nhà tranh vách đất, 1 nhà ngói ba gian (HOUSE), 2 nhà ngói năm gian, 3 nhà gỗ lim hai tầng mái
def thatch(im,x0,y0,x1,y1,inset):
    a=arr(im).copy()
    for y in range(y0,y1+1):
        t=(y-y0)/(y1-y0); ins=int(inset*(1-t)**1.1)
        for x in range(x0+ins,x1-ins+1):
            ry=(y-y0)%6; wav=int(1.2*math.sin(x*.55+(y-y0)//6*1.7))
            k=2+((x*7+y*3)%5==0)-((x*3+y*5)%7==0)+(1 if t<.2 else 0)-(1 if t>.85 else 0)
            if ry+wav<=0: k+=1
            if ry+wav>=5: k-=2
            elif ry+wav==4: k-=1
            if x<x0+ins+3 or x>x1-ins-3: k-=1
            a[y,x]=ci('S%d'%max(0,min(4,k)))
    darker(a,range(y1+1,y1+5),x0+3,x1-3); darker(a,[y1+1,y1+2],x0+3,x1-3)
    im=Image.fromarray(a);d=dr(im);d.line([x0+inset,y0,x1-inset,y0],fill=ci('S0'));d.line([x0,y1,x1,y1],fill=ci('S0'))
    for x in range(x0+2,x1,4): d.line([x,y1,x+1,y1+2],fill=ci('S1'))
    return im
im=new(116,78);d=dr(im)
d.rectangle([10,42,105,75],fill=ci('D2'))
for y in range(44,75,3):
    for x in range(11+(y%2)*2,105,5): d.point([x,y],fill=ci('D1' if (x+y)%3 else 'D3'))
for x in(10,56,102): d.rectangle([x,42,x+3,75],fill=ci('K1'))
d.rectangle([48,52,63,75],fill=ci('K1'));d.rectangle([49,53,62,75],fill=ci('O1'));d.rectangle([49,53,55,75],fill=ci('K2'))
for a in(22,76): d.rectangle([a,52,a+16,63],fill=ci('O1'));[d.line([x,52,x,63],fill=ci('K3')) for x in range(a+2,a+16,3)]
im=thatch(im,0,10,115,46,16); im=outline(im); add('HOUSE0',im,58,76)
im=new(116,78);d=dr(im)
d.rectangle([6,40,109,74],fill=ci('L1'));d.rectangle([6,40,109,45],fill=ci('L0'))
d.rectangle([2,71,113,77],fill=ci('B1'));d.line([2,71,113,71],fill=ci('B3'));[d.line([x,72,x,77],fill=ci('B0')) for x in range(4,113,8)]
for x in(6,26,46,66,86,106): d.rectangle([x,40,x+3,70],fill=ci('K2'));d.line([x,40,x,70],fill=ci('K3'))
for a in(10,30,70,90):
    d.rectangle([a,48,a+15,70],fill=ci('K1'));[d.rectangle([a+1+i*5,49,a+4+i*5,69],fill=ci('K3')) for i in range(3)]
d.rectangle([50,46,65,70],fill=ci('E1'));d.rectangle([51,47,57,69],fill=ci('E2'));d.rectangle([58,47,64,69],fill=ci('E2'));d.rectangle([53,55,55,58],fill=ci('Z1'));d.rectangle([60,55,62,58],fill=ci('Z1'))
for x in(47,67): d.rectangle([x,47,x+1,66],fill=ci('E1'));[d.point([x,y],fill=ci('Z1')) for y in(50,55,60)]
im=roof(im,0,6,115,40,12,curl=6); im=outline(im); add('HOUSE2',im,58,76)
im=new(116,78);d=dr(im)
d.rectangle([6,44,109,74],fill=ci('K1'))
for a in range(8,108,16):
    d.rectangle([a,47,a+13,70],fill=ci('K2'));d.rectangle([a+2,49,a+11,57],fill=ci('K0'));d.rectangle([a+2,60,a+11,68],fill=ci('K0'))
    d.ellipse([a+4,50,a+9,55],outline=ci('K3'));d.line([a+3,64,a+10,64],fill=ci('K3'))
d.rectangle([2,71,113,77],fill=ci('A2'));d.line([2,71,113,71],fill=ci('A4'))
d.rectangle([48,47,67,70],fill=ci('E0'));d.rectangle([50,49,65,70],fill=ci('E1'));d.line([57,49,57,70],fill=ci('O1'));[d.point([x,58],fill=ci('Z1')) for x in(55,59)]
d.rectangle([42,40,73,44],fill=ci('E1'));d.rectangle([44,41,71,43],fill=ci('Z1'))
im=roof(im,4,26,111,44,10,curl=5)
im=roof(im,14,4,101,24,14,curl=7)
d=dr(im);d.rectangle([20,24,95,27],fill=ci('K0'));[d.rectangle([x,24,x+2,27],fill=ci('Z2')) for x in range(22,94,8)]
im=outline(im); add('HOUSE3',im,58,76)
# sân trước nhà tranh: đất nện thay sân gạch
a=np.zeros((48,128),np.uint8)
for y in range(48):
    for x in range(128):
        v=(x*37+y*91+(x*y)%13)%17; a[y,x]=ci('D3' if v<9 else 'D2' if v<14 else 'D4')
add('YARD0',Image.fromarray(a))
# trong nhà: nền đất nện, vách đất (nhà tranh); vách gỗ lim (nhà gỗ); tranh Đông Hồ, câu đối, hoành phi
a=np.zeros((128,224),np.uint8)
for y in range(128):
    for x in range(224):
        v=(x*53+y*29+(x//7)*(y//5))%19; a[y,x]=ci('D2' if v<11 else 'D1' if v<15 else 'D3')
add('FLOOR0',Image.fromarray(a))
im=new(256,48);d=dr(im);d.rectangle([0,0,255,47],fill=ci('D2'))
for y in range(2,46,3):
    for x in range((y%2)*3,256,6): d.point([x,y],fill=ci('D1'));d.point([x+2,y+1],fill=ci('D3'))
for x in(0,88,168,252): d.rectangle([x,0,x+3,47],fill=ci('K1'))
d.rectangle([0,0,255,4],fill=ci('K1'));d.rectangle([0,40,255,47],fill=ci('D1'))
add('WALL0',im)
im=new(256,48);d=dr(im);d.rectangle([0,0,255,47],fill=ci('K1'))
for a0 in range(4,252,24): d.rectangle([a0,8,a0+19,38],fill=ci('K2'));d.rectangle([a0+3,11,a0+16,35],fill=ci('K0'));d.ellipse([a0+6,17,a0+13,28],outline=ci('K3'))
for x in(0,88,168,252): d.rectangle([x,0,x+3,47],fill=ci('K0'));d.line([x+1,0,x+1,47],fill=ci('Z2'))
d.rectangle([0,0,255,5],fill=ci('K0'));d.line([0,5,255,5],fill=ci('Z2'));d.rectangle([0,41,255,47],fill=ci('K0'))
add('WALL3',im)
def dongho(kind):
    im=new(18,22);d=dr(im);d.rectangle([0,0,17,21],fill=ci('L2'));d.rectangle([1,1,16,20],fill=ci('L3'))
    if kind==0:   # tranh lợn
        d.ellipse([3,9,15,17],fill=ci('A0'));d.ellipse([2,10,6,14],fill=ci('A0'));d.arc([5,10,13,16],200,340,fill=ci('L3'));d.line([5,17,5,19],fill=ci('A0'));d.line([13,17,13,19],fill=ci('A0'))
        d.line([9,3,9,8],fill=ci('F2'));d.ellipse([6,2,12,6],fill=ci('V1'))
    else:         # tranh gà
        d.ellipse([4,8,13,16],fill=ci('E2'));d.ellipse([10,4,15,9],fill=ci('E2'));d.polygon([(4,10),(1,4),(6,8)],fill=ci('U2'));d.rectangle([12,2,14,4],fill=ci('E1'));d.point([16,6],fill=ci('Z2'))
        d.line([8,16,8,19],fill=ci('Z2'));d.line([11,16,11,19],fill=ci('Z2'))
    return outline(im)
add('TRANH0',dongho(0),9,21);add('TRANH1',dongho(1),9,21)
im=new(5,34);d=dr(im);d.rectangle([0,0,4,33],fill=ci('E1'));[d.rectangle([1,y,3,y+3],fill=ci('Z1')) for y in range(3,31,7)];add('CAUDOI',outline(im),2,33)
im=new(52,12);d=dr(im);d.rectangle([0,0,51,11],fill=ci('O1'));d.rectangle([1,1,50,10],fill=ci('E0'));[d.rectangle([x,3,x+5,8],fill=ci('Z1')) for x in(9,20,31,42)];add('HOANHPHI',outline(im),26,11)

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
im=outline(im); add('DINH',im,84,94)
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
im=outline(Image.fromarray(a)); add('SHOP',im,38,60)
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
clumps(im,46,38,34,26,34,7,11); d=dr(im)
for x in(20,28,64,72,56): d.line([x,56,x,random.randrange(66,78)],fill=ci('K2'))
add('BANYAN',outline(im,'F0'),46,96)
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
# ------------------------------------------------ nhân vật
# Tỉ lệ kiểu tranh điểm ảnh nông trại: đầu to (12 dòng), mắt, má hồng, tay buông hai bên, cao 25-26 điểm.
# O viền, H nón (h bóng nón), B tóc (b tóc tối), K khăn, S da (s da tối), E mắt, Q má hồng, C áo (c áo tối), P quần (p quần tối)
HEAD_HAT='''
.......OO.......
......OHHO......
.....OHHHhO.....
....OHHHHHhO....
...OHHHHHHHhO...
..OHHHHHHHHHhO..
.OHHHHHHHHHHHhO.
OOhhhhhhhhhhhhOO
..OBSSSSSSSSbO..
..OSSESSSSESsO..
..OSSESSSSESsO..
..OSQSSSSSSQsO..
...OSSSssSSsO...
....OOssssOO....
'''.strip('\n').split('\n')
HEAD_HAIR='''
................
.....OOOOOO.....
....OBBBBBbO....
...OBBBBBBBbO...
..OBBBBBBBBBbO..
..OBBBBBBBBbbO..
..OBSSBBBBSSbO..
..OBSSSSSSSSbO..
..OSSESSSSESsO..
..OSSESSSSESsO..
..OSQSSSSSSQsO..
...OSSSssSSsO...
....OOssssOO....
'''.strip('\n').split('\n')
BACK_HAT=HEAD_HAT[:8]+['..OBBBBBBBBBbO..']*4+['...OBBBBBBbbO...','....OOssssOO....']
BACK_HAIR=HEAD_HAIR[:6]+['..OBBBBBBBBBbO..']*4+['...OBBBBBBbbO...','....OOssssOO....']
BODY='''
...OCCCSSCCcO...
..OCCCCCCCCCcO..
..OCOCCCCCCOcO..
..OCOCCCCCCOcO..
..OSOCCCCCcOSO..
...OOcCCCccOO...
....OPPPPPpO....
'''.strip('\n').split('\n')
SIDE_HAT=HEAD_HAT[:8]+'''
....OSSSSSBBO...
....OESSSSBBO...
....OESSSSBbO...
....OSQSSsBbO...
.....OSSSssO....
......OOssO.....
'''.strip('\n').split('\n')
SIDE_HAIR='''
................
.....OOOOOO.....
....OBBBBBBO....
...OBBBBBBBbO...
...OBBBBBBBBbO..
...OSBBBBBBBbO..
..OSSSSBBBBBbO..
..OSSSSSBBBbO...
..OSESSSSBBbO...
..OSESSSSSBbO...
..OSSQSSSSSsO...
...OSSSSSssO....
....OOsssOO.....
'''.strip('\n').split('\n')
SBODY='''
.....OCCCCcO....
....OCCCCCcO....
....OCCcCCcO....
....OCCcCCcO....
....OCSSCccO....
.....OCCCcO.....
.....OPPPpO.....
'''.strip('\n').split('\n')
LF=[['....OPPOOPpO....','....OPPOOPpO....','....OSSOOSSO....','.....OO..OO.....'],
    ['....OPPOOPpO....','....OSSOOPpO....','.....OO.OSSO....','.........OO.....'],
    ['....OPPOOPpO....','....OPPOOSSO....','....OSSO.OO.....','.....OO.........']]
LS=[['.....OPPPpO.....','.....OPPPpO.....','.....OSSSsO.....','......OOOO......'],
    ['....OPPPPPpO....','...OPPOOOPpO....','...OSSO..OSSO...','....OO....OO....'],
    ['.....OPPPpO.....','.....OPPpO......','.....OSSSO......','......OOO.......']]
def setc(r,y,xs,c): r[y]=''.join(c if i in xs else ch for i,ch in enumerate(r[y]))
def person(name,hat=None,hair='O0',cl=('C1','C0'),pt=('A0','O0'),skin=('N2','N1'),kerchief=None,braid=0):
    hair='O2' if hair=='O0' else hair; kerchief='O2' if kerchief=='O0' else kerchief
    hb={'O2':'O2','A4':'A3','A5':'A4','A1':'A0','C0':'C0','N2':'N1'}.get(hair,hair)
    m=dict(O='O0',S=skin[0],s=skin[1],Q='E3',E='O1',B=hair,b=hb,K=kerchief or hair,C=cl[0],c=cl[1],P=pt[0],p=pt[1],H='S3',h='S1')
    for dn,head,body,l in(('D',HEAD_HAT if hat else HEAD_HAIR,BODY,LF),('U',BACK_HAT if hat else BACK_HAIR,BODY,LF),('L',SIDE_HAT if hat else SIDE_HAIR,SBODY,LS)):
        hh=list(head); bb=list(body)
        if dn=='U': bb=[r.replace('SS','CC') if i==0 else r for i,r in enumerate(bb)]
        if kerchief and not hat:   # khăn vấn quanh đầu
            for y in range(1,5): hh[y]=hh[y].replace('B','K').replace('b','K')
        if braid:   # tóc dài tết bím
            if dn=='D': [setc(hh,y,(2,13),'B') for y in(8,9,10)]
            if dn=='U': [setc(bb,y,(7,8),'b') for y in(0,1,2,3)]
            if dn=='L': [setc(hh,y,(12,),'B') for y in(9,10,11)]
        rows_=hh+bb
        for f in range(3):
            g=rows_+l[f]; add(f'{name}_{dn}{f}',rows('\n'.join(g),m),8,len(g)-1)
person('HERO',hat=1)
person('HEROF',hat=1,hair='C0',cl=('P2','P1'),pt=('A0','O0'),braid=1)   # nhân vật chính là bạn nữ: áo hồng, tóc tết
person('CHIEF',hair='A4',cl=('U1','U0'),pt=('L2','L0'),kerchief='A0')
person('BACA',hair='A1',cl=('P1','P0'),pt=('O0','O1'),kerchief='K1')
person('LUA',hat=1,hair='O0',cl=('V1','V0'),pt=('A0','O0'))
person('CUDO',hair='A5',cl=('L2','L0'),pt=('L1','L0'),kerchief='O0')
person('TI',hair='O0',cl=('E2','E1'),pt=('U2','U1'))
person('SU',hair='N2',kerchief='N2',cl=('C2','C1'),pt=('C1','C0'))          # sư cô: đầu cạo, áo nâu sồng
person('BAY',hat=1,cl=('U1','U0'),pt=('A2','A1'),skin=('N1','N0'))         # ông lái đò
person('MAN',hat=1,cl=('K3','K2'),pt=('A0','O0'))                          # chị Mận
person('THIET',hair='O0',cl=('A1','A0'),pt=('C1','C0'),skin=('N1','N0'))   # bác thợ rèn
person('MIT',hair='O0',kerchief='E2',cl=('Z1','Z2'),pt=('P1','P0'))        # bé Mít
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
# mèo mướp (thú cưng nếu chọn mèo)
for f in(0,1):
    im=new(18,16);d=dr(im)
    d.ellipse([5,6,15,14],fill=ci('K3'));d.ellipse([1,2,10,10],fill=ci('K3'));d.polygon([(2,4),(2,0),(5,3)],fill=ci('K2'));d.polygon([(7,3),(9,0),(9,4)],fill=ci('K2'))
    for x in(7,10,13): d.line([x,7,x-1,11],fill=ci('K1'))
    d.line([3,4,5,5],fill=ci('K1'));d.point([3,6],fill=ci('V2'));d.point([7,6],fill=ci('V2'));d.point([5,8],fill=ci('E3'))
    d.ellipse([5,11,8,15],fill=ci('L2'));d.ellipse([10,11,13,15],fill=ci('L2'))
    d.line([15,12,17,6 if f else 9],fill=ci('K2'),width=2)
    add('CAT%d'%f,outline(im),9,15)
# vịt (trắng, mỏ cam), vịt bơi, lợn ỉ (lợn con, lợn lớn)
for f in(0,1):
    im=new(13,11);d=dr(im)
    d.ellipse([3,3,12,9],fill=ci('L2'));d.ellipse([4,3,11,6],fill=ci('L3'));d.ellipse([1,0,6,5],fill=ci('L3'));d.rectangle([0,2,1,3],fill=ci('Z2'));d.point([3,1],fill=ci('O1'))
    d.line([6+f,9,6+f,10],fill=ci('Z2'));d.line([9-f,9,9-f,10],fill=ci('Z2'));d.line([10,5,12,4],fill=ci('L1'))
    add('VIT%d'%f,outline(im),6,10)
im=new(13,9);d=dr(im);d.ellipse([3,3,12,8],fill=ci('L2'));d.ellipse([4,3,11,6],fill=ci('L3'));d.ellipse([1,0,6,5],fill=ci('L3'));d.rectangle([0,2,1,3],fill=ci('Z2'));d.point([3,1],fill=ci('O1'))
add('VITS',outline(im),6,7)
def pig(w,h,f):
    im=new(w,h);d=dr(im);b=h-3
    for i,x in enumerate((3,5,w-6,w-4)): d.rectangle([x,b-1,x+1,h-1-((i+f)%2 if f else 0)],fill=ci('A0'))
    d.ellipse([2,1,w-1,b+1],fill=ci('A1'));d.ellipse([4,1,w-3,b-3],fill=ci('A2'));d.chord([4,b-4,w-3,b+2],0,180,fill=ci('A0'))   # bụng ỉ
    d.ellipse([0,2,6,b-1],fill=ci('A1'));d.ellipse([0,b-5,3,b-2],fill=ci('N1'));d.point([1,b-4],fill=ci('O1'));d.point([3,3],fill=ci('O1'));d.polygon([(3,1),(6,0),(6,3)],fill=ci('A0'))
    d.line([w-1,3,w,2],fill=ci('A1'));return outline(im)
for f in(0,1): add('LONC%d'%f,pig(14,10,f),7,9); add('LON%d'%f,pig(22,15,f),11,14)
# chuồng gà, chuồng vịt (mái rạ, vách tre), chuồng lợn (tường gạch, mái ngói); bản cũ hỏng của bà để lại
def shed(w,h,roofh,kind,broken):
    im=new(w,h);d=dr(im);wt=roofh-3
    if kind=='LON':
        d.rectangle([1,wt,w-2,h-2],fill=ci('B1'));[d.line([1,y,w-2,y],fill=ci('B0')) for y in range(wt+3,h-2,4)]
        [d.line([x+(y//4%2)*3,y,x+(y//4%2)*3,y+3],fill=ci('B0')) for y in range(wt,h-2,4) for x in range(3,w-2,6)]
        d.rectangle([w//2-4,h-12,w//2+4,h-2],fill=ci('O1'));d.rectangle([w//2-4,h-12,w//2+4,h-11],fill=ci('B3'))
        rc=('R1','R2','R3','R4')
    else:
        d.rectangle([2,wt,w-3,h-2],fill=ci('K2'));[d.line([x,wt,x,h-2],fill=ci('K1')) for x in range(3,w-3,3)]
        d.rectangle([w//2-3,h-10,w//2+3,h-2],fill=ci('O1'));d.line([w//2-3,h-10,w//2+3,h-10],fill=ci('K3'))
        if kind=='GA': d.line([2,h-1,2,h+2],fill=ci('K1'))
        rc=('S0','S1','S2','S3')
    pts=[(0,roofh),(w//2,0),(w-1,roofh)]
    d.polygon(pts,fill=ci(rc[1]));d.polygon([(3,roofh-1),(w//2,2),(w//2,roofh-1)],fill=ci(rc[2]))
    for y in range(3,roofh,3): d.line([w//2-y*w//(2*roofh),y,w//2+y*w//(2*roofh),y],fill=ci(rc[0]))
    d.line([0,roofh,w-1,roofh],fill=ci(rc[0]))
    if broken:
        d.polygon([(w//2-2,3),(w//2+7,roofh-2),(w//2+1,roofh-2)],fill=0)
        d.line([w//2+1,roofh-2,w//2+9,4],fill=ci('K1'))
        for x in range(4,w-4,7): d.rectangle([x,wt+3,x+1,h-6],fill=ci('O1'))
        d.line([3,h-3,w-6,wt+4],fill=ci('K1'))
    return outline(im)
for k,(w,h,r) in{'GA':(36,34,18),'VIT':(34,28,15),'LON':(36,30,14)}.items():
    add('SHED_'+k,shed(w,h,r,k,0),w//2,h-1); add('SHED_'+k+'_OLD',shed(w,h,r,k,1),w//2,h-1)
im=new(16,9);d=dr(im);d.polygon([(0,1),(15,1),(13,8),(2,8)],fill=ci('K2'));d.rectangle([2,2,13,4],fill=ci('K0'));d.line([0,1,15,1],fill=ci('K4'));add('TROUGH',outline(im),8,8)
im=new(16,9);d=dr(im);d.polygon([(0,1),(15,1),(13,8),(2,8)],fill=ci('K2'));d.rectangle([2,2,13,4],fill=ci('S2'));[d.point([x,3],fill=ci('S4')) for x in(4,7,10,12)];d.line([0,1,15,1],fill=ci('K4'));add('TROUGH_F',outline(im),8,8)
im=new(12,8);d=dr(im);d.chord([0,2,11,9],180,360,fill=ci('S1'));d.chord([0,0,11,10],0,180,fill=ci('S2'));d.ellipse([2,1,6,6],fill=ci('L3'));d.ellipse([6,0,10,5],fill=ci('L2'));add('NEST',outline(im),6,7)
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
# ---- cây mới (0.2): lạc, bí đỏ, mướp, dưa hấu, mồng tơi, bầu, dưa chuột, ớt, cải, bắp cải, hành lá, khoai tây, cà chua
def leaves(d,pts,cols,r=2):
    for i,(x,y) in enumerate(pts): d.ellipse([x-r,y-r+1,x+r,y+r-1],fill=ci(cols[i%len(cols)])); d.point([x,y-1],fill=ci('V3'))
def lac(d,s,h):
    if s==0: return sprout(d,h)
    n=[0,5,10,13][s]
    for i in range(n):
        a=i*2.4;q=[0,3,5,6][s]*math.sqrt((i+1)/n);x=9+q*math.cos(a);y=h-5+q*math.sin(a)*.5-([0,1,2,2][s])
        for dx,dy in((-1,0),(1,0),(0,-1),(0,1)): d.point([x+dx,y+dy],fill=ci(['F3','V1','F2'][i%3]))
    if s>=2: [d.point([x,y],fill=ci('Z1')) for x,y in((5,h-7),(12,h-8),(9,h-9))]
    if s==3: [(d.ellipse([x,y,x+3,y+2],fill=ci('L1')),d.point([x+1,y+1],fill=ci('D3'))) for x,y in((3,h-3),(8,h-2),(12,h-3))]
crop('LAC',lac)
def vine(d,s,h,fruit):
    if s==0: return sprout(d,h)
    n=[0,3,6,8][s];pts=[(9+((i*5)%11)-5,h-3-(i*3)%7) for i in range(n)]
    d.line([4,h-3,14,h-5],fill=ci('V0'))
    for x,y in pts: d.ellipse([x-3,y-2,x+3,y+2],fill=ci('F3'));d.ellipse([x-2,y-2,x,y],fill=ci('F4'));d.line([x,y,x,y+2],fill=ci('V0'))
    if s==2: [ (d.ellipse([x-1,y-1,x+1,y+1],fill=ci('Z1')),d.point([x,y],fill=ci('Z2'))) for x,y in((6,h-9),(13,h-7))]
    if s==3: fruit(d,h)
def f_bido(d,h): d.ellipse([3,h-9,14,h-1],fill=ci('Z2'));[d.line([x,h-8,x,h-2],fill=ci('T5')) for x in(6,9,12)];d.line([8,h-11,9,h-9],fill=ci('F1'),width=2);d.point([5,h-7],fill=ci('S4'))
def f_duahau(d,h): d.ellipse([2,h-9,15,h-1],fill=ci('F2'));[d.arc([2+k,h-9,15-k,h-1],250,290,fill=ci('V1')) for k in(0,3)];[d.line([x,h-8,x+1,h-2],fill=ci('F4')) for x in(5,9,12)];d.point([6,h-7],fill=ci('V3'))
crop('BIDO',lambda d,s,h:vine(d,s,h,f_bido))
crop('DUAHAU',lambda d,s,h:vine(d,s,h,f_duahau))
def trellis(d,s,h,flower,fruit,big=0):
    if s==0: return sprout(d,h)
    for x in(2,15): d.line([x,h-1,x,h-22],fill=ci('K3'))
    d.line([1,h-21,16,h-21],fill=ci('S2'));d.line([1,h-14,16,h-14],fill=ci('S1'))
    H_=[0,8,18,20][s]
    for i in range(H_//2):
        y=h-2-i*2;x=9+int(3*math.sin(i*1.3))
        if i%2==0: d.ellipse([x-2,y-2,x+2,y+1],fill=ci(['F3','F2','V1'][i%3]));d.point([x-1,y-1],fill=ci('F4'))
        else: d.point([x,y],fill=ci('V0'))
    if s>=2: [(d.ellipse([x-1,y-1,x+1,y+1],fill=ci(flower)),d.point([x,y],fill=ci('Z2'))) for x,y in((5,h-18),(13,h-15),(7,h-11))]
    if s==3: fruit(d,h)
def f_muop(d,h): [(d.line([x,h-19,x,h-19+L],fill=ci('V1'),width=2),d.line([x+1,h-18,x+1,h-20+L],fill=ci('V0'))) for x,L in((5,11),(11,13))]
def f_bau(d,h): [(d.ellipse([x-2,h-19,x+2,h-14],fill=ci('V3')),d.ellipse([x-3,h-15,x+3,h-7],fill=ci('V3')),d.arc([x-3,h-15,x+3,h-7],0,140,fill=ci('V2'))) for x in(6,12)]
def f_duachuot(d,h): [(d.rounded_rectangle([x-1,y,x+2,y+6],1,fill=ci('F3')),d.point([x,y+2],fill=ci('V3')),d.point([x+1,y+4],fill=ci('V2'))) for x,y in((5,h-17),(11,h-13),(8,h-9))]
crop('MUOP',lambda d,s,h:trellis(d,s,h,'Z1',f_muop),26)
crop('BAU',lambda d,s,h:trellis(d,s,h,'L3',f_bau),26)
crop('DUACHUOT',lambda d,s,h:trellis(d,s,h,'Z1',f_duachuot),26)
def mongtoi(d,s,h):
    if s==0: return sprout(d,h)
    H_=[0,7,13,17][s];d.line([9,h-1,9,h-1-H_],fill=ci('K3'))
    for i in range(H_//3+1):
        y=h-3-i*3;x=9+(4 if i%2 else -4); d.line([9,y+1,x,y],fill=ci('P0'));d.ellipse([x-3,y-3,x+3,y+2],fill=ci('F2'));d.ellipse([x-2,y-2,x,y],fill=ci('F3'))
    if s==3: [d.point([x,y],fill=ci('P1')) for x,y in((6,h-14),(12,h-11),(7,h-8))]
crop('MONGTOI',mongtoi)
def bush(d,s,h,fruit,flower='L3',H=(0,6,11,13)):
    if s==0: return sprout(d,h)
    H_=H[s];d.line([9,h-1,9,h-1-H_],fill=ci('V0'),width=2)
    for i in range([0,4,8,10][s]):
        y=h-3-i*H_//9;x=9+(-1)**i*(3+i%3);d.ellipse([x-2,y-2,x+2,y+1],fill=ci(['F3','F2','V1'][i%3]));d.point([x,y-1],fill=ci('F4'))
    if s==2: [d.point([x,y],fill=ci(flower)) for x,y in((5,h-8),(13,h-10),(8,h-12))]
    if s==3: fruit(d,h)
def f_ot(d,h): [(d.line([x,y,x+1,y-4],fill=ci('E2'),width=2),d.point([x,y+1],fill=ci('V0')),d.point([x+1,y-3],fill=ci('E3'))) for x,y in((4,h-5),(12,h-6),(7,h-10),(11,h-12),(6,h-14))]
def f_cachua(d,h):
    d.line([15,h-1,15,h-18],fill=ci('K3'))
    [(d.ellipse([x-2,y-2,x+2,y+2],fill=ci('E2')),d.point([x-1,y-1],fill=ci('E3')),d.point([x,y-2],fill=ci('V0'))) for x,y in((5,h-5),(12,h-7),(8,h-11),(4,h-12))]
def f_khoaitay(d,h): [(d.ellipse([x,y,x+5,y+3],fill=ci('D4')),d.point([x+2,y+1],fill=ci('D2'))) for x,y in((1,h-4),(11,h-3))]
crop('OT',lambda d,s,h:bush(d,s,h,f_ot))
crop('CACHUA',lambda d,s,h:bush(d,s,h,f_cachua,'Z1',(0,7,13,16)),26)
crop('KHOAITAY',lambda d,s,h:bush(d,s,h,f_khoaitay,'P2',(0,5,8,9)))
def cai(d,s,h):
    if s==0: return sprout(d,h)
    L=[0,6,10,13][s]
    for a,c in((-50,'V2'),(-20,'V3'),(10,'V2'),(40,'V3'),(-35,'V1'),(25,'V1')):
        x=9+math.sin(math.radians(a))*L*.55;y=h-2-math.cos(math.radians(a))*L
        d.line([9,h-2,x,y],fill=ci('L2'));d.ellipse([x-2,y-1,x+2,y+L//3],fill=ci(c))
crop('CAI',cai)
def bapcai(d,s,h):
    if s==0: return sprout(d,h)
    r=[0,3,5,6][s];cy=h-3-r//2
    for a in(160,200,240,300,340,20):
        x=9+math.cos(math.radians(a))*(r+3);y=cy+math.sin(math.radians(a))*(r+1)*.6;d.ellipse([x-3,y-2,x+3,y+2],fill=ci('V1'));d.line([9,cy,x,y],fill=ci('V0'))
    if s>=2: d.ellipse([9-r,cy-r,9+r,cy+r-1],fill=ci('V3'));d.arc([9-r,cy-r,9+r,cy+r-1],200,340,fill=ci('V2'));d.line([9,cy-r+1,9,cy+r-2],fill=ci('V2'))
crop('BAPCAI',bapcai)
def hanhla(d,s,h):
    if s==0: return sprout(d,h)
    H_=[0,6,10,13][s]
    for x0 in(4,9,14):
        for k,dx in enumerate((-1,0,1)):
            d.line([x0,h-2,x0+dx*2,h-2-H_+k],fill=ci(['V1','V2','F3'][k]))
        if s==3: d.ellipse([x0-1,h-4,x0+1,h-1],fill=ci('L3'))
crop('HANHLA',hanhla)
# ------------------------------------------------ biểu tượng 16x16
def icon(n,f):
    im=new(16,16);f(dr(im)); add(n,outline(im),0,0)
icon('I_HOUSE',lambda d:(d.polygon([(1,8),(8,2),(15,8)],fill=ci('R2')),d.rectangle([3,8,13,14],fill=ci('L1')),d.rectangle([7,10,9,14],fill=ci('K1')),d.line([1,8,15,8],fill=ci('R0'))))
icon('I_HOE',lambda d:(d.line([3,13,11,4],fill=ci('K3'),width=2),d.polygon([(8,2),(14,4),(13,9),(10,6)],fill=ci('A4')),d.line([13,9,14,4],fill=ci('A2'))))
icon('I_CAN',lambda d:(d.polygon([(2,6),(11,6),(10,14),(3,14)],fill=ci('K3')),d.line([2,8,11,8],fill=ci('S3')),d.line([3,12,10,12],fill=ci('S3')),d.rectangle([3,5,10,6],fill=ci('W3')),d.arc([2,1,11,11],180,360,fill=ci('K1')),d.line([13,9,13,11],fill=ci('W2'))))
icon('I_ROD',lambda d:(d.line([2,14,12,2],fill=ci('S2'),width=2),d.line([12,2,13,10],fill=ci('A5')),d.ellipse([12,10,14,13],fill=ci('E2'))))
cc={'RICE':('S3','S1'),'RAU':('V2','V0'),'KHOAI':('P1','P0'),'DO':('S2','K3'),'CA':('L2','V1'),'NGO':('Z1','Z2'),'SUHAO':('V3','V1'),
    'LAC':('L1','D3'),'BIDO':('Z2','T5'),'MUOP':('V1','V0'),'DUAHAU':('F2','E2'),'MONGTOI':('F2','P0'),'BAU':('V3','V2'),'DUACHUOT':('F3','V1'),'OT':('E2','E1'),
    'CAI':('V3','L2'),'BAPCAI':('V2','V3'),'HANHLA':('V1','L3'),'KHOAITAY':('D4','D2'),'CACHUA':('E2','E3')}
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
icon('P_LAC',lambda d:[(d.rounded_rectangle([x,y,x+7,y+3],2,fill=ci('L1')),d.line([x+3,y,x+3,y+3],fill=ci('D3')),d.point([x+1,y+1],fill=ci('L3'))) for x,y in((1,4),(6,8),(3,11))])
icon('P_BIDO',f_bido and (lambda d:(d.ellipse([1,4,15,14],fill=ci('Z2')),[d.line([x,5,x,13],fill=ci('T5')) for x in(4,8,12)],d.line([8,1,9,4],fill=ci('F1'),width=2),d.point([4,6],fill=ci('S4')))))
icon('P_MUOP',lambda d:(d.line([3,13,13,3],fill=ci('V1'),width=3),d.line([4,13,13,4],fill=ci('V0')),d.line([12,2,14,1],fill=ci('F1')),d.point([6,9],fill=ci('V3'))))
icon('P_DUAHAU',lambda d:(d.chord([1,2,15,16],180,360,fill=ci('F2')),d.chord([2,3,14,15],180,360,fill=ci('E2')),[d.point([x,y],fill=ci('O0')) for x,y in((5,6),(8,5),(11,6),(7,7),(10,7))],d.line([1,9,15,9],fill=ci('L3'))))
icon('P_MONGTOI',lambda d:(d.line([8,15,8,3],fill=ci('P0')),[ (d.ellipse([x-4,y-3,x+3,y+3],fill=ci('F2')),d.ellipse([x-3,y-2,x,y],fill=ci('F3'))) for x,y in((5,5),(11,8),(5,11))]))
icon('P_BAU',lambda d:(d.ellipse([5,1,10,7],fill=ci('V3')),d.ellipse([3,5,13,15],fill=ci('V3')),d.arc([3,5,13,15],0,140,fill=ci('V2')),d.line([7,0,8,2],fill=ci('F1'))))
icon('P_DUACHUOT',lambda d:[(d.rounded_rectangle([x,y,x+11,y+4],2,fill=ci('F3')),[d.point([x+k,y+1],fill=ci('V3')) for k in(2,5,8)]) for x,y in((1,3),(4,9))])
icon('P_OT',lambda d:[(d.line([x,y,x+3,y+10],fill=ci('E2'),width=2),d.line([x,y,x-1,y-2],fill=ci('V0')),d.point([x+1,y+2],fill=ci('E3'))) for x,y in((4,3),(9,2))])
icon('P_CAI',lambda d:(d.polygon([(6,15),(3,4),(7,1),(9,6)],fill=ci('V2')),d.polygon([(9,15),(13,3),(10,1),(7,7)],fill=ci('V3')),d.line([7,15,6,5],fill=ci('L2')),d.line([9,15,11,5],fill=ci('L2'))))
icon('P_BAPCAI',lambda d:(d.ellipse([1,3,15,15],fill=ci('V1')),d.ellipse([3,4,13,14],fill=ci('V3')),d.arc([3,4,13,14],200,340,fill=ci('V2')),d.line([8,5,8,13],fill=ci('V2'))))
icon('P_HANHLA',lambda d:([d.line([x,14,x+dx,1],fill=ci(c)) for x,dx,c in((5,-3,'V1'),(7,0,'V2'),(9,2,'F3'),(11,4,'V1'))],d.rectangle([4,11,12,14],fill=ci('L3')),d.line([4,12,12,12],fill=ci('S2'))))
icon('P_KHOAITAY',lambda d:[(d.ellipse([x,y,x+8,y+6],fill=ci('D4')),d.point([x+2,y+2],fill=ci('D2')),d.point([x+5,y+4],fill=ci('D2'))) for x,y in((1,3),(6,8))])
icon('P_CACHUA',lambda d:(d.ellipse([2,4,14,15],fill=ci('E2')),d.ellipse([4,6,8,9],fill=ci('E3')),d.polygon([(5,4),(8,2),(11,4),(8,6)],fill=ci('V1'))))
def fish(a,b,c,long=0):
    def f(d):
        d.ellipse([1,5-(0 if long else 1),11,11+(0 if long else 1)],fill=ci(a));d.polygon([(10,8),(14,4),(14,12)],fill=ci(b));d.line([3,10,9,10],fill=ci(c));d.point([3,7],fill=ci('O1'));d.line([5,6,5,9],fill=ci(b))
        if long: d.line([1,9,0,12],fill=ci(b)); d.line([2,10,2,13],fill=ci(b))
    return f
icon('P_RO',fish('F3','F1','S3'));icon('P_CHEP',fish('E2','E1','S3'));icon('P_TRE',fish('A2','A1','L0',1));icon('P_TRAM',fish('A4','A2','L2'))
icon('P_DIEC',fish('A4','A3','L2'));icon('P_ME',lambda d:(fish('A5','A3','L3')(d),d.ellipse([1,4,6,11],fill=ci('A4')),d.point([3,7],fill=ci('O1'))))
icon('P_BONG',lambda d:(fish('D3','D1','D4')(d),[d.point([x,y],fill=ci('D0')) for x,y in((5,7),(7,9),(9,7))]))
icon('P_QUA',lambda d:(fish('A1','O0','A3',1)(d),[d.point([x,6],fill=ci('O0')) for x in(4,7,10)]))
icon('P_LUON',lambda d:[d.line([x,8+int(3*math.sin(x/2.2)),x+1,8+int(3*math.sin((x+1)/2.2))],fill=ci('S1' if x>2 else 'O1'),width=2) for x in range(1,15)])
icon('P_NGANH',lambda d:(fish('U3','U2','L2')(d),d.line([2,10,0,13],fill=ci('U1'))))
icon('P_LANG',lambda d:(fish('A3','A1','A5',1)(d),d.line([1,8,0,5],fill=ci('A1'))))
icon('P_CHIEN',lambda d:(fish('K4','K2','S3',1)(d),[d.point([x,y],fill=ci('K1')) for x,y in((4,6),(7,8),(9,6),(6,10))]))
icon('I_TRAU',lambda d:(d.ellipse([3,5,12,14],fill=ci('A2')),d.ellipse([4,10,11,15],fill=ci('A3')),d.line([4,6,1,2],fill=ci('L1'),width=2),d.line([11,6,14,2],fill=ci('L1'),width=2),d.point([6,8],fill=ci('O1')),d.point([9,8],fill=ci('O1'))))
# ---- đồ bếp (mua ở quán, chợ)
def q_nep(d): d.polygon([(4,4),(11,4),(13,14),(2,14)],fill=ci('L2'));d.line([5,4,10,4],fill=ci('K2'));d.polygon([(6,1),(9,1),(10,4),(5,4)],fill=ci('L1'));[d.point([x,y],fill=ci('S4')) for x,y in((5,8),(8,10),(10,7),(7,12))]
def q_bot(d): d.chord([1,5,14,15],0,180,fill=ci('K2'));d.ellipse([3,3,12,9],fill=ci('L3'));d.line([2,10,13,10],fill=ci('K3'))
def q_duong(d): d.rectangle([2,6,13,13],fill=ci('K4'));d.rectangle([3,4,12,8],fill=ci('S1'));d.line([2,10,13,10],fill=ci('K3'));d.line([7,4,7,13],fill=ci('K3'))
def q_vung(d): [d.point([x,y],fill=ci('A0' if (x+y)%3 else 'L2')) for x in range(3,13) for y in range(8,14) if (x-8)**2+(y-12)**2*2<30 and (x*5+y)%2]; d.line([3,14,12,14],fill=ci('K2'))
def q_mam(d): d.rectangle([5,5,10,14],fill=ci('K1'));d.rectangle([6,2,9,5],fill=ci('K2'));d.rectangle([6,8,9,11],fill=ci('Z1'));d.point([7,9],fill=ci('E1'))
def q_hanh(d): [(d.ellipse([x-3,8,x+3,14],fill=ci('P1')),d.line([x,8,x,2],fill=ci('V1')),d.point([x-1,10],fill=ci('P3'))) for x in(5,11)]
def q_ladong(d): d.polygon([(2,13),(5,5),(10,2),(14,3),(12,9),(6,14)],fill=ci('F2'));d.line([2,13,13,3],fill=ci('F4'));d.line([7,8,5,6],fill=ci('F3'))
def q_gac(d): d.ellipse([2,3,14,14],fill=ci('E2'));[d.point([x,y],fill=ci('E1')) for x,y in((4,6),(7,4),(11,5),(12,9),(9,12),(5,11),(8,8))];d.line([8,3,9,1],fill=ci('F1'))
def q_thit(d): d.polygon([(1,8),(13,5),(15,10),(3,14)],fill=ci('E3'));d.line([1,8,13,5],fill=ci('L3'));d.line([2,10,14,7],fill=ci('L2'));d.line([3,14,15,10],fill=ci('N3'))
def q_trung(d): d.ellipse([1,5,8,14],fill=ci('L2'));d.ellipse([7,4,14,13],fill=ci('L3'));d.point([9,6],fill=ci('L3'))
def q_dauphu(d): d.rectangle([2,6,13,13],fill=ci('L3'));d.polygon([(2,6),(5,3),(15,3),(13,6)],fill=ci('L2'));d.line([13,6,13,13],fill=ci('L0'))
def q_cua(d): d.ellipse([3,6,12,13],fill=ci('D1'));d.ellipse([4,6,10,10],fill=ci('D2'));[d.line([x,11,x+(x-7),14],fill=ci('D0')) for x in(4,6,9,11)];d.ellipse([0,3,4,7],fill=ci('D1'));d.ellipse([11,3,15,7],fill=ci('D1'))
def q_bun(d): d.chord([1,6,14,15],0,180,fill=ci('K3'));[d.arc([2+i,1+i%3,13-i%2,11],190,350,fill=ci('L3')) for i in range(0,5)]
def q_trungvit(d): d.ellipse([2,2,13,15],fill=ci('W3'));d.ellipse([3,3,11,12],fill=ci('L3'));d.point([5,5],fill=ci('L3'))
def q_cam(d): d.polygon([(3,4),(12,4),(14,15),(1,15)],fill=ci('D3'));d.rectangle([4,1,11,4],fill=ci('D2'));d.line([3,4,12,4],fill=ci('D0'));[d.point([x,y],fill=ci('D1')) for x,y in((5,8),(9,10),(7,13),(11,7))]
def q_rauday(d): [(d.line([8,14,x,4],fill=ci('V0')),d.ellipse([x-3,y-2,x+2,y+3],fill=ci(c))) for x,y,c in((4,5,'F2'),(8,3,'F3'),(12,5,'F2'),(6,8,'F3'),(11,9,'F1'))]
for n,f in(('NEP',q_nep),('BOT',q_bot),('DUONG',q_duong),('VUNG',q_vung),('MAM',q_mam),('HANH',q_hanh),('LADONG',q_ladong),('GAC',q_gac),('THIT',q_thit),('TRUNG',q_trung),('DAUPHU',q_dauphu),('CUA',q_cua),('BUN',q_bun),('RAUDAY',q_rauday),('TRUNGVIT',q_trungvit),('CAM',q_cam)): icon('Q_'+n,f)
# ---- món ăn: bát men lam, đĩa, niêu
def bowl(d,a,b=None,dome=0):
    d.chord([1,4,14,15],0,180,fill=ci('L3'));d.line([2,13,13,13],fill=ci('U2'));d.line([5,15,10,15],fill=ci('U1'))
    d.ellipse([1,6-dome,14,11],fill=ci(a))
    if b: [d.point([x,y],fill=ci(b)) for x,y in((4,8),(7,7),(10,9),(12,8),(6,9))]
    d.line([1,10,14,10],fill=ci('U2'))
def plate(d): d.ellipse([0,10,15,15],fill=ci('L3'));d.arc([0,10,15,15],0,180,fill=ci('U2'))
def leaf(d): d.ellipse([0,9,15,15],fill=ci('F2'));d.line([1,12,14,12],fill=ci('F4'))
F={}
F['COM']=lambda d:bowl(d,'L3','L1',3)
F['RAU']=lambda d:(plate(d),[d.line([2+i*2,11,6+i,4+i%3],fill=ci('V1' if i%2 else 'F3')) for i in range(6)])
F['KHOAI']=lambda d:(plate(d),d.ellipse([1,6,9,12],fill=ci('P1')),d.ellipse([6,5,14,11],fill=ci('P0')),d.ellipse([7,6,11,8],fill=ci('Z1')))
F['NGO']=lambda d:(plate(d),d.ellipse([3,3,13,12],fill=ci('Z1')),[d.point([x,y],fill=ci('Z2')) for x in(5,8,11) for y in(5,7,9)])
F['CAMUOI']=lambda d:(plate(d),[ (d.ellipse([x-2,y-2,x+2,y+2],fill=ci('L2')),d.point([x,y-2],fill=ci('V1'))) for x,y in((4,10),(8,9),(12,10),(6,7),(10,7))])
F['SUHAO']=lambda d:(plate(d),[d.line([2+i*2,12,4+i*2,6],fill=ci('V3' if i%2 else 'V2')) for i in range(6)])
F['DAUPHU']=lambda d:(plate(d),[(d.rectangle([x,y,x+4,y+3],fill=ci('Z2')),d.line([x,y,x+4,y],fill=ci('Z1'))) for x,y in((2,8),(7,9),(5,5),(10,6))])
F['CARO']=lambda d:(plate(d),d.ellipse([2,6,11,12],fill=ci('S1')),d.polygon([(10,9),(14,6),(14,12)],fill=ci('S0')),d.line([4,9,9,9],fill=ci('K3')))
F['CAKHO']=lambda d:(d.ellipse([1,5,14,15],fill=ci('D1')),d.ellipse([2,4,13,9],fill=ci('K1')),d.ellipse([4,5,10,8],fill=ci('K3')),d.line([1,9,14,9],fill=ci('D0')))
F['CANHCHUA']=lambda d:bowl(d,'S3','V2')
F['CANHCUA']=lambda d:bowl(d,'F3','D2')
F['BUNRIEU']=lambda d:(bowl(d,'E3','D2'),d.arc([3,5,12,10],200,340,fill=ci('L3')),d.point([7,7],fill=ci('V2')))
F['BANHCUON']=lambda d:(plate(d),[ (d.rounded_rectangle([x,6,x+3,12],1,fill=ci('L3')),d.point([x+1,9],fill=ci('K2'))) for x in(2,6,10)])
F['NEM']=lambda d:(plate(d),[d.rounded_rectangle([2,y,13,y+3],1,fill=ci('S1')) for y in(5,9)],d.line([3,6,12,6],fill=ci('S2')))
F['GIO']=lambda d:(d.ellipse([0,4,8,14],fill=ci('F2')),d.rectangle([4,4,12,14],fill=ci('F2')),d.ellipse([8,4,15,14],fill=ci('P3')),d.ellipse([10,7,13,11],fill=ci('L3')))
F['THITDONG']=lambda d:(bowl(d,'L1','E3'),d.point([8,8],fill=ci('O0')))
F['DUAHANH']=lambda d:(plate(d),[d.ellipse([x-2,y-2,x+2,y+2],fill=ci('L3' if x%3 else 'P2')) for x,y in((4,10),(8,9),(12,10),(6,7),(10,7))])
F['CHUNG']=lambda d:(d.rectangle([2,3,13,14],fill=ci('F2')),d.rectangle([3,4,12,13],fill=ci('F3')),d.line([7,3,7,14],fill=ci('S3')),d.line([2,8,13,8],fill=ci('S3')),d.line([2,10,13,10],fill=ci('S3')))
F['GIAY']=lambda d:(leaf(d),d.ellipse([1,5,9,11],fill=ci('L3')),d.ellipse([6,3,14,9],fill=ci('L2')),d.point([10,5],fill=ci('L3')))
F['TROI']=lambda d:(plate(d),[ (d.ellipse([x-2,y-2,x+2,y+2],fill=ci('L3')),d.point([x+1,y-1],fill=ci('L2'))) for x,y in((4,10),(8,10),(12,10),(6,7),(10,7))])
F['CHAY']=lambda d:(bowl(d,'K4'),[d.ellipse([x-2,y-2,x+2,y+1],fill=ci('L3')) for x,y in((5,8),(10,8),(8,6))],d.point([6,7],fill=ci('L0')),d.point([10,7],fill=ci('L0')))
F['TRO']=lambda d:(leaf(d),d.polygon([(2,12),(8,3),(14,12)],fill=ci('Z2')),d.polygon([(5,11),(8,6),(11,11)],fill=ci('Z1')))
F['XOIGAC']=lambda d:(plate(d),d.chord([2,3,14,15],180,360,fill=ci('E2')),d.point([6,6],fill=ci('E3')),d.point([10,8],fill=ci('E3')))
F['XOIDO']=lambda d:(plate(d),d.chord([2,3,14,15],180,360,fill=ci('S3')),d.point([6,6],fill=ci('Z1')),d.point([10,8],fill=ci('L3')))
F['CHE']=lambda d:bowl(d,'S2','S3',1)
F['COM2']=lambda d:(leaf(d),d.chord([2,4,14,15],180,360,fill=ci('V2')),[d.point([x,y],fill=ci('V3')) for x,y in((5,7),(8,6),(11,8),(7,9))])
F['RUOU']=lambda d:(bowl(d,'L2','S4'),d.point([8,7],fill=ci('L3')))
F['CANHMANG']=lambda d:(bowl(d,'S3','S2'),[d.line([x,8,x+2,4],fill=ci('S1')) for x in(5,8,11)])
F['CHESEN']=lambda d:(bowl(d,'L2','S3',1),[d.ellipse([x-1,y-1,x+1,y+1],fill=ci('L3')) for x,y in((6,8),(9,7),(11,9),(8,9))])
for n,f in F.items(): icon('F_'+n,f)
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
# các khu, bản đồ nhỏ

# ------------------------------------------------------------ phố huyện
person('HANG',hat=1,hair='O0',cl=('U2','U1'),pt=('A0','O0'))              # cô hàng xén chợ huyện
person('SAT',hair='O0',cl=('A3','A2'),pt=('U1','U0'),skin=('N1','N0'))     # chú bán đồ nghề
def shophouse(wall,wall2,shut,goods):
    """nhà ống hai tầng: tầng dưới mở cửa bán hàng, tầng trên ban công cửa chớp, mái ngói"""
    im=new(64,92);d=dr(im)
    d.rectangle([4,30,59,88],fill=ci(wall));d.rectangle([4,30,7,88],fill=ci(wall2));d.rectangle([56,30,59,88],fill=ci(wall2))
    d.rectangle([2,86,61,91],fill=ci('A3'));d.line([2,86,61,86],fill=ci('A4'))
    d.rectangle([10,36,53,52],fill=ci(wall2))
    for x in(12,33):
        d.rectangle([x,37,x+18,51],fill=ci(shut))
        for y in range(39,51,3): d.line([x+1,y,x+17,y],fill=ci('O0'))
        d.line([x+9,37,x+9,51],fill=ci('O0'))
    d.rectangle([8,53,55,55],fill=ci('A4'))
    for x in range(9,55,4): d.line([x,55,x,58],fill=ci('A2'))
    d.rectangle([10,60,53,66],fill=ci('E1'));d.rectangle([11,61,52,65],outline=ci('Z2'))
    for x in range(16,50,6): d.rectangle([x,62,x+2,64],fill=ci('Z1'))
    d.rectangle([10,68,53,85],fill=ci('O0'))
    for i,g in enumerate(goods):
        x=12+i*10; d.rectangle([x,74,x+8,85],fill=ci('K2')); d.rectangle([x+1,70,x+7,76],fill=ci(g)); d.point([x+3,72],fill=ci('Z0'))
    for k in range(9): d.polygon([(8+k*5,67),(13+k*5,67),(13+k*5,70),(8+k*5,71)],fill=ci('E2' if k%2 else 'L2'))
    im=roof(im,0,4,63,32,6);return outline(im)
add('SHOPH0',shophouse('S3','S2','V1',['E2','Z2','V2','S1']),32,90)
add('SHOPH1',shophouse('L1','L0','U2',['A3','K3','A4','U3']),32,90)
add('SHOPH2',shophouse('P3','P2','V1',['P2','E3','L3','Z1']),32,90)
# chợ huyện: mái ngói lớn trên hàng cột gạch, trong có sạp
im=new(176,96);d=dr(im)
d.rectangle([4,86,171,95],fill=ci('A3'));d.line([4,86,171,86],fill=ci('A4'))
d.rectangle([10,46,165,86],fill=ci('O0'))
for i in range(9):
    x=10+i*19; d.rectangle([x,46,x+5,86],fill=ci('B2'));d.line([x,46,x,86],fill=ci('B3'));d.line([x+5,46,x+5,86],fill=ci('B0'))
for i in range(8):
    x=17+i*19
    d.rectangle([x,72,x+11,80],fill=ci('K2'));d.line([x,72,x+11,72],fill=ci('K4'))
    for k in range(4): d.ellipse([x+k*3-1,67,x+k*3+3,73],fill=ci(['E2','V2','S3','Z2','P2','U3','F3','D4'][(i+k)%8]))
im=roof(im,0,10,175,50,22,8);d=dr(im)
d.rectangle([66,26,109,36],fill=ci('E1'));d.rectangle([67,27,108,35],outline=ci('Z2'))
for x in range(72,104,7): d.rectangle([x,29,x+3,33],fill=ci('Z1'))
add('MARKET',outline(im),88,94)
# cây bàng: tán xòe từng tầng
im=new(72,88);d=dr(im)
d.line([36,86,36,20],fill=ci('K1'),width=5);d.line([35,86,35,24],fill=ci('K3'))
for y,w in((14,12),(28,20),(44,26),(60,30)):   # cây bàng: tán xòe từng tầng, mỗi tầng một hàng cụm lá dẹt
    d.line([36-w,y+2,36+w,y+2],fill=ci('K1'),width=2)
    clumps(im,36,y-2,w,3,max(5,w//3),4,7,sq=.6); d=dr(im)
for _ in range(10):
    x=random.uniform(8,64);yy=random.uniform(10,62);d.ellipse([x-2,yy-1,x+2,yy+1],fill=ci(random.choice(['E2','Z2'])))
add('BANGTREE',outline(im,'F0'),36,86)
# cột đèn
im=new(12,44);d=dr(im);d.rectangle([5,8,6,43],fill=ci('A1'));d.rectangle([3,40,8,43],fill=ci('A2'));d.rectangle([2,0,9,8],fill=ci('A2'));d.rectangle([3,2,8,7],fill=ci('Z1'));d.point([5,4],fill=ci('Z0'))
add('LAMP',outline(im),6,43)
# ------------------------------------------------------------ nghĩa trang làng
im=new(26,16);d=dr(im);d.ellipse([1,2,24,15],fill=ci('G1'));d.ellipse([3,2,21,10],fill=ci('G2'));d.ellipse([7,3,15,7],fill=ci('G3'))
for x in(5,10,16,20): d.line([x,6,x,3],fill=ci('G4'))
add('GRAVE0',outline(im,'G0'),13,14)
im=new(26,24);d=dr(im);d.rectangle([2,12,23,22],fill=ci('L1'));d.rectangle([2,12,23,14],fill=ci('L2'));d.rectangle([4,15,21,21],fill=ci('G2'))
d.rectangle([8,1,17,13],fill=ci('A4'));d.pieslice([8,-3,17,5],180,360,fill=ci('A4'));d.rectangle([10,4,15,11],fill=ci('A3'))
for y in(6,8,10): d.line([11,y,14,y],fill=ci('A1'))
add('GRAVE1',outline(im),13,22)
# mộ bà: xây vôi, bia đá, bát hương, lọ hoa
im=new(36,32);d=dr(im)
d.rectangle([1,14,34,30],fill=ci('L2'));d.rectangle([1,14,34,16],fill=ci('L3'));d.rectangle([4,18,31,28],fill=ci('G2'));d.ellipse([6,18,29,28],fill=ci('G3'))
d.rectangle([11,1,24,15],fill=ci('A4'));d.pieslice([11,-4,24,6],180,360,fill=ci('A4'));d.rectangle([13,4,22,13],fill=ci('A2'))
for y in(6,8,10,12): d.line([14,y,21,y],fill=ci('Z2'))
d.ellipse([14,14,21,19],fill=ci('A3'));d.ellipse([14,14,21,16],fill=ci('A5'))
for x in(16,18,20): d.line([x,9,x,15],fill=ci('K4'));d.point([x,9],fill=ci('E2'))
for x,c in((7,'Z0'),(28,'Z0')): d.rectangle([x-1,11,x+1,16],fill=ci('U2'));d.ellipse([x-3,7,x+3,12],fill=ci('V1'));d.point([x-1,8],fill=ci(c));d.point([x+2,10],fill=ci('Z1'))
add('GRAVEBA',outline(im),18,30)
# cây hoa đại (hoa sứ): thân xám sần, cành chĩa, hoa trắng nhụy vàng
im=new(60,72);d=dr(im)
for x0,y0,x1,y1,w in((30,70,30,40,5),(30,44,16,22,3),(30,42,46,20,3),(30,52,10,40,2),(31,50,52,36,2),(16,24,10,12,2),(46,22,52,10,2)):
    d.line([x0,y0,x1,y1],fill=ci('A2'),width=w);d.line([x0-1,y0,x1-1,y1],fill=ci('A3'))
for cx,cy in((14,18),(46,16),(10,36),(52,32),(30,12),(22,26),(40,28)):
    for _ in range(5):
        x=cx+random.uniform(-6,6);y=cy+random.uniform(-4,4);d.ellipse([x-3,y-1.5,x+3,y+1.5],fill=ci(random.choice(['F2','F3'])))
    for _ in range(3):
        x=cx+random.uniform(-5,5);y=cy+random.uniform(-4,3);d.ellipse([x-2,y-2,x+2,y+2],fill=ci('L3'));d.point([x,y],fill=ci('Z1'))
add('HOADAI',outline(im,'A1'),30,70)
# khói hương bay lên (3 khung), bướm trắng (2 khung), bóng trăng dưới nước
for f in range(3):
    im=new(8,18);d=dr(im)
    for k in range(9):
        x=3+math.sin((k+f*3)*.7)*2.2;y=17-k*2;d.point([round(x),y],fill=ci('A5' if k<5 else 'A4'))
    add('SMOKE%d'%f,im,4,17)
for f in range(2):
    im=new(9,7);d=dr(im)
    if f==0: d.ellipse([0,0,3,4],fill=ci('L3'));d.ellipse([5,0,8,4],fill=ci('L3'))
    else: d.ellipse([1,1,3,5],fill=ci('L3'));d.ellipse([5,1,7,5],fill=ci('L3'))
    d.line([4,1,4,5],fill=ci('A1'))
    add('BUTTER%d'%f,im,4,6)
im=new(28,22);d=dr(im)                                  # bóng trăng: vầng sáng tròn, dưới là vệt sáng gợn sóng
d.ellipse([6,0,21,9],fill=ci('W3'));d.ellipse([8,1,19,8],fill=ci('Q3'));d.ellipse([10,2,17,7],fill=ci('Q0'))
for y,(a,b) in zip((11,13,15,17,19,21),((5,22),(8,19),(3,12),(15,25),(9,18),(12,15))):
    d.line([a,y,b,y],fill=ci('Q3'));d.line([a+2,y,b-2,y],fill=ci('Q0'))
add('MOONREF',im,14,5)
# ------------------------------------------------------------ tre, sen, chè, cây thuốc, đồi núi (0.2)
person('LANG',hair='A5',kerchief='K1',cl=('C2','C1'),pt=('L1','L0'))          # ông lang thuốc nam
# nhân vật trong truyện xưa (tự vẽ theo lời tả trong truyện, mỗi người một nhiệm vụ)
person('LAOHAC',hair='A4',cl=('C1','C0'),pt=('C1','C0'),skin=('N1','N0'))   # lão Hạc: tóc bạc, áo nâu
person('THINO',hair='O0',kerchief='K1',cl=('K2','K1'),pt=('O0','O1'))         # Thị Nở
person('LIEN',hair='O0',cl=('L2','L0'),pt=('O0','O1'),braid=1)                # chị Liên
person('AN',hair='O0',cl=('U2','U1'),pt=('A0','O0'))                          # bé An
person('SON',hair='O0',cl=('U1','U0'),pt=('A0','O0'))                         # bé Sơn mặc áo bông
person('THANH',hair='O0',cl=('L3','L1'),pt=('A1','A0'))                       # anh Thanh đi làm trên tỉnh về
person('TAM',hat=1,cl=('P1','P0'),pt=('O0','O1'))                             # cô Tâm hàng xén
person('COM',hat=1,cl=('V1','V0'),pt=('O0','O1'))                             # cô hàng cốm
person('DAU',hair='O0',kerchief='C0',cl=('C2','C1'),pt=('O0','O1'))           # chị Dậu
person('VAN',hair='O0',kerchief='O0',cl=('L2','L1'),pt=('L1','L0'))           # anh khóa Vân: khăn đen, áo trắng
# trẻ con chơi ở bãi sông, ở chợ; người đi chợ phiên
person('KID0',hair='O0',cl=('L2','L1'),pt=('U1','U0'))                         # cậu bé áo trắng thả diều
person('KID1',hair='C0',cl=('P2','P1'),pt=('O0','O1'),braid=1)                 # bé gái tóc tết
person('KID2',hair='O0',cl=('S2','S1'),pt=('C1','C0'),skin=('N1','N0'))       # cậu bé áo vàng
person('KID3',hair='O0',kerchief='E2',cl=('V2','V1'),pt=('O0','O1'))           # bé gái buộc khăn đỏ
person('KID4',hair='O0',cl=('E2','E1'),pt=('A1','A0'))                         # cậu bé áo đỏ
im=new(14,22);d=dr(im)   # diều giấy: khung tre chéo, đuôi dài
d.polygon([(7,0),(13,7),(7,14),(1,7)],fill=ci('E2'));d.polygon([(7,0),(13,7),(7,7)],fill=ci('Z1'));d.polygon([(7,7),(7,14),(1,7)],fill=ci('Z1'))
d.line([7,0,7,14],fill=ci('K2'));d.line([1,7,13,7],fill=ci('K2'))
for y in range(15,22): d.point([7+(1 if y%4<2 else -1),y],fill=ci('E2' if y%2 else 'U2'))
add('KITE',outline(im),7,21)
person('KHACH0',hat=1,cl=('P1','P0'),pt=('O0','O1'))                           # chị bán rau
person('KHACH1',hair='O0',kerchief='O0',cl=('U1','U0'),pt=('A2','A1'),skin=('N1','N0'))   # bác bán nồi đất
person('KHACH2',hair='A4',kerchief='K1',cl=('C2','C1'),pt=('O0','O1'))         # cụ bà đi chợ
person('KHACH3',hat=1,cl=('L2','L1'),pt=('O0','O1'))                           # cô bán nón
person('KHACH4',hair='O0',cl=('K3','K2'),pt=('O0','O1'))                       # anh đi chợ
person('KHACH5',hair='A5',cl=('L2','L0'),pt=('C1','C0'),skin=('N1','N0'))      # cụ ông bán gà
person('KHACH6',hat=1,cl=('E2','E1'),pt=('O0','O1'))                           # cô bán hàng xáo
person('MO',hair='A3',kerchief='E1',cl=('C1','C0'),pt=('C0','O0'),skin=('N1','N0'))  # ông Mõ
# tre non: khóm thấp, ít cây
im=new(30,40);d=dr(im)
for i in range(5):
    x=8+i*3.2;lean=(i-2)*1.6;top=random.randrange(26,36)
    for t in range(top):
        px=x+lean*(t/36)**1.5;d.point([px,38-t],fill=ci('V2' if t%7 else 'F4'));d.point([px+1,38-t],fill=ci('F2'))
        if t>10 and random.random()<.35: sgn=random.choice((-1,1));d.line([px,38-t,px+sgn*4,38-t+2],fill=ci(random.choice(['F2','F3','V1'])))
add('TRENON',outline(im,'F0'),15,38)
# gốc tre vừa chặt, có khi nhú măng
im=new(36,22);d=dr(im)
for x in(8,12,15,19,23,27):
    h=random.randrange(5,10);d.rectangle([x,20-h,x+2,20],fill=ci('F3'));d.line([x,20-h,x+2,20-h],fill=ci('S3'));d.point([x+1,20-h+1],fill=ci('S1'))
for x in(4,31): d.line([x,20,x+2,14],fill=ci('F2'));d.line([x+2,14,x+5,12],fill=ci('F3'))
for x in range(3,34):
    for q in range(random.randrange(1,4)): d.point([x,21-q],fill=ci(random.choice(['G0','G1','F1','D1'])))
add('STUMP',outline(im,'F0'),18,20)
im=new(10,16);d=dr(im);d.polygon([(5,0),(1,15),(9,15)],fill=ci('S1'));d.polygon([(5,2),(3,15),(7,15)],fill=ci('S3'))
for y in(5,9,13): d.line([2+y//6,y,8-y//6,y],fill=ci('K2'))
add('MANG',outline(im),5,15)
# khóm sen trên đầm: lá, có hoa (tháng 4-6), có gương sen (tháng 7-8)
for k,(nm) in enumerate(('SENLA','SENHOA','SENGUONG')):
    im=new(28,26);d=dr(im)
    for x,y,r in((7,19,6),(19,20,7),(13,14,5)):
        d.ellipse([x-r,y-r*.6,x+r,y+r*.6],fill=ci('F2'));d.ellipse([x-r+2,y-r*.6,x+r-1,y+r*.4],fill=ci('F3'));d.line([x,y,x+r-1,y-1],fill=ci('F1'))
    if k==1:
        d.line([14,13,14,6],fill=ci('V0'))
        d.polygon([(9,5),(14,8),(19,5),(17,1),(14,-1),(11,1)],fill=ci('P2'));d.polygon([(11,5),(14,7),(17,5),(14,1)],fill=ci('P3'));d.point([14,4],fill=ci('Z1'))
    if k==2:
        d.line([14,13,14,6],fill=ci('V0'));d.polygon([(9,2),(19,2),(17,7),(11,7)],fill=ci('V1'));d.line([9,2,19,2],fill=ci('V3'))
        for x in(11,14,17): d.point([x,2],fill=ci('K1'))
    add(nm,outline(im,'F0'),14,22)
# chè: cây giống, bụi chè, bụi có búp non
for k in range(3):
    im=new(24,22);d=dr(im)
    if k==0:
        d.line([12,21,12,12],fill=ci('K2'))
        for x,y in((9,14),(15,13),(11,10),(14,17)): d.ellipse([x-3,y-1,x+3,y+1],fill=ci('F3'))
    else:
        d.ellipse([1,6,23,21],fill=ci('F1'));d.ellipse([3,5,21,17],fill=ci('F2'))
        for _ in range(16): x,y=random.randrange(4,21),random.randrange(6,19);d.ellipse([x-2,y-1,x+2,y+1],fill=ci(random.choice(['F1','F3','F2'])))
        if k==2:
            for x,y in((6,7),(11,5),(16,6),(19,10),(4,11),(13,9)): d.line([x,y,x,y-2],fill=ci('V3'));d.point([x+1,y-2],fill=ci('V2'))
    add('CHE%d'%k,outline(im,'F0'),12,20)
# cây thuốc: ngải cứu, tía tô, kinh giới, gừng, nghệ, kim ngân; và mầm nhỏ khi vừa hái
def herb(nm,f):
    im=new(18,18);d=dr(im);f(d);add(nm,outline(im,'F0'),9,16)
herb('H_NGAICUU',lambda d:[d.line([x,17,x+(x-9)//2,5+abs(x-9)],fill=ci(c)) for x,c in((5,'A4'),(7,'F3'),(9,'A5'),(11,'F3'),(13,'A4'))]+[d.ellipse([x-2,y-1,x+2,y+1],fill=ci('A4')) for x,y in((5,8),(13,8),(9,5),(7,11),(11,11))])
herb('H_TIATO',lambda d:[d.ellipse([x-3,y-2,x+3,y+2],fill=ci(c)) for x,y,c in((6,12,'P0'),(12,12,'P1'),(9,8,'P0'),(5,6,'P1'),(13,6,'P0'),(9,3,'P1'))]+[d.line([9,17,9,4],fill=ci('V0'))])
herb('H_KINHGIOI',lambda d:[d.line([9,17,9,6],fill=ci('V0')),d.line([6,17,5,8],fill=ci('V0')),d.line([12,17,13,8],fill=ci('V0'))]+[d.ellipse([x-2,y-1,x+2,y+1],fill=ci('F3')) for x,y in((7,13),(11,12),(6,10),(12,10))]+[d.line([x,y,x,y-4],fill=ci('P2')) for x,y in((9,6),(5,8),(13,8))])
herb('H_GUNG',lambda d:[d.line([x,17,x+s,2],fill=ci(c)) for x,s,c in((6,-3,'F3'),(8,-1,'V1'),(10,1,'F3'),(12,3,'V1'))]+[d.ellipse([5,14,13,17],fill=ci('S2'))])
herb('H_NGHE',lambda d:[d.ellipse([x-3,y-6,x+3,y+6],fill=ci(c)) for x,y,c in((6,9,'V1'),(12,9,'F3'),(9,7,'V2'))]+[d.ellipse([6,14,12,17],fill=ci('Z2'))])
herb('H_KIMNGAN',lambda d:[d.arc([2,2,16,18],200,340,fill=ci('F2')),d.arc([4,6,14,18],180,360,fill=ci('F3'))]+[d.line([x,y,x+2,y-3],fill=ci(c)) for x,y,c in((4,10,'L3'),(8,6,'Z1'),(12,8,'L3'),(14,12,'Z1'),(6,13,'L3'))])
herb('H_MAM',lambda d:[d.line([9,17,9,12],fill=ci('V0')),d.ellipse([5,10,9,13],fill=ci('V2')),d.ellipse([9,9,13,12],fill=ci('V1'))])
# cỏ dại trên ô đất
im=new(16,16);d=dr(im)
for x,h,c in((3,7,'G1'),(5,10,'F2'),(7,6,'G3'),(9,11,'F3'),(11,8,'G2'),(13,6,'F2'),(6,4,'G4')): d.line([x,15,x+random.choice((-1,1)),15-h],fill=ci(c))
d.point([9,4],fill=ci('Z0'));d.point([4,8],fill=ci('Z1'))
add('WEED',outline(im,'G0'),8,15)
# vò rượu trên bếp đất (nấu rượu gạo), chum ướp trà sen
im=new(30,30);d=dr(im)
d.rectangle([2,20,27,29],fill=ci('D2'));d.rectangle([2,20,27,22],fill=ci('D3'));d.rectangle([11,24,18,29],fill=ci('O0'))
d.ellipse([6,4,23,22],fill=ci('K1'));d.ellipse([8,5,19,16],fill=ci('K2'));d.rectangle([11,1,18,5],fill=ci('K1'));d.rectangle([12,0,17,2],fill=ci('S2'))
d.line([22,10,29,14],fill=ci('A3'),width=2);d.point([29,16],fill=ci('W3'))
add('VORUOU',outline(im),15,29)
im=new(30,30);d=dr(im)
d.rectangle([2,20,27,29],fill=ci('D2'));d.rectangle([2,20,27,22],fill=ci('D3'));d.rectangle([11,24,18,29],fill=ci('E2'));d.rectangle([12,26,17,29],fill=ci('Z1'))
d.ellipse([6,4,23,22],fill=ci('K1'));d.ellipse([8,5,19,16],fill=ci('K2'));d.rectangle([11,1,18,5],fill=ci('K1'));d.rectangle([12,0,17,2],fill=ci('S2'))
d.line([22,10,29,14],fill=ci('A3'),width=2);d.point([29,16],fill=ci('W3'))
add('VORUOU1',outline(im),15,29)
im=new(24,26);d=dr(im)
d.ellipse([2,6,21,25],fill=ci('R1'));d.ellipse([4,7,17,18],fill=ci('R2'));d.rectangle([6,2,17,7],fill=ci('R1'));d.ellipse([5,0,18,5],fill=ci('R3'))
d.ellipse([8,0,15,4],fill=ci('O0'));d.line([4,15,20,15],fill=ci('R0'))
add('CHUMTRA',outline(im),12,25)
im=new(24,30);d=dr(im)
d.ellipse([2,10,21,29],fill=ci('R1'));d.ellipse([4,11,17,22],fill=ci('R2'));d.rectangle([6,6,17,11],fill=ci('R1'));d.ellipse([5,4,18,9],fill=ci('R3'))
d.polygon([(6,5),(11,8),(16,5),(14,1),(11,-1),(8,1)],fill=ci('P2'));d.polygon([(8,5),(11,7),(14,5),(11,1)],fill=ci('P3'));d.line([4,19,20,19],fill=ci('R0'))
add('CHUMTRA1',outline(im),12,29)
# núi đá vôi xa xa, tảng đá, thác nhỏ
for k in range(2):
    im=new(112,96);d=dr(im)
    pk=[(0,95),(10,60),(18,40),(26,22),(34,12),(42,20),(50,8) if k==0 else (50,30),(58,3) if k==0 else (58,26),(66,14),(76,30),(86,24),(96,46),(104,70),(111,95)]
    d.polygon(pk,fill=ci('A2'));d.polygon([(p[0]+4,min(95,p[1]+8)) for p in pk[1:-1]]+[(108,95),(4,95)],fill=ci('A3'))
    for _ in range(70):
        x=random.randrange(8,104);y=random.randrange(12,92);d.line([x,y,x+random.choice((-2,2)),y+random.randrange(3,8)],fill=ci(random.choice(['A1','A4','A2'])))
    for _ in range(40):
        x=random.randrange(6,106);y=random.randrange(20,94);r=random.uniform(2,5);d.ellipse([x-r,y-r*.7,x+r,y+r*.7],fill=ci(random.choice(['F1','F2','F0'])))
    mk=new(112,96);dr(mk).polygon(pk,fill=1);a_=arr(im);a_[arr(mk)==0]=0;im=Image.fromarray(a_)
    add('NUI%d'%k,outline(im,'A0'),56,95)
im=new(26,18);d=dr(im);d.ellipse([1,3,24,17],fill=ci('A2'));d.ellipse([3,2,20,12],fill=ci('A3'));d.ellipse([6,3,14,8],fill=ci('A4'));d.line([5,14,20,14],fill=ci('A1'))
add('ROCK',outline(im,'A0'),13,16)
# biểu tượng đồ mới: liềm, rìu; tre, củi, măng, bông sen, hạt sen, búp chè, trà sen, rượu gạo, cỏ, cây chè giống, 6 vị thuốc
icon('I_LIEM',lambda d:(d.line([3,14,7,10],fill=ci('K3'),width=2),d.arc([5,1,16,13],180,330,fill=ci('A4')),d.arc([6,2,15,12],190,320,fill=ci('A5'))))
icon('I_RIU',lambda d:(d.line([3,14,11,4],fill=ci('K3'),width=2),d.polygon([(9,2),(15,4),(14,9),(10,6)],fill=ci('A4')),d.line([14,9,15,4],fill=ci('A5'))))
icon('G_TRE',lambda d:[d.line([x,14,x+6,2],fill=ci(c),width=2) for x,c in((2,'F3'),(5,'V1'),(8,'F2'))]+[d.point([x+3,8],fill=ci('S3')) for x in(2,5,8)])
icon('G_CUI',lambda d:[d.line([2,y,14,y-3],fill=ci(c),width=2) for y,c in((14,'K2'),(10,'K3'),(6,'K1'))]+[d.ellipse([12,y-5,15,y-1],fill=ci('S3')) for y in(14,10)])
icon('G_MANG',lambda d:(d.polygon([(8,1),(3,14),(13,14)],fill=ci('S1')),d.polygon([(8,4),(6,14),(10,14)],fill=ci('S3')),d.line([4,10,12,10],fill=ci('K2'))))
icon('G_SEN',lambda d:(d.line([8,15,8,10],fill=ci('V0')),d.polygon([(2,6),(8,11),(14,6),(12,2),(8,0),(4,2)],fill=ci('P2')),d.polygon([(5,6),(8,9),(11,6),(8,2)],fill=ci('P3')),d.point([8,6],fill=ci('Z1'))))
icon('G_HATSEN',lambda d:[d.ellipse([x-2,y-2,x+2,y+2],fill=ci('L2')) for x,y in((5,6),(10,5),(7,10),(12,10),(4,12))]+[d.point([x,y],fill=ci('V2')) for x,y in((5,6),(10,5),(7,10),(12,10),(4,12))])
icon('G_CHE',lambda d:[d.ellipse([x-2,y-4,x+2,y+4],fill=ci(c)) for x,y,c in((5,9,'F3'),(10,8,'V1'),(8,5,'V2'))]+[d.line([8,14,8,6],fill=ci('F1'))])
icon('G_TRASEN',lambda d:(d.rectangle([2,6,13,14],fill=ci('L2')),d.rectangle([2,6,13,8],fill=ci('E1')),d.polygon([(4,5),(8,1),(12,5)],fill=ci('P2')),d.point([8,3],fill=ci('Z1')),d.line([5,11,10,11],fill=ci('F2'))))
icon('G_RUOU',lambda d:(d.ellipse([3,5,12,15],fill=ci('L1')),d.rectangle([6,1,9,6],fill=ci('L1')),d.rectangle([6,0,9,1],fill=ci('E1')),d.ellipse([5,8,9,12],fill=ci('L3'))))
icon('G_CO',lambda d:[d.line([x,15,x+s,3],fill=ci(c)) for x,s,c in((3,-1,'G1'),(5,1,'F3'),(7,0,'G3'),(9,2,'F2'),(11,-2,'G2'),(13,1,'F3'))])
icon('G_CHEGIONG',lambda d:(d.polygon([(4,9),(12,9),(11,15),(5,15)],fill=ci('R2')),d.line([8,9,8,4],fill=ci('K2')),d.ellipse([3,2,8,6],fill=ci('F3')),d.ellipse([8,1,13,5],fill=ci('F2'))))
for n in('NGAICUU','TIATO','KINHGIOI','GUNG','NGHE','KIMNGAN'):
    i_=Image.fromarray(np.array(next(Image.frombytes('L',(s[1] if s[1]%4==0 else s[1]+4-s[1]%4,s[2]),bytes(BLOB[s[5]:s[5]+(s[1] if s[1]%4==0 else s[1]+4-s[1]%4)*s[2]])) for s in SPR if s[0]=='H_'+n))).crop((1,1,17,17))
    add('G_'+n,i_,0,0)
TOOLS=os.path.dirname(os.path.abspath(__file__))
exec(open(os.path.join(TOOLS,'zones.py'),encoding='utf8').read())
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
add('TITLE' if GAME=='lang' else 'TITLE_LANG',im)
# ------------------------------------------------ chữ
import re
import glob
src=''.join(open(f,encoding='utf8').read() for f in (glob.glob('src/*.[ch]') if GAME=='lang' else glob.glob('src/%s/*.[ch]'%GAME)))
al="aăâeêioôơuưyAĂÂEÊIOÔƠUƯY"; import unicodedata
chars=set(chr(c) for c in range(32,127))|set('đĐ–…·×“”’→←↑↓►▼●♥♡✓')|set(al)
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
if GAME!='lang':   # game khác: chỉ giữ hình game đó dùng (KEEP do tools/zones_<game>.py khai), bỏ hình riêng của Làng Ven Đê cho nhẹ
    used={q[0] for z in ZONES for q in z.obj}
    keep=[s_ for s_ in SPR if s_[0] in used or s_[0].startswith('MINI_') or KEEP(s_[0])]
    nb=bytearray(); ns=[]
    for n_,w_,h_,ox_,oy_,o_ in keep: ns.append((n_,w_,h_,ox_,oy_,len(nb))); nb.extend(BLOB[o_:o_+w_*h_])
    SPR[:]=ns; BLOB[:]=nb
to_=len(BLOB)
for t in TILEB: BLOB.extend(t)
# bóng đổ dưới người, con vật, cây, đồ vật: bán kính ngang (game vẽ hình bầu dục sẫm, xem shadow() trong game.c)
SHW={'BANYAN':34,'BAMBOO0':12,'BAMBOO1':12,'BANANA':10,'CAU':7,'BANGTREE':20,'HOADAI':14,'TRENON':9,'WELL':13,'JAR':8,'STRAW':17,'VORUOU':10,'VORUOU1':10,
     'CHUMTRA':8,'CHUMTRA1':8,'ROCK':12,'BUFF0':15,'BUFF1':15,'HEN0':5,'HEN1':5,'DOG0':8,'DOG1':8,'CAT0':7,'CAT1':7,'VIT0':5,'VIT1':5,'LONC0':6,'LONC1':6,'LON0':9,'LON1':9,
     'SENHOA':0,'CHE1':9,'CHE2':9,'STUMP':10,'GAO':12,'BELL':10,'STALL1':0}
SHW.update(globals().get('SHW_EXTRA',{}))
def shadowOf(n):
    if n in SHW: return SHW[n]
    if len(n)>3 and n[-3]=='_' and n[-2] in 'DUL' and n[-1] in '012': return 7     # người
    return 0
# màu bóng: mỗi màu đổi sang màu gần nhất với chính nó tối đi, ngả xanh tím
_cand=[i for k,i in IDX.items() if k[0] not in 'QZTY' and i>0]
_P=np.array(PAL,float)
SHADE=list(range(256))
for i in range(1,len(PAL)):
    r,g,b=PAL[i]; t=np.array([r*.62,g*.66,b*.78+10])
    SHADE[i]=min(_cand,key=lambda j:((_P[j]-t)**2).sum()) if IDX.get('Q0',-1)>i or i>IDX['Q3'] else i
with open(OUT+'/gfx.h','w') as o:
    o.write('#pragma once\ntypedef struct{unsigned short w,h;short ox,oy;unsigned off;unsigned char sh;}Spr;\ntypedef struct{short s,x,y;}Obj;\ntypedef struct{unsigned char x0,y0,x1,y1,to,tx,ty,d;}Warp;\ntypedef struct{const char*name;unsigned char w,h,ms;const unsigned short*map;const unsigned char*sol;const char*ch;const Obj*obj;unsigned char nobj;const Warp*warp;unsigned char nwarp;short mini;}ZoneDef;\nextern const unsigned char gfx_bin[];\nenum{%s,SPR_N};\n'%','.join('SP_'+s[0] for s in SPR))
    o.write('static const Spr sprs[]={%s};\n'%','.join('{%d,%d,%d,%d,%d,%d}'%(s[1:]+(shadowOf(s[0]),)) for s in SPR))
    o.write('static const unsigned char shadeLUT[256]={%s};\n'%','.join(map(str,SHADE)))
    o.write('#define TILE_OFF %d\n#define NTILE %d\n'%(to_,len(TILEB)))
    o.write('enum{%s,NZONE};\n'%','.join('Z_'+z.key for z in ZONES))
    o.write('#define ZMAXW %d\n#define ZMAXH %d\n'%(max(z.w for z in ZONES),max(z.h for z in ZONES)))
    # dữ liệu từng khu: ô hình, ô chắn, loại ô, vật thể, cổng
    for z in ZONES:
        o.write('static const unsigned short zmap_%s[]={%s};\n'%(z.key,','.join(map(str,z.idx.flatten()))))
        o.write('static const unsigned char zsol_%s[]={%s};\n'%(z.key,','.join(map(str,z.sol.flatten()))))
        o.write('static const char zch_%s[]="%s";\n'%(z.key,''.join(''.join(r) for r in z.T)))
        o.write('static const Obj zobj_%s[]={%s};\n'%(z.key,','.join('{SP_%s,%d,%d}'%q for q in sorted(z.obj,key=lambda q:q[2]))))
        o.write('static const Warp zwarp_%s[]={%s};\n'%(z.key,','.join('{%d,%d,%d,%d,Z_%s,%d,%d,%d}'%(w[:4]+(w[4],)+w[5:]) for w in z.warps)))
    o.write('static const ZoneDef zones[NZONE]={%s};\n'%','.join('{"%s",%d,%d,%d,zmap_%s,zsol_%s,zch_%s,zobj_%s,%d,zwarp_%s,%d,SP_MINI_%s}'%(z.name,z.w,z.h,z.ms,z.key,z.key,z.key,z.key,len(z.obj),z.key,len(z.warps),z.key) for z in ZONES))
    o.write('typedef struct{unsigned char z,x,y,k;}Node;\nstatic const Node nodes[]={%s};\n#define NNODE %d\n'%(','.join('{%d,%d,%d,%d}'%n for n in NODES),len(NODES)))
    if MARKS: o.write('static const Node marks[]={%s};\n#define NMARK %d\n'%(','.join('{%d,%d,%d,%d}'%n for n in MARKS),len(MARKS)))
    for n,(zi,x,y) in SPOTS.items(): o.write('#define SPOT_%s_Z %d\n#define SPOT_%s_X %d\n#define SPOT_%s_Y %d\n'%(n,zi,n,x,n,y))
    o.write('static const unsigned short pals[4][256]={%s};\n'%','.join('{'+','.join(str(c15(c)) for c in p)+'}' for p in SE))
    for k,v in I.items(): o.write('#define C_%s %d\n'%(k,v))
    o.write('typedef struct{unsigned short cp;unsigned char w;unsigned short r[17];}Glyph;\nstatic const Glyph font[]={%s};\n#define NGLYPH %d\n'%(','.join('{%d,%d,{%s}}'%(a,w,','.join(map(str,r))) for a,w,r in G),len(G)))
open(OUT+'/gfx.bin','wb').write(BLOB)
print('palette',len(PAL),'sprites',len(SPR),'blob',len(BLOB),'missing',[c for c in set(src) if ord(c)>126 and c not in chars])
if len(sys.argv)>1:   # ảnh xem trước: build/map_<khu>.png
    P=[v for c in PAL for v in c]
    S={s[0]:s for s in SPR}
    for z in ZONES:
        a=z.M.copy();H,W=a.shape
        for sp,x,y in sorted(z.obj,key=lambda q:q[2]):
            n,w,h,ox,oy,o=S[sp]; q=np.frombuffer(bytes(BLOB[o:o+w*h]),np.uint8).reshape(h,w)
            Y0,X0=y-oy,x-ox; ys=slice(max(0,Y0),min(H,Y0+h)); xs=slice(max(0,X0),min(W,X0+w))
            if ys.stop<=ys.start or xs.stop<=xs.start: continue
            qq=q[ys.start-Y0:ys.stop-Y0,xs.start-X0:xs.stop-X0]; reg=a[ys,xs]; reg[qq>0]=qq[qq>0]
        im=Image.fromarray(a);im.putpalette(P);im.convert('RGB').save(OUT+'/map_%s.png'%z.key.lower())
    sh=Image.new('RGB',(512,400),(110,140,90));x=y=0;rh=0
    for n,w,h,ox,oy,o in SPR:
        if w>60:continue
        q=Image.frombytes('L',(w,h),bytes(BLOB[o:o+w*h]));mk=q.point(lambda v:255 if v else 0);q.putpalette(P)
        if x+w>510:x=0;y+=rh+2;rh=0
        sh.paste(q.convert('RGB'),(x,y),mk);x+=w+2;rh=max(rh,h)
    sh.resize((1536,1200),0).save(OUT+'/sheet.png')
    for n in('TITLE','PAPER'):
        if n not in S: continue
        s=S[n];q=Image.frombytes('L',(256,192),bytes(BLOB[s[5]:s[5]+256*192]));q.putpalette(P);q.convert('RGB').resize((768,576),0).save(f'{OUT}/{n}.png')
