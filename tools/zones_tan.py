# Trường Mây: hình và các khu của game trường phép trên núi Tản. Được tools/zones.py chạy khi GAME=tan.
# Dùng lại các hàm vẽ của art.py (person, roof, clumps, outline...) và lớp Zone của zones.py.
_n0=len(SPR)
SOLIDCH+='yjuhao'
COL_EXTRA={'y':'X2','t':'J3','j':'J1','n':'K3','u':'K1','e':'J1','h':'A0','a':'W1','o':'O0'}
BIG_EXTRA={'HALL':'R3','NHASAN':'S2'}
SHW_EXTRA={'PINE':14,'LANTERN':5,'STELE':9,'CRANE0':5,'CRANE1':5,'BANNER0':3,'BANNER1':3,'BANNER2':3,'BANNER3':3,
  'DA':7,'LANTERN0':5,'RUA0':12,'RUA1':12,'MANGDA':5,'BIEN':5,'RAO':0,'DOM0':5,'DOM1':5,'DOMN0':4,'DOMN1':4,'NGHE0':8,'NGHE1':8,'NOI':7,'CHUONG':16,
  'PHALE':6,'TUONGPH':12,'TUONGQUY':14,'TUONGLAN':12,'TUONGLONG':14,'BENGOC':6,'TLKIM0':5,'TLKIM1':5,'TLMOC0':5,'TLMOC1':5,'TLTHO0':5,'TLTHO1':5,'TLNUOC0':5,'TLNUOC1':5}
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
    # sàn gỗ nhà sàn, giảng đường: ván nằm ngang, so le
    nm=isin(hard,'n')
    if nm.any():
        r=yy//8; ox=(r%3)*11; bx=(xx+ox)//32; h=(bx*29+r*53)%7
        out=np.where(h<2,ci('K4'),ci('K3')).astype(np.uint8)
        out[(n3>.9)]=ci('K4'); out[(yy%8==7)]=ci('K1'); out[((xx+ox)%32==31)]=ci('K2'); out[(yy%8==0)]=ci('K4')
        M[nm]=out[nm]
    # vách gỗ: ván đứng, xà trên, chân vách
    um=isin(hard,'u')
    if um.any():
        out=np.where((xx//8)%2==0,ci('K2'),ci('K1')).astype(np.uint8); out[xx%8==0]=ci('K0'); out[(n3>.95)]=ci('K3')
        out[yy<5]=ci('K1'); out[yy==5]=ci('K0'); out[(yy>=44)&(yy<48)]=ci('K0')
        side=(xx<16)|(xx>=W-16)|(yy>=H-16); out[side]=ci('K1'); out[side&((xx%16==0)|(yy%16==0))]=ci('K0')
        M[um]=out[um]
    # nền hang, vách hang, suối ngầm
    em=isin(hard,'e')
    if em.any():
        shade(em,['J0','J1','J2'],n1*.45+n2*.45+n3*.1,[.3,.72]); M[em&(n3>.985)]=ci('A0'); M[em&(n3<.012)]=ci('J3')
    hm=isin(hard,'h')
    if hm.any():
        shade(hm,['O1','A0','A1'],n1*.5+n2*.4+n3*.1,[.42,.66])
        def dn(a,k):
            r=np.roll(a,k,0); r[:k]=a[:1]; return r
        face=hm&~dn(~np.roll(hm,-14,0)&~hm,0)&np.roll(~hm,-14,0)     # mặt vách: 14 điểm phía trên nền hang
        shade(face,['A0','A1','J0'],n2*.6+n3*.4,[.3,.6]); M[face&(xx%9==0)&(n3>.3)]=ci('O1')
        lip=hm&np.roll(~hm,-1,0); M[lip]=ci('O1')
    am=isin(hard,'a')
    if am.any():
        shade(am,['U0','W0','W1'],n1*.5+n2*.4,[.3,.62]); rip=am&(n2>.6)&((yy%7)==3)&(((xx+yy*3)%14)<4); M[rip]=ci('W2')
        M[am&~np.roll(am,3,0)]=ci('O1'); M[am&(n3>.99)]=ci('Q3')
    # khe sâu trong hang: tối dần xuống dưới, mép trên lộ vách đá
    om=isin(hard,'o')
    if om.any():
        shade(om,['O0','O1','U0'],n1*.5+n2*.5,[.55,.85])
        M[om&~np.roll(om,7,0)]=ci('A0'); M[om&~np.roll(om,3,0)]=ci('J0'); M[om&~np.roll(om,1,0)]=ci('J1')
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
# ------------------------------------------------------------ giai đoạn 2: học trò, thầy cô, nhà sàn, lớp học, vườn, hang
# áo học trò theo màu nhà: Long chàm, Lân đỏ, Quy ngọc, Phượng vàng. HS<g><k>: g 0 bạn trai, 1 bạn gái; k là nhà
for k,cl in enumerate((('U2','U1'),('E2','E1'),('H2','H1'),('Z1','Z2'))):
    person('HS0%d'%k,hair='O0',cl=cl,pt=('A1','A0'))
    person('HS1%d'%k,hair='C0',cl=cl,pt=('A1','A0'),braid=1)
person('COVAN',hair='O0',cl=('P2','P1'),pt=('L2','L0'),kerchief='X1')        # cô Vân dạy Bùa chú: áo hồng cánh sen, khăn vấn màu mây
person('SAM',hat=1,cl=('V1','V0'),pt=('C1','C0'),skin=('N1','N0'))        # thầy Sâm dạy Thảo dược: nón lá, áo xanh lá
person('KHAI',hair='O0',cl=('U1','U0'),pt=('A1','A0'),kerchief='U3')       # anh Khải lớp trên, nhà Long
# nhà sàn: nhà gỗ trên cột, mái lá, cầu thang ở giữa
def nhasan():
    im=new(112,88);d=dr(im)
    d.rectangle([10,62,101,84],fill=ci('O0'))                                   # gầm sàn tối
    for x in(10,34,74,98): d.rectangle([x,58,x+3,86],fill=ci('K1'));d.line([x,58,x,86],fill=ci('K3'))
    d.rectangle([6,56,105,62],fill=ci('K2'));d.line([6,56,105,56],fill=ci('K4'));d.line([6,62,105,62],fill=ci('K0'))
    d.rectangle([12,30,99,56],fill=ci('K3'))
    for x in range(12,100,7): d.line([x,30,x,56],fill=ci('K2'))
    d.rectangle([12,30,99,33],fill=ci('K1'))
    for x in(22,76):                                                           # cửa sổ chấn song
        d.rectangle([x,38,x+13,50],fill=ci('O0'));d.rectangle([x+1,39,x+12,49],fill=ci('Q1'))
        for k in range(x+4,x+12,3): d.line([k,39,k,49],fill=ci('K1'))
    d.rectangle([47,36,64,56],fill=ci('K0'));d.rectangle([49,38,62,56],fill=ci('E0'));d.line([55,38,55,56],fill=ci('K0'))
    for i in range(6):                                                         # cầu thang
        y=58+i*5; d.rectangle([46-i,y,65+i,y+2],fill=ci('K4'));d.line([46-i,y+3,65+i,y+3],fill=ci('K1'))
    d.line([45,57,38,87],fill=ci('K2'));d.line([66,57,73,87],fill=ci('K2'))
    im=thatch(im,2,4,109,32,22)
    return outline(im)
add('NHASAN',nhasan(),56,86)
# hàng rào tre thấp quanh vườn thuốc
im=new(16,14);d=dr(im)
for x in(1,6,11): d.rectangle([x,2,x+2,13],fill=ci('S2'));d.line([x,2,x,13],fill=ci('S3'));d.point([x+1,1],fill=ci('S3'))
d.line([0,5,15,5],fill=ci('S1'));d.line([0,10,15,10],fill=ci('S1'))
add('RAO',outline(im,'S0'),8,13)
# luống thuốc (trang trí): mấy khóm lá
for k,(c1,c2,c3) in enumerate((('F2','F3','P2'),('V1','V2','Z1'),('F1','F3','E2'))):
    im=new(16,14);d=dr(im)
    for x,y in((3,9),(8,7),(12,10)):
        d.line([x,y+3,x,y],fill=ci(c1));d.line([x,y,x-2,y-2],fill=ci(c2));d.line([x,y,x+2,y-2],fill=ci(c2));d.point([x,y-2],fill=ci(c3))
    add('HERB%d'%k,outline(im,'F0'),8,13)
# cỏ sao: 4 mức lớn, lá hình sao phát sáng khi chín
for k in range(4):
    im=new(16,20);d=dr(im)
    if k==0: d.line([8,18,8,15],fill=ci('V1'));d.point([7,15],fill=ci('V2'));d.point([9,14],fill=ci('V2'))
    if k>=1:
        h=(0,7,11,13)[k]; d.line([8,18,8,18-h],fill=ci('F2'))
        for y,s in((16,1),(13,-1),(10,1))[:k+0 if k<3 else 3]:
            if 18-h<y: d.line([8,y,8+3*s,y-2],fill=ci('F3'));d.point([8+4*s,y-2],fill=ci('V2'))
    if k>=2: d.ellipse([6,18-h-2,10,18-h+2],fill=ci('V2'))
    if k==3:
        cx,cy=8,4
        for dx,dy in((0,-3),(3,-1),(2,3),(-2,3),(-3,-1)): d.line([cx,cy,cx+dx,cy+dy],fill=ci('Q2'))
        d.rectangle([cx-1,cy-1,cx+1,cy+1],fill=ci('Q0'));d.point([cx,cy],fill=ci('Z0'))
    add('COSAO%d'%k,outline(im,'F0') if k else im,0,4)
# biểu tượng 16x16: phép Gọi mưa, phép Gọi nắng, hạt cỏ sao, lá cỏ sao
im=new(16,16);d=dr(im)
d.ellipse([1,3,8,9],fill=ci('X2'));d.ellipse([5,1,13,8],fill=ci('X3'));d.ellipse([8,4,15,10],fill=ci('X2'));d.rectangle([3,7,13,10],fill=ci('X2'));d.line([3,10,13,10],fill=ci('X0'))
for x in(4,8,12): d.line([x,12,x-1,15],fill=ci('W3'))
add('I_MUA',outline(im,'U0'))
im=new(16,16);d=dr(im)
for a in range(8):
    x=7.5+7*math.cos(a*.785);y=7.5+7*math.sin(a*.785); d.line([7.5+4*math.cos(a*.785),7.5+4*math.sin(a*.785),x,y],fill=ci('Z2'))
d.ellipse([4,4,11,11],fill=ci('Z1'));d.ellipse([5,5,9,9],fill=ci('Q0'))
add('I_NANG',outline(im,'S0'))
im=new(16,16);d=dr(im);d.polygon([(4,5),(11,5),(13,14),(2,14)],fill=ci('S2'));d.rectangle([5,3,10,5],fill=ci('S3'));d.line([4,6,11,6],fill=ci('E1'))
for x,y in((6,10),(9,9),(8,12)): d.point([x,y],fill=ci('Q2'))
add('I_HAT',outline(im,'K0'))
im=new(16,16);d=dr(im)
for dx,dy in((0,-6),(6,-2),(4,5),(-4,5),(-6,-2)): d.line([8,8,8+dx,8+dy],fill=ci('V2'),width=2)
d.ellipse([6,6,10,10],fill=ci('Q2'));d.point([8,8],fill=ci('Z0'));d.line([8,10,8,15],fill=ci('F2'))
add('I_LA',outline(im,'F0'))
# ----- trong nhà: bàn học, cửa sổ nhìn ra mây, giá sách, hoành phi, bàn thấp của học trò, chiếu
im=new(40,30);d=dr(im)
d.rectangle([1,10,38,16],fill=ci('K3'));d.line([1,10,38,10],fill=ci('K4'));d.line([1,16,38,16],fill=ci('K1'))
for x in(3,34): d.rectangle([x,16,x+2,28],fill=ci('K1'))
d.rectangle([6,5,15,10],fill=ci('L2'));d.line([6,7,15,7],fill=ci('A2'));d.line([6,9,13,9],fill=ci('A2'))      # tờ giấy
d.rectangle([22,3,24,10],fill=ci('S2'));d.rectangle([21,8,29,10],fill=ci('A1'))                              # ống bút, nghiên mực
d.line([26,2,27,8],fill=ci('K1'));d.point([26,1],fill=ci('O1'))
add('DESK',outline(im),20,28)
im=new(34,28);d=dr(im)
d.rectangle([0,0,33,27],fill=ci('K1'));d.rectangle([2,2,31,25],fill=ci('X1'))
d.ellipse([4,12,18,24],fill=ci('X3'));d.ellipse([14,8,30,22],fill=ci('X2'));d.rectangle([2,20,31,25],fill=ci('X3'));d.ellipse([22,4,27,9],fill=ci('Q0'))
d.line([16,2,16,25],fill=ci('K1'));d.line([2,13,31,13],fill=ci('K1'))
add('WINDOW',im,17,27)
im=new(34,46);d=dr(im)
d.rectangle([1,1,32,44],fill=ci('K1'));d.rectangle([3,3,30,42],fill=ci('K0'))
for i,y in enumerate((3,16,29)):
    d.line([3,y+12,30,y+12],fill=ci('K3'))
    for j in range(6):
        c=('E1','U2','H1','S2','P1','L1')[(i*2+j)%6]; x=4+j*4+(j>3)
        if (i+j)%4==3: d.ellipse([x,y+6,x+5,y+11],fill=ci('L2'));d.point([x+2,y+8],fill=ci('E1'))    # cuộn giấy
        else: d.rectangle([x,y+2+(j%2),x+3,y+11],fill=ci(c));d.line([x,y+4+(j%2),x+3,y+4+(j%2)],fill=ci('Z1'))
add('SHELF',outline(im),17,45)
im=new(84,24);d=dr(im)
d.rectangle([0,0,83,23],fill=ci('K1'));d.rectangle([2,2,81,21],fill=ci('E0'));d.rectangle([3,3,80,20],outline=ci('Z2'))
for k in range(4):      # bốn hoa văn vàng trên hoành phi (hình mây cuộn, không phải chữ)
    x=13+k*16
    d.polygon([(x+4,6),(x+9,12),(x+4,18),(x-1,12)],outline=ci('Z1'));d.rectangle([x+3,11,x+5,13],fill=ci('Q0'))
add('HOANH',im,42,23)
im=new(30,20);d=dr(im)
d.rectangle([1,6,28,10],fill=ci('K3'));d.line([1,6,28,6],fill=ci('K4'));d.line([1,10,28,10],fill=ci('K1'))
for x in(3,25): d.rectangle([x,10,x+1,16],fill=ci('K1'))
d.rectangle([8,3,16,6],fill=ci('L2'));d.line([9,4,14,4],fill=ci('A2'));d.rectangle([20,2,22,6],fill=ci('S2'))
d.ellipse([9,14,21,19],fill=ci('E1'));d.ellipse([10,14,20,17],fill=ci('E2'))       # đệm ngồi
add('BANHOC',outline(im),15,18)
# ----- rừng trúc, hang
# cửa hang trong vách đá
im=new(52,52);d=dr(im)
d.ellipse([0,0,51,70],fill=ci('J1'));d.ellipse([4,4,47,70],fill=ci('J2'));d.ellipse([10,12,41,70],fill=ci('O1'));d.ellipse([14,18,37,70],fill=ci('U0'))
for x,y in((8,10),(40,14),(24,5)): d.line([x,y,x+3,y+2],fill=ci('F2'));d.point([x+1,y-1],fill=ci('F3'))
for x,y in((20,30),(30,26),(25,38)): d.point([x,y],fill=ci('Q2'))
add('CUAHANG',outline(im,'A0'),26,51)
# đèn đá chưa thắp
im=new(14,26);d=dr(im)
d.rectangle([5,14,8,23],fill=ci('J2'));d.line([5,14,5,23],fill=ci('J3'));d.rectangle([2,23,11,25],fill=ci('J1'));d.line([2,23,11,23],fill=ci('J3'))
d.rectangle([2,7,11,14],fill=ci('J2'));d.rectangle([4,8,9,13],fill=ci('O1'));d.line([6,8,6,13],fill=ci('J1'))
d.polygon([(0,7),(13,7),(9,3),(4,3)],fill=ci('J1'));d.line([4,3,9,3],fill=ci('J3'));d.rectangle([6,0,7,3],fill=ci('J2'))
add('LANTERN0',outline(im,'A0'),7,25)
# cửa đá chắn lối, khắc mặt trời
im=new(18,34);d=dr(im)
d.rounded_rectangle([0,0,17,33],3,fill=ci('J1'));d.rounded_rectangle([1,1,15,31],3,fill=ci('J2'));d.line([2,2,2,30],fill=ci('J3'))
d.ellipse([5,8,12,15],outline=ci('J0'));d.point([8,11],fill=ci('J0'));d.point([9,12],fill=ci('J0'))
for dx,dy in((0,-6),(0,6),(-6,0),(6,0)): d.point([8+dx,11+dy],fill=ci('J0'));d.point([9+dx,12+dy],fill=ci('J0'))
d.line([3,22,14,22],fill=ci('J0'));d.line([3,26,14,26],fill=ci('J0'))
add('CUADA',outline(im,'A0'),9,31)
# tảng đá đẩy được, đá kê chân dưới nước
im=new(16,18);d=dr(im)
d.ellipse([0,2,15,17],fill=ci('J1'));d.ellipse([1,2,13,14],fill=ci('J2'));d.ellipse([3,4,8,8],fill=ci('J3'));d.line([9,10,12,13],fill=ci('J0'));d.line([4,12,6,14],fill=ci('J0'))
add('DA',outline(im,'A0'),8,16)
im=new(16,16);d=dr(im);d.ellipse([1,3,14,13],fill=ci('J0'));d.ellipse([2,2,13,11],fill=ci('J2'));d.ellipse([4,3,9,6],fill=ci('J3'))
add('DAKE',im,0,0)
# Đốm: tinh linh lửa nghịch (2 khung), lúc đã dịu (2 khung)
for f in(0,1):
    im=new(14,18);d=dr(im)
    d.polygon([(7,0+f),(11,7),(12,12),(9,16),(4,16),(1,12),(3,7)],fill=ci('E2'));d.polygon([(7,4+f),(9,9),(10,13),(7,15),(4,13),(5,9)],fill=ci('Z2'));d.ellipse([5,10,8,14],fill=ci('Q0'))
    d.point([5,11],fill=ci('O1'));d.point([8,11],fill=ci('O1'));d.line([5,13,8,13],fill=ci('E1'))
    d.point([2-f,4],fill=ci('Z1'));d.point([12+f,5],fill=ci('Z1'))
    add('DOM%d'%f,im,7,17)
    im=new(12,14);d=dr(im)
    d.ellipse([1,3+f,10,12+f],fill=ci('Z2'));d.ellipse([3,5+f,8,10+f],fill=ci('Q0'));d.polygon([(6,0+f),(8,4+f),(4,4+f)],fill=ci('Z2'))
    d.line([3,8+f,4,8+f],fill=ci('O1'));d.line([7,8+f,8,8+f],fill=ci('O1'))      # mắt nhắm lim dim
    add('DOMN%d'%f,im,6,13)
# rùa đá nhỏ: ngủ, thức
for f in(0,1):
    im=new(30,20);d=dr(im)
    d.ellipse([2,4,24,19],fill=ci('J1'));d.ellipse([4,2,22,15],fill=ci('J2' if not f else 'H1'));d.ellipse([7,4,15,9],fill=ci('J3' if not f else 'H2'))
    for x in(9,13,17): d.line([x,4,x,14],fill=ci('J0' if not f else 'H0'))
    d.line([5,9,21,9],fill=ci('J0' if not f else 'H0'))
    d.ellipse([20,8,29,16],fill=ci('J2'));d.line([24,11,26,11] if not f else [25,10,25,11],fill=ci('O1'))
    if f: d.point([25,10],fill=ci('Q2'))
    for x in(5,19): d.rectangle([x,17,x+3,19],fill=ci('J1'))
    add('RUA%d'%f,outline(im,'A0'),15,19)
# bích họa cổ trên vách hang: sóng nước dâng, núi, bốn linh vật
im=new(64,34);d=dr(im)
d.rounded_rectangle([0,0,63,33],4,fill=ci('J0'));d.rounded_rectangle([2,2,61,31],3,fill=ci('J1'))
d.polygon([(24,24),(32,8),(40,24)],fill=ci('J3'));d.rectangle([29,6,35,8],fill=ci('H2'))
for x in range(4,60,8): d.arc([x,22,x+8,30],180,360,fill=ci('H2'))
for x in range(8,56,8): d.arc([x,18,x+8,26],180,360,fill=ci('H1'))
d.line([6,8,12,6],fill=ci('H3'));d.line([12,6,16,10],fill=ci('H3'))               # rồng
d.ellipse([48,5,54,10],outline=ci('H3'))                                          # rùa
d.line([8,14,12,12],fill=ci('H3'));d.point([13,11],fill=ci('H3'))                 # lân
d.line([50,14,54,12],fill=ci('H3'));d.line([54,12,57,15],fill=ci('H3'))           # phượng
add('BICHHOA',im,32,33)
# măng đá
im=new(12,18);d=dr(im);d.polygon([(6,0),(10,16),(2,16)],fill=ci('J1'));d.polygon([(6,0),(7,16),(2,16)],fill=ci('J2'));d.line([5,4,4,14],fill=ci('J3'))
add('MANGDA',outline(im,'A0'),6,16)
# biển chỉ đường gỗ
im=new(16,20);d=dr(im);d.rectangle([7,8,8,19],fill=ci('K1'));d.polygon([(1,2),(12,2),(15,5),(12,9),(1,9)],fill=ci('K3'));d.line([3,4,10,4],fill=ci('K0'));d.line([3,6,9,6],fill=ci('K0'))
add('BIEN',outline(im),8,19)
# ---- giai đoạn 3: đời sống ở trường
person('BAMO',hair='A4',cl=('C1','C0'),pt=('O1','O0'),kerchief='O0')          # bà Mơ: bà lang ở phòng thuốc, dạy Bào chế
person('CUTHU',hair='A5',cl=('A1','A0'),pt=('L2','L0'))                     # cụ Thư giữ thư viện, dạy Sử tích
person('LOC',hair='O0',cl=('S2','S1'),pt=('K2','K1'),kerchief='E2')         # chú Lộc dạy Linh thú
person('COMAN',hat=1,cl=('E2','E1'),pt=('O1','O0'))                           # cô Mận bán hàng ở chợ chân núi
# nghê con: linh vật thuần Việt hay ngồi canh cổng đình, chùa
for f in(0,1):
    im=new(22,18);d=dr(im)
    d.ellipse([5,7,17,15],fill=ci('S3'));d.ellipse([7,9,15,14],fill=ci('Z2'))
    d.rectangle([6,14,8,17],fill=ci('S2'));d.rectangle([14,14,16,17],fill=ci('S2'))
    d.ellipse([1,3+f,10,12+f],fill=ci('S3'));d.arc([0,2+f,11,13+f],120,330,fill=ci('E2'))          # đầu, bờm
    d.point([4,7+f],fill=ci('O1'));d.point([7,7+f],fill=ci('O1'));d.line([4,10+f,7,10+f],fill=ci('E1'));d.point([2,3+f],fill=ci('E2'));d.point([8,3+f],fill=ci('E2'))
    d.arc([15,2-f,21,9-f],90,350,fill=ci('E2'));d.point([18,5-f],fill=ci('Z1'))                    # đuôi xoắn
    add('NGHE%d'%f,outline(im,'K0'),11,17)
# hoa đèn: hoa hình lồng đèn, chín thì sáng; sâm mây: lá bạc, củ trắng
for k in range(4):
    im=new(16,20);d=dr(im)
    h=(3,8,12,14)[k]; d.line([8,18,8,18-h],fill=ci('F2'))
    if k>=1: d.line([8,15,5,13],fill=ci('F3'));d.line([8,13,11,11],fill=ci('F3'))
    if k>=2: d.line([8,18-h,11,18-h+2],fill=ci('F2'));d.rectangle([10,18-h+2,12,18-h+5],fill=ci('E2'))
    if k==3: d.rectangle([10,7,12,10],fill=ci('Q0'));d.point([11,11],fill=ci('Z1'));d.line([8,4,5,6],fill=ci('F2'));d.rectangle([4,6,6,9],fill=ci('Q0'));d.point([5,10],fill=ci('Z1'))
    add('HOADEN%d'%k,outline(im,'F0') if k else im,0,4)
    im=new(16,20);d=dr(im)
    h=(2,5,8,10)[k]
    for s_ in(-1,1)[:1+(k>0)]: d.line([8,18,8+s_*(2+k),18-h],fill=ci('X1'));d.ellipse([8+s_*(2+k)-2,18-h-2,8+s_*(2+k)+2,18-h+1],fill=ci('X2'))
    d.line([8,18,8,18-h-1],fill=ci('F3'));d.ellipse([6,18-h-3,10,18-h],fill=ci('X2'))
    if k==3: d.ellipse([5,14,11,19],fill=ci('L2'));d.point([8,15],fill=ci('Q3'));d.point([7,3],fill=ci('Q3'));d.point([9,4],fill=ci('Z0'))
    add('SAMMAY%d'%k,outline(im,'F0') if k else im,0,4)
# biểu tượng 16x16 cho phép Gọi gió và đồ trong túi
im=new(16,16);d=dr(im)
d.arc([2,2,12,10],180,90,fill=ci('X3'));d.line([2,10,12,10],fill=ci('X3'));d.arc([6,7,14,14],270,180,fill=ci('X2'));d.line([1,13,9,13],fill=ci('X2'));d.point([13,5],fill=ci('Z0'))
add('I_GIO',outline(im,'U0'))
for n_,c in(('I_HATDEN','E2'),('I_HATSAM','X2')):
    im=new(16,16);d=dr(im);d.polygon([(4,5),(11,5),(13,14),(2,14)],fill=ci('S2'));d.rectangle([5,3,10,5],fill=ci('S3'));d.line([4,6,11,6],fill=ci('E1'))
    d.rectangle([6,9,9,12],fill=ci(c));d.point([7,10],fill=ci('Q0'))
    add(n_,outline(im,'K0'))
im=new(16,16);d=dr(im);d.line([8,15,8,6],fill=ci('F2'));d.line([8,6,5,4],fill=ci('F2'));d.rectangle([3,4,7,10],fill=ci('E2'));d.rectangle([4,5,6,9],fill=ci('Q0'));d.point([5,11],fill=ci('Z1'));d.line([8,11,11,9],fill=ci('F3'))
add('I_HOADEN',outline(im,'K0'))
im=new(16,16);d=dr(im);d.ellipse([4,7,11,14],fill=ci('L2'));d.line([6,14,5,15],fill=ci('L0'));d.line([9,14,10,15],fill=ci('L0'));d.line([8,7,8,3],fill=ci('F3'));d.ellipse([5,1,8,4],fill=ci('X2'));d.ellipse([8,2,11,5],fill=ci('X2'));d.point([7,10],fill=ci('L0'))
add('I_SAM',outline(im,'K0'))
for n_,c1,c2 in(('I_TRA','V1','V2'),('I_CAO','E2','Z1'),('I_NUOC','X2','X3')):
    im=new(16,16);d=dr(im);d.rectangle([6,2,9,5],fill=ci('L2'));d.rectangle([5,1,10,2],fill=ci('K2'));d.ellipse([3,5,12,14],fill=ci('L2'));d.pieslice([4,6,11,13],0,180,fill=ci(c1));d.rectangle([4,9,11,10],fill=ci(c1));d.point([6,8],fill=ci('Z0'));d.line([5,11,10,11],fill=ci(c2))
    add(n_,outline(im,'K0'))
im=new(16,16);d=dr(im);d.rectangle([2,4,13,13],fill=ci('F2'));d.rectangle([3,5,12,12],fill=ci('V1'));d.line([2,8,13,8],fill=ci('E2'));d.line([7,4,7,13],fill=ci('E2'));d.point([7,8],fill=ci('Z1'))
add('I_COM',outline(im,'F0'))
im=new(16,16);d=dr(im);d.polygon([(8,2),(13,7),(8,14),(3,7)],fill=ci('H2'));d.polygon([(8,2),(10,7),(8,14),(6,7)],fill=ci('H3'));d.point([7,5],fill=ci('Z0'));d.point([8,4],fill=ci('Q3'))
add('I_NGOC',outline(im,'U0'))
for n_,c in(('I_TIM','E2'),('I_TIM0','L0')):
    im=new(9,8);d=dr(im);d.polygon([(0,2),(2,0),(4,2),(6,0),(8,2),(8,4),(4,7),(0,4)],fill=ci(c))
    if c=='E2': d.point([2,2],fill=ci('Z0'))
    add(n_,im)
# nồi đất trên bếp nhỏ (bàn bào chế); chuồng linh thú mái lá
im=new(20,22);d=dr(im);d.rectangle([2,14,17,21],fill=ci('J1'));d.rectangle([6,16,13,21],fill=ci('O0'));d.rectangle([8,18,11,21],fill=ci('E2'));d.point([9,17],fill=ci('Q0'))
d.ellipse([3,5,16,15],fill=ci('K1'));d.ellipse([4,4,15,9],fill=ci('K3'));d.ellipse([6,5,13,8],fill=ci('V1'));d.point([8,6],fill=ci('Q2'));d.point([11,2],fill=ci('X3'));d.point([9,0],fill=ci('X3'))
add('NOI',outline(im),10,20)
im=new(40,36);d=dr(im);d.rectangle([4,16,35,34],fill=ci('K2'));d.rectangle([12,20,27,34],fill=ci('O0'))
for x in range(4,36,6): d.line([x,16,x,34],fill=ci('K1'))
im=thatch(im,0,2,39,18,14)
add('CHUONG',outline(im),20,34)
# ---- giai đoạn 4: bốn hang thử thách (hang Phượng, Lân, Quy, Long), đỉnh núi, thác Bạc
# bệ đá: chưa lún, đã lún (sáng lên)
for f in(0,1):
    im=new(16,16);d=dr(im)
    d.rectangle([1,1+f,14,14],fill=ci('J2' if not f else 'J1'));d.rectangle([1,1+f,14,14],outline=ci('A0'))
    d.rectangle([4,4+f,11,11],outline=ci('J0' if not f else 'H1'));d.rectangle([6,6+f,9,9],fill=ci('J0' if not f else 'Q2'))
    if not f: d.line([2,2,13,2],fill=ci('J3'))
    add('BEDA%d'%f,im,0,0)
# hạt mầm bên mép khe; cầu dây leo nằm ngang, nằm dọc
im=new(16,16);d=dr(im)
d.ellipse([5,9,10,13],fill=ci('K2'));d.line([8,9,8,5],fill=ci('V1'));d.line([8,6,5,4],fill=ci('V2'));d.line([8,5,11,3],fill=ci('V2'));d.point([8,4],fill=ci('Q2'))
add('MAMNON',im,0,0)
def dayleo(v):
    im=new(16,16);d=dr(im)
    d.rectangle([0,3,15,12],fill=ci('F1'))
    for y in(3,7,12): d.line([0,y,15,y],fill=ci('F0' if y!=7 else 'F2'))
    for x in range(1,16,4): d.line([x,4,x+2,11],fill=ci('F3'))
    for x,y in((3,2),(11,13),(7,1)): d.point([x,y],fill=ci('V2'));d.point([x+1,y],fill=ci('V1'))
    return im.transpose(Image.ROTATE_90) if v else im
add('DAYLEOH',dayleo(0),0,0); add('DAYLEOV',dayleo(1),0,0)
# đá pha lê chắn lối
im=new(16,24);d=dr(im)
d.polygon([(4,22),(2,10),(5,4),(8,10),(8,22)],fill=ci('X2'));d.polygon([(8,22),(8,6),(11,0),(14,8),(13,22)],fill=ci('X3'));d.polygon([(5,22),(6,14),(9,12),(11,22)],fill=ci('X1'))
d.line([5,5,5,18],fill=ci('Z0'));d.line([11,2,11,14],fill=ci('Z0'));d.point([4,9],fill=ci('Q3'));d.point([12,6],fill=ci('Q3'))
add('PHALE',outline(im,'U0'),8,22)
# bãi cạn: chỗ nước nông lấp lánh, đắp đất lên được
im=new(16,16);d=dr(im)
for x,y in((3,4),(10,3),(6,9),(12,11),(2,12)): d.point([x,y],fill=ci('Q3'));d.point([x+1,y],fill=ci('W3'))
d.ellipse([5,5,10,8],fill=ci('W2'));d.ellipse([8,10,12,12],fill=ci('W2'));d.point([7,6],fill=ci('J2'));d.point([10,11],fill=ci('J2'))
add('BAICAN',im,0,0)
# tinh linh nghịch của bốn hành còn lại (hành Hỏa là Đốm): 2 khung lúc nghịch, 2 khung lúc đã dịu
def tl_kim(d,f,calm):       # chuông đồng tí hon
    y=3 if calm else 0
    d.polygon([(8,1+f+y),(12,5+y),(13,12),(15,14),(1,14),(3,12),(4,5+y)],fill=ci('S2'));d.polygon([(8,2+f+y),(10,6+y),(10,12),(5,12),(5,6+y)],fill=ci('Z1'))
    d.line([1,14,15,14],fill=ci('S1'));d.rectangle([7,15,8,16],fill=ci('S1'))
    if calm: d.line([5,9,6,9],fill=ci('O1'));d.line([9,9,10,9],fill=ci('O1'))
    else: d.point([6,8],fill=ci('O1'));d.point([10,8],fill=ci('O1'));d.line([7,11,9,11],fill=ci('E1'));d.point([0+f,3],fill=ci('Q0'));d.point([15-f,5],fill=ci('Q0'))
def tl_moc(d,f,calm):       # búi dây leo
    d.ellipse([2,5,13,16],fill=ci('F1'));d.ellipse([4,6,11,13],fill=ci('F3'))
    if calm: d.line([5,10,6,10],fill=ci('O1'));d.line([9,10,10,10],fill=ci('O1'));d.arc([3,4,12,15],200,340,fill=ci('V2'))
    else:
        d.point([6,9],fill=ci('O1'));d.point([10,9],fill=ci('O1'));d.line([7,12,9,12],fill=ci('F0'))
        for x,s_ in((2,-1),(13,1),(8,0)): d.line([x,6,x+s_*(2+f),1+f],fill=ci('V1'));d.point([x+s_*(2+f),f],fill=ci('V2'))
def tl_tho(d,f,calm):       # cục đất tròn
    d.ellipse([1,5+f,14,16],fill=ci('K1'));d.ellipse([3,5+f,12,13],fill=ci('K2'));d.point([4,8+f],fill=ci('J3'));d.point([11,12],fill=ci('J3'));d.point([9,7+f],fill=ci('K4'))
    if calm: d.line([5,11,6,11],fill=ci('O1'));d.line([9,11,10,11],fill=ci('O1'));d.line([8,5,8,2],fill=ci('V1'));d.point([7,2],fill=ci('V2'));d.point([9,1],fill=ci('V2'))
    else: d.point([6,10+f],fill=ci('O1'));d.point([10,10+f],fill=ci('O1'));d.line([7,13,9,13],fill=ci('K0'));d.point([0,4-f],fill=ci('L2'));d.point([14,3+f],fill=ci('L2'));d.point([3,2+f],fill=ci('L1'))
def tl_nuoc(d,f,calm):      # giọt nước to
    d.polygon([(8,1+f),(12,8),(13,12),(10,16),(5,16),(2,12),(3,8)],fill=ci('W2'));d.polygon([(8,4+f),(10,9),(10,13),(6,13),(5,9)],fill=ci('W3'));d.point([6,8],fill=ci('Z0'))
    if calm: d.line([5,12,6,12],fill=ci('U0'));d.line([9,12,10,12],fill=ci('U0'))
    else: d.point([6,11],fill=ci('U0'));d.point([10,11],fill=ci('U0'));d.line([7,14,9,14],fill=ci('U0'));d.point([1-f+1,3],fill=ci('W3'));d.point([14+f-1,4],fill=ci('W3'))
for n_,fn,oc in(('TLKIM',tl_kim,'K0'),('TLMOC',tl_moc,'F0'),('TLTHO',tl_tho,'K0'),('TLNUOC',tl_nuoc,'U0')):
    for f in(0,1):
        im=new(16,18);d=dr(im);fn(d,f,0);add(n_+'%d'%f,outline(im,oc),8,17)
        im=new(16,18);d=dr(im);fn(d,f,1);add(n_+'N%d'%f,outline(im,oc),8,17)
# tượng đá ba linh vật (Quy dùng lại bia đá trên lưng rùa) và bệ ngọc nước
im=new(32,38);d=dr(im)      # phượng: cổ cao, mào, đuôi xòe
d.rectangle([6,32,25,37],fill=ci('J1'));d.line([6,32,25,32],fill=ci('J3'))
d.ellipse([9,16,22,30],fill=ci('J2'));d.polygon([(20,20),(30,10),(31,22),(26,32),(20,28)],fill=ci('J1'))
for x,y in((27,13),(29,18),(27,24)): d.line([21,24,x,y],fill=ci('J3'))
d.line([12,18,9,7],fill=ci('J2'),width=3);d.ellipse([5,2,12,9],fill=ci('J2'));d.polygon([(5,5),(0,7),(5,8)],fill=ci('J1'))
d.line([8,2,7,0],fill=ci('J3'));d.line([10,2,11,0],fill=ci('J3'));d.point([8,5],fill=ci('O1'))
d.line([13,30,13,32],fill=ci('J0'));d.line([18,30,18,32],fill=ci('J0'));d.arc([10,18,20,28],20,160,fill=ci('J0'))
add('TUONGPH',outline(im,'A0'),16,36)
im=new(32,34);d=dr(im)      # kỳ lân: nằm khoanh chân, một sừng, bờm
d.rectangle([4,28,27,33],fill=ci('J1'));d.line([4,28,27,28],fill=ci('J3'))
d.ellipse([8,14,28,28],fill=ci('J2'));d.rectangle([10,24,14,28],fill=ci('J1'));d.rectangle([21,24,25,28],fill=ci('J1'))
d.ellipse([2,4,15,18],fill=ci('J2'));d.arc([1,3,16,19],200,20,fill=ci('J3'));d.line([8,4,9,0],fill=ci('J3'));d.point([5,10],fill=ci('O1'));d.point([10,10],fill=ci('O1'));d.arc([5,10,11,15],20,160,fill=ci('J0'))
for x in(13,17,21): d.arc([x,14,x+6,20],180,360,fill=ci('J0'))
d.arc([24,10,31,18],270,90,fill=ci('J3'))
add('TUONGLAN',outline(im,'A0'),16,32)
im=new(36,40);d=dr(im)      # rồng: thân uốn ba khúc, đầu ngẩng
d.rectangle([5,34,30,39],fill=ci('J1'));d.line([5,34,30,34],fill=ci('J3'))
d.arc([4,18,22,34],0,360,fill=ci('J2'),width=4);d.arc([14,8,32,26],180,90,fill=ci('J2'),width=4);d.line([14,17,12,8],fill=ci('J2'),width=4)
d.ellipse([6,0,18,10],fill=ci('J2'));d.polygon([(6,5),(0,7),(6,9)],fill=ci('J1'));d.line([12,1,15,-2+2],fill=ci('J3'));d.line([15,2,19,0],fill=ci('J3'));d.point([10,4],fill=ci('O1'))
for x,y in((8,26),(18,30),(24,14),(28,20)): d.point([x,y],fill=ci('J0'));d.point([x+1,y+1],fill=ci('J3'))
d.line([2,9,0,12],fill=ci('J3'));d.line([3,10,2,14],fill=ci('J3'))
add('TUONGLONG',outline(im,'A0'),18,38)
im=new(36,30);d=dr(im)      # rùa: mai khum có vân lục giác, đầu ngẩng
d.rectangle([4,24,31,29],fill=ci('J1'));d.line([4,24,31,24],fill=ci('J3'))
d.ellipse([6,6,30,25],fill=ci('J2'));d.arc([6,6,30,25],180,360,fill=ci('J3'))
for x,y in((14,9),(21,9),(10,15),(18,15),(25,15)): d.polygon([(x,y),(x+3,y-2),(x+6,y),(x+6,y+4),(x+3,y+6),(x,y+4)],outline=ci('J0'))
d.ellipse([0,10,9,18],fill=ci('J2'));d.point([3,13],fill=ci('O1'));d.line([1,16,5,16],fill=ci('J0'))
d.rectangle([8,22,12,25],fill=ci('J1'));d.rectangle([24,22,28,25],fill=ci('J1'));d.line([30,18,34,20],fill=ci('J2'))
add('TUONGQUY',outline(im,'A0'),18,28)
im=new(16,16);d=dr(im)      # chỗ nước nông chờ đá: vòng đá mờ dưới nước; đất đã đắp
d.ellipse([2,3,13,12],outline=ci('W3'));d.ellipse([5,6,10,9],outline=ci('W2'));d.point([3,2],fill=ci('Q3'));d.point([12,13],fill=ci('Q3'))
add('CHODA',im,0,0)
im=new(16,16);d=dr(im)
d.rectangle([0,1,15,14],fill=ci('K2'));d.rectangle([1,2,14,12],fill=ci('K3'));d.line([0,14,15,14],fill=ci('K0'));d.line([0,1,15,1],fill=ci('K4'))
for x,y in((3,4),(9,6),(12,10),(5,10)): d.point([x,y],fill=ci('K1'));d.point([x+1,y+1],fill=ci('J3'))
d.point([7,3],fill=ci('V2'));d.point([11,5],fill=ci('V1'))
add('DATDAP',im,0,0)
im=new(16,22);d=dr(im)
d.rectangle([3,12,12,21],fill=ci('J1'));d.line([3,12,12,12],fill=ci('J3'));d.rectangle([1,19,14,21],fill=ci('J1'));d.arc([4,8,11,14],0,180,fill=ci('J0'))
add('BENGOC',outline(im,'A0'),8,20)
im=new(12,12);d=dr(im);d.ellipse([0,0,11,11],fill=ci('W2'));d.ellipse([1,1,9,9],fill=ci('W3'));d.ellipse([3,2,6,5],fill=ci('Q3'));d.point([4,3],fill=ci('Z0'));d.arc([0,0,11,11],20,120,fill=ci('U2'))
add('NGOCNUOC',im,6,11)
# thác Bạc: dải nước trắng đổ từ vách đá
im=new(44,84);d=dr(im)
d.rectangle([8,0,35,76],fill=ci('W2'))
for x in range(9,35,3): d.line([x,0,x+((x*7)%3)-1,76],fill=ci('X3' if x%2 else 'Z0'))
for x in range(11,34,6): d.line([x,6+(x*5)%20,x,30+(x*3)%30],fill=ci('W3'))
d.polygon([(0,0),(8,0),(8,76),(3,70),(0,40)],fill=ci('J1'));d.polygon([(43,0),(35,0),(35,76),(40,68),(43,36)],fill=ci('J1'))
d.line([7,0,7,76],fill=ci('J3'));d.line([36,0,36,76],fill=ci('J0'))
d.ellipse([2,68,41,83],fill=ci('Z0'));d.ellipse([6,70,24,80],fill=ci('X3'));d.ellipse([22,72,38,82],fill=ci('X2'))
add('THACBAC',im,22,82)
# biểu tượng phép Gọi mầm, Rung chuông, Đắp đất
im=new(16,16);d=dr(im);d.line([8,15,8,6],fill=ci('F2'),width=2);d.ellipse([2,2,8,8],fill=ci('V1'));d.ellipse([8,4,14,10],fill=ci('V2'));d.point([4,4],fill=ci('Q2'));d.line([3,15,12,15],fill=ci('K2'))
add('I_MAM',outline(im,'F0'))
im=new(16,16);d=dr(im);d.polygon([(8,1),(12,5),(12,11),(14,13),(1,13),(3,11),(3,5)],fill=ci('S2'));d.polygon([(8,2),(10,5),(10,11),(5,11),(5,5)],fill=ci('Z1'));d.rectangle([7,14,8,15],fill=ci('S1'));d.point([6,5],fill=ci('Q0'))
add('I_CHUONG',outline(im,'K0'))
im=new(16,16);d=dr(im);d.polygon([(1,14),(5,6),(8,10),(11,4),(15,14)],fill=ci('K2'));d.polygon([(5,6),(8,10),(6,14),(3,14)],fill=ci('K3'));d.line([1,14,15,14],fill=ci('K0'));d.point([11,6],fill=ci('V2'));d.point([10,7],fill=ci('V1'))
add('I_DAT',outline(im,'K0'))
# biểu tượng sáu phép học thêm ở lớp Bùa chú: đom đóm, hạc, nghe đất, ong, sấm, hát ru
im=new(16,16);d=dr(im)
for x,y,r in((4,5,2),(11,3,1),(10,10,2),(4,12,1)): d.ellipse([x-r,y-r,x+r,y+r],fill=ci('Q2'));d.point([x,y],fill=ci('Q3'))
d.point([7,8],fill=ci('Z1'));d.point([13,7],fill=ci('Z1'))
add('I_DOMDOM',outline(im,'K0'))
im=new(16,16);d=dr(im);d.ellipse([4,6,12,12],fill=ci('Z0'));d.line([11,7,14,2],fill=ci('Z0'),width=2);d.point([14,1],fill=ci('E2'));d.line([14,2,15,3],fill=ci('K2'))
d.polygon([(4,8),(0,11),(5,11)],fill=ci('K1'));d.line([7,12,6,15],fill=ci('K2'));d.line([9,12,10,15],fill=ci('K2'));d.arc([5,7,11,12],200,340,fill=ci('X2'))
add('I_HAC',outline(im,'K0'))
im=new(16,16);d=dr(im);d.rectangle([0,11,15,15],fill=ci('K2'));d.line([0,11,15,11],fill=ci('F1'))
for r,c in((3,'U2'),(6,'U1'),(9,'U0')): d.arc([8-r,10-r,8+r,10+r],180,360,fill=ci(c))
d.point([8,13],fill=ci('Q2'))
add('I_NGHE',outline(im,'K0'))
im=new(16,16);d=dr(im);d.ellipse([3,5,12,12],fill=ci('Z2'));d.line([6,5,6,12],fill=ci('K0'));d.line([9,5,9,12],fill=ci('K0'));d.ellipse([4,1,9,5],fill=ci('X3'));d.ellipse([8,1,13,5],fill=ci('X2'));d.point([13,9],fill=ci('K0'))
add('I_ONG',outline(im,'K0'))
im=new(16,16);d=dr(im);d.ellipse([1,1,14,8],fill=ci('J2'));d.ellipse([3,2,10,6],fill=ci('J3'));d.polygon([(9,7),(5,11),(8,11),(5,15),(12,9),(9,9),(11,7)],fill=ci('Q2'))
add('I_SAM2',outline(im,'K0'))
im=new(16,16);d=dr(im);d.ellipse([2,2,13,13],fill=ci('Q3'));d.ellipse([6,0,15,10],fill=0);d.point([12,3],fill=ci('Q2'));d.point([13,7],fill=ci('Q2'));d.point([10,5],fill=ci('Z0'))
add('I_RU',outline(im,'K0'))
# phiến đá dấu phép: nằm sát đất ở chỗ có bí mật, khắc một vòng xoáy như hoa văn trống đồng
im=new(14,9);d=dr(im);d.ellipse([0,1,13,8],fill=ci('J1'));d.ellipse([1,1,12,6],fill=ci('J2'));d.arc([3,2,10,6],0,300,fill=ci('U1'));d.point([7,4],fill=ci('Q2'));d.point([5,3],fill=ci('J3'))
add('DAUPHEP',outline(im,'J0'),7,8)
# ---- giai đoạn 8: đồ trang trí gian nhà sàn và hòm góp đắp đê
im=new(30,12);d=dr(im);d.rectangle([0,0,29,11],fill=ci('S2'));d.rectangle([1,1,28,10],fill=ci('Q2'))
for x in range(4,28,6): d.rectangle([x,4,x+2,7],fill=ci('E2'));d.point([x+1,5],fill=ci('Q3'))
d.rectangle([0,0,29,0],fill=ci('E2'));d.rectangle([0,11,29,11],fill=ci('E2'))
add('D_CHIEU',im,15,11)
im=new(10,20);d=dr(im);d.line([5,0,5,4],fill=ci('K1'));d.ellipse([0,4,9,15],fill=ci('E2'));d.ellipse([2,5,6,13],fill=ci('Q2'));d.line([1,4,8,4],fill=ci('S2'));d.line([2,15,7,15],fill=ci('S2'));d.line([5,16,5,19],fill=ci('E2'))
add('D_DENLONG',outline(im,'K0'),5,19)
im=new(14,24);d=dr(im);d.rectangle([0,0,13,1],fill=ci('K1'))
for x in range(1,13,2): d.line([x,2,x,21+(x%4==1)],fill=ci('F2' if x%4==1 else 'F1'))
for y in(7,13,19): d.line([1,y,12,y],fill=ci('K2'))
add('D_REM',outline(im,'K0'),7,23)
im=new(18,16);d=dr(im);d.rectangle([0,0,17,15],fill=ci('K1'));d.rectangle([2,2,15,13],fill=ci('Q3'));d.ellipse([4,5,10,11],fill=ci('E2'));d.point([10,6],fill=ci('Q2'));d.point([5,4],fill=ci('E2'))
d.ellipse([11,9,14,12],fill=ci('Q2'));d.ellipse([3,10,5,12],fill=ci('Q2'));d.line([6,12,6,13],fill=ci('K0'));d.line([9,12,9,13],fill=ci('K0'));d.line([8,0,8,0],fill=ci('Z0'))
add('D_TRANH',im,9,20)
im=new(18,28);d=dr(im);d.polygon([(4,18),(13,18),(12,27),(5,27)],fill=ci('E1'));d.line([4,18,13,18],fill=ci('E2'));d.line([9,18,9,10],fill=ci('K1'))
d.ellipse([1,1,16,15],fill=ci('F1'));d.ellipse([3,2,12,10],fill=ci('F2'))
for x,y in((4,5),(8,3),(12,6),(6,10),(10,11),(14,10),(3,9),(9,7)): d.ellipse([x-1,y-1,x+1,y+1],fill=ci('S2'));d.point([x,y],fill=ci('Q2'))
add('D_QUAT',outline(im,'K0'),9,27)
im=new(18,18);d=dr(im);d.polygon([(9,0),(17,7),(9,12),(0,7)],fill=ci('Z1'));d.polygon([(9,1),(15,7),(9,10),(2,7)],fill=ci('E2'));d.line([9,1,9,11],fill=ci('K1'));d.line([2,7,16,7],fill=ci('K1'))
d.rectangle([6,3,12,4],fill=ci('F2'));d.line([9,12,7,17],fill=ci('Q2'));d.line([9,12,11,16],fill=ci('Q2'))
add('D_DIEU',outline(im,'K0'),9,21)
im=new(16,22);d=dr(im);d.rectangle([1,0,5,21],fill=ci('E2'));d.rectangle([10,0,14,21],fill=ci('E2'))
for y in(3,8,13,18): d.rectangle([2,y,4,y+1],fill=ci('Q2'));d.rectangle([11,y,13,y+1],fill=ci('Q2'));d.point([3,y+1],fill=ci('K0'));d.point([12,y],fill=ci('K0'))
add('D_CAUDOI',im,8,23)
im=new(12,20);d=dr(im);d.ellipse([1,6,10,19],fill=ci('Z0'));d.rectangle([4,1,7,7],fill=ci('Z0'));d.line([3,0,8,0],fill=ci('U1'));d.arc([2,8,9,17],30,200,fill=ci('U1'));d.point([5,12],fill=ci('U2'));d.point([7,10],fill=ci('U1'));d.line([3,15,8,15],fill=ci('U2'));d.line([4,3,7,3],fill=ci('U1'))
add('D_BINH',outline(im,'K0'),6,19)
im=new(30,16);d=dr(im);d.rectangle([1,9,28,13],fill=ci('K2'));d.line([1,9,28,9],fill=ci('K3'));d.line([3,14,3,15],fill=ci('K1'));d.line([26,14,26,15],fill=ci('K1'))
d.line([4,9,2,0],fill=ci('K1'));d.ellipse([0,0,4,3],fill=ci('S2'));d.line([3,2,27,8],fill=ci('Z0'));d.rectangle([25,6,27,8],fill=ci('K0'))
add('D_DANBAU',outline(im,'K0'),15,15)
im=new(14,18);d=dr(im);d.rectangle([2,14,11,17],fill=ci('K1'));d.polygon([(3,14),(3,7),(5,5),(9,5),(11,7),(11,14)],fill=ci('K2'));d.ellipse([3,1,10,8],fill=ci('K3'))
d.point([5,4],fill=ci('K0'));d.point([8,4],fill=ci('K0'));d.line([5,6,8,6],fill=ci('K0'));d.point([2,2],fill=ci('K2'));d.point([11,2],fill=ci('K2'));d.line([6,9,7,12],fill=ci('K1'))
add('D_NGHEGO',outline(im,'K0'),7,17)
im=new(14,24);d=dr(im);d.polygon([(7,0),(13,5),(0,5)],fill=ci('E2'));d.rectangle([1,5,12,18],fill=ci('Q3'));d.rectangle([1,5,12,6],fill=ci('E2'));d.rectangle([1,17,12,18],fill=ci('E2'))
for x in(3,7,10): d.rectangle([x,10,x+1,13],fill=ci('K0'));d.point([x,9],fill=ci('K0'))
d.line([2,14,11,14],fill=ci('K1'));d.line([3,19,3,23],fill=ci('K1'));d.line([10,19,10,23],fill=ci('K1'));d.line([2,23,11,23],fill=ci('K1'))
add('D_KEOQUAN',outline(im,'K0'),7,23)
im=new(18,18);d=dr(im);d.rectangle([1,6,16,17],fill=ci('E1'));d.rectangle([0,3,17,7],fill=ci('E2'));d.line([0,3,17,3],fill=ci('Q2'));d.rectangle([6,5,11,5],fill=ci('K0'));d.rectangle([7,10,10,13],fill=ci('Q2'));d.point([8,11],fill=ci('E2'));d.line([1,17,16,17],fill=ci('K0'))
add('HOMQUY',outline(im,'K0'),9,17)
# ---- giai đoạn 7: lễ hội ở sân trường và Làng Ven Đê ngày Tết
# bệ đá bày cỗ (luôn có ở sân trường) và mâm cỗ ngày hội đặt lên trên
im=new(26,16);d=dr(im);d.rectangle([3,6,22,15],fill=ci('J1'));d.rectangle([0,2,25,7],fill=ci('J2'));d.line([0,2,25,2],fill=ci('J3'));d.line([4,9,4,15],fill=ci('J0'));d.line([21,9,21,15],fill=ci('J0'));d.arc([9,8,16,14],0,360,fill=ci('J0'))
add('BEDA',outline(im,'J0'),13,15)
im=new(24,16);d=dr(im);d.ellipse([2,9,21,15],fill=ci('S2'));d.ellipse([3,9,20,13],fill=ci('Q2'))
d.ellipse([4,5,10,11],fill=ci('E2'));d.ellipse([9,3,15,10],fill=ci('V1'));d.ellipse([14,5,20,11],fill=ci('Q2'));d.point([6,7],fill=ci('Z0'));d.point([11,5],fill=ci('V2'));d.point([16,7],fill=ci('Z0'))
d.line([12,3,12,0],fill=ci('F2'));d.rectangle([7,11,10,13],fill=ci('F2'));d.rectangle([13,11,16,13],fill=ci('Z0'))
add('MAMCO',outline(im,'K0'),12,15)
# cây nêu: cây tre cao, ngọn còn lá, treo dải vải đỏ và khánh đất
im=new(22,62);d=dr(im);d.line([10,61,10,6],fill=ci('F1'),width=2)
for y in range(12,60,9): d.line([10,y,11,y],fill=ci('F0'))
for a,b in(((10,6),(3,1)),((10,6),(16,0)),((10,8),(1,6)),((10,8),(19,5)),((10,5),(10,0))): d.line([a,b],fill=ci('F2'))
d.polygon([(12,12),(20,13),(19,22),(21,30),(15,27),(12,29)],fill=ci('E2'));d.line([13,14,18,15],fill=ci('Q2'));d.line([13,20,17,22],fill=ci('Q2'))
d.ellipse([4,13,8,17],fill=ci('S2'));d.line([6,10,6,13],fill=ci('K1'))
add('CAYNEU',outline(im,'K0'),10,61)
# cây đào ngày Tết
im=new(36,42);d=dr(im);d.line([18,41,18,24],fill=ci('K1'),width=3);d.line([18,28,8,16],fill=ci('K1'),width=2);d.line([18,26,29,14],fill=ci('K1'),width=2);d.line([18,24,18,8],fill=ci('K1'),width=2)
for k,(x,y) in enumerate(((8,14),(4,20),(13,9),(18,5),(24,9),(29,13),(32,19),(12,18),(24,17),(18,13),(8,8),(28,6))):
    d.ellipse([x-3,y-3,x+3,y+3],fill=ci('P1' if k%3 else 'P2'));d.point([x,y],fill=ci('Q2'));d.point([x-2,y-1],fill=ci('Z0'))
for x,y in((14,22),(22,22),(6,25),(30,24)): d.point([x,y],fill=ci('F2'))
add('DAOTET',outline(im,'K0'),18,41)
# nồi bánh chưng trên bếp củi
im=new(22,24);d=dr(im);d.polygon([(2,23),(6,16),(10,21),(14,15),(19,23)],fill=ci('E2'));d.polygon([(6,23),(10,19),(14,23)],fill=ci('Q2'))
d.line([0,23,8,20],fill=ci('K1'),width=2);d.line([21,23,13,20],fill=ci('K1'),width=2)
d.ellipse([2,4,19,18],fill=ci('J0'));d.ellipse([3,3,18,8],fill=ci('J1'));d.ellipse([5,4,16,7],fill=ci('F2'));d.rectangle([8,4,10,6],fill=ci('F1'));d.rectangle([12,4,14,6],fill=ci('F1'))
d.point([6,1],fill=ci('Z0'));d.point([11,0],fill=ci('Z0'));d.point([15,1],fill=ci('Z0'))
add('NOIBANH',outline(im,'K0'),11,23)
# giá treo câu đối đỏ của cụ Đồ
im=new(20,26);d=dr(im);d.line([1,25,1,2],fill=ci('K1'));d.line([18,25,18,2],fill=ci('K1'));d.line([0,2,19,2],fill=ci('K1'));d.rectangle([4,3,8,20],fill=ci('E2'));d.rectangle([11,3,15,20],fill=ci('E2'))
for y in(6,10,14,17): d.point([6,y],fill=ci('Q2'));d.point([13,y],fill=ci('Q2'));d.point([5,y+1],fill=ci('K0'));d.point([14,y+1],fill=ci('K0'))
add('LIENDO',outline(im,'K0'),10,25)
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
assert not _new&{s_[0] for s_ in SPR[:_n0]},('trùng tên hình với Làng Ven Đê',_new&{s_[0] for s_ in SPR[:_n0]})
def KEEP(n): return n in _new or n.startswith(('HERO_','HEROF_','BAY_','MOON')) or n in('CURSOR','BANG','PAPER','SOIL0','SOIL1','BED','CHEST','JAR','ROCK','BAMBOO0','BAMBOO1','STALL1','STALL2','HOUSE') or n.startswith(('CHIEF_','BACA_','LUA_','CUDO_','TI_'))
# ------------------------------------------------------------ các khu
# Bến mây: đò của ông Bảy cập bến giữa biển mây, lối đá đi lên sân trường
B=Zone('BEN','Bến mây',24,18,'y')
B.rect('g',6,2,17,12); B.rect('g',9,0,14,2); B.rect('p',11,0,12,12); B.rect('k',11,13,12,15)
B.rect('t',10,5,13,7)
B.o('BOAT',14*16+4,15*16+6)
B.ot('STELE',8,6,(8,6,8,6)); B.ot('LANTERN',10,3,(10,3,10,3)); B.ot('LANTERN',13,3,(13,3,13,3))
B.tree('PINE',7,4); B.tree('PINE',16,4); B.tree('PINE',6,11); B.tree('PINE',17,10)
B.ot('HOADAI',15,7,(15,7,15,7))
B.warp(11,0,12,0,'SAN',19,27,1); B.warp(11,15,11,15,'CHO',12,13,1)
B.spot('START',11*16+8,12*16+10); B.spot('BAY',12*16+8,14*16+10); B.spot('CRANE',9*16+8,9*16+12)
# Sân trường: giảng đường tựa vách núi, sân đá, cờ bốn nhà, cây đa cổ. Tây sang xóm nhà sàn, đông sang rừng trúc, cửa giảng đường vào lớp
S_=Zone('SAN','Sân trường',40,30)
S_.rect('y',0,0,1,29); S_.rect('y',38,0,39,29); S_.rect('y',0,28,39,29)
S_.rect('j',2,0,37,3)
for i,x in enumerate(range(4,38,8)): S_.o('NUI%d'%(i%2),x*16+8,(3 if i%2 else 4)*16+2)
S_.o('HALL',20*16,9*16+14,(15,4,25,9))
S_.rect('t',12,10,28,18)
S_.rect('p',19,19,20,29); S_.rect('p',2,15,11,15); S_.rect('p',29,15,37,15); S_.rect('k',0,15,1,15); S_.rect('k',38,15,39,15)
for k,x in enumerate((13,15,25,27)): S_.ot('BANNER%d'%k,x,11,(x,11,x,11))
for x,y in((12,13),(28,13),(12,18),(28,18),(18,20),(21,20)): S_.ot('LANTERN',x,y,(x,y,x,y))
S_.o('BANYAN',7*16+8,12*16+8,(7,11,8,12)); S_.o('WELL',32*16+8,12*16+8,(32,11,32,12))
S_.ot('STELE',23,21,(23,21,23,21))
S_.o('BEDA',24*16+8,15*16+14,(24,15,24,15)); S_.spot('BEDA',24,15)   # bệ đá bày cỗ ngày hội
S_.o('HOMQUY',16*16+8,19*16+14,(16,19,16,19)); S_.spot('HOMQUY',16,19)   # hòm góp tiền đắp đê
for x,y in((3,6),(6,5),(10,6),(30,6),(34,5),(36,7),(3,20),(5,24),(10,25),(15,24),(25,24),(30,25),(35,23),(36,19),(3,11),(36,11)): S_.tree('PINE',x,y)
for x,y in((10,20),(29,20),(33,18),(6,18)): S_.ot('HOADAI',x,y,(x,y,x,y))
S_.warp(19,29,20,29,'BEN',11,1,0); S_.warp(0,15,0,15,'NHA',27,11,2); S_.warp(39,15,39,15,'RUNG',2,10,3); S_.warp(19,9,20,9,'LOP',7,10,1)
S_.spot('TUNG',20*16,12*16+10); S_.spot('SIM',9*16+8,16*16+10); S_.spot('CRANE2',31*16+8,17*16+12); S_.spot('KHAI2',30*16+8,14*16+10)
# Xóm nhà sàn: gian nhà sàn của mình, mảnh vườn 8 ô, vườn thuốc của thầy Sâm
N=Zone('NHA','Xóm nhà sàn',30,22)
N.rect('y',0,0,29,1); N.rect('y',0,20,29,21); N.rect('y',0,0,1,21); N.rect('y',28,0,29,21); N.rect('k',28,11,29,11)
N.rect('p',8,9,8,11); N.rect('p',8,11,27,11); N.rect('p',20,8,20,11)
N.o('NHASAN',8*16+8,8*16+14,(5,4,11,8)); N.ot('JAR',12,8,(12,8,12,8)); N.ot('LANTERN',10,9,(10,9,10,9))
N.rect('v',4,13,7,14)
N.rect('v',18,5,23,6)
for x in range(17,25):
    N.ot('RAO',x,4,(x,4,x,4))
    if x!=20: N.ot('RAO',x,7,(x,7,x,7))
for i,(x,y) in enumerate(((18,5),(19,6),(20,5),(21,6),(22,5),(23,6),(19,5),(22,6))): N.ot('HERB%d'%(i%3),x,y)
N.o('NHASAN',22*16+8,17*16+14,(19,13,25,17))
for x,y in((3,4),(14,3),(26,3),(3,17),(16,18),(15,13),(26,9)): N.tree('PINE',x,y)
for x,y in((13,13),(3,10)): N.ot('HOADAI',x,y,(x,y,x,y))
N.warp(29,11,29,11,'SAN',2,15,3); N.warp(8,8,8,8,'PHONG',7,9,1)
N.rect('p',13,2,13,10); N.rect('k',13,0,13,1); N.warp(13,0,13,0,'DINH',12,15,1)    # lối lên đỉnh núi
N.spot('SAM',20*16+8,9*16+10); N.spot('GARDEN',4*16,13*16)
N.o('CHUONG',10*16,15*16+14,(9,14,10,15)); N.spot('NGHE',11*16+10,16*16+6); N.spot('LOC',13*16+8,15*16+10)
# Gian nhà sàn: giường, bàn học cạnh cửa sổ, hòm gỗ, chiếu
Q=Zone('PHONG','Gian nhà sàn',16,12,'n')
Q.rect('u',0,0,15,2); Q.rect('u',0,0,0,11); Q.rect('u',15,0,15,11); Q.rect('u',0,11,15,11); Q.rect('n',7,11,8,11)
Q.o('WINDOW',4*16,2*16+8); Q.o('DESK',4*16,4*16+12,(3,3,4,4)); Q.o('CHEST',9*16,3*16+14,(8,3,9,3)); Q.o('BED',13*16+8,4*16+14,(12,3,14,4))
Q.deco.append(('mat',6*16,6*16+8))
Q.warp(7,11,8,11,'NHA',8,9,0)
Q.spot('BED',13*16+8,5*16+12)
Q.o('NOI',2*16+8,8*16+12,(2,8,2,8)); Q.spot('POT',2,8)
# Giảng đường: lớp Bùa chú của cô Vân
C_=Zone('LOP','Giảng đường',16,12,'n')
C_.rect('u',0,0,15,2); C_.rect('u',0,0,0,11); C_.rect('u',15,0,15,11); C_.rect('u',0,11,15,11); C_.rect('n',7,11,8,11)
C_.o('HOANH',8*16,2*16+4); C_.o('WINDOW',4*16+8,2*16+10); C_.o('WINDOW',11*16+8,2*16+10)
C_.o('SHELF',2*16,3*16+14,(1,3,2,3)); C_.o('SHELF',14*16,3*16+14,(13,3,14,3))
for y in(7,9):
    for x in(4,8,12):
        if (x,y)!=(8,9): C_.o('BANHOC',x*16,y*16+14,(x-1,y,x,y))
C_.warp(7,11,8,11,'SAN',19,10,0)
C_.rect('n',0,6,0,6); C_.rect('n',15,6,15,6); C_.warp(0,6,0,6,'TVIEN',14,6,2); C_.warp(15,6,15,6,'THUOC',1,6,3)
C_.spot('VAN',8*16,4*16+10)
# Rừng trúc sương: lối mòn qua rừng trúc tới cửa hang Đom Đóm
R_=Zone('RUNG','Rừng trúc sương',28,20)
R_.rect('j',0,0,27,3); R_.rect('y',0,4,1,19); R_.rect('k',0,10,1,10)
for i,x in enumerate(range(3,28,8)): R_.o('NUI%d'%(i%2),x*16+8,(3 if i%2 else 4)*16+2)
R_.rect('p',2,10,12,10); R_.rect('p',12,10,12,13); R_.rect('p',12,13,20,13); R_.rect('p',20,4,20,13)
R_.o('CUAHANG',20*16+8,3*16+15)
for x,y in((4,6),(7,7),(10,5),(14,7),(16,10),(24,6),(25,10),(23,13),(5,13),(8,15),(15,16),(19,16),(24,16),(3,17),(11,17),(26,14)):
    R_.o('BAMBOO%d'%((x+y)%2),x*16+8,y*16+14); R_.T[y][x]='#'
for x in range(2,28,3): R_.o('BAMBOO%d'%(x//3%2),x*16+8,19*16+10); R_.T[19][x]='#'; R_.T[19][min(27,x+1)]='#'; R_.T[19][min(27,x+2)]='#'
for y in range(5,19,3): R_.o('BAMBOO%d'%(y//3%2),27*16+4,y*16+12)
R_.rect('#',27,4,27,19)
for x,y in((17,6),(22,9),(9,12),(6,9)): R_.ot('ROCK',x,y,(x,y,x,y))
R_.ot('BIEN',21,9,(21,9,21,9))
R_.warp(0,10,0,10,'SAN',37,15,2); R_.warp(20,3,20,3,'HANG',12,18,1)
R_.spot('KHAI',22*16+8,6*16+10); R_.spot('BIEN',21,9)
R_.rect('p',12,4,12,9); R_.o('CUAHANG',12*16+8,3*16+15); R_.warp(12,3,12,3,'HLAN',11,18,1); R_.spot('KHAI3',14*16+8,5*16+10)    # hang Lân: sương che, gọi gió mới thấy lối
# Hang Đom Đóm: phòng ba đèn đá, cửa đá, Đốm chắn lối, suối ngầm phải đẩy đá kê, rùa đá và bích họa
HANGMAP='''
hhhhhhhhhhhhhhhhhhhhhhhhhh
hhhhhhhhhhhhhhhhhhhhhhhhhh
hhhhhhhhheeeeeeeehhhhhhhhh
hhhhhhhhheeeeeeeehhhhhhhhh
hhhhhhhhhaaaaaaaahhhhhhhhh
hhhhhhhhhaaaaaaaahhhhhhhhh
hhhhhheeeeeeeeeeeeeehhhhhh
hhhhhheeeeeeeeeeeeeehhhhhh
hhhhhheeeeeeeeeeeeeehhhhhh
hhhhhheeeeeeeeeeeeeehhhhhh
hhhhhhhhhhhhehhhhhhhhhhhhh
hhhhhhhhhhhhehhhhhhhhhhhhh
hhhhheeeeeeeeeeeeeeeehhhhh
hhhhheeeeeeeeeeeeeeeehhhhh
hhhhheeeeeeeeeeeeeeeehhhhh
hhhhheeeeeeeeeeeeeeeehhhhh
hhhhheeeeeeeeeeeeeeeehhhhh
hhhhhhhhhhhhehhhhhhhhhhhhh
hhhhhhhhhhhhehhhhhhhhhhhhh
hhhhhhhhhhhhehhhhhhhhhhhhh
'''.strip().split('\n')
H_=Zone('HANG','Hang Đom Đóm',26,20,'h')
for y,r in enumerate(HANGMAP):
    for x,c in enumerate(r): H_.T[y][x]=c
for k,(x,y) in enumerate(((7,13),(18,13),(15,15))): H_.solid.append((x,y,x,y)); H_.spot('LAMP%d'%k,x*16+8,y*16+14)
H_.o('BICHHOA',13*16,2*16+1); H_.solid.append((12,2,13,2)); H_.spot('RUA',13*16,2*16+14)
H_.ot('STELE',7,9,(7,9,7,9))
for x,y in((5,12),(20,16),(6,6),(19,9),(9,2),(16,2),(10,16)): H_.ot('MANGDA',x,y,(x,y,x,y))
H_.warp(12,19,12,19,'RUNG',20,5,0)
H_.spot('DOOR',12*16+8,11*16+14); H_.spot('DOM',12*16+8,10*16+12); H_.spot('DA0',9,7); H_.spot('DA1',16,8); H_.spot('RESET',7,9); H_.spot('WATER',9,4)

# Thư viện: gian bên trái giảng đường, cụ Thư dạy Sử tích
L_=Zone('TVIEN','Thư viện',16,12,'n')
L_.rect('u',0,0,15,2); L_.rect('u',0,0,0,11); L_.rect('u',15,0,15,11); L_.rect('u',0,11,15,11); L_.rect('n',15,6,15,6)
for x in(2,5,11,14): L_.o('SHELF',x*16,3*16+14,(x-1,3,x,3))
L_.o('WINDOW',8*16,2*16+10)
for x in(3,6): L_.o('SHELF',x*16,9*16+14,(x-1,9,x,9))
L_.o('DESK',11*16,9*16+12,(10,8,11,9)); L_.deco.append(('mat',6*16,5*16+8))
L_.warp(15,6,15,6,'LOP',1,6,3)
L_.spot('THU',8*16,4*16+10)
# Phòng thuốc: gian bên phải giảng đường, bà Mơ dạy Bào chế; ngủ gục trong hang thì tỉnh dậy ở đây
T_=Zone('THUOC','Phòng thuốc',16,12,'n')
T_.rect('u',0,0,15,2); T_.rect('u',0,0,0,11); T_.rect('u',15,0,15,11); T_.rect('u',0,11,15,11); T_.rect('n',0,6,0,6)
T_.o('BED',4*16+8,4*16+14,(3,3,5,4)); T_.o('BED',8*16+8,4*16+14,(7,3,9,4)); T_.o('WINDOW',11*16+8,2*16+10)
T_.o('SHELF',14*16,3*16+14,(13,3,14,3)); T_.ot('JAR',12,9,(12,9,12,9)); T_.ot('JAR',13,9,(13,9,13,9)); T_.o('NOI',10*16+8,9*16+12,(10,9,10,9))
T_.warp(0,6,0,6,'LOP',14,6,2)
T_.spot('MO',11*16+8,6*16+10); T_.spot('THUOCBED',4*16+8,5*16+12)
# Chợ chân núi: đò ông Bảy cập bến sông dưới chân núi Tản, cô Mận bán hạt giống, bánh cốm
M_=Zone('CHO','Chợ chân núi',24,18)
M_.rect('j',0,0,23,2); M_.rect('w',0,15,23,17); M_.rect('k',12,14,12,16)
for i,x in enumerate(range(3,24,8)): M_.o('NUI%d'%(i%2),x*16+8,(2 if i%2 else 3)*16+2)
M_.rect('p',4,9,19,9); M_.rect('p',12,9,12,13)
M_.o('STALL1',8*16,7*16+14,(6,6,9,7)); M_.o('STALL2',16*16,7*16+14,(14,6,17,7))
M_.o('BOAT',14*16+4,16*16+6)
for x,y in((2,5),(21,5),(2,12),(21,12),(5,13),(18,13)): M_.tree('PINE',x,y)
for x,y in((1,8),(22,7),(10,5),(19,4)): M_.o('BAMBOO%d'%((x+y)%2),x*16+8,y*16+14); M_.T[y][x]='#'
for x,y in((4,4),(13,4)): M_.ot('HOADAI',x,y,(x,y,x,y))
M_.ot('LANTERN',11,12,(11,12,11,12)); M_.ot('LANTERN',13,12,(13,12,13,12))
M_.warp(12,16,12,16,'BEN',11,13,1)
M_.rect('p',19,9,23,9); M_.warp(23,9,23,9,'THAC',1,11,3)    # đường sang thác Bạc
M_.spot('MAN',8*16,8*16+12)

# ------------------------------------------------------------ giai đoạn 4: đỉnh núi, thác Bạc, bốn hang thử thách
D_=Zone('DINH','Đỉnh núi',24,18)
D_.rect('y',0,0,23,1); D_.rect('y',0,16,23,17); D_.rect('y',0,0,1,17); D_.rect('y',22,0,23,17); D_.rect('k',12,16,12,17)
D_.rect('j',6,2,17,4)
for i,x in enumerate((8,15)): D_.o('NUI%d'%i,x*16+8,4*16+2)
D_.o('CUAHANG',12*16+8,4*16+15); D_.rect('p',12,5,12,15); D_.rect('t',9,8,15,11)
D_.ot('STELE',10,9,(10,9,10,9)); D_.ot('LANTERN',9,7,(9,7,9,7)); D_.ot('LANTERN',15,7,(15,7,15,7))
for x,y in((4,5),(19,5),(4,12),(19,13),(7,14),(17,10)): D_.tree('PINE',x,y)
for x,y in((6,9),(16,13),(14,5)): D_.ot('HOADAI',x,y,(x,y,x,y))
D_.warp(12,17,12,17,'NHA',13,2,0); D_.warp(12,4,12,4,'HPHUONG',11,18,1)
D_.spot('KHAI2C',14*16+8,6*16+10); D_.spot('BIADINH',10,9)
W_=Zone('THAC','Thác Bạc',24,18)
W_.rect('j',0,0,23,4); W_.rect('w',5,5,10,8); W_.rect('w',7,9,8,17); W_.rect('p',0,11,17,11); W_.rect('k',7,11,8,11); W_.rect('p',17,5,17,11)
for i,x in enumerate((2,13,21)): W_.o('NUI%d'%(i%2),x*16+8,(3 if i%2 else 4)*16+2)
W_.o('THACBAC',8*16,7*16); W_.o('CUAHANG',17*16+8,4*16+15)
for x,y in((2,7),(12,7),(21,8),(3,14),(13,15),(20,14),(11,13)): W_.tree('PINE',x,y)
for x,y in((14,9),(4,9),(10,14),(22,11)): W_.ot('ROCK',x,y,(x,y,x,y))
for x,y in((20,6),(15,13),(1,9)): W_.o('BAMBOO%d'%((x+y)%2),x*16+8,y*16+14); W_.T[y][x]='#'
W_.warp(0,11,0,11,'CHO',22,9,2); W_.warp(17,4,17,4,'HQUY',6,18,1)
W_.spot('KHAI4',19*16+8,7*16+10)
# Hang thử thách vẽ bằng chữ: h vách, e nền, a nước, o khe sâu. Chữ khác là đồ vật trên nền (src/tan/cave.h):
#  L/l đèn đá nhóm 0/1, P/p bệ đá nhóm 0/1, D/d cửa đá nhóm 0/1 (mở khi mọi đèn và bệ cùng nhóm đã sáng),
#  F K M T N tinh linh Hỏa Kim Mộc Thổ Thủy, V hạt mầm trên ô khe đầu tiên, C đá pha lê, = chỗ nước nông chờ đá, ~ bãi cạn,
#  S tảng đá đẩy được (s: tảng dành cho chỗ nước nông, kê xong thì không hiện lại), A tượng linh vật (rộng 2 ô), R bia đặt lại đá, 1 2 bia chỉ dẫn, x măng đá
CT={'L':(1,0),'l':(1,1),'P':(2,0),'p':(2,1),'D':(3,0),'d':(3,1),'F':(4,1),'K':(4,3),'M':(4,2),'T':(4,4),'N':(4,0),'C':(6,0),'=':(7,0),'~':(8,0),'S':(9,0),'s':(9,1),'A':(10,0),'R':(11,0),'1':(12,0),'2':(12,1)}
def cave(key,name,rows,exitx,to,tx,ty,statue):
    rows=rows.strip().split('\n'); h=len(rows); w=len(rows[0]); z=Zone(key,name,w,h,'h')
    for y,r in enumerate(rows):
        assert len(r)==w,(key,y,len(r))
        for x,c in enumerate(r):
            z.T[y][x]='a' if c in'a=~' else 'o' if c in'oV' else 'h' if c=='h' else 'e'
    for y,r in enumerate(rows):
        for x,c in enumerate(r):
            if c in CT:
                t,q=CT[c]; NODES.append((z.id,x,y,t*16+q))
                if t in(1,11,12): z.solid.append((x,y,x,y))
                if t==10: z.solid.append((x,y,x+1,y)); z.o(statue,x*16+16,y*16+14)
                if t==11: z.ot('STELE',x,y)
                if t==12: z.ot('BIEN',x,y)
            if c=='V':
                for q,(dx,dy) in enumerate(((0,1),(0,-1),(-1,0),(1,0))):
                    if rows[y-dy][x-dx] not in 'hoaV=~':
                        n=0
                        while rows[y+dy*n][x+dx*n] in 'oV': n+=1
                        NODES.append((z.id,x,y,5*16+q+(n-1)*4)); break
                else: assert 0,(key,x,y)
            if c=='x': z.ot('MANGDA',x,y,(x,y,x,y))
    z.warp(exitx,h-1,exitx,h-1,to,tx,ty,0)
    return z
cave('HPHUONG','Hang Phượng',"""
hhhhhhhhhhhhhhhhhhhhhhhh
hhhhhhhhhhhhhhhhhhhhhhhh
hhhhhhhheeeAeeeehhhhhhhh
hhhhhhhhxeeeeeexhhhhhhhh
hhhhhhhheeeeeeeehhhhhhhh
hhhhhhhhhhhdhhhhhhhhhhhh
hhhhhepeeeeeeeeeeeehhhhh
hhhhheeeeeeeeeSeeeRhhhhh
hhhhheeeeeeeeeeeeeehhhhh
hhhhhhhhhhhhhhhhKhhhhhhh
hhhhhe2eeeeooeeeeexhhhhh
hhhhheeeeeeVoeeeeeehhhhh
hhhhhxeeeeeooeeeeeehhhhh
hhhhhhhFhhhhhhhhhhhhhhhh
hhhhhhhDhhhhhhhhhhhhhhhh
hhhhheeeeeee1eeeeeehhhhh
hhhhheLeeeeeeeeeeLehhhhh
hhhhhxeeeeeeeeeeeexhhhhh
hhhhhhhhhhhehhhhhhhhhhhh
hhhhhhhhhhhehhhhhhhhhhhh
""",11,'DINH',12,5,'TUONGPH')
cave('HLAN','Hang Lân',"""
hhhhhhhhhhhhhhhhhhhhhhhh
hhhhhhhhhhhhhhhhhhhhhhhh
hhhhhhhheeeAeeeehhhhhhhh
hhhhhhhhxeeeeeexhhhhhhhh
hhhhhhhhhhhdhhhhhhhhhhhh
hhhhepeeeeeeeeeeeepehhhh
hhhheeeeeSeeeeSeeeeehhhh
hhhheeeeeeeeeeeeeeeehhhh
hhhheeeeeeeReeeeeeeehhhh
hhhhhhhhhhhhhhhhhhThhhhh
hhhh2eeeeaeeeeeeeeexhhhh
hhhheesee=eeeeeeeeeehhhh
hhhhReeeeaeeeeeeeeeehhhh
hhhhhChhhhhhhhhhhhhhhhhh
hhhheeeeeeeeeeeeeeexhhhh
hhhheeeeeeee1eeeeeeehhhh
hhhhxeeeeeeeeeeeeeeehhhh
hhhhhhhhhhhehhhhhhhhhhhh
hhhhhhhhhhhehhhhhhhhhhhh
hhhhhhhhhhhehhhhhhhhhhhh
""",11,'RUNG',12,4,'TUONGLAN')
cave('HQUY','Hang Quy',"""
hhhhhhhhhhhhhhhhhhhhhhhh
hhhhhhhhhhhhhhhhhhhhhhhh
hhhhhhhheeeAeeeehhhhhhhh
hhhhhhhhxeeeeeexhhhhhhhh
hhhhhhhhaaaa=aaahhhhhhhh
hhhhhhhheeeeeeeehhhhhhhh
hhhhhhhheseeeeRehhhhhhhh
hhhhhhhheeeeeeeehhhhhhhh
hhhhhhhhhhhDhhhhhhhhhhhh
hhhheeeeeeeMeeeeeeeehhhh
hhhheLeeeeeeeeeeeeLehhhh
hhhheeeee2aaaeeeeeeehhhh
hhhhxeeeeeaLaeeeeeexhhhh
hhhhhhhhhhhhhhhhNhhhhhhh
hhhheeeeeeaaeeeeeeexhhhh
hhhhee1eeeaaeeeeeeeehhhh
hhhheeeeee~~eeeeeeeehhhh
hhhhxeeeeeaaeeeeeeeehhhh
hhhhhhehhhhhhhhhhhhhhhhh
hhhhhhehhhhhhhhhhhhhhhhh
""",6,'THAC',17,5,'TUONGQUY')
zl=cave('HLONG','Hang Long',"""
hhhhhhhhhhhhhhhhhhhhhhhh
hhhhhhhhhhhhhhhhhhhhhhhh
hhhhhhheeeeAeeeeehhhhhhh
hhhhhhheeeeeeeeeehhhhhhh
hhhhhhhxeeeeeeeexhhhhhhh
hhhhhhhhhhhDhhhhhhhhhhhh
hhhheeeeeeeNeeeeeeeehhhh
hhhheLeeeeeeeeeeeeLehhhh
hhhhxeeeeeeeeeeeeeeehhhh
hhhhhhhhhhhhhhhhhhThhhhh
hhhheeeeeheeeeaeeeeehhhh
hhhheeeeeCeeee~eeeeehhhh
hhhhxeeeeheeeeaeeeeehhhh
hhhhhMhhhhhhhhhhhhhhhhhh
hhhheeeeeeeooeeeeeexhhhh
hhhheeeeeeeoVeeeeeeehhhh
hhhheeeeeeeooeeeeeeehhhh
hhhhhhhhhhhhhhhhhhKhhhhh
hhhheeeeeeeeeeeeeeeehhhh
hhhhxeeeeeeeeeeeeeeehhhh
hhhheeeeeeeeeeeeeeexhhhh
hhhhhFhhhhhhhhhhhhhhhhhh
hhhheeeeeeeeeeeeeeeehhhh
hhhhxeeeeeee1eeeeeexhhhh
hhhhhhhhhhhehhhhhhhhhhhh
hhhhhhhhhhhehhhhhhhhhhhh
""",11,'SAN',32,13,'TUONGLONG')
zl.o('BENGOC',8*16+8,2*16+14,(8,2,8,2)); zl.spot('NGOC',8*16+8,2*16+14); zl.spot('KHAI5',14*16+8,3*16+10)

# Làng Ven Đê ngày Tết: ông Bảy chở về từ Bến mây trong mấy ngày Tết (23 tháng Chạp tới mồng 5 tháng Giêng)
G_=Zone('LANG','Làng Ven Đê',24,18)
G_.rect('w',0,15,23,17); G_.rect('k',12,14,12,16); G_.o('BOAT',14*16+4,16*16+6)
for x in range(0,24,2): G_.o('BAMBOO%d'%(x//2%2),x*16+8,1*16+14)
for y in range(3,14,3): G_.o('BAMBOO%d'%(y%2),8,y*16+14); G_.o('BAMBOO%d'%((y+1)%2),23*16+8,y*16+14)
G_.solid+=[(0,0,23,1),(0,0,0,14),(23,0,23,14)]
G_.rect('p',12,8,12,13); G_.rect('p',3,9,20,9); G_.rect('p',6,8,7,8)
G_.o('HOUSE',6*16+12,7*16+14,(4,4,9,7))
G_.o('BANYAN',19*16+8,6*16+8,(19,5,20,6))
G_.o('DAOTET',11*16+8,6*16+14,(11,6,11,6)); G_.o('CAYNEU',15*16+8,6*16+14,(15,6,15,6))
G_.o('NOIBANH',17*16+8,12*16+14,(17,12,17,12)); G_.o('LIENDO',4*16+8,12*16+14,(4,12,4,12)); G_.deco.append(('mat',6*16,12*16+8))
G_.ot('JAR',3,8,(3,8,3,8)); G_.ot('LANTERN',11,13,(11,13,11,13)); G_.ot('LANTERN',13,13,(13,13,13,13))
for x,y in((2,3),(21,10)): G_.ot('HOADAI',x,y,(x,y,x,y))
G_.spot('LANGIN',12*16+8,12*16+10); G_.spot('BAYLANG',13*16+8,14*16+2); G_.spot('CHIEF',14*16+8,7*16+10); G_.spot('BACA',16*16+8,12*16+10)
G_.spot('CUDO',6*16+8,12*16+6); G_.spot('LUA',9*16+8,10*16+10); G_.spot('TI',15*16+8,10*16+10)
G_.spot('NHABA',6,7); G_.spot('NEU',15,6); G_.spot('DAO',11,6); G_.spot('DALANG',19,6)

# ------------------------------------------------------------ dấu phép: 30 bí mật (loại 0..29, đúng thứ tự bảng secret trong src/tan/more.h)
# và 17 chỗ của việc nhờ (loại 100 + người*3 + việc, bảng errand). tools/zones.py tự xếp chỗ
SECZ=['SAN','THAC','NHA','DINH','RUNG','BEN','NHA','CHO','SAN','HANG','THAC','RUNG',
      'SAN','DINH','BEN','SAN','THAC','CHO','NHA','RUNG','DINH','NHA','RUNG','CHO','DINH','BEN','THAC','SAN','CHO','RUNG']
ERRZ={0:'CHO',2:'BEN',4:'SAN',5:'DINH',7:'RUNG',8:'NHA',11:'SAN',12:'NHA',14:'NHA',15:'BEN',17:'THAC',19:'SAN',21:'SAN',23:'TVIEN',25:'NHA',26:'THAC',29:'CHO'}
PLACE=[(z,i,(5,12,20,16) if z=='HANG' else None) for i,z in enumerate(SECZ)]+[(z,100+k,None) for k,z in sorted(ERRZ.items())]
