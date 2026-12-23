# Các khu của Làng Ven Đê. Được tools/zones.py chạy (xem đầu tệp đó).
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
