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
# ------------------------------------------------------------ dựng các khu
# Nhà mình: vườn, ao, ruộng giữ đúng chỗ cũ (G0X=3,G0Y=13; P0X=3,P0Y=21)
F=Zone('FARM','Nhà mình',40,30)
F.rect('p',19,0,20,27); F.rect('p',10,10,20,10); F.rect('p',21,11,39,11); F.rect('p',11,19,19,19); F.rect('p',5,11,5,12); F.rect('p',2,18,11,18); F.rect('p',10,11,10,18)
F.rect('b',2,8,9,10); F.rect('D',5,8,6,8); F.rect('W',11,8,11,9)
F.rect('v',3,13,8,16); F.rect('w',12,12,17,16); F.T[12][14]='k'; F.T[13][14]='k'; F.T[11][14]='p'
F.rect('o',2,20,11,26); F.rect('r',3,21,10,25)
F.rect('p',21,19,30,19); F.rect('v',23,14,30,17)                  # đất hoang, sau này mở rộng vườn
F.rect('o',23,22,36,26); F.rect('q',24,23,35,25)
F.solid.append((3,5,8,8))   # nhà mình do game vẽ theo cấp nhà
F.o('WELL',184,152,(11,8,11,9)); F.o('JAR',40,152,(2,9,2,9)); F.o('STRAW',232,150,(13,8,15,9))
for x in range(3,9):
    if x!=5: F.ot('FENCE',x,12); F.solid.append((x,12,x,12))
for y in range(12,17): F.ot('FENCE',2,y); F.solid.append((2,y,2,y))
for x,y in((34,146),(26,180),(284,118),(360,200),(380,212)): F.o('BANANA',x,y,((x)//16,(y-4)//16,(x)//16,(y-4)//16))
for x,y in((158,92),(170,128),(520,150),(600,130),(560,104)): F.o('CAU',x,y,((x)//16,(y-4)//16,(x)//16,(y-4)//16))
F.o('BANYAN',540,90,(32,4,35,5))
F.top_bamboo(1,gaps=[(18,21)])
F.bamboo_edge(gaps=[(39,11,39,11),(19,29,20,29)])
F.rect('#',0,0,39,0); F.rect('p',19,0,20,1)
# chuồng gà, ao vịt, chuồng lợn: hàng rào cố định, chuồng (X, Y, L) và máng ăn (M) do game vẽ (chuồng cũ hỏng hay đã sửa)
def pen(x0,y0,x1,y1,gate):
    for x in range(x0,x1+1):
        for y in(y0,y1):
            if (x,y)!=gate: F.ot('FENCE',x,y); F.solid.append((x,y,x,y))
    for y in range(y0+1,y1):
        for x in(x0,x1):
            if (x,y)!=gate: F.ot('FENCE',x,y); F.solid.append((x,y,x,y))
pen(22,3,29,8,(25,8)); F.rect('X',23,4,24,5); F.rect('M',28,7,28,7); F.rect('p',25,9,25,10)
pen(12,20,18,25,(15,20)); F.rect('Y',13,21,14,22); F.rect('w',16,22,17,24); F.rect('M',13,24,13,24)
pen(31,13,37,19,(34,13)); F.rect('L',32,14,33,15); F.rect('M',36,18,36,18); F.rect('p',34,12,34,12)
for x,y in((11,4),(14,4),(17,4)): F.node(0,x,y)          # bụi tre chặt được
for y in(14,16):
    for x in(24,26,28): F.node(3,x,y)                    # vườn chè: mua cây chè giống về trồng
F.rect('U',9,8,9,8); F.rect('O',17,9,17,9); F.spot('RUOU',9*16+8,8*16+14); F.spot('TRA',17*16+8,9*16+14)              # vò rượu góc sân, chum ướp trà bên đường; tránh chỗ chó mèo, gà nằm (DOG, HEN, HEN2)
F.warp(39,11,39,11,'VILLAGE',2,21,3); F.warp(19,0,20,0,'DIKE',12,20,1)
F.warp(5,8,6,8,'INSIDE',7,10,1); F.spot('DOG',136,164); F.spot('HEN',230,172); F.spot('HEN2',60,168)
# Xóm làng
V=Zone('VILLAGE','Xóm làng',56,40)
V.rect('p',27,0,28,39); V.rect('p',0,20,55,21)
V.rect('x',35,9,48,12); V.rect('p',36,13,37,19)                    # sân đình
V.o('DINH',41*16+12,142,(37,5,46,8)); V.o('BANYAN',32*16+8,120,(31,6,33,7))
V.rect('p',22,16,26,17); V.o('SHOP',24*16+8,15*16+6,(22,13,25,15))  # quán bà Cả
V.rect('m',31,23,47,31); V.rect('T',34,25,35,26); V.rect('T',38,25,39,26); V.rect('T',42,25,43,26)   # lều và hàng ngay sau lều                   # chợ phiên
V.rect('p',9,10,14,11); V.o('HUT',11*16+8,9*16+14,(9,7,14,9))       # nhà cụ Đồ
V.rect('p',11,12,11,19); V.ot('JAR',8,10,(8,10,8,10))
V.rect('p',9,29,14,30); V.o('HUT',11*16+8,28*16+14,(9,26,14,28))    # nhà bé Tí
V.rect('p',11,22,11,28)
V.rect('p',49,33,54,34); V.o('HUT',51*16+8,32*16+14,(49,30,54,32))  # nhà cô Lụa
V.rect('p',48,22,48,33)
V.rect('b',15,29,22,31); V.o('HOUSE',18*16+12,28*16+14,(16,25,21,28))   # nhà và lò rèn bác Thiết
V.rect('w',14,33,21,37); V.T[33][17]='k'; V.T[34][17]='k'                  # ao làng
V.o('WELL',30*16+8,17*16+8,(30,17,30,17)); V.rect('W',30,17,30,17)
for x,y in((20,9),(16,13),(5,24),(24,34),(45,17),(51,15),(52,26),(40,36),(6,35)): V.tree('CAU' if (x+y)%2 else 'BANANA',x,y)
V.ot('GATE',27,38,None,dx=24,dy=14); V.solid+= [(26,38,26,39),(29,38,29,39)]
V.top_bamboo(1,gaps=[(26,29)])
V.bamboo_edge(gaps=[(0,20,0,21),(55,20,55,21),(27,39,28,39)])
V.rect('#',0,0,55,0); V.rect('p',27,0,28,1)
V.warp(0,20,0,21,'FARM',37,11,2); V.warp(27,0,28,0,'DIKE',44,20,1); V.warp(55,20,55,21,'PAGODA',2,19,3); V.warp(27,39,28,39,'FIELD',27,1,0)
V.spot('CHIEF',41*16+12,174); V.spot('BACA',24*16+4,16*16+12); V.spot('LUA',38*16+8,27*16+14); V.spot('CUDO',12*16+8,11*16+8); V.spot('TI',20*16,24*16)
V.spot('LUAHOME',50*16+8,33*16+12); V.spot('THIET',19*16+8,30*16+8)
V.o('FORGE',22*16,30*16+8,(21,29,22,30))
V.rect('p',49,7,54,8); V.o('HUT',51*16+8,6*16+14,(49,4,54,6))           # nhà lão Hạc, góc đông bắc
# nhân vật truyện xưa (chỉ ra mặt vào mùa của truyện)
V.spot('LAOHAC',50*16+8,8*16+10); V.spot('VANG',52*16+8,8*16+12); V.spot('SON',25*16+8,19*16+10); V.spot('TAM',6*16+8,19*16+10)
V.spot('VAN',15*16+8,11*16+10); V.spot('THANH',8*16+8,30*16+10); V.spot('MO',34*16+8,13*16+10)
# chợ phiên đông người: người bán sau lều, người mua trước lều, trẻ con theo mẹ đi chợ
V.spot('KHACH0',35*16,27*16+14); V.spot('KHACH3',43*16,27*16+14); V.spot('KHACH1',33*16+8,29*16+10); V.spot('KHACH2',41*16+8,29*16+12); V.spot('KHACH4',46*16+8,28*16+10)
V.spot('KHACH5',32*16+8,24*16+10); V.spot('KHACH6',45*16+8,24*16+12)
V.spot('KID3',36*16+8,30*16+10); V.spot('KID4',40*16+8,30*16+12)
V.spot('STALL1',35*16,26*16+6); V.spot('STALL2',39*16,26*16+6); V.spot('STALL3',43*16,26*16+6); V.spot('FLAG',37*16,100)
# Đê sông Hồng: sông, bãi bồi, mặt đê
K=Zone('DIKE','Đê sông Hồng',60,22)
K.rect('~',0,0,59,5); K.rect('s',0,6,59,10); K.rect('c',3,7,14,9); K.rect('c',38,7,52,9)
K.rect('k',30,3,31,5); K.o('BOAT',33*16,4*16+4)
K.rect('p',30,6,31,11); K.rect('d',0,12,59,13); K.rect('p',12,14,13,21); K.rect('p',44,14,45,21)
K.o('MIEU',22*16+8,11*16+12,(22,11,22,11))
# chân đê phía làng: vài khóm tre thưa, ruộng rau, cây chuối; ra mép dưới là lũy tre
for x in(2,7,20,25,34,51,56):
    K.o('BAMBOO%d'%(x%2),x*16+12,16*16+4); K.T[15][x]='#'; K.T[15][x+1]='#'
K.rect('v',17,17,22,18); K.rect('v',50,17,55,18)
for x,y in((5,18),(29,17),(37,19),(9,19)): K.tree('CAU' if x%2 else 'BANANA',x,y)
K.rect('#',0,21,59,21); K.rect('#',0,14,0,21); K.rect('#',59,14,59,21); K.rect('p',12,14,13,21); K.rect('p',44,14,45,21)
for x in range(0,60,4):
    if not(9<=x<=16 or 41<=x<=48): K.o('BAMBOO%d'%(x//4%2),x*16+8,21*16+10)
K.warp(12,21,13,21,'FARM',19,1,0); K.warp(44,21,45,21,'VILLAGE',27,1,0)
K.spot('BAY',29*16+8,6*16+12); K.spot('THINO',44*16+8,11*16+10)
K.spot('KID0',20*16+8,8*16+10); K.spot('KID1',23*16+8,7*16+12); K.spot('KID2',36*16+8,8*16+10)   # trẻ con chơi trên bãi sông
K.warp(59,12,59,13,'TOWN',2,15,3)                                   # theo mặt đê lên phố huyện
# Cánh đồng và đầm sen
D=Zone('FIELD','Cánh đồng',56,40)
D.rect('p',27,0,28,10); D.rect('o',2,10,53,37); D.rect('p',2,10,55,10)
for x0 in(3,15,40):
    for y0 in(12,22):
        D.rect('q',x0,y0,x0+9,y0+7)
D.rect('p',27,11,28,37); D.rect('w',31,13,38,31); D.rect('k',29,21,30,21)
for x in range(31,39,2):
    for y in range(13,32,3): D.deco.append(('lotus',x*16+8+(y%2)*6,y*16+8))
for x,y in((31,15),(31,19),(31,25),(38,14),(38,20),(38,28)): D.node(1,x,y)   # khóm sen hái được
D.o('GAO',22*16+8,6*16+12,(22,6,22,6)); D.o('MIEU',33*16+8,6*16+12,(33,6,33,6)); D.o('STRAW',8*16,7*16+8,(7,6,8,7))
D.top_bamboo(1,gaps=[(26,29)])
D.bamboo_edge(gaps=[(27,0,28,0),(55,10,55,10)])
D.rect('#',0,0,55,0); D.rect('p',27,0,28,1)
D.warp(27,0,28,0,'VILLAGE',27,37,1); D.warp(55,10,55,10,'NGHIA',2,13,3)   # bờ ruộng phía đông ra nghĩa trang làng
D.spot('DAU',11*16+8,7*16+10); D.spot('BUFF',20*16,9*16+8); D.spot('MAN',11*16+8,11*16+8); D.spot('MIT',30*16,17*16+8)
# Chùa làng
C=Zone('PAGODA','Chùa làng',40,30)
C.rect('p',0,19,19,19); C.rect('p',0,18,19,18); C.rect('p',19,12,20,23)
C.rect('b',11,9,28,15); C.o('TEMPLE',20*16,8*16+14,(15,4,25,8)); C.o('BELL',13*16+8,9*16+14,(13,8,13,9))
C.ot('TAMQUAN',19,17,None,dx=16,dy=14); C.solid+=[(16,16,18,17),(21,16,23,17)]
C.rect('w',3,22,10,27)
for x in range(3,11,2):
    for y in range(22,28,2): C.deco.append(('lotus',x*16+8,y*16+8))
C.o('BANYAN',31*16,12*16+4,(30,10,32,11))
for x,y in((7,10),(9,14),(33,20),(28,25),(14,25)): C.tree('CAU',x,y)
C.top_bamboo(1)
C.bamboo_edge(gaps=[(0,18,0,19)])
C.rect('#',0,0,39,0)
C.warp(0,18,0,19,'VILLAGE',53,20,2)
C.spot('MONK',20*16,10*16+12)

# Phố huyện: phố lát gạch, dãy nhà ống, chợ huyện họp hằng ngày, hiệu đồ nghề
T=Zone('TOWN','Phố huyện',48,30)
T.rect('#',0,0,47,0); T.rect('#',0,29,47,29); T.rect('#',47,0,47,29); T.rect('#',0,0,0,29)
T.rect('x',0,14,46,16); T.rect('x',22,17,25,20); T.rect('m',6,21,41,27)
for i,x in enumerate((3,10,17,30,37,43)):
    T.o('SHOPH%d'%(i%3),x*16+16,13*16+10,(x,9,x+3,13))
T.rect('x',2,7,45,8); T.rect('x',22,9,25,13)                                       # phố sau
for i,x in enumerate(range(2,45,6)):
    if not 19<=x<=26: T.o('SHOPH%d'%((i+1)%3),x*16+16,6*16+10,(x,2,x+3,6))
T.o('BANGTREE',23*16+8,5*16+12,(23,5,23,5))
T.o('MARKET',24*16,24*16+6,(19,20,29,24))
for x in(2,44): T.o('BANGTREE',x*16+8,20*16+12,(x,20,x,20))
for x in(4,43): T.o('BANGTREE',x*16+8,27*16+12,(x,27,x,27))
for x in(11,20,28,36): T.o('LAMP',x*16+8,17*16+12,(x,17,x,17))
for x in(9,14,33,38): T.o('STALL%d'%(x%3+1),x*16+8,(23 if x in(9,38) else 26)*16+6,(x-1,(21 if x in(9,38) else 24),x+1,(23 if x in(9,38) else 26)))   # chắn cả hàng sau sạp: không đứng khuất sau mái
T.rect('p',0,15,1,15)
T.warp(0,14,0,16,'DIKE',57,12,2)
T.spot('HANG',24*16+8,25*16+12); T.spot('SAT',11*16+8,14*16+12)
T.spot('KID5',18*16+8,27*16+10); T.spot('KID6',30*16+8,27*16+10)   # trẻ con chơi ở chợ huyện
T.spot('LIEN',31*16+8,16*16+10); T.spot('AN',33*16+8,16*16+10); T.spot('COM',16*16+8,19*16+10)
# Nghĩa trang làng: ngoài cánh đồng, lũy tre, cây hoa đại, mộ bà, am thờ chúng sinh
N=Zone('NGHIA','Nghĩa trang làng',36,26)
N.rect('p',0,13,35,13); N.rect('p',17,4,18,22); N.rect('p',6,7,30,7); N.rect('p',6,19,30,19)
N.o('MIEU',4*16+8,11*16+12,(4,11,4,11)); N.rect('I',4,11,4,11)            # am thờ ở lối vào
N.o('GRAVEBA',22*16+8,10*16+14,(21,10,23,10)); N.rect('G',21,10,23,10)    # mộ bà
graves=[(9,5),(12,5),(24,5),(27,5),(30,5),(9,10),(12,10),(27,10),(30,10),(9,16),(12,16),(22,16),(25,16),(28,16),(31,16),(9,22),(13,22),(23,22),(27,22)]
for i,(x,y) in enumerate(graves):
    N.o('GRAVE%d'%((x*3+y)%2),x*16+8,y*16+14,(x,y,x,y)); N.rect('R',x,y,x,y)
for x,y in((15,9),(20,16),(33,12),(7,16),(15,21),(32,21)): N.o('HOADAI',x*16+8,y*16+12,(x,y,x,y))
N.top_bamboo(1)
N.bamboo_edge(gaps=[(0,13,0,13),(35,13,35,13)])
N.rect('#',0,0,35,0)
N.warp(0,13,0,13,'FIELD',53,10,2); N.warp(35,13,35,13,'NUI',2,15,3)   # lối lên đồi núi
N.spot('GRAVEBA',22*16+8,11*16+12); N.spot('AM',4*16+8,12*16+12)
# Đồi núi: núi đá vôi phía bắc, suối, nhà ông lang, đồi chè, rừng tre, cây thuốc nam
U=Zone('NUI','Đồi núi',44,30)
U.rect('#',0,0,43,5)
for i,x in enumerate(range(2,44,7)): U.o('NUI%d'%(i%2),x*16+8,(5 if i%2 else 6)*16+14)
U.rect('p',0,15,25,15); U.rect('p',12,10,12,14); U.rect('p',25,8,25,26); U.rect('p',26,17,42,17); U.rect('p',26,10,42,10)
U.rect('w',6,6,7,29); U.rect('k',6,15,7,15)                                   # suối nhỏ, cầu gỗ
U.o('HUT',12*16+8,8*16+14,(9,6,14,8)); U.ot('JAR',15,8,(15,8,15,8))           # nhà ông lang
for y in(8,12):
    for x in range(27,43):
        if (x,y) not in((30,8),(34,8),(38,8),(30,12),(34,12),(38,12)) and x%2==1: U.ot('CHE1',x,y,(x,y,x,y))
for x,y in((30,8),(34,8),(38,8),(30,12),(34,12),(38,12)): U.node(2,x,y)          # chè dại hái được
for x,y in((28,20),(31,22),(34,20),(37,22),(40,20),(29,25),(35,25),(41,25)): U.node(0,x,y)   # rừng tre
for x,y in((27,27),(33,27),(39,27),(43,22)): U.o('BAMBOO%d'%(x%2),x*16+8,y*16+14); U.T[y][min(43,x)]='#'
for x,y,k in((3,9,4),(10,12,5),(15,13,6),(4,20,7),(9,22,8),(14,18,9),(18,12,4),(20,20,5),(3,25,6),(16,25,7),(21,9,8),(22,24,9)): U.node(k,x,y)  # cây thuốc
for x,y in((2,12),(17,7),(20,17),(11,26),(23,12),(4,17)): U.o('ROCK',x*16+8,y*16+14,(x,y,x,y))
for x,y in((9,18),(18,22),(14,27)): U.tree('CAU',x,y)
U.bamboo_edge(gaps=[(0,15,0,15)])
U.warp(0,15,0,15,'NGHIA',34,13,2)
U.spot('LANG',12*16+8,9*16+12)
# Trong nhà: nhà ba gian. Gian trái là bếp, gian giữa thờ tổ tiên, gian phải có giường
Q=Zone('INSIDE','Trong nhà',16,12,'f')
Q.rect('V',0,0,15,2); Q.rect('V',0,0,0,11); Q.rect('V',15,0,15,11); Q.rect('V',0,11,15,11); Q.rect('f',7,11,8,11)
Q.rect('S',1,3,2,4); Q.o('STOVE',2*16,4*16+14); Q.rect('C',4,3,4,3); Q.o('CUPBOARD',4*16+8,3*16+14)
Q.rect('J',1,9,1,9); Q.o('CHUM',1*16+8,9*16+14)
Q.rect('A',6,3,9,4); Q.o('ALTAR',8*16,4*16+6); Q.deco.append(('mat',6*16,6*16+8))
Q.rect('Z',12,3,14,4); Q.o('BED',13*16+8,4*16+14); Q.rect('H',13,9,14,9); Q.o('CHEST',14*16,9*16+14)
Q.warp(7,11,8,11,'FARM',5,9,0)
Q.spot('HOME',13*16+8,5*16+12)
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
print('o 16x16 khac nhau:',len(TILEB),'=',len(TILEB)*256//1024,'KB')
# bản đồ nhỏ cho màn dưới
COL={'K':'F1','E':'F2','U':'K1','O':'R1','G':'L3','R':'L1','I':'R2','X':'S1','Y':'S1','L':'B1','M':'K2','f':'B2','V':'K1','Z':'S3','S':'D1','A':'E1','C':'K2','J':'D1','H':'K2','~':'W1','d':'S3','g':'G2','p':'D4','b':'B2','x':'B2','m':'D3','T':'D3','v':'M2','w':'W2','k':'K3','o':'G1','r':'W3','q':'G3','s':'S3','c':'V1','#':'F1','D':'B2','W':'B2','B':'F1'}
BIG={'NUI0':'A2','NUI1':'A2','SHOPH0':'R3','SHOPH1':'R3','SHOPH2':'R3','MARKET':'R2','HOUSE':'R3','HOUSE0':'S2','DINH':'R3','TEMPLE':'R3','HUT':'S2','SHOP':'S2','TAMQUAN':'R2','GATE':'R2','MIEU':'R2','BELL':'R2'}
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
