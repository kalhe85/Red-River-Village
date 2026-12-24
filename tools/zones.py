# Các khu (bản đồ) của làng. Được art.py chạy sau khi đã vẽ xong các hình nhân vật, nhà cửa.
# Mỗi khu vẽ thành một ảnh lớn rồi cắt ra ô 16x16; hoa văn cỏ, đất, nước lặp lại theo chu kỳ PER điểm ảnh
# nên rất nhiều ô giống hệt nhau và chỉ cần lưu một lần (bộ ô dùng chung cho mọi khu).
PER=128
prng=np.random.RandomState(11)
def pnoise(s):
    """nhiễu mượt tuần hoàn PER x PER, ô lưới s điểm ảnh"""
    n=PER//s; g=prng.rand(n,n); t=np.arange(PER)/s; i0=t.astype(int); f=t-i0; f=f*f*(3-2*f); i1=(i0+1)%n
    a=g[i0][:,i0];b=g[i0][:,i1];c=g[i1][:,i0];d=g[i1][:,i1]
    return (a*(1-f[None])+b*f[None])*(1-f[:,None])+(c*(1-f[None])+d*f[None])*f[:,None]
PN1=pnoise(32);PN2=pnoise(8);PN3=prng.rand(PER,PER);PNX=pnoise(8);PNY=pnoise(8);PNR=pnoise(16)
# khóm cỏ, hoa dại: vị trí cố định trong một chu kỳ
TUFT=[(prng.randint(2,PER-3),prng.randint(3,PER-2),['G0','G0','G4'][prng.randint(3)]) for _ in range(70)]
TUFT2=[(x,y,prng.randint(3)) for x,y,_ in TUFT]+[(prng.randint(3,PER-4),prng.randint(4,PER-2),prng.randint(3)) for _ in range(40)]   # khóm cỏ kiểu mới: 2-3 ngọn
FLOW=[(prng.randint(2,PER-3),prng.randint(3,PER-3),['Z0','Z1','P3'][prng.randint(3)]) for _ in range(7)]
def per(a,H,W): return np.tile(a,(H//PER+1,W//PER+1))[:H,:W]
BASE={'K':'g','E':'v','U':'b','O':'g','G':'g','R':'g','I':'g','D':'b','W':'b','T':'m','#':'g','c':'s','B':'g','Z':'f','S':'f','A':'f','C':'f','J':'f','H':'f','X':'g','Y':'g','L':'g','M':'g'}      # ô đánh dấu vẽ giống ô nào
SOLIDCH='~wq#DWcBVZSACJHXYLMGRIKEUO'
ZONES=[];SPOTS={};NODES=[]   # NODES: chỗ khai thác (khu, x, y, loại): 0 bụi tre, 1 khóm sen, 2 chè dại, 3 chỗ trồng chè nhà mình, 4-9 cây thuốc
class Zone:
    def __init__(s,key,name,w,h,fill='g'):
        s.key,s.name,s.w,s.h=key,name,w,h; s.T=[[fill]*w for _ in range(h)]; s.obj=[]; s.solid=[]; s.warps=[]; s.deco=[]; s.id=len(ZONES); ZONES.append(s)
    def rect(s,c,x0,y0,x1,y1):
        for y in range(max(0,y0),min(s.h-1,y1)+1):
            for x in range(max(0,x0),min(s.w-1,x1)+1): s.T[y][x]=c
    def o(s,sp,x,y,sol=None):          # x,y: tâm chân (điểm ảnh); sol: (x0,y0,x1,y1) ô chắn
        s.obj.append((sp,x,y))
        if sol: s.solid.append(sol)
    def ot(s,sp,tx,ty,sol=None,dx=8,dy=14): s.o(sp,tx*16+dx,ty*16+dy,sol)
    def tree(s,sp,tx,ty): s.ot(sp,tx,ty,(tx,ty,tx,ty))
    def warp(s,x0,y0,x1,y1,to,tx,ty,d): s.warps.append((x0,y0,x1,y1,to,tx,ty,d))
    def spot(s,n,x,y): SPOTS[n]=(s.id,x,y)
    def node(s,k,x,y):
        NODES.append((s.id,x,y,k))
        if k==0: s.T[y][x]='K'
        if k in(2,3): s.T[y][x]='E'
    def bamboo_edge(s,gaps=()):
        """lũy tre quanh khu; gaps: các ô chừa lối đi (x,y)"""
        W,H=s.w,s.h
        def ok(x,y): return all(not(gx0<=x<=gx1 and gy0<=y<=gy1) for gx0,gy0,gx1,gy1 in gaps)
        for x in range(0,W,3):
            if ok(x,H-1) and ok(min(W-1,x+1),H-1): s.o('BAMBOO%d'%(x//3%2),x*16+12,H*16-6)
        for y in range(2,H,3):
            # khóm tre cao, đứng sát cổng thì che mất người vừa sang khu: chừa thêm hai ô quanh cổng
            if all(ok(0,yy) for yy in range(y-2,y+3)): s.o('BAMBOO%d'%(y//3%2),8,y*16+8)
            if all(ok(W-1,yy) for yy in range(y-2,y+3)): s.o('BAMBOO%d'%(y//3%2+1&1),W*16-8,y*16+12)
        for y in range(H):
            for x in(0,W-1):
                if ok(x,y) and s.T[y][x] not in '~': s.T[y][x]='#'
        for x in range(W):
            if ok(x,H-1): s.T[H-1][x]='#'
    def top_bamboo(s,y,gaps=(),x0=0,x1=None):
        x1=s.w-1 if x1 is None else x1
        for x in range(x0,x1+1,3):
            if all(not(a<=x<=b or a<=x+1<=b) for a,b in gaps):
                s.o('BAMBOO%d'%(x//3%2),x*16+12,y*16+12); s.T[y][x]='#'; s.T[y][min(x1,x+1)]='#'
# ------------------------------------------------------------ hình mới cho các khu
def forge():
    im=new(34,36);d=dr(im)
    d.rectangle([2,8,20,34],fill=ci('B1'));d.rectangle([2,8,5,34],fill=ci('B2'))
    for y in range(11,34,4): d.line([2,y,20,y],fill=ci('B0'))
    d.rectangle([6,18,16,26],fill=ci('O0'));d.rectangle([7,21,15,26],fill=ci('E2'));d.rectangle([9,23,13,26],fill=ci('Z1'));d.point([11,20],fill=ci('Z2'))
    d.rectangle([7,2,12,8],fill=ci('A1'));d.rectangle([7,2,8,8],fill=ci('A2'))
    d.rectangle([24,26,31,34],fill=ci('K1'));d.rectangle([21,21,33,25],fill=ci('A1'));d.rectangle([21,21,33,22],fill=ci('A3'));d.polygon([(21,21),(17,22),(21,24)],fill=ci('A2'))
    return outline(im)
# nhà tranh vách đất
im=new(84,64);d=dr(im)
d.rectangle([8,30,75,62],fill=ci('D3'))
for _ in range(90): x,y=random.randrange(9,75),random.randrange(31,62); d.line([x,y,x+2,y],fill=ci(random.choice(['D2','D4'])))
d.rectangle([6,60,77,63],fill=ci('D1'))
d.rectangle([36,40,48,62],fill=ci('K1'));d.rectangle([37,41,47,62],fill=ci('K2'));d.line([42,41,42,62],fill=ci('K0'))
for a_ in(14,56):
    d.rectangle([a_,40,a_+13,50],fill=ci('O0'))
    for x in range(a_+1,a_+13,3): d.line([x,40,x,50],fill=ci('K3'))
im=thatch(im,1,2,82,33,16); im=outline(im); add('HUT',im,42,62)
add('FORGE',forge(),17,34)
# chùa
im=new(176,104);d=dr(im)
d.rectangle([10,94,165,103],fill=ci('A3'));d.line([10,94,165,94],fill=ci('A5'));d.line([10,98,165,98],fill=ci('A2'))
d.rectangle([18,56,157,94],fill=ci('S3'));d.rectangle([18,56,157,60],fill=ci('S2'))
for i in range(8):
    x=20+i*19; d.rectangle([x,56,x+4,94],fill=ci('K1'));d.line([x,56,x,94],fill=ci('K2'))
for i in range(7):
    x=26+i*19
    if i in(2,3,4): d.rectangle([x,64,x+12,93],fill=ci('K2'));d.rectangle([x+1,66,x+11,93],fill=ci('E0'));d.line([x+6,66,x+6,93],fill=ci('K0'))
    else:
        d.ellipse([x+1,66,x+11,78],fill=ci('O0'));d.ellipse([x+3,68,x+9,76],fill=ci('K3'))
im=roof(im,8,30,167,58,24,10);d=dr(im)
im=roof(im,40,6,135,30,16,7);d=dr(im)
d.rectangle([74,34,101,42],fill=ci('E0'));d.rectangle([75,35,100,41],outline=ci('Z2'))
for x in range(80,98,6): d.rectangle([x,37,x+2,38],fill=ci('Z1'))
d.ellipse([83,0,92,8],fill=ci('Z2'));d.ellipse([85,2,90,6],fill=ci('Z1'))
add('TEMPLE',outline(im),88,102)
# cổng tam quan
im=new(104,78);d=dr(im)
for x0,x1,h in((4,30,46),(38,66,30),(74,100,46)):
    d.rectangle([x0,h,x1,76],fill=ci('L1'));d.rectangle([x0,h,x0+3,76],fill=ci('L0'));d.line([x1,h,x1,76],fill=ci('A3'))
for x0,x1 in((10,24),(44,60),(80,94)): d.rectangle([x0,58,x1,76],fill=ci('O0'));d.pieslice([x0,52,x1,64],180,360,fill=ci('O0'))
d.rectangle([44,34,60,42],fill=ci('E0'));d.rectangle([45,35,59,41],outline=ci('Z2'))
im=roof(im,0,34,34,46,5);im=roof(im,70,34,103,46,5);im=roof(im,30,10,74,30,8,5)
add('TAMQUAN',outline(im),52,76)
# đò
im=new(56,26);d=dr(im)
d.polygon([(0,14),(55,14),(48,24),(7,24)],fill=ci('K1'));d.line([0,14,55,14],fill=ci('K3'));d.line([7,24,48,24],fill=ci('K0'))
d.chord([14,2,40,22],180,360,fill=ci('S1'));d.chord([16,4,38,22],180,360,fill=ci('S2'))
for x in range(18,38,4): d.line([x,6,x,13],fill=ci('S0'))
d.line([50,2,44,20],fill=ci('K2'))
add('BOAT',outline(im),28,22)
# miếu nhỏ
im=new(36,40);d=dr(im)
d.rectangle([4,34,31,39],fill=ci('A3'));d.rectangle([7,18,28,34],fill=ci('L1'));d.rectangle([12,22,23,33],fill=ci('O0'));d.rectangle([15,28,20,33],fill=ci('E1'))
im=roof(im,1,8,34,20,6,3);d=dr(im);d.ellipse([15,30,20,34],fill=ci('A4'))
add('MIEU',outline(im),18,38)
# cây gạo
im=new(84,110);d=dr(im)
d.line([42,108,42,30],fill=ci('K1'),width=7);d.line([40,108,40,34],fill=ci('K3'))
for (x0,y0,x1,y1) in((42,60,16,38),(42,52,70,32),(42,40,26,18),(42,38,60,14),(42,76,68,62),(42,74,14,58)):
    d.line([x0,y0,x1,y1],fill=ci('K1'),width=3)
for _ in range(140):
    a_=random.random()*6.283;q=random.random()**.6*34;x=42+math.cos(a_)*q;y=36+math.sin(a_)*q*.8
    c=random.choice(['E2','E2','E3','E1','F2']); d.ellipse([x-2,y-2,x+2,y+1],fill=ci(c))
add('GAO',outline(im,'K0'),42,108)
# tầng tháp nhỏ (tháp chuông) dùng lại mái
im=new(40,70);d=dr(im);d.rectangle([8,30,31,68],fill=ci('L1'));d.rectangle([14,38,25,52],fill=ci('O0'));d.ellipse([15,40,24,50],fill=ci('D0'))
im=roof(im,2,20,37,32,6,3);im=roof(im,6,4,33,20,6,3);add('BELL',outline(im),20,68)
# ---- đồ đạc trong nhà ba gian
# bàn thờ tổ tiên: hoành phi, câu đối, bát hương, đôi đèn, mâm ngũ quả
im=new(64,70);d=dr(im)
d.rectangle([10,0,53,9],fill=ci('E0'));d.rectangle([11,1,52,8],outline=ci('Z2'))
for x in range(16,50,7): d.rectangle([x,3,x+3,6],fill=ci('Z1'))
for x in(2,56): d.rectangle([x,4,x+5,40],fill=ci('E0'));d.line([x+1,5,x+1,39],fill=ci('Z2'));[d.rectangle([x+2,y,x+3,y+2],fill=ci('Z1')) for y in range(8,38,6)]
d.rectangle([6,40,57,46],fill=ci('E1'));d.line([6,40,57,40],fill=ci('Z2'));d.rectangle([8,46,55,68],fill=ci('K1'));d.rectangle([10,48,53,66],fill=ci('K2'))
d.rectangle([12,50,51,52],fill=ci('Z2'));d.line([31,52,31,66],fill=ci('K0'))
d.ellipse([25,31,38,40],fill=ci('A3'));d.ellipse([25,31,38,35],fill=ci('A4'))
for x in(28,31,34): d.line([x,20,x,32],fill=ci('K4'));d.point([x,20],fill=ci('E2'))
for x in(13,47): d.rectangle([x,28,x+3,39],fill=ci('Z2'));d.ellipse([x-1,24,x+4,29],fill=ci('Z0'));d.point([x+1,25],fill=ci('E2'))
d.ellipse([39,33,47,39],fill=ci('L2'));d.ellipse([40,30,44,34],fill=ci('Z1'));d.ellipse([43,31,47,35],fill=ci('E2'));d.ellipse([17,34,23,39],fill=ci('F3'))
add('ALTAR',outline(im),32,68)
# bếp kiềng: ba ông đầu rau, nồi đất, lửa, củi
im=new(40,34);d=dr(im)
d.rectangle([1,20,38,33],fill=ci('D1'));d.rectangle([1,20,38,22],fill=ci('D2'))
for x in(7,18,29): d.polygon([(x,30),(x+2,18),(x+5,18),(x+7,30)],fill=ci('A2'))
d.ellipse([9,4,30,22],fill=ci('D0'));d.ellipse([11,4,28,10],fill=ci('O0'));d.chord([9,6,30,22],0,180,fill=ci('M1'))
d.polygon([(12,30),(16,22),(19,28),(22,20),(26,30)],fill=ci('E2'));d.polygon([(15,30),(19,25),(23,30)],fill=ci('Z1'))
d.line([0,31,13,26],fill=ci('K2'),width=2);d.line([26,26,39,32],fill=ci('K3'),width=2)
d.arc([14,0,20,6],180,360,fill=ci('A4'));d.arc([18,-2,24,4],0,180,fill=ci('A4'))
add('STOVE',outline(im),20,32)
# chạn bát
im=new(26,44);d=dr(im)
d.rectangle([1,1,24,43],fill=ci('K2'));d.rectangle([3,3,22,41],fill=ci('K1'))
for y in(14,27): d.line([3,y,22,y],fill=ci('K3'))
for x in(5,11,17): d.chord([x,7,x+5,14],0,180,fill=ci('L3'));d.line([x,12,x+5,12],fill=ci('U2'))
for x in(5,13): d.rectangle([x,19,x+6,26],fill=ci('D1'))
d.ellipse([6,32,19,40],fill=ci('L2'));d.line([1,43,24,43],fill=ci('K0'))
add('CUPBOARD',outline(im),13,43)
# chum nước có gáo dừa
im=new(20,24);d=dr(im);d.ellipse([1,4,18,23],fill=ci('D1'));d.ellipse([3,4,16,13],fill=ci('D2'));d.ellipse([3,2,16,8],fill=ci('K0'));d.ellipse([5,3,14,7],fill=ci('W1'));d.line([12,4,18,0],fill=ci('K3'));d.ellipse([9,3,13,6],fill=ci('K2'))
add('CHUM',outline(im),10,23)
# giường gỗ trải chiếu hoa, chăn gấp
im=new(56,52);d=dr(im)
d.rectangle([1,6,54,46],fill=ci('K2'));d.rectangle([1,0,54,8],fill=ci('K1'));d.rectangle([3,2,52,6],fill=ci('K3'))
d.rectangle([4,10,51,42],fill=ci('S3'))
for y in range(12,42,4): d.line([4,y,51,y],fill=ci('S2'))
for x,y in((14,20),(30,28),(44,18),(22,36)): d.rectangle([x-2,y-1,x+2,y+1],fill=ci('E2'));d.point([x,y],fill=ci('Z1'))
d.rounded_rectangle([8,10,47,17],2,fill=ci('U2'));d.line([8,13,47,13],fill=ci('U3'))
for x in(2,51): d.rectangle([x,46,x+3,51],fill=ci('K0'))
add('BED',outline(im),28,51)
# hòm gỗ
im=new(30,24);d=dr(im);d.rectangle([1,6,28,23],fill=ci('K2'));d.rectangle([1,1,28,8],fill=ci('K3'));d.line([1,8,28,8],fill=ci('K0'));d.rectangle([12,8,17,13],fill=ci('Z2'));d.rectangle([3,10,26,21],outline=ci('K1'))
add('CHEST',outline(im),15,23)
# ------------------------------------------------------------ vẽ một khu
def paint(z):
    W,H=z.w*16,z.h*16
    T=[[BASE.get(c,c) for c in r] for r in z.T]
    TT=np.array([[ord(c) for c in r] for r in T])
    nx=((per(PNX,H,W)-.5)*9).astype(int); ny=((per(PNY,H,W)-.5)*9).astype(int)
    yy,xx=np.mgrid[0:H,0:W]
    soft=TT[np.clip((yy+ny)//16,0,z.h-1),np.clip((xx+nx)//16,0,z.w-1)]
    hard=TT[yy//16,xx//16]
    def isin(a,s): return np.isin(a,[ord(c) for c in s])
    M=np.zeros((H,W),np.uint8)
    n1=per(PN1,H,W);n2=per(PN2,H,W);n3=per(PN3,H,W)
    def shade(mask,cols,v,th):
        out=np.full(mask.shape,ci(cols[0]),np.uint8)
        for c,t in zip(cols[1:],th): out[v>t]=ci(c)
        M[mask]=out[mask]
    # cỏ: nền một màu, mảng sáng tối to và mềm (ít loang lổ), nhiều khóm cỏ có ngọn rõ
    gv=n1*.7+n2*.3+(n3-.5)*.05
    shade(np.ones((H,W),bool),['G1','G2','G3'],gv,[.22,.7])
    edge=(np.abs(gv-.7)<.012)&(((xx+yy)&1)==0); M[edge]=ci('G3')     # chuyển màu chấm xen kẽ cho mềm
    edge=(np.abs(gv-.22)<.012)&(((xx+yy)&1)==0); M[edge]=ci('G1')
    g=isin(hard,'g')
    BL=(((-2,0,'G0'),(-2,-1,'G1'),(-1,-2,'G3')),((0,0,'G0'),(0,-1,'G1'),(0,-2,'G1'),(0,-3,'G4')),((2,0,'G0'),(2,-1,'G1'),(3,-2,'G3')))
    for oy in range(0,H,PER):
        for ox in range(0,W,PER):
            for x,y,k in TUFT2:
                for bl in BL[:2+(k>0)]:
                    for dx,dy,c in bl:
                        X,Y=ox+x+dx-(k==2),oy+y+dy
                        if 0<=X<W and 0<=Y<H and g[Y,X]: M[Y,X]=ci(c)
            for x,y,c in FLOW:
                for dx,dy in((0,-1),(0,1),(-1,0),(1,0),(0,0)):
                    X,Y=ox+x+dx,oy+y+dy
                    if 0<=X<W and 0<=Y<H and g[Y,X]: M[Y,X]=ci('Z2' if dx==dy==0 else c)
    # bãi cát bồi
    sm=isin(soft,'s')&~isin(hard,'bxvrqowk~')
    shade(sm,['S1','S2','S3'],n1*.5+n2*.3+n3*.2,[.4,.66])
    # đường đất, chợ, mặt đê
    pm=isin(soft,'pdm')&~isin(hard,'bxvrqow~ks')
    pe=pm&~(np.roll(pm,2,0)&np.roll(pm,-1,0)&np.roll(pm,1,1)&np.roll(pm,-1,1))
    shade(pm,['D2','D3','D4'],n1*.4+n2*.4+n3*.2,[.36,.7]); M[pe]=ci('D1')
    peb=pm&~pe&(n3>.993); M[peb]=ci('D1'); M[np.roll(peb,1,0)&pm]=ci('D4')
    # ngọn cỏ mép đường trùm ra mặt đất (mép trên và hai bên)
    gr=isin(hard,'g')
    tip=pm&np.roll(gr,1,0)&((((xx%16)*5)%7)<2)
    M[tip]=ci('G1'); M[np.roll(tip,1,0)&pm&~np.roll(gr,2,0)&((xx%8)==0)]=ci('G0')
    for sx in(1,-1):
        tip=pm&np.roll(gr,sx,1)&((((yy%16)*5)%7)<2); M[tip]=ci('G1')
    # mặt đê: viền cỏ dày hai bên
    dm=isin(hard,'d'); dtop=dm&~np.roll(dm,3,0); dbot=dm&~np.roll(dm,-3,0)
    M[dtop|dbot]=ci('G0'); M[dm&~np.roll(dm,4,0)&~dtop]=ci('G1')
    # gạch
    def brick(mask):
        r=yy//6; bx=(xx+(r%2)*6)//12; h=((bx*73+r*151)%7)
        out=np.where(h<2,ci('B1'),np.where(h<5,ci('B2'),ci('B3'))).astype(np.uint8)
        out[(yy%6==5)|((xx+(r%2)*6)%12==11)]=ci('B0'); M[mask]=out[mask]
    bm=isin(hard,'bx'); brick(bm)
    be=bm&~(np.roll(bm,2,0)&np.roll(bm,-2,0)&np.roll(bm,2,1)&np.roll(bm,-2,1)); M[be]=ci('A3')
    be=bm&~(np.roll(bm,1,0)&np.roll(bm,-1,0)&np.roll(bm,1,1)&np.roll(bm,-1,1)); M[be]=ci('A2')
    # vườn
    vm=isin(hard,'v'); shade(vm,['D1','D2'],n2*.6+n3*.4,[.52]); M[vm&((yy%16==15)|(xx%16==15))&(n3>.25)]=ci('D0')
    # nước: sông và ao
    for wc,cols,th in(('~',['W0','W1','W2'],[.4,.62]),('w',['W0','W1','W2'],[.42,.64])):
        wm=isin(TT[np.clip((yy+ny//2)//16,0,z.h-1),np.clip((xx+nx//2)//16,0,z.w-1)],wc)&~isin(hard,'k')
        wy=wm&~isin(hard,'bxvrq#')
        shade(wy,cols,n1*.5+n2*.3+n3*.06+.1,th)
        def dn(a,k):   # dời xuống k dòng, mép trên coi như nước nối tiếp ra ngoài bản đồ
            r=np.roll(a,k,0); r[:k]=a[:1]; return r
        top=wy&~dn(wy,5); M[top]=ci('D1'); M[wy&~dn(wy,2)]=ci('D0'); M[top&~(wy&~dn(wy,4))]=ci('W0')
        ed=~wy&(np.roll(wy,1,0)|np.roll(wy,-1,0)|np.roll(wy,1,1)|np.roll(wy,-1,1))&~isin(hard,'k'); M[ed]=ci('G0' if wc=='w' else 'D1')
        rip=wy&(per(PN2,H,W)>.62)&((yy%8)==3)&(((xx+yy*3)%16)<4)&~dn(wy,6); M[rip]=ci('W3')   # gợn sóng sáng
        sp=wy&(per(PN3,H,W)>.985); M[sp]=ci('Y1'); M[np.roll(sp,1,1)&wy]=ci('Y2'); M[np.roll(sp,2,1)&wy]=ci('Y0')
    # cầu ao, bến gỗ
    km=isin(hard,'k')
    M[km]=ci('K3'); M[km&(yy%6==0)]=ci('K4'); M[km&(yy%6==5)]=ci('K1')
    kl=km&~np.roll(km,1,1); kr=km&~np.roll(km,-1,1); M[kl|np.roll(kl,1,1)&km]=ci('K1'); M[kr|np.roll(kr,-1,1)&km]=ci('K1')
    # ruộng
    om=isin(hard,'o'); shade(om,['G1','G2','D2'],n2*.6+n3*.4,[.45,.68])
    for c in 'rq':
        rm=isin(hard,c); shade(rm,['M1','M2','W1'],n2*.5+n3*.2+n1*.3,[.42,.6])
        rt=rm&~np.roll(rm,3,0); M[rt]=ci('M0'); rl=rm&~np.roll(rm,1,1); M[rl]=ci('M0')
    qm=isin(hard,'q')
    for y in range(4,H,5):
        for x in range(0,W,5):
            x0=x+(y//5%2)*2
            if x0<W-2 and qm[y,x0] and y%16:
                for dx,h in((-1,4),(0,6),(1,4)):
                    for k in range(h):
                        if y-k>0 and qm[y-k,x0+dx]: M[y-k,x0+dx]=ci(['G0','G1','G2','G3','G3','G4'][k])
    # nương ngô trên bãi
    cm=np.array([[ord(c) for c in r] for r in z.T])[yy//16,xx//16]==ord('c')
    for y in range(6,H,8):
        for x in range(2,W,6):
            if cm[y,x]:
                for k in range(9): M[y-k,x]=ci('V0' if k<3 else 'V1')
                for k,s_ in((3,-1),(5,1),(7,-1)): M[y-k,x+s_]=ci('V2'); M[y-k-1,x+2*s_]=ci('V2')
                M[y-9,x]=ci('S3')
    # nền gạch bát trong nhà
    fm=isin(hard,'f')
    if fm.any():
        q=((xx//16)+(yy//16))%2; out=np.where(q==0,ci('B2'),ci('B1')).astype(np.uint8)
        out[(n3>.9)&(q==0)]=ci('B3'); out[(xx%16==0)|(yy%16==0)]=ci('B0'); M[fm]=out[fm]
    # vách đất, xà gỗ, cột
    vm=isin(hard,'V')
    if vm.any():
        out=np.where(n2>.55,ci('D3'),ci('D4')).astype(np.uint8); out[(n3>.96)]=ci('D2')
        out[yy<6]=ci('K1'); out[yy==6]=ci('K0'); out[(yy>=42)&(yy<48)]=ci('K2'); out[yy==47]=ci('K0')
        side=(xx<16)|(xx>=W-16)|(yy>=H-16); out[side]=ci('K1'); out[side&((xx%16==0)|(yy%16==0))]=ci('K0')
        for cx in(88,168):
            c=(np.abs(xx-cx)<4)&(yy<48); out[c]=ci('K2'); out[c&(np.abs(xx-cx)==3)]=ci('K0')
        M[vm]=out[vm]
    if 'PAINT_EXTRA' in globals(): PAINT_EXTRA(z,M,hard,soft,isin,shade,n1,n2,n3,xx,yy)   # nền riêng của game khác (mây, đá núi...)
    im=Image.fromarray(M); d=dr(im)
    for kind,x,y in z.deco:
        if kind=='mat':
            d.rectangle([x,y,x+63,y+31],fill=ci('S3'));d.rectangle([x+2,y+2,x+61,y+29],outline=ci('E1'))
            for k in range(x+4,x+60,6): d.line([k,y+4,k,y+27],fill=ci('S2'))
            continue
        if kind=='lotus':
            fl=(x*7+y*3)%3==0
            d.ellipse([x-6,y-3,x+6,y+3],fill=ci('F1'));d.ellipse([x-5,y-3,x+5,y+2],fill=ci('F3'));d.line([x,y,x+5,y-1],fill=ci('F1'))
            if fl:
                d.polygon([(x-5,y-5),(x,y-1),(x+5,y-5),(x+2,y-7),(x,y-11),(x-2,y-7)],fill=ci('P2'));d.line([x,y-10,x,y-3],fill=ci('P3'))
    return arr(im)
# ------------------------------------------------------------ dựng các khu: mỗi game một tệp zones_<game>.py
exec(open(os.path.join(TOOLS,'zones_%s.py'%GAME),encoding='utf8').read())
ZK={z.key:z.id for z in ZONES}
# ------------------------------------------------------------ cắt ô, gộp ô giống nhau
TILES={};TILEB=[];ZDATA=[]
def tid(b):
    if b not in TILES: TILES[b]=len(TILEB); TILEB.append(b)
    return TILES[b]
for z in ZONES:
    M=paint(z); idx=np.zeros((z.h,z.w),np.uint16)
    for ty in range(z.h):
        for tx in range(z.w): idx[ty,tx]=tid(M[ty*16:ty*16+16,tx*16:tx*16+16].tobytes())
    sol=np.zeros((z.h,z.w),np.uint8)
    for y in range(z.h):
        for x in range(z.w):
            if z.T[y][x] in SOLIDCH: sol[y,x]=1
    for x0,y0,x1,y1 in z.solid: sol[y0:y1+1,x0:x1+1]=1
    for w in z.warps: sol[w[1]:w[3]+1,w[0]:w[2]+1]=0
    z.M=M; z.idx=idx; z.sol=sol
# ------------------------------------------------------------ dấu phép tự xếp chỗ (chỉ game nào khai PLACE mới dùng)
# PLACE: danh sách (khu, loại, vùng hoặc None). Mỗi dấu nằm trên một ô đi được, tới được từ lối vào khu, nép cạnh cây đá,
# cách lối sang khu khác và chỗ người đứng, cách nhau ít nhất 4 ô. Xếp theo số ngẫu nhiên cố định nên lần dựng nào cũng ra một chỗ.
MARKS=[]
def autoplace(place):
    import random
    out=[];taken={}
    for zkey,kind,reg in place:
        z=ZONES[ZK[zkey]];rng=random.Random(kind*7919+len(zkey));sol=z.sol
        ent=[(w[5],w[6]) for q in ZONES for w in q.warps if w[4]==zkey]
        ban=set((sx//16,(sy-2)//16) for n,(zi,sx,sy) in SPOTS.items() if zi==z.id and sx>=z.w)|set((sx,sy) for n,(zi,sx,sy) in SPOTS.items() if zi==z.id and sx<z.w and sy<z.h)
        wt=[(x,y) for w in z.warps for x in range(w[0],w[2]+1) for y in range(w[1],w[3]+1)]
        block=lambda x,y: x<0 or y<0 or x>=z.w or y>=z.h or sol[y,x] or (x,y) in ban
        seen=set(e for e in ent if not block(*e));q=list(seen)
        while q:
            x,y=q.pop()
            for dx,dy in((1,0),(-1,0),(0,1),(0,-1)):
                n=(x+dx,y+dy)
                if n not in seen and not block(*n) and n not in wt: seen.add(n);q.append(n)
        cand=[]
        for (x,y) in sorted(seen):
            if reg and not(reg[0]<=x<=reg[2] and reg[1]<=y<=reg[3]): continue
            if z.T[y][x] in 'pd' or (x,y) in ent: continue
            if any(max(abs(x-a),abs(y-b))<3 for a,b in wt+ent): continue
            if any(max(abs(x-a),abs(y-b))<2 for a,b in ban): continue
            if any(max(abs(x-a),abs(y-b))<4 for a,b in taken.get(zkey,[])): continue
            if sum((x+dx,y+dy) in seen for dx,dy in((1,0),(-1,0),(0,1),(0,-1)))<2: continue
            tuck=sum(bool(block(x+dx,y+dy)) for dx in(-1,0,1) for dy in(-1,0,1))
            cand.append((tuck,x,y))
        assert cand,('khong con cho dat dau phep',zkey,kind)
        best=max(c[0] for c in cand);pool=[c for c in cand if c[0]>=min(best,2)] if best>=2 else cand
        t,x,y=rng.choice(pool);taken.setdefault(zkey,[]).append((x,y));out.append((z.id,x,y,kind))
    return out
if globals().get('PLACE'): MARKS=autoplace(PLACE)
print('o 16x16 khac nhau:',len(TILEB),'=',len(TILEB)*256//1024,'KB')
# bản đồ nhỏ cho màn dưới
COL={'K':'F1','E':'F2','U':'K1','O':'R1','G':'L3','R':'L1','I':'R2','X':'S1','Y':'S1','L':'B1','M':'K2','f':'B2','V':'K1','Z':'S3','S':'D1','A':'E1','C':'K2','J':'D1','H':'K2','~':'W1','d':'S3','g':'G2','p':'D4','b':'B2','x':'B2','m':'D3','T':'D3','v':'M2','w':'W2','k':'K3','o':'G1','r':'W3','q':'G3','s':'S3','c':'V1','#':'F1','D':'B2','W':'B2','B':'F1'}
BIG={'NUI0':'A2','NUI1':'A2','SHOPH0':'R3','SHOPH1':'R3','SHOPH2':'R3','MARKET':'R2','HOUSE':'R3','HOUSE0':'S2','DINH':'R3','TEMPLE':'R3','HUT':'S2','SHOP':'S2','TAMQUAN':'R2','GATE':'R2','MIEU':'R2','BELL':'R2'}
COL.update(globals().get('COL_EXTRA',{})); BIG.update(globals().get('BIG_EXTRA',{}))
for z in ZONES:
    s=max(1,min(120//z.w,90//z.h)); a=np.zeros((z.h*s,z.w*s),np.uint8)
    for y in range(z.h):
        for x in range(z.w): a[y*s:y*s+s,x*s:x*s+s]=ci(COL[z.T[y][x]])
    for sp,x,y in z.obj:
        if sp.startswith('BAMBOO') or sp in('CAU','BANANA','BANYAN','GAO','BANGTREE','HOADAI'):
            a[max(0,y*s//16-s):y*s//16,max(0,x*s//16-1):x*s//16+1]=ci('F1' if sp!='GAO' else 'E2')
    for x0,y0,x1,y1 in z.solid:
        pass
    for sp,x,y in z.obj:
        if sp in BIG:
            sx=[r for r in z.solid if r[0]*16<=x<=(r[2]+1)*16 and r[1]*16<=y+16 and y-16<=(r[3]+1)*16]
            if sx: x0,y0,x1,y1=sx[0]; a[y0*s:(y1+1)*s,x0*s:(x1+1)*s]=ci(BIG[sp]); a[(y1+1)*s-1,x0*s:(x1+1)*s]=ci('K1')
    z.ms=s; add('MINI_'+z.key,Image.fromarray(a))
