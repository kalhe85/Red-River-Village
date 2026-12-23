# Trường Mây: hình và các khu của game trường phép trên núi Tản. Được tools/zones.py chạy khi GAME=tan.
# Dùng lại các hàm vẽ của art.py (person, roof, clumps, outline...) và lớp Zone của zones.py.
_n0=len(SPR)
SOLIDCH+='yj'
COL_EXTRA={'y':'X2','t':'J3','j':'J1'}
BIG_EXTRA={'HALL':'R3'}
SHW_EXTRA={'PINE':14,'LANTERN':5,'STELE':9,'CRANE0':5,'CRANE1':5,'BANNER0':3,'BANNER1':3,'BANNER2':3,'BANNER3':3}
def PAINT_EXTRA(z,M,hard,soft,isin,shade,n1,n2,n3,xx,yy):
    H,W=M.shape
    # biển mây quanh núi: những đụn mây tròn, sáng ở trên
    ym=isin(soft,'y')&~isin(hard,'gptkbj')
    ym|=isin(hard,'y')
    v=n1*.62+n2*.38
    shade(ym,['X1','X2','X3'],v,[.36,.6])
    puff=ym&(np.abs(v-.6)<.018); M[puff]=ci('Z0')
    puff=ym&(np.abs(v-.36)<.014)&(((xx+yy)&1)==0); M[puff]=ci('X0')
    # mép núi: đất đá lộ ra phía trên mây (mây ở ngay dưới)
    def up(a,k):
        r=np.roll(a,-k,0); r[-k:]=a[-1:]; return r
    land=~ym
    rim=land&up(ym,5); M[rim]=ci('J1'); M[land&up(ym,2)]=ci('J0'); M[rim&~up(ym,4)]=ci('J2')
    side=land&(np.roll(ym,1,1)|np.roll(ym,-1,1)); M[side]=ci('J1')
    # sân lát đá xanh
    tm=isin(hard,'t')
    if tm.any():
        r=yy//16; ox=(r%2)*8; bx=(xx+ox)//16; h=(bx*37+r*91)%5
        out=np.where(h==0,ci('J3'),ci('J2')).astype(np.uint8)
        out[(n3>.93)]=ci('J3'); out[(n3<.05)]=ci('J1')
        out[(yy%16==15)|((xx+ox)%16==15)]=ci('J1'); out[(yy%16==0)|((xx+ox)%16==0)]=ci('J3')
        M[tm]=out[tm]
        e=tm&~(np.roll(tm,1,0)&np.roll(tm,-1,0)&np.roll(tm,1,1)&np.roll(tm,-1,1)); M[e]=ci('J0')
    # vách đá núi
    jm=isin(hard,'j')
    if jm.any():
        shade(jm,['J0','J1','J2'],n1*.4+n2*.45+n3*.15,[.38,.62])
        cr=jm&(np.abs(n2-.5)<.02); M[cr]=ci('A0')
        M[jm&(n3>.985)]=ci('J3')
        moss=jm&~np.roll(jm,-3,0); M[moss]=ci('F1')
# ------------------------------------------------------------ hình
# giảng đường: nhà gỗ lớn trên nền đá, hai tầng mái cong, bậc thềm ở giữa
im=new(184,112);d=dr(im)
d.rectangle([6,98,177,111],fill=ci('J1'));d.line([6,98,177,98],fill=ci('J3'));d.line([6,104,177,104],fill=ci('J0'))
d.rectangle([76,98,107,111],fill=ci('J2'))
for y in(101,105,109): d.line([76,y,107,y],fill=ci('J0'))
d.rectangle([16,58,167,98],fill=ci('K2'));d.rectangle([16,58,167,62],fill=ci('K1'))
for i in range(9):
    x=18+i*18; d.rectangle([x,58,x+4,98],fill=ci('K1'));d.line([x,58,x,98],fill=ci('K3'))
for i in range(8):
    x=24+i*18
    if i in(3,4): d.rectangle([x,66,x+11,97],fill=ci('K3'));d.rectangle([x+1,68,x+10,97],fill=ci('E0'));d.rectangle([x+2,70,x+9,80],outline=ci('Z2'))
    else:
        d.rectangle([x,68,x+11,88],fill=ci('O0'));d.rectangle([x+1,69,x+10,87],fill=ci('L1'))
        for k in range(x+3,x+10,3): d.line([k,69,k,87],fill=ci('K3'))
        d.line([x+1,78,x+10,78],fill=ci('K3'))
d.line([91,68,91,97],fill=ci('K0'))
im=roof(im,4,32,179,60,26,11);d=dr(im)
im=roof(im,40,6,143,32,18,8);d=dr(im)
d.rectangle([70,36,113,46],fill=ci('H0'));d.rectangle([71,37,112,45],outline=ci('Z2'))
for x in range(77,108,7): d.rectangle([x,40,x+3,42],fill=ci('Z1'))
d.ellipse([86,0,97,9],fill=ci('H2'));d.ellipse([88,2,95,7],fill=ci('H3'))
add('HALL',outline(im),92,110)
# đèn đá
im=new(14,26);d=dr(im)
d.rectangle([5,14,8,23],fill=ci('J2'));d.line([5,14,5,23],fill=ci('J3'));d.rectangle([2,23,11,25],fill=ci('J1'));d.line([2,23,11,23],fill=ci('J3'))
d.rectangle([2,7,11,14],fill=ci('J2'));d.rectangle([4,8,9,13],fill=ci('Q1'));d.rectangle([5,9,8,12],fill=ci('Q0'));d.line([6,8,6,13],fill=ci('J1'))
d.polygon([(0,7),(13,7),(9,3),(4,3)],fill=ci('J1'));d.line([4,3,9,3],fill=ci('J3'));d.rectangle([6,0,7,3],fill=ci('J2'))
add('LANTERN',outline(im,'A0'),7,25)
# cờ bốn nhà: Long (xanh chàm), Lân (đỏ), Quy (ngọc), Phượng (vàng)
for k,(c1,c2,c3) in enumerate((('U2','U1','U3'),('E2','E1','E3'),('H2','H1','H3'),('Z1','Z2','Q0'))):
    im=new(18,44);d=dr(im)
    d.rectangle([2,2,3,43],fill=ci('K2'));d.point([2,1],fill=ci('Z1'));d.rectangle([1,0,4,1],fill=ci('Z2'))
    d.polygon([(4,4),(16,4),(16,26),(13,30),(10,26),(7,30),(4,26)],fill=ci(c1))
    d.line([4,4,16,4],fill=ci(c3));d.line([16,5,16,25],fill=ci(c2));d.line([5,25,15,25],fill=ci(c2))
    if k==0: d.line([7,9,12,9],fill=ci(c3));d.line([12,9,8,14],fill=ci(c3));d.line([8,14,13,14],fill=ci(c3));d.line([13,14,9,20],fill=ci(c3))      # rồng uốn
    if k==1: d.ellipse([7,9,13,15],outline=ci(c3));d.point([9,11],fill=ci('Z0'));d.point([11,11],fill=ci('Z0'));d.line([8,18,12,18],fill=ci(c3))      # mặt lân
    if k==2: d.polygon([(10,8),(14,12),(13,17),(7,17),(6,12)],outline=ci(c3));d.line([10,8,10,17],fill=ci(c3));d.line([6,12,14,12],fill=ci(c3))        # mai rùa
    if k==3: d.line([10,8,10,20],fill=ci('E2'));d.line([10,10,6,14],fill=ci('E2'));d.line([10,10,14,14],fill=ci('E2'));d.line([10,14,7,19],fill=ci('E2'));d.line([10,14,13,19],fill=ci('E2'))  # đuôi phượng
    add('BANNER%d'%k,outline(im),3,43)
# bia đá đặt trên lưng rùa
im=new(24,30);d=dr(im)
d.ellipse([1,20,22,29],fill=ci('J1'));d.ellipse([3,20,20,26],fill=ci('J2'));d.ellipse([19,21,23,25],fill=ci('J2'));d.point([22,22],fill=ci('O1'))
d.rectangle([6,4,17,22],fill=ci('J2'));d.pieslice([6,0,17,9],180,360,fill=ci('J2'));d.line([6,5,6,22],fill=ci('J3'));d.line([17,5,17,22],fill=ci('J1'))
for y in(8,11,14,17): d.line([9,y,14,y],fill=ci('J0'))
add('STELE',outline(im,'A0'),12,29)
# hạc
for f in(0,1):
    im=new(18,24);d=dr(im)
    d.line([8,16,8,22],fill=ci('A1'));d.line([11,16,11+f,22],fill=ci('A1'));d.line([7,23,9,23],fill=ci('A1'));d.line([10+f,23,12+f,23],fill=ci('A1'))
    d.ellipse([4,9,14,17],fill=ci('Z0'));d.ellipse([5,10,12,14],fill=ci('L3'));d.polygon([(12,12),(17,14),(14,17)],fill=ci('O1'))
    d.line([6,10,5,4-f],fill=ci('Z0'),width=2);d.ellipse([3,1-f+1,7,5-f+1],fill=ci('Z0'));d.point([5,2-f+1],fill=ci('E2'));d.point([4,3-f+1],fill=ci('O1'));d.line([0,4-f+1,3,4-f+1],fill=ci('S1'))
    add('CRANE%d'%f,outline(im,'A1'),9,23)
# thông núi
im=new(48,72);d=dr(im)
d.polygon([(22,70),(27,70),(26,30),(23,30)],fill=ci('K1'));d.line([24,30,24,70],fill=ci('K2'));d.line([22,66,19,70],fill=ci('K1'));d.line([27,66,30,70],fill=ci('K1'))
random.seed(41)
for cy,rx in((50,19),(38,16),(27,13),(17,9),(9,5)):
    clumps(im,24,cy,rx,5,int(rx*1.1),rmin=3.5,rmax=5.5,cols=('F0','F0','F1','F2','F3'))
add('PINE',outline(im,'F0'),24,70)
# người: thầy hiệu trưởng (áo chàm, tóc bạc, khăn xếp), bạn Sim (áo màu ngọc, tóc tết)
person('TUNG',hair='A5',cl=('U1','U0'),pt=('L2','L0'))
person('SIM',hair='O0',cl=('H2','H1'),pt=('A0','O0'),braid=1)
# ------------------------------------------------------------ màn tiêu đề
a=np.zeros((192,256),np.uint8)
for y in range(192):
    t=y/191
    for x in range(256):
        v=t*5+(((x*7+y*13)%5)-2)*.12
        a[y,x]=ci(['U0','U1','U2','U3','X1','X2'][max(0,min(5,int(v)))])
rt=np.random.RandomState(7)
for _ in range(46):
    x,y=rt.randint(0,256),rt.randint(0,70); a[y,x]=ci('Q3' if rt.rand()<.7 else 'Z0')
im=Image.fromarray(a);d=dr(im)
d.ellipse([196,18,224,46],fill=ci('Q0'));d.ellipse([200,20,222,42],fill=ci('Z0'));d.ellipse([207,25,212,30],fill=ci('Q0'));d.ellipse([213,33,216,36],fill=ci('Q0'))   # trăng
def peak(pts,c1,c2):
    d.polygon(pts,fill=ci(c1)); top=min(pts,key=lambda p:p[1]); d.polygon([top,(top[0]+26,top[1]+60),(top[0]+6,top[1]+60)],fill=ci(c2))
peak([(30,192),(78,92),(120,192)],'J0','J1'); peak([(150,192),(206,104),(256,170),(256,192)],'J0','J1')
peak([(70,192),(132,66),(196,192)],'J1','J2')
# trường trên đỉnh giữa
d.rectangle([118,62,146,72],fill=ci('K1'));d.polygon([(110,62),(154,62),(146,54),(118,54)],fill=ci('R1'));d.polygon([(120,54),(144,54),(138,48),(126,48)],fill=ci('R2'))
d.line([110,62,106,59],fill=ci('R1'));d.line([154,62,158,59],fill=ci('R1'));d.rectangle([129,65,134,72],fill=ci('Q1'));d.point([122,66],fill=ci('Q1'));d.point([141,66],fill=ci('Q1'))
a=arr(im).copy();yy,xx=np.mgrid[0:192,0:256]
for base,amp,per_,c,ph in((132,5,37,'X1',0),(146,6,29,'X2',11),(160,6,43,'X3',5),(176,5,31,'Z0',19)):   # biển mây nhiều lớp
    edge=base+amp*np.sin((xx+ph)*6.283/per_)+amp*.6*np.sin((xx*2+ph*3)*6.283/(per_*1.7)); a[yy>=edge]=ci(c)
im=Image.fromarray(a);d=dr(im)
for x,y,s in((44,52,1),(64,40,1),(88,50,1)):     # đàn hạc bay
    d.line([x-6*s,y-3,x,y],fill=ci('Z0'),width=2);d.line([x,y,x+6*s,y-4],fill=ci('Z0'),width=2);d.line([x,y,x+5,y+1],fill=ci('Z0'));d.point([x+6,y+1],fill=ci('E2'))
FS='/usr/share/fonts/truetype/dejavu/DejaVuSerif-Bold.ttf'
f=ImageFont.truetype(FS,30); t='Trường Mây'; d.fontmode='1'; w=d.textlength(t,font=f); tx=int(128-w/2)
for dx in range(-2,3):
    for dy in range(-2,4): d.text((tx+dx,4+dy),t,font=f,fill=ci('O0'))
d.text((tx,5),t,font=f,fill=ci('H2'));d.text((tx,4),t,font=f,fill=ci('Q0'))
f2=ImageFont.truetype(FS,12);t2='Học trò núi Tản';x2=int(128-d.textlength(t2,font=f2)/2)
for dx in(-1,0,1):
    for dy in(-1,0,1): d.text((x2+dx,42+dy),t2,font=f2,fill=ci('O0'))
d.text((x2,42),t2,font=f2,fill=ci('H3'))
add('TITLE',im)
# biểu tượng 32x32 của tệp .nds: mái trường trên đỉnh núi, trăng và mây (tools/icon.py lấy hình này)
im=Image.new('L',(32,32),ci('U1'));d=dr(im)
d.rectangle([0,0,31,9],fill=ci('U0'));d.ellipse([21,2,28,9],fill=ci('Q0'));d.point([4,4],fill=ci('Z0'));d.point([11,2],fill=ci('Z0'));d.point([16,7],fill=ci('Z0'))
d.polygon([(2,31),(9,17),(15,31)],fill=ci('J0'));d.polygon([(20,31),(26,19),(31,27),(31,31)],fill=ci('J0'))
d.polygon([(6,31),(16,12),(26,31)],fill=ci('J1'));d.polygon([(16,12),(26,31),(18,31)],fill=ci('J2'))
d.rectangle([12,10,20,13],fill=ci('K1'));d.polygon([(9,10),(23,10),(20,7),(12,7)],fill=ci('R2'));d.line([9,10,8,9],fill=ci('R2'));d.line([23,10,24,9],fill=ci('R2'));d.rectangle([15,11,17,13],fill=ci('Q1'))
a=arr(im).copy()
for base,amp,c,ph in((23,2,'X1',0),(26,2,'X2',5),(29,1,'Z0',2)):
    for x in range(32):
        e=int(round(base+amp*math.sin((x+ph)*6.283/11))); a[e:,x]=ci(c)
add('ICON',Image.fromarray(a))
_new={s_[0] for s_ in SPR[_n0:]}
def KEEP(n): return n in _new or n.startswith(('HERO_','HEROF_','BAY_')) or n in('CURSOR','BANG','PAPER')
# ------------------------------------------------------------ các khu
# Bến mây: đò của ông Bảy cập bến giữa biển mây, lối đá đi lên sân trường
B=Zone('BEN','Bến mây',24,18,'y')
B.rect('g',6,2,17,12); B.rect('g',9,0,14,2); B.rect('p',11,0,12,12); B.rect('k',11,13,12,15)
B.rect('t',10,5,13,7)
B.o('BOAT',14*16+4,15*16+6)
B.ot('STELE',8,6,(8,6,8,6)); B.ot('LANTERN',10,3,(10,3,10,3)); B.ot('LANTERN',13,3,(13,3,13,3))
B.tree('PINE',7,4); B.tree('PINE',16,4); B.tree('PINE',6,11); B.tree('PINE',17,10)
B.ot('HOADAI',15,7,(15,7,15,7))
B.warp(11,0,12,0,'SAN',19,27,1)
B.spot('START',11*16+8,12*16+10); B.spot('BAY',12*16+8,14*16+10); B.spot('CRANE',9*16+8,9*16+12)
# Sân trường: giảng đường tựa vách núi, sân đá, cờ bốn nhà, cây đa cổ
S_=Zone('SAN','Sân trường',40,30)
S_.rect('y',0,0,1,29); S_.rect('y',38,0,39,29); S_.rect('y',0,28,39,29)
S_.rect('j',2,0,37,3)
for i,x in enumerate(range(4,38,8)): S_.o('NUI%d'%(i%2),x*16+8,(3 if i%2 else 4)*16+2)
S_.o('HALL',20*16,9*16+14,(15,4,25,9))
S_.rect('t',12,10,28,18)
S_.rect('p',19,19,20,29); S_.rect('p',2,15,11,15); S_.rect('p',29,15,37,15)
for k,x in enumerate((13,15,25,27)): S_.ot('BANNER%d'%k,x,11,(x,11,x,11))
for x,y in((12,13),(28,13),(12,18),(28,18),(18,20),(21,20)): S_.ot('LANTERN',x,y,(x,y,x,y))
S_.o('BANYAN',7*16+8,12*16+8,(7,11,8,12)); S_.o('WELL',32*16+8,12*16+8,(32,11,32,12))
S_.ot('STELE',23,21,(23,21,23,21))
for x,y in((3,6),(6,5),(10,6),(30,6),(34,5),(36,7),(3,20),(5,24),(10,25),(15,24),(25,24),(30,25),(35,23),(36,19),(3,11),(36,11)): S_.tree('PINE',x,y)
for x,y in((10,20),(29,20),(33,18),(6,18)): S_.ot('HOADAI',x,y,(x,y,x,y))
S_.warp(19,29,20,29,'BEN',11,1,0)
S_.spot('TUNG',20*16,12*16+10); S_.spot('SIM',9*16+8,16*16+10); S_.spot('CRANE2',31*16+8,17*16+12)
