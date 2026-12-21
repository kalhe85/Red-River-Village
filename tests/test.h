/* thẻ nhớ giả: chỉ bật trong bài thử lưu game */
static char hostSav[520];static int hostSavN,hostSaveOn,hostSaves;
int plat_save(const char*s,int n){if(!hostSaveOn)return 0;memcpy(hostSav,s,n);hostSavN=n;hostSaves++;return 1;}
int plat_load(char*s,int max){if(!hostSaveOn)return 0;int n=hostSavN<max?hostSavN:max;memcpy(s,hostSav,n);s[n]=0;return n;}
#pragma once
static void shot(const char*n){char f[99];sprintf(f,"build/shots/%s.ppm",n);FILE*o=fopen(f,"wb");fprintf(o,"P6 256 384 255\n");
  for(int i=0;i<256*384;i++){int t=i<256*192;int c=t?fbTop[i]:fbBot[i-256*192];int p=t?palTop[c]:palNow[c];int q[3]={p&31,p>>5&31,p>>10&31};int k=palNow[tintColor];int b[3]={k&31,k>>5&31,k>>10&31};
    for(int j=0;j<3;j++){int v=q[j];if(t){v=v*(16-fadeAmt)/16;}fputc(v<<3|v>>2,o);}}fclose(o);}
static void F(u32 k,int n){while(n--)game_frame(k,0,0);}
static void P(u32 k){F(k,1);F(0,1);}
static void touch(int x,int y){game_frame(K_TOUCH,x,y);F(0,1);}
static void skip(void){for(int i=0;i<400&&mode==DLG;i++)P(K_A);assert(mode!=DLG);F(0,AGUARD);}
static void face(int d){u32 k[4]={K_DOWN,K_UP,K_LEFT,K_RIGHT};dir=d;(void)k;F(0,1);}
static void go(int cx,int cy){int x,y;mmxy(cx,cy,&x,&y);touch(x,y);int n=0;while(autoN&&n++<900)F(0,1);while(mode==TRANS)F(0,1);}
/* đi sang khu z rồi tới ô (cx,cy): tìm lối qua các khu như người chơi đi bộ */
static void travel(int z,int cx,int cy){
  for(int hop=0;hop<8&&zone!=z;hop++){int prev[NZONE],wi[NZONE],qq[NZONE],a=0,b=0;for(int i=0;i<NZONE;i++)prev[i]=-1;prev[zone]=zone;qq[b++]=zone;
    while(a<b){int u=qq[a++];for(int i=0;i<zones[u].nwarp;i++){int v=zones[u].warp[i].to;if(prev[v]<0){prev[v]=u;wi[v]=i;qq[b++]=v;}}}
    assert(prev[z]>=0);int v=z;while(prev[v]!=zone)v=prev[v];const Warp*w=&Z->warp[wi[v]];
    int z0=zone;for(int t=0;t<3&&zone==z0;t++){go(w->x0,w->y0);for(int n=0;n<40&&zone==z0;n++)F(0,1);}
    if(zone==z0){printf("khong sang duoc khu %d tu khu %d, dung o %d,%d mode %d\n",v,zone,px>>4,(py-2)>>4,mode);assert(0);}}
  go(cx,cy);}
/* tới đứng sát người thứ i (thử dưới, trái, phải, trên) rồi quay mặt vào */
static int near(int i){static const s8 ox[4]={0,-1,1,0},oy[4]={1,0,0,-1},fd[4]={1,3,2,0};
  for(int t=0;t<4;t++){int x=(npc[i].x>>4)+ox[t],y=((npc[i].y-2)>>4)+oy[t];travel(npc[i].z,x,y);if((px>>4)!=x||((py-2)>>4)!=y)continue;face(fd[t]);if(i<NPPL?facing()==i:iabs(npc[i].x-px-DX[dir]*14)<12&&iabs(npc[i].y-py-DY[dir]*12)<12)return 1;}
  printf("khong toi duoc nguoi %d o %d,%d khu %d; dang o %d,%d khu %d\n",i,npc[i].x,npc[i].y,npc[i].z,px,py,zone);return 0;}
static void toChief(void){travel(SPOT_CHIEF_Z,SPOT_CHIEF_X>>4,((SPOT_CHIEF_Y-2)>>4)+1);face(1);}
static void sleep_(void){travel(Z_INSIDE,13,5);face(1);P(K_A);assert(mode==NIGHT);F(0,70);assert(mode==PLAY);}
static void act(void){P(K_A);F(0,14);}
/* đứng ngay dưới ô (cx,cy), quay mặt lên */
static void below(int z,int cx,int cy){travel(z,cx,cy+1);px=cx*16+8;py=(cy+1)*16+10;face(1);F(0,12);}
/* kiểm tra từng trang (cách nhau bởi |) xuống dòng không quá n dòng */
static void fits(const char*t,int w,int n){static char b[400];while(*t){int i=0;while(*t&&*t!='|')b[i++]=*t++;b[i]=0;if(*t)t++;fb=fbTop;int l=wrap(0,0,w,b,0,14,0);if(l>n){printf("qua dai (%d dong): %s\n",l,b);assert(0);}}}
int main(void){
  setvbuf(stdout,0,_IONBF,0);game_init(1234);F(0,2);shot("01_title");touch(128,80);F(0,2);shot("02_nhapma");P(K_B);P(K_A);assert(mode==NEWC&&S.girl&&!S.pet);F(0,2);shot("02b_nhan_vat");
  P(K_DOWN);P(K_A);assert(mode==NAMEK&&nameW==0);for(int k=0;k<3;k++){static const u8 L_[3]={13,0,15};typeKey(L_[k]);}F(0,2);shot("02c_dat_ten");P(K_START);assert(mode==NEWC&&!strcmp(nameOf(0),"Lan"));
  P(K_DOWN);P(K_RIGHT);assert(S.pet==1&&!strcmp(nameOf(1),"Mướp"));P(K_DOWN);P(K_A);assert(mode==NAMEK&&nameW==1);typeKey(14);typeKey(25);typeKey(NK_TONE+4);typeKey(4);typeKey(NLET-1);typeKey(NLET-1);typeKey(14);typeKey(NK_TONE+1);typeKey(NK_TONE+1);typeKey(NK_DEL);
  printf("ten: %s, %s\n",nameOf(0),nameOf(1));assert(!strcmp(nameOf(1),"Mực "));typeKey(NK_OK);assert(!strcmp(nameOf(1),"Mực"));F(0,2);shot("02d_chon_meo");
  P(K_START);assert(mode==DLG&&S.girl&&S.pet&&!strncmp(dlgAll,"Lan yêu quý",13));F(0,60);shot("03_thu");{char t[300];snprintf(t,300,"WWWWWWWW%s",dlgAll+3);fits(t,224,4);}skip();F(0,30);shot("04_nha");
  P(K_SELECT);F(0,1);shot("05_help");P(K_A);
  toChief();printf("den dinh %d,%d\n",px>>4,py>>4);assert(S.quest==0);F(0,2);shot("06_dinh");P(K_A);if(mode!=DLG){printf("khong noi duoc, tai %d %d\n",px,py);return 1;}F(0,150);shot("07_truongthon");skip();assert(S.quest==1);
  /* vườn */
  travel(Z_FARM,3,14);
  for(int i=0;i<6;i++){go(3+i,14);if((px>>4)!=3+i||(py>>4)!=14)printf("lech %d: %d %d\n",i,px,py);face(1);tool=0;act();assert(S.p[i].st==1);tool=3+DO;act();assert(S.p[i].st==2);tool=1;act();assert(S.p[i].wet);}
  shot("08_vuon");for(int i=0;i<4;i++){go(3+i,15);face(1);tool=0;act();tool=3+KHOAI;act();if(!S.water){go(10,9);face(3);tool=1;act();assert(S.water==12);go(3+i,15);face(1);}tool=1;act();assert(S.p[6+i].wet);}
  printf("suc %d nuoc %d\n",S.energy,S.water);
  for(int i=0;i<4;i++){go(3+i,21);face(0);tool=0;act();tool=3+RICE;act();assert(S.p[NG+PW+i].st==2);}shot("09_ruong");
  sleep_();assert(S.day==1);assert(S.p[0].age==1);shot("10_ngay2");toChief();P(K_A);skip();printf("quest %d tien %d\n",S.quest,S.money);assert(S.quest==2);
  travel(SPOT_STALL1_Z,39,27);face(1);F(0,2);shot("11_cho");P(K_A);F(0,80);skip();assert(mode==SHOP);F(0,2);shot("12_ban");P(K_L);F(0,2);shot("13_mua");int m=S.money;P(K_A);printf("mua: %d->%d\n",m,S.money);P(K_B);
  /* câu cá */
  travel(Z_FARM,14,13);face(0);tool=2;int got=0;for(int t=0;t<12&&S.energy>4;t++){P(K_A);int n=0;while(mode==FISH&&n++<3000){if(fishSt==0)F(0,1);else if(fishSt==1){if(!t)shot("14_can");P(K_A);}else{int f=(fishPos>>4)+5,b=(barPos>>4)+15+barV/2;F(f<b?K_A:0,1);if(t==0&&n==150)shot("15_cau");}}}
  got=fishc();printf("ca %d\n",got);assert(got>0);
  tmin=1150;F(0,10);shot("16_dem");P(K_X);F(0,2);shot("17_tui");P(K_B);
  P(K_START);F(0,1);shot("18_dung");P(K_DOWN);P(K_DOWN);P(K_A);F(0,1);shot("19_ma");char c[240];strcpy(c,code);int d0=S.day,mo=S.money;typeof(S) sv=S;P(K_A);printf("ma %d ky tu %s\n",codeN,c);
  mode=TITLE;S.money=0;strcpy(code,c);codeN=strlen(c);assert(loadcode());assert(S.day==d0&&S.money==mo&&S.girl&&S.pet&&!strcmp(nameOf(0),"Lan")&&!strcmp(nameOf(1),"Mực"));for(int i=0;i<NP;i++)assert(S.p[i].st==sv.p[i].st&&S.p[i].crop==sv.p[i].crop&&S.p[i].age==sv.p[i].age);
  for(int i=0;i<NI;i++)assert(S.item[i]==sv.item[i]);c[5]=c[5]=='A'?'B':'A';strcpy(code,c);assert(!loadcode());mode=PLAY;
  /* kiểm tra ngẫu nhiên mã lưu */
  int mx=0;for(int r=0;r<3000;r++){S.day=rn(2047);S.money=rn(2)?rn(1023):rn(999999);S.quest=rn(7);for(int i=0;i<NC;i++)S.seed[i]=rn(3)?0:rn(99);for(int i=0;i<NI;i++)S.item[i]=rn(99);Plot pl={0};for(int i=0;i<NP;i++){if(i==NG||!rn(r%9+1)){pl.st=rn(3);pl.crop=pl.st==2&&i<NG?1+rn(NC-1):0;pl.age=pl.st==2?rn(crop[pl.crop].days+1):0;}S.p[i]=pl;}for(int i=0;i<NPPL;i++){S.fr[i]=rn(3)?rn(5*HEART+1):0;S.fl[i]=rn(2)?S.fr[i]/HEART:rn(6);}S.fseen=rn(1<<NFEST);for(int i=0;i<NPAN;i++)S.pan[i]=rn(3)?0:rn(99);for(int i=0;i<ND;i++)S.dsh[i]=rn(3)?0:rn(99);S.fcung=rn(1<<NFEST);S.pen=rn(8);S.na[0]=rn(7);S.na[1]=rn(7);S.na[2]=rn(3);for(int i=0;i<2;i++)S.pigd[i]=rn(32);S.egg[0]=rn(16);S.egg[1]=rn(16);S.girl=rn(2);S.pet=rn(2);S.petl=rn(100);S.hlv=rn(4);S.hb=rn(4);for(int k=0;k<4;k++)S.xp[k]=rn(4001);for(int w=0;w<2;w++){int n=rn(9);memset(S.nm[w],0,8);for(int i=0;i<n;i++){int c=rn(NLET);S.nm[w][i]=(c+1)|(VI[c]>=0?rn(6):0)<<5;}}S.fcaught=rn(1<<NFISH);S.gear=rn(4);S.tea=rn(64);S.hseen=rn(64);S.brew[0]=rn(4);S.brew[1]=rn(4);for(int i=0;i<NNODE;i++)S.nd[i]=nodes[i].k?0:rn(4);sv=S;mkcode();if(codeN>mx)mx=codeN;assert(codeN<=CODEMAX+60);assert(S.gear==sv.gear&&S.tea==sv.tea&&S.hseen==sv.hseen&&!memcmp(S.brew,sv.brew,2)&&!memcmp(S.nd,sv.nd,NNODE));assert(loadcode());assert(!memcmp(S.seed,sv.seed,NC)&&!memcmp(S.item,sv.item,NI)&&(S.fcaught&sv.fcaught)==sv.fcaught);assert(S.day==sv.day&&S.money==sv.money&&(S.fseen&sv.fseen)==sv.fseen);for(int i=0;i<NPPL;i++)assert(S.fr[i]==sv.fr[i]&&S.fl[i]==sv.fl[i]);for(int i=0;i<NPAN;i++)assert(S.pan[i]==sv.pan[i]);for(int i=0;i<ND;i++)assert(S.dsh[i]==sv.dsh[i]);assert((S.fcung&sv.fcung)==sv.fcung);assert(S.hlv==sv.hlv&&S.hb==sv.hb&&!memcmp(S.xp,sv.xp,8)&&!memcmp(S.nm,sv.nm,16)&&S.girl==sv.girl&&S.pet==sv.pet&&S.petl==sv.petl&&S.pen==sv.pen&&!memcmp(S.na,sv.na,3)&&!memcmp(S.pigd,sv.pigd,2)&&!memcmp(S.egg,sv.egg,2));for(int i=0;i<NP;i++)assert(S.p[i].st==sv.p[i].st&&S.p[i].crop==sv.p[i].crop&&S.p[i].age==sv.p[i].age);}
  printf("ma dai nhat %d\n",mx);
  /* chơi qua cốt truyện */
  newgame();mode=PLAY;S.quest=5;S.money=1500;S.day=44;morning();S.trau=1;for(int i=0;i<NP;i++){S.p[i].st=2;S.p[i].crop=i<NG?(i%6)+1:0;S.p[i].age=i<NG?crop[S.p[i].crop].days-(i/6==0?0:i/6*2-1):i%13;}F(0,9);travel(Z_FARM,6,18);F(0,3);shot("20_he");go(7,20);F(0,3);shot("21_lua");
  toChief();P(K_A);F(0,5);skip();P(K_A);skip();printf("quest %d\n",S.quest);F(0,3);shot("22_hoi");S.day=74;morning();F(0,9);travel(Z_FARM,20,14);F(0,3);shot("23_thu");
  /* đi một vòng các khu, chụp ảnh từng khu */
  {static const char*const nm[NZONE]={"30_nha","31_xom","32_de","33_dong","34_chua","35_trongnha"};static const u8 at[NZONE][2]={{20,11},{30,19},{31,9},{27,11},{20,13},{7,8}};
   for(int z=1;z<NZONE;z++){travel(z,at[z][0],at[z][1]);assert(zone==z);F(0,3);shot(nm[z]);printf("khu %s: o %d,%d\n",Z->name,px>>4,(py-2)>>4);}travel(Z_FARM,20,11);}
  /* lối sang khu nào cũng có lối về, chỗ đến không bị chắn */
  for(int z=0;z<NZONE;z++)for(int i=0;i<zones[z].nwarp;i++){const Warp*w=&zones[z].warp[i];const ZoneDef*t=&zones[w->to];assert(!t->sol[w->ty*t->w+w->tx]);int back=0;for(int j=0;j<t->nwarp;j++)back|=t->warp[j].to==z;assert(back);}
  /* mã lưu của bản 0.1.0 vẫn nạp được, việc làng bắt đầu từ đầu */
  strcpy(code,"AAUDV4GKAAE4GT7XA4GGAAAAAGPJAAAAA99D");codeN=strlen(code);assert(loadcode());printf("ma 0.1.0: ngay %d tien %d\n",S.day,S.money);assert(S.day==1&&S.vq==0&&S.vst==0&&S.vdone==0&&S.hlv==1&&!S.girl);mode=PLAY;
  /* thân thiết: gặp đủ 10 người ở các khu, biếu quà, nghe chuyện, sổ tay */
  newgame();mode=PLAY;S.quest=6;S.day=4;morning();assert(!market());
  {static const char*const sh[NPPL]={0,0,0,0,0,"43_su_co","44_ong_bay","45_chi_man","46_bac_thiet","47_be_mit"};
   for(int i=0;i<NPPL;i++){assert(near(i));P(K_A);assert(mode==DLG);if(sh[i]){F(0,60);shot(sh[i]);}skip();if(mode==SHOP)P(K_B);mode=PLAY;assert(S.fr[i]==1);printf("gap %s o khu %s\n",ppl[i].name,Z->name);}}
  P(K_A);skip();if(mode==SHOP)P(K_B);mode=PLAY;assert(S.fr[N_MIT]==1);   /* trò chuyện lần nữa trong ngày thì không cộng thêm */
  assert(near(N_BACA));S.item[KHOAI]=3;P(K_X);assert(mode==BAG&&giftTo==N_BACA);sel=KHOAI;botDirty=1;F(0,2);shot("40_bieu_qua");P(K_A);assert(mode==DLG);F(0,40);shot("41_ba_ca_thich");skip();
  assert(S.item[KHOAI]==2&&S.fr[N_BACA]==9&&gifted[N_BACA]);P(K_X);sel=KHOAI;P(K_A);assert(mode==BAG&&S.item[KHOAI]==2);P(K_B);   /* mỗi ngày biếu một lần */
  assert(near(N_SU));S.item[RO]=1;P(K_X);sel=RO;P(K_A);assert(mode==DLG&&S.item[RO]==1&&S.fr[N_SU]==1);skip();   /* nhà chùa không nhận cá */
  S.fr[N_BACA]=HEART;assert(near(N_BACA));P(K_A);assert(mode==DLG&&S.fl[N_BACA]==1);F(0,60);shot("42_ke_chuyen");skip();if(mode==SHOP)P(K_B);mode=PLAY;
  /* nghe hết 50 chuyện, kiểm tra quà */
  {int m=S.money,sk=S.seed[KHOAI];for(int i=0;i<NPPL;i++)for(int k=S.fl[i];k<5;k++){S.fr[i]=(k+1)*HEART;assert(storyDue(i));assert(story(i,PLAY));fits(dlgAll,224,4);skip();mode=PLAY;assert(!storyDue(i));}
   printf("tien %d->%d, khoai %d->%d\n",m,S.money,sk,S.seed[KHOAI]);assert(S.money==m+300&&S.seed[KHOAI]==sk+6);for(int i=0;i<NPPL;i++)assert(S.fl[i]==5);
   assert(itscost(KHOAI)<crop[KHOAI].cost);shopMkt=1;int pr=price(SUHAO);S.fl[N_LUA]=4;assert(price(SUHAO)<pr);S.fl[N_LUA]=5;}
  openBook();F(0,2);shot("50_so_tay_dan_lang");P(K_R);F(0,2);shot("51_so_tay_chuyen");P(K_A);assert(mode==DLG);skip();assert(mode==BOOK);P(K_R);F(0,2);shot("52_so_tay_le_tet");P(K_B);assert(mode==PLAY);
  /* cuốc nhẹ của bác Thiết */
  travel(Z_FARM,3,14);face(1);tool=0;S.p[0].st=0;S.weed=0;S.energy=50;P(K_A);assert(S.energy==48);F(0,14);
  /* nấu ăn: mọi người đã thân 5 tim nên biết hết 27 món */
  {for(int d=0;d<ND;d++)assert(dknown(d));
   travel(Z_INSIDE,1,5);face(1);P(K_A);assert(mode==COOK);F(0,2);shot("60_bep");
   for(int d=0;d<ND;d++){for(int k=0;k<4&&dish[d].ing[k][1];k++){int c=dish[d].ing[k][0];if(c<NI)S.item[c]=dish[d].ing[k][1];else S.pan[c-NI]=dish[d].ing[k][1];}
     assert(dcan(d));sel=d;int t0=tmin;S.xp[SK_COOK]=0;P(K_A);assert(S.dsh[d]==1&&!dcan(d)&&tmin>t0);if(d==D_CHUNG){botDirty=1;F(0,2);shot("61_nau_banh_chung");}
     fits(dish[d].desc,224,4);assert(textw(dish[d].n)<120);for(int k=0;k<4&&dish[d].ing[k][1];k++)assert(dish[d].ing[k][0]<NI+NPAN);}
   sel=D_COM;P(K_A);assert(S.dsh[D_COM]==1);P(K_B);assert(mode==PLAY);
   /* món chưa học thì không nấu được */
   S.fl[N_BAY]=0;assert(!dknown(D_CAKHO)&&dknown(D_COM));S.item[TRAM]=1;S.pan[P_MAM]=9;S.pan[P_HANH]=9;cookOne(D_CAKHO);assert(S.dsh[D_CAKHO]==1);S.fl[N_BAY]=5;
   /* túi món ăn, ăn cho lại sức */
   P(K_X);assert(mode==BAG);P(K_R);assert(bagTab==1);F(0,2);shot("62_tui_mon_an");S.energy=40;sel=0;P(K_A);assert(S.dsh[D_COM]==0&&S.energy==40+dishEat(D_COM));P(K_B);bagTab=0;
   /* biếu món: sư cô không nhận món mặn, món thích được nhiều tình cảm hơn */
   tmin=600;assert(near(N_SU));S.fr[N_SU]=20;int f0=20;giveDish(N_SU,D_CAKHO);assert(mode==DLG&&S.dsh[D_CAKHO]==1&&!gifted[N_SU]);fits(dlgAll,224,4);skip();
   S.dsh[D_TROI]=1;giveDish(N_SU,D_TROI);assert(S.dsh[D_TROI]==0&&gifted[N_SU]);fits(dlgAll,224,4);skip();printf("su co: %d->%d\n",f0,S.fr[N_SU]);assert(S.fr[N_SU]==f0+(dlove[N_SU]>>D_TROI&1?12:5));
   for(int i=0;i<NPPL;i++){if(dhateLine[i])fits(dhateLine[i],224,4);for(int d=0;d<ND;d++){assert(!((dlove[i]&dhate[i])>>d&1));sbeg();adddish(ppl[i].love,d);sadd("|Ngày lễ được biếu quà, ai cũng vui gấp đôi!");fits(sb,224,4);}}
   /* mua đồ bếp: quán bà Cả có đồ khô, chợ phiên có đồ tươi */
   mode=SHOP;shopMkt=0;shopTab=0;S.money=500;for(int r=0;r<buyN();r++)if(buyAt(r)==100+P_NEP)sel=r;int pn=S.pan[P_NEP];P(K_A);assert(S.pan[P_NEP]==pn+1&&S.money==500-pan[P_NEP].cost);F(0,2);sel=buyN()-1;botDirty=1;F(0,2);shot("63_quan_do_bep");
   shopMkt=1;for(int r=0;r<buyN();r++){assert(buyAt(r)!=NC);if(buyAt(r)>=100&&buyAt(r)<200)assert(pan[buyAt(r)-100].at==1);if(buyAt(r)==100+P_RAUDAY)sel=r;}P(K_A);assert(S.pan[P_RAUDAY]>=1);P(K_B);mode=PLAY;
   /* cúng ngày lễ ở bàn thờ: thiếu món thì được chỉ món cần nấu */
   int nf=0;for(int d=0;d<120;d++){S.day=d;morning();int f=festToday();if(f<0)continue;nf++;assert(festDish[f]);
     for(int x=0;x<ND;x++)S.dsh[x]=0;mode=PLAY;travel(Z_INSIDE,7,5);face(1);P(K_A);if(mode!=DLG)printf("ban tho: ngay %d le %d khu %d o %d,%d mode %d\n",d,f,zone,px>>4,(py-2)>>4,mode);assert(mode==DLG&&!(S.fcung>>f&1));fits(dlgAll,224,4);skip();
     int x=0;while(!(festDish[f]>>x&1))x++;S.dsh[x]=1;S.energy=20;P(K_A);assert(mode==DLG&&S.fcung>>f&1&&S.dsh[x]==0&&S.energy==100);fits(dlgAll,224,4);if(nf==1){F(0,60);shot("64_cung");}skip();
     P(K_A);assert(mode==DLG);skip();}
   assert(nf==NFEST);S.day=4;morning();travel(Z_INSIDE,7,5);face(1);P(K_A);assert(mode==DLG);fits(dlgAll,224,4);skip();
   /* giường, chum nước, sổ tay món ăn */
   travel(Z_INSIDE,13,5);face(1);P(K_A);assert(mode==NIGHT);F(0,70);assert(mode==PLAY&&zone==Z_INSIDE);
   travel(Z_INSIDE,2,9);face(2);tool=1;S.water=0;act();assert(S.water==12);
   bookTab=0;openBook();P(K_R);P(K_R);P(K_R);assert(bookTab==3);F(0,2);shot("65_so_tay_mon_an");sel=D_CHUNG;P(K_A);assert(mode==DLG);skip();assert(mode==BOOK);P(K_L);F(0,2);shot("66_so_tay_cung");P(K_B);
   printf("nau an ok\n");}
  /* thú cưng: trò chuyện mỗi ngày thì thân hơn */
  {S.petl=9;travel(npc[N_DOG].z,(npc[N_DOG].x>>4),((npc[N_DOG].y-2)>>4)+1);face(1);npc[N_DOG].x=px;npc[N_DOG].y=py-14;P(K_A);assert(mode==DLG&&!strcmp(dlgName,nameOf(1))&&S.petl==10);fits(dlgAll,224,4);F(0,40);shot("76_thu_cung");skip();P(K_A);assert(S.petl==10);skip();}
  /* gà vịt lợn: sửa chuồng, mua con giống, cho ăn, vuốt ve, nhặt trứng, bán lợn */
  {newgame();mode=PLAY;S.quest=6;S.day=4;morning();S.money=3000;static const u8 st[3][2]={{24,6},{14,23},{33,16}};
   for(int k=0;k<3;k++){fits(penOld[k],224,4);fits(penDone[k],224,4);for(int i=0;i<3;i++)assert(strlen(petLine[k][i])<95);
     travel(Z_FARM,st[k][0],st[k][1]);face(1);int m=S.money;P(K_A);if(mode!=DLG)printf("chuong %d: o %d,%d mode %d\n",k,px>>4,(py-2)>>4,mode);assert(mode==DLG&&!(S.pen>>k&1));skip();P(K_A);assert(mode==DLG&&(S.pen>>k&1)&&S.money==m-pcost[k]);if(k==2){F(0,40);shot("70_sua_chuong_lon");}skip();
     P(K_A);assert(mode==DLG);fits(dlgAll,224,4);skip();}
   S.day=6;morning();assert(market());mode=SHOP;shopMkt=1;shopTab=0;for(int r=0;r<buyN();r++)if(buyAt(r)==200)sel=r;P(K_A);P(K_A);P(K_A);assert(S.na[A_GA]==3);botDirty=1;F(0,2);shot("71_mua_ga");
   buyAnimal(A_VIT);buyAnimal(A_VIT);buyAnimal(A_LON);buyAnimal(A_LON);buyAnimal(A_LON);assert(S.na[A_VIT]==2&&S.na[A_LON]==2);mode=PLAY;
   /* cho ăn: thiếu đồ thì không cho được; gà ăn cám trước rồi mới tới thóc */
   travel(Z_FARM,27,7);face(3);S.pan[P_CAM]=0;S.item[RICE]=0;P(K_A);assert(!fed[A_GA]);S.pan[P_CAM]=2;S.item[RICE]=5;P(K_A);assert(fed[A_GA]&&S.pan[P_CAM]==0&&S.item[RICE]==4);
   for(int j=0;j<nan;j++)if(an[j].k==A_GA&&an[j].i==0){an[j].x=an[j].tx=27*16+8;an[j].y=an[j].ty=6*16+10;an[j].t=200;}face(1);P(K_A);assert(petted[A_GA]&1);F(0,2);shot("72_chuong_ga");
   travel(Z_FARM,14,24);face(2);S.item[RICE]=2;P(K_A);assert(fed[A_VIT]);travel(Z_FARM,35,18);face(3);S.item[RAU]=1;S.item[KHOAI]=1;P(K_A);assert(fed[A_LON]&&!S.item[RAU]&&!S.item[KHOAI]);
   {int j=0;while(an[j].k!=A_LON)j++;an[j].x=an[j].tx=35*16+8;an[j].y=an[j].ty=17*16+10;an[j].t=200;face(1);P(K_A);assert(petted[A_LON]);}F(0,2);shot("73_chuong_lon");
   S.day=8;morning();printf("trung ga %d, trung vit %d, lon %d %d\n",S.egg[0],S.egg[1],S.pigd[0],S.pigd[1]);assert(S.egg[0]>=1&&S.egg[0]<=3&&S.egg[1]<=2&&S.pigd[0]+S.pigd[1]==3);
   travel(Z_FARM,25,7);F(0,2);shot("74_o_trung");travel(Z_FARM,24,6);face(1);int e=S.egg[0],tr=S.pan[P_TRUNG];P(K_A);assert(S.pan[P_TRUNG]==tr+e&&!S.egg[0]);P(K_A);assert(mode==DLG);skip();
   assert(!fed[0]&&!fed[1]&&!fed[2]);
   /* lợn lớn bán cho lái lợn ở chợ phiên */
   S.pigd[1]=PIGDAYS;assert(grownPigs()==1);travel(Z_FARM,33,16);face(1);P(K_A);assert(mode==DLG);fits(dlgAll,224,4);skip();
   mode=SHOP;shopMkt=1;shopTab=1;sel=-1;for(int r=0;r<shopRows();r++)if(sellAt(r)==302)sel=r;assert(sel>=0);int m=S.money;botDirty=1;F(0,2);shot("75_ban_lon");P(K_A);assert(S.money==m+900&&S.na[A_LON]==1&&!grownPigs());
   shopMkt=0;for(int r=0;r<shopRows();r++)assert(sellAt(r)!=302);P(K_B);mode=PLAY;
   /* mã lưu giữ chuồng trại */
   S.egg[1]=5;S.pan[P_CAM]=17;S.pan[P_TRUNGVIT]=3;typeof(S) sv=S;mkcode();assert(loadcode());assert(S.pen==7&&S.na[0]==3&&S.na[1]==2&&S.na[2]==1&&S.pigd[0]==sv.pigd[0]&&S.egg[1]==5&&S.pan[P_CAM]==17&&S.pan[P_TRUNGVIT]==3);mode=PLAY;
   printf("ga vit lon ok\n");}
  /* kỹ năng: lên cấp báo ngắn gọn, lợi từng cấp có tác dụng */
  {for(int k=0;k<NSK;k++)for(int l=0;l<5;l++){sbeg();sadd(skName[k]);sadd(" lên cấp ");snum(l+1);sadd("! ");sadd(skPerk[k][l]);assert(sl<95);}
   newgame();mode=PLAY;S.quest=6;S.day=4;morning();assert(wcap()==12&&fishBar()==42&&emax()==100);
   S.xp[SK_FARM]=99;gainxp(SK_FARM,1);assert(sklv(SK_FARM)==1&&wcap()==18&&!strncmp(toast,"Trồng trọt lên cấp 1",22));
   travel(Z_FARM,10,9);face(3);tool=1;act();assert(S.water==18);
   S.xp[SK_FARM]=skNeed[4];travel(Z_FARM,3,14);face(1);tool=0;S.p[0].st=0;S.weed=0;S.energy=50;rain=0;act();assert(S.energy==48);tool=3+DO;S.seed[DO]=1;act();tool=1;int w=S.water;act();assert(S.energy==47&&S.water==w-1);
   S.xp[SK_FISH]=skNeed[5];assert(fishBar()==54);fishToday=4;travel(Z_FARM,14,13);face(0);tool=2;P(K_A);assert(mode==FISH);mode=PLAY;fishToday=5;P(K_A);assert(mode==PLAY);
   S.xp[SK_COOK]=skNeed[2];S.item[RAU]=1;travel(Z_INSIDE,1,5);face(1);P(K_A);sel=D_RAU;int t0=tmin;P(K_A);assert(tmin==t0+5);P(K_B);
   S.xp[SK_COOK]=skNeed[4];assert(dishEat(D_CHUNG)==dish[D_CHUNG].eat*14/10);
   bookTab=4;openBook();sel=0;F(0,2);shot("86_ky_nang");P(K_A);assert(mode==DLG);fits(dlgAll,224,4);skip();sel=NSK;P(K_A);fits(dlgAll,224,4);skip();P(K_B);mode=PLAY;
   printf("ky nang ok\n");}
  /* làm nhà: tranh vách đất -> ngói ba gian -> ngói năm gian -> gỗ lim */
  {newgame();mode=PLAY;S.quest=6;S.day=4;morning();assert(S.hlv==0);travel(Z_FARM,6,11);F(0,2);shot("80_nha_tranh");travel(Z_INSIDE,7,7);F(0,2);shot("84_trong_nha_tranh");
   S.fr[N_THIET]=1;S.money=20000;S.item[RICE]=99;S.pan[P_TRE]=38;S.gear=3;assert(near(N_THIET));
   for(int l=0;l<3;l++){int m=S.money;P(K_A);if(mode==DLG&&!S.hb&&hAsk!=S.day+1)skip(),P(K_A);assert(mode==DLG&&hAsk==S.day+1);fits(dlgAll,224,4);skip();P(K_A);assert(S.hb==3&&S.money==m-hMoney[l]);fits(dlgAll,224,4);skip();
     P(K_A);assert(mode==DLG);skip();   /* đang làm thì bác báo còn mấy ngày */
     for(int d=0;d<3;d++)nextday();assert(S.hlv==l+1&&!S.hb&&hDoneMsg);F(0,3);assert(mode==DLG);fits(hDone[l],224,4);F(0,60);if(l==0)shot("87_cat_noc");skip();
     S.energy=1;travel(Z_INSIDE,13,5);face(1);P(K_A);assert(mode==NIGHT);F(0,70);assert(S.energy==emax()&&emax()==110+l*10);
     static const char*const sh[3]={"81_nha_ngoi","82_nha_nam_gian","83_nha_go_lim"};travel(Z_FARM,6,11);F(0,2);shot(sh[l]);if(l==2){travel(Z_INSIDE,7,7);F(0,2);shot("85_trong_nha_go");}
     S.fr[N_THIET]=1;assert(near(N_THIET));}
   P(K_A);skip();mode=PLAY;assert(S.hlv==3&&S.pan[P_TRE]==0);shopMkt=1;assert(price(RICE)>itsell(RICE));
   printf("lam nha ok\n");}
  /* lời chào, lời thường ngày, lời cảm ơn quà đều vừa khung */
  for(int i=0;i<NPPL;i++){const Person*q=&ppl[i];if(q->intro)fits(q->intro,224,4);for(int k=0;k<5;k++)if(q->lines[k])fits(q->lines[k],224,4);
    for(int it=0;it<NI;it++){const char*t[3]={q->love,q->like,q->hate};for(int k=0;k<3;k++)if(t[k]){sbeg();addname(t[k],it);sadd("|Ngày lễ được biếu quà, ai cũng vui gấp đôi!");fits(sb,224,4);}}
    assert(!(q->mlove&q->mhate)&&!(q->mlike&q->mhate)&&!(q->mlove&q->mlike));assert(textw(q->name)+12+54<236);}
  /* mọi trang lời thoại phải vừa khung (4 dòng), dòng việc làng vừa ô màn dưới */
  for(int i=0;i<NFEST;i++){fits(fest[i].t,224,4);fits("Bác biếu cháu 40đ lấy may nhé!",224,4);}
  for(int i=0;i<NV;i++){fits(VT[i].ask,224,4);fits(VT[i].wait,224,4);fits(VT[i].done,224,4);sbeg();sadd(VT[i].title);sadd(" (3/3)");fits(sb,114,4);
    if(i)assert(VT[i].s>VT[i-1].e);assert(VT[i].s<=VT[i].e&&VT[i].e<120);}
  /* chơi hết việc làng một năm */
  newgame();mode=PLAY;S.quest=6;S.money=5000;S.trau=1;
  for(int d=0;d<120;d++){S.day=d;morning();S.energy=100;int k=vcur(),guard=0;
    while(k>=0&&S.vq==k&&guard++<6){const VTask*v=&VT[k];
      if(S.vst){if(v->type==VG_GIVE)S.item[v->a]=v->need;
        if(v->type==VG_PLANT)for(int i=v->a==RICE?NG:0,n=0;n<v->need;i++){S.p[i].st=2;S.p[i].crop=v->a;S.p[i].age=0;n++;}
        if(v->type==VG_DIKE){travel(Z_DIKE,20,13);face(1);tool=0;act();F(0,20);if(S.vprog==1)shot("26_dap_de");}
        if(v->type==VG_GRAVE&&!vready(k)){for(int j=0;j<3;j++){travel(Z_NGHIA,22,11);face(1);tool=0;act();if(mode==DLG){fits(dlgAll,224,4);skip();mode=PLAY;}}if(S.vprog==3){F(0,30);shot("27_tao_mo");}}
        if(v->type==VG_RELEASE){S.item[v->a]=1;travel(Z_FARM,14,13);face(0);tool=1;act();if(mode==DLG){fits(dlgAll,224,4);skip();}continue;}
        if(v->type==VG_NIGHT)tmin=d==v->e?1100:600;}
      if(v->type==VG_DIKE&&S.vst&&!vready(k))break;
      if(v->type==VG_NIGHT&&S.vst&&!vready(k))break;
      talk(v->who);assert(mode==DLG);fits(dlgAll,224,4);if((k==7&&S.vst&&!S.vprog)||k==9&&S.vq>k){F(0,90);shot(k==7?"24_ho_de":"25_trung_thu");}skip();mode=PLAY;}
    if(d%10==9)printf("thang %d: xong %d viec, tien %d\n",d/10+1,S.vdone,S.money);}
  assert(S.vdone==NV);
  /* sang năm mới thì việc làng làm lại từ đầu */
  S.day=119;morning();tmin=1310;ttick=119;mode=PLAY;F(0,80);printf("nam moi: ngay %d, viec %d\n",S.day,S.vq);assert(S.day==120&&S.vq==0&&S.vdone==0);
  /* tự đi khi bé Tí đứng chắn: dựng lại lỗi bot pace gặp (đi từ cầu ao ra chợ phiên, bé Tí đứng giữa đường) */
  newgame();mode=PLAY;S.day=1;morning();assert(market());travel(Z_VILLAGE,27,15);npc[N_TI].x=27*16+12;npc[N_TI].y=20*16+8;npc[N_TI].mv=0;npc[N_TI].t=300;
  go(36,27);printf("ra cho: o %d,%d\n",px>>4,(py-2)>>4);assert((px>>4)==36&&((py-2)>>4)==27);
  /* chạm bản đồ ngẫu nhiên, có dân làng đi lại: ô nào đi tới được thì phải tới nơi */
  {static u8 ok[ZMAXH][ZMAXW];static s16 q[ZMAXW*ZMAXH];int tries=0,miss=0;
   for(int r=0;r<250;r++){if(r%50==0){S.day=rn(120);morning();setzone(r/50%NZONE);do{px=rn(MAPW)*16+8;py=rn(MAPH)*16+10;}while(blocked(px,py));}
    int gx=rn(MAPW),gy=rn(MAPH),a=0,b=0;memset(ok,0,sizeof ok);ok[(py-2)>>4][px>>4]=1;q[b++]=((py-2)>>4)*MAPW+(px>>4);
    while(a<b){int c=q[a++],x=c%MAPW,y=c/MAPW;for(int k=0;k<4;k++){int nx=x+DX[k],ny=y+DY[k];if(nx<0||ny<0||nx>=MAPW||ny>=MAPH||ok[ny][nx]||solidAt(nx*16+8,ny*16+8))continue;ok[ny][nx]=1;q[b++]=ny*MAPW+nx;}}
    int busy=0;for(int i=0;i<NNPC;i++)if(npcOn(i)&&npc[i].kind!=2&&iabs(gx*16+8-npc[i].x)<16&&iabs(gy*16+10-npc[i].y)<12)busy=1;  /* đích có người đứng thì chỉ cần tới sát */
    if(!ok[gy][gx]||busy)continue;tries++;int z0=zone;go(gx,gy);if(zone!=z0){tmin=600;S.energy=100;continue;}  /* chạm lối sang khu: sang khu khác là đúng */
    if((px>>4)!=gx||((py-2)>>4)!=gy){miss++;printf("tu di ket: toi %d,%d nhung dung o %d,%d\n",gx,gy,px>>4,(py-2)>>4);}
    tmin=600;S.energy=100;}
   printf("tu di: %d lan, ket %d\n",tries,miss);assert(!miss);}
  /* phá phách: bấm ngẫu nhiên lâu */
  newgame();mode=PLAY;u32 k=0;for(int i=0;i<60000;i++){if(!rn(6))k=rnd()&0x1FFF&rnd()&~K_START;game_frame(k,rn(256),rn(192));assert(px>0&&py>0&&px<MAPW*16&&py<MAPH*16&&S.energy>=0&&S.energy<=emax()&&S.money>=0);if(solidAt(px,py)&&tileCh(px>>4,py>>4)!='T'){printf("ket tuong %d %d\n",px,py);return 1;}}
  {/* 0.2: 20 loại cây, 12 loại cá. Mã lưu làm trước khi có cây, cá mới vẫn nạp đúng */
   strcpy(code,"AV2AVLRCQFVKUD3JCJUERDTNARCPZ2DVNJ7Y1QZ0SUF25YZ4X3Q6NA7T1U37P0SKZ5Q9DX43P8XN058HHZV37G1Q16RSNFX4QR5S2680JAAAAAAEAAAAAAAAAAAAAAAAAAPAABTVAAAAAAA416");codeN=strlen(code);assert(loadcode());
   assert(S.day==37&&S.money==2345&&S.seed[RAU]==5&&S.seed[SUHAO]==3&&S.item[RICE]==20&&S.item[NGO]==4&&S.item[RO]==2&&S.item[TRAM]==1&&S.item[TRE]==3&&S.hlv==2&&S.xp[1]==777);
   for(int i=0;i<NP;i++){int st=i<NG?(i%3==0?2:i%3):2;assert(S.p[i].st==st);if(st==2){int c=i<NG?(i/3)%NC0:RICE;assert(S.p[i].crop==c&&S.p[i].age==(i<NG?(i%5<crop[c].days?i%5:0):i%9));}}
   assert(S.fcaught==(1u|1u<<(TRAM-RO)|1u<<(TRE-RO)));
   for(int m=1;m<=12;m++){int n=0;for(int c=0;c<NC;c++)n+=crop[c].season>>m&1;assert(n>=4);}
   for(int c=0;c<NC;c++){assert(crop[c].days>=4&&crop[c].days<=15&&crop[c].season&&textw(crop[c].name)<92&&textw(crop[c].prod)<92);sbeg();sadd(crop[c].name);sadd(": ");sadd(crop[c].months);assert(textw(sb)<240);}
   /* trồng từng cây mới ở ô vườn đầu tiên tới lúc thu hoạch */
   for(int c=NC0;c<NC;c++){newgame();mode=PLAY;S.quest=6;for(S.day=0;;S.day++){morning();if(inseason(c))break;}assert(S.day<120);
     S.p[0].st=1;S.seed[c]=1;tool=3+c;travel(Z_FARM,G0X,G0Y+1);face(1);act();assert(S.p[0].st==2&&S.p[0].crop==c&&!S.seed[c]);
     for(int d=0;d<crop[c].days;d++){S.p[0].wet=1;nextday();}S.energy=100;mode=PLAY;tool=0;travel(Z_FARM,G0X,G0Y+1);face(1);act();if(mode==DLG)skip();mode=PLAY;
     if(S.item[c]<crop[c].yield)printf("thu hoach %d: st %d age %d item %d px %d py %d dir %d zone %d mode %d\n",c,S.p[0].st,S.p[0].age,S.item[c],px>>4,(py-2)>>4,dir,zone,mode);assert(S.item[c]>=crop[c].yield);assert(crop[c].regrow?S.p[0].st==2:S.p[0].st==1);}
   newgame();mode=PLAY;S.quest=6;S.day=60;morning();for(int i=0;i<NG;i++){int c=NC0+i%(NC-NC0);S.p[i].st=2;S.p[i].crop=c;S.p[i].age=i<13?crop[c].days:i<18?crop[c].days/2:1;}
   travel(Z_FARM,6,18);F(0,3);shot("90_cay_moi");
   {int sv[NP*3];for(int i=0;i<NP;i++)sv[i*3]=S.p[i].st,sv[i*3+1]=S.p[i].crop,sv[i*3+2]=S.p[i].age;mkcode();assert(loadcode());for(int i=0;i<NP;i++)assert(S.p[i].st==sv[i*3]&&S.p[i].crop==sv[i*3+1]&&S.p[i].age==sv[i*3+2]);}
   /* túi nhiều món, thanh dụng cụ nhiều hạt giống, quán chỉ bán hạt đúng vụ */
   for(int i=0;i<NI;i++)S.item[i]=i%3?i%7+1:0;for(int c=0;c<NC;c++)S.seed[c]=c%2?0:c+1;mode=PLAY;tool=3+18;F(0,2);shot("91_thanh_hat_giong");
   openBag();bagTab=0;sel=LAC;botDirty=1;F(0,2);P(K_RIGHT);assert(sel==BIDO);P(K_DOWN);P(K_DOWN);P(K_DOWN);F(0,2);shot("92_tui_nhieu");P(K_B);mode=PLAY;
   mode=SHOP;shopMkt=0;shopTab=0;sel=0;top_=0;for(int r=0;r<shopRows();r++){int b=buyAt(r);if(b<NC)assert(inseason(b));}botDirty=1;F(0,2);shot("93_quan_hat_giong");
   shopTab=1;for(int r=0;r<shopRows();r++){int c=sellAt(r);assert(c>=300||S.item[c]);}
   {int r=0;while(sellAt(r)!=DUAHAU)r++;sel=r;int h=S.item[DUAHAU],m=S.money;P(K_X);assert(!S.item[DUAHAU]&&S.money>m);assert(sel<shopRows());(void)h;}mode=PLAY;
   /* cá: mỗi chỗ câu tháng nào cũng có cá, loại nào cũng câu được ở đâu đó; ao chùa không câu */
   {u16 got=0;static const u8 zs[4]={Z_FARM,Z_VILLAGE,Z_DIKE,Z_FIELD};
    for(int z=0;z<4;z++){setzone(zs[z]);for(S.day=0;S.day<120;S.day+=5){setday();for(tmin=360;tmin<1300;tmin+=200)for(rain=0;rain<2;rain++){int any=0;
      for(int k=0;k<NFISH;k++)if(fishOk(k,fishSpot()))any=1,got|=1<<k;assert(any);for(int t=0;t<20;t++){int k=pickFish();assert(fishOk(k,fishSpot()));}}}}
    assert(got==(1<<NFISH)-1);setzone(Z_PAGODA);assert(!fishSpot());rain=0;}
   for(int k=0;k<NFISH;k++){fits(fishd[k].t,224,4);assert(textw(fishd[k].n)<90);sbeg();sadd("Lần đầu câu được ");addlow(fishd[k].n);sadd("! Đã ghi vào sổ tay.");assert(sl<95);sbeg();sadd("Câu ở: ");sadd(fishd[k].where_);if(textw(sb)>=240)printf("dai: %s %d\n",sb,textw(sb));assert(textw(sb)<240);}
   for(int i=0;i<NPPL;i++)for(int it=0;it<NI;it++)assert(!((ppl[i].mlove&ppl[i].mhate)>>it&1));
   newgame();mode=PLAY;S.quest=6;S.fcaught=0x5A5;S.item[CHIEN]=1;bookTab=5;openBook();sel=0;F(0,2);shot("94_so_tay_ca");P(K_A);assert(mode==DLG);skip();sel=1;P(K_A);assert(mode==BOOK);
   P(K_R);assert(bookTab==0);P(K_L);assert(bookTab==5);mode=PLAY;
   /* câu thử ở sông Hồng: được cá sông, lần đầu thì ghi sổ tay */
   newgame();mode=PLAY;S.quest=6;S.day=40;morning();travel(Z_DIKE,26,6);face(1);{int cx,cy;target(&cx,&cy);assert(tileCh(cx,cy)=='~');}
   tool=2;S.energy=100;act();assert(mode==FISH);for(int t=0;t<400&&fishSt==0;t++)F(0,1);assert(fishSt==1);P(K_A);assert(fishSt==2);
   for(int t=0;t<900&&mode==FISH;t++){fishPos=barPos+(4<<4);F(K_A*(t&1),1);}assert(mode==PLAY&&fishd[fishKind].where&W_SONG&&S.fcaught==1u<<fishKind);printf("cau song: %s\n",fishd[fishKind].n);
   puts("cay ca ok");}
  {/* lỗi từ lượt chơi thử trên melonDS */
   newgame();mode=PLAY;S.quest=6;S.day=40;morning();S.money=500;
   travel(SPOT_BACA_Z,SPOT_BACA_X>>4,((SPOT_BACA_Y-2)>>4)+1);face(1);P(K_A);for(int i=0;i<400&&mode==DLG;i++)P(K_A);assert(mode==SHOP&&shopTab==0);
   int m=S.money;P(K_A);P(K_A);assert(S.money==m);                       /* bấm A dư sau lời thoại thì không mua nhầm */
   F(0,AGUARD);P(K_A);assert(S.money<m);                                  /* chờ chút thì mua được */
   P(K_L);assert(shopTab==0);P(K_R);assert(shopTab==1);P(K_R);assert(shopTab==1);P(K_L);assert(shopTab==0);P(K_B);assert(mode==PLAY);
   dialog("Bà Cả","Cháu đi chợ về rồi à?",PLAY);for(int i=0;i<400&&mode==DLG;i++)P(K_A);P(K_A);assert(mode==PLAY);F(0,AGUARD);  /* không nói lại từ đầu */
   P(K_START);assert(mode==PAUSE);sel=4;P(K_A);assert(mode==PAUSE&&askQuit);F(0,2);shot("95_hoi_thoat");P(K_UP);assert(!askQuit);
   sel=4;P(K_A);P(K_A);assert(mode==TITLE);assert(textw(QUITMSG)<240);
   fits(CODEMSG0,224,3);fits(CODEMSG1,224,3);
   newgame();mode=PLAY;S.quest=2;S.item[DO]=4;assert(!strncmp(vline(),"Đủ rồi",8));S.item[DO]=4;F(0,2);shot("96_du_roi");S.item[DO]=3;assert(vline()==qtext[2]);
   travel(Z_FARM,37,11);for(int t=0;t<200&&zone!=Z_VILLAGE;t++)F(K_RIGHT,1);F(0,40);shot("97_vao_xom");    /* vừa sang khu: không bị lũy tre che */
   travel(Z_VILLAGE,53,20);for(int t=0;t<200&&zone!=Z_PAGODA;t++)F(K_RIGHT,1);F(0,40);shot("98_vao_chua");
   travel(Z_INSIDE,7,7);rain=1;F(0,2);shot("99_mua_trong_nha");rain=0;
   puts("loi choi thu ok");}
  {/* phố huyện, nghĩa trang, đồ nghề, thời tiết, đêm trăng */
   newgame();mode=PLAY;S.quest=6;S.day=4;morning();rain=0;wx=0;S.money=9000;
   travel(Z_TOWN,12,15);assert(zone==Z_TOWN);F(0,20);shot("60_pho_huyen");
   assert(near(N_SAT));P(K_A);skip();assert(mode==SHOP&&shopMkt==3&&shopTab==0);F(0,AGUARD);F(0,2);shot("61_do_nghe");
   int m=S.money;sel=1;P(K_A);assert(S.tlv[1]==1&&S.money==m-tlCost[0]&&wcap()==24);P(K_A);assert(S.tlv[1]==2&&S.money==m-tlCost[0]-tlCost[1]);P(K_A);assert(S.tlv[1]==2&&S.money==m-tlCost[0]-tlCost[1]);
   P(K_R);assert(shopTab==0);P(K_B);mode=PLAY;
   assert(near(N_HANG));P(K_A);skip();assert(mode==SHOP&&shopMkt==2);F(0,AGUARD);F(0,2);shot("62_cho_huyen");P(K_B);mode=PLAY;
   S.tlv[2]=2;assert(fishBar()==42+6);
   for(int k=0;k<3;k++)for(int l=0;l<3;l++)assert(textw(tlName[k][l])<100);for(int k=0;k<3;k++)for(int l=0;l<2;l++)assert(textw(tlPerk[k][l])<236);
   /* nghĩa trang: lần đầu ra mộ bà, kỷ niệm mồng một, am thờ */
   for(int k=0;k<12;k++){sbeg();sadd(GRAVE_BUTTER);sadd("|");sadd(bamem[k].text);sadd("|(Sổ tay, mục Chuyện: “");sadd(bamem[k].title);sadd("”)");fits(sb,224,4);assert(sl<1000);}
   fits(GRAVE_FIRST,224,4);fits(AM_TEXT,224,4);fits(AM_RAM7,224,4);fits(AM_TET,224,4);for(int k=0;k<4;k++){assert(textw(graveLine[k])<500);fits(graveLine[k],224,3);fits(incLine[k],224,3);}
   S.day=10;morning();rain=0;wx=0;assert(ngay==1);travel(Z_NGHIA,22,11);face(1);S.energy=50;P(K_A);assert(mode==DLG&&(S.bamem>>12&1)&&S.energy==60);F(0,60);shot("63_mo_ba");skip();mode=PLAY;
   P(K_A);F(0,2);assert(mode==DLG&&(S.bamem>>1&1));F(0,90);shot("64_nho_ba");skip();mode=PLAY;F(0,30);shot("65_buom_trang");
   P(K_A);assert(mode==PLAY);P(K_A);assert(mode==PLAY&&S.energy==60);   /* mỗi ngày thắp hương một lần */
   travel(Z_NGHIA,4,12);face(1);P(K_A);assert(mode==DLG);skip();mode=PLAY;
   bookTab=1;openBook();sel=NPPL*5+1;F(0,2);shot("66_so_tay_ba");P(K_A);assert(mode==DLG);skip();sel=NPPL*5;P(K_A);assert(mode==BOOK);mode=PLAY;
   {typeof(S) sv=S;mkcode();assert(loadcode());assert(S.bamem==sv.bamem&&S.tlv[0]==sv.tlv[0]&&S.tlv[1]==2&&S.tlv[2]==2);mode=PLAY;}
   /* thời tiết theo mùa, ngày đêm, đêm trăng */
   static const struct{int day,rain,tm,z,x,y;const char*n;}W[]={{12,1,600,Z_FARM,8,12,"70_mua_phun"},{54,1,700,Z_FIELD,20,12,"71_mua_giong"},{102,0,400,Z_FIELD,20,12,"72_suong_som"},
     {80,0,800,Z_VILLAGE,30,19,"73_la_thu"},{3,0,800,Z_FARM,8,12,"74_hoa_dao"},{45,0,1180,Z_FARM,8,12,"75_dom_dom"},{75,0,1200,Z_DIKE,30,9,"76_trang_ram"},{71,0,1200,Z_DIKE,30,9,"77_dem_khong_trang"},{55,0,1200,Z_TOWN,28,15,"78_pho_dem"}};
   for(int i=0;i<(int)(sizeof W/sizeof W[0]);i++){S.day=W[i].day;morning();rain=W[i].rain;setWx();toastT=0;travel(W[i].z,W[i].x,W[i].y);tmin=W[i].tm;ttick=0;
     for(int f=0;f<400&&!flashT&&wx==3;f++)F(0,1);F(0,wx==3?1:3);toastT=0;F(0,1);shot(W[i].n);printf("%s: ngay %d thang %d, thoi tiet %d, trang %d\n",W[i].n,ngay,month,wx,moonLv());}
   S.day=75;setday();assert(ngay==15&&moonLv()==4);S.day=70;setday();assert(ngay==1&&moonLv()==0);
   S.day=75;morning();rain=0;travel(Z_DIKE,30,9);tmin=1130;ttick=119;mode=PLAY;F(0,1);assert(tmin==1140&&!strncmp(toast,"Trăng rằm",11));
   for(int k=0;k<5;k++)assert(textw(wxName[k])+textw("Mùa xuân · ")<200);
   puts("pho huyen, nghia trang, thoi tiet ok");}
  {/* tre, sen, chè, thuốc nam, cỏ dại, rượu gạo, trà sen, liềm, rìu, đồi núi, ông lang (src/nature.h) */
   newgame();mode=PLAY;S.quest=6;S.energy=100;
   #define TOMONTH(m) do{for(int d_=0;d_<400;d_++){S.day=d_;setday();if(month==(m))break;}assert(month==(m));}while(0)
   int tn=-1,sn=-1,cn=-1,hn=-1;for(int i=0;i<NNODE;i++){if(nodes[i].z==Z_FARM&&nodes[i].k==K_TRE&&tn<0)tn=i;if(nodes[i].k==K_SEN&&sn<0)sn=i;if(nodes[i].k==K_CHENHA&&cn<0)cn=i;if(nodes[i].k==K_H0&&hn<0)hn=i;}
   assert(tn>=0&&sn>=0&&cn>=0&&hn>=0&&treStage(tn)==3);
   for(int h=0;h<NHERB;h++)fits(herbd[h].t,224,4);for(int g=0;g<NGOOD;g++)assert(textw(gUse[g])<232);
   /* chặt tre: chưa có rìu thì không chặt được; bụi già bổ 3 nhát mới đổ */
   TOMONTH(5);S.day+=0;morning();S.energy=100;S.weed=0;
   below(Z_FARM,nodes[tn].x,nodes[tn].y);assert(nodeAt(px>>4,((py-2)>>4)-1)==tn);
   F(0,2);shot("a0_bui_tre");P(K_A);assert(mode==PLAY&&S.pan[P_TRE]==0&&S.energy==100);skip();
   S.gear=G_RIU;act();assert(treStage(tn)==3&&S.energy==98);act();assert(treStage(tn)==3);act();
   assert(treStage(tn)==0&&S.pan[P_TRE]==3&&S.pan[P_CUI]==2&&S.energy==94);F(0,2);shot("a1_goc_tre");
   /* tre mọc lại: gốc -> măng -> tre non; đào măng thì về gốc */
   {int n=0;while(treStage(tn)<1&&n++<50)natureMorning();assert(treStage(tn)==1);F(0,2);shot("a2_mang");
    act();assert(treStage(tn)==0&&S.pan[P_MANG]==2);
    n=0;while(treStage(tn)<2&&n++<80)natureMorning();assert(treStage(tn)==2);act();assert(treStage(tn)==0&&S.pan[P_TRE]==4&&S.pan[P_CUI]==3);
    int slow=0,fast=0;for(int r=0;r<200;r++){S.nd[tn]=3;TOMONTH(11);rain=0;natureMorning();slow+=treStage(tn)>0;S.nd[tn]=3;TOMONTH(5);rain=1;natureMorning();fast+=treStage(tn)>0;}
    printf("tre moc: mua dong %d/200, mua he co mua %d/200\n",slow,fast);assert(slow<fast);rain=0;}
   /* sen theo mùa */
   TOMONTH(5);S.energy=100;nodeAct(sn);assert(S.pan[P_SEN]>=1);int sv_=S.pan[P_SEN];nodeAct(sn);assert(S.pan[P_SEN]==sv_);mode=PLAY;
   travel(Z_FIELD,nodes[sn].x-1,nodes[sn].y);F(0,2);shot("a3_sen_no");
   TOMONTH(8);S.nd[sn]=0;nodeAct(sn);assert(S.pan[P_HATSEN]==3);TOMONTH(12);S.nd[sn]=0;nodeAct(sn);assert(S.pan[P_HATSEN]==3);mode=PLAY;
   S.pan[P_SEN]=2;
   /* chè: trồng cây giống, 7 ngày mới hái, búp ra 3 ngày một lần */
   TOMONTH(4);nodeAct(cn);assert(!(S.tea&1));mode=PLAY;S.pan[P_CHEGIONG]=1;nodeAct(cn);assert(S.tea&1&&!S.pan[P_CHEGIONG]);mode=PLAY;
   for(int d=0;d<4;d++)natureMorning();nodeAct(cn);assert(S.pan[P_CHE]==0);mode=PLAY;
   for(int d=0;d<3;d++)natureMorning();nodeAct(cn);assert(S.pan[P_CHE]==2);nodeAct(cn);assert(S.pan[P_CHE]==2);mode=PLAY;
   travel(Z_FARM,nodes[cn].x,nodes[cn].y+1);F(0,2);shot("a4_vuon_che");
   /* ướp trà sen, nấu rượu gạo */
   S.energy=100;brewAct(1);assert(S.brew[1]==2&&!S.pan[P_SEN]&&!S.pan[P_CHE]);mode=PLAY;natureMorning();brewAct(1);assert(S.pan[P_TRASEN]==1&&!S.brew[1]);mode=PLAY;
   S.item[RICE]=2;brewAct(0);assert(mode==DLG&&!S.brew[0]);fits(dlgAll,224,4);skip();S.item[RICE]=3;brewAct(0);assert(S.brew[0]==3&&!S.item[RICE]&&S.pan[P_CUI]==1);mode=PLAY;
   brewAct(1);assert(mode==DLG);fits(dlgAll,224,4);skip();
   travel(Z_FARM,SPOT_RUOU_X>>4,(SPOT_RUOU_Y>>4)+1);F(0,2);shot("a5_vo_ruou");
   /* con vật (trâu, gà, chó mèo) không được đứng trong ô chắn: trước đây vò rượu, chum trà đè đúng chỗ mèo và gà nằm, chúng kẹt sau chum */
   for(int i=0;i<NNPC;i++)if(npc[i].kind==2&&npc[i].z<NZONE){const ZoneDef*q=&zones[npc[i].z];int R=i==N_BUFF?40:26,ry=i==N_BUFF?4:13,x=npc[i].hx,y=npc[i].hy;
     assert(!q->sol[(y>>4)*q->w+((x-6)>>4)]&&!q->sol[(y>>4)*q->w+((x+6)>>4)]);
     for(int k=0;k<2;k++){int sx=k?SPOT_TRA_X:SPOT_RUOU_X,sy=k?SPOT_TRA_Y:SPOT_RUOU_Y;if(npc[i].z==Z_FARM)assert(iabs(sx-x)>R+8||iabs(sy-y)>ry+8);}}
   natureMorning();brewAct(0);assert(!S.pan[P_RUOU]);mode=PLAY;natureMorning();brewAct(0);assert(S.pan[P_RUOU]==2);mode=PLAY;
   /* cỏ dại cần liềm; liềm gặt lúa 3 ô một lượt */
   S.weed=0;S.p[0].st=0;S.weed=1;S.energy=50;assert(weedAct(0)&&S.weed==1&&S.energy==50);mode=PLAY;S.gear|=G_LIEM;assert(weedAct(0)&&!S.weed&&S.pan[P_CO]==1);mode=PLAY;
   {int n0=0;for(int r=0;r<60;r++)natureMorning();for(int i=0;i<NP;i++)n0+=S.weed>>i&1;assert(n0>0&&n0<=10);printf("co dai sau 60 ngay: %d o\n",n0);travel(Z_FARM,8,12);F(0,2);shot("a6_co_dai");S.weed=0;}
   for(int i=0;i<3;i++){Plot*q=&S.p[NG+i];q->st=2;q->crop=RICE;q->age=crop[RICE].days;}
   {int r0=S.item[RICE];mode=PLAY;below(Z_FARM,P0X+1,P0Y);S.energy=100;assert(plotAt(P0X+1,P0Y)==NG+1);F(0,12);act();printf("gat lua bang liem: thoc %d->%d\n",r0,S.item[RICE]);for(int i=0;i<3;i++)assert(S.p[NG+i].st!=2||S.p[NG+i].age<crop[RICE].days);}
   /* bác Thiết bán liềm, rìu; ông lang mua thuốc nam, bán chè giống */
   S.gear=0;S.money=500;S.fr[N_THIET]=1;assert(near(N_THIET));P(K_A);assert(mode==DLG);fits(dlgAll,224,4);skip();assert(mode==SHOP&&shopMkt==4&&buyN()==2);
   F(0,2);shot("a7_lo_ren");P(K_A);skip();mode=SHOP;P(K_DOWN);P(K_A);skip();assert(S.gear==3&&S.money==500-210);mode=PLAY;
   travel(Z_NUI,12,12);F(0,2);shot("a8_doi_nui");
   S.pan[P_NGAICUU]=3;assert(near(N_LANG));P(K_A);assert(mode==DLG);fits(dlgAll,224,4);skip();assert(mode==SHOP&&shopMkt==5&&shopTab==1);F(0,2);shot("a9_ong_lang");
   {int m=S.money,pr=price(100+P_NGAICUU);assert(pr>gsell[P_NGAICUU-NPAN1]);P(K_A);assert(S.money==m+pr&&S.pan[P_NGAICUU]==2);P(K_L);assert(buyAt(0)==100+P_CHEGIONG);mode=PLAY;}
   /* hái cây thuốc lần đầu: kể công dụng */
   {int h=nodes[hn].k-K_H0;TOMONTH(5);S.nd[hn]=0;S.hseen=0;if(herbIn(h)){nodeAct(hn);assert(mode==DLG&&S.hseen>>h&1);skip();mode=PLAY;bookTab=1;openBook();sel=NPPL*5+12+h;F(0,2);shot("ab_so_tay_thuoc");P(K_A);assert(mode==DLG);skip();assert(mode==BOOK);mode=PLAY;}}
   /* túi: ngăn đồ quê; ăn hạt sen, chè hạt sen */
   S.pan[P_HATSEN]=3;mode=PLAY;P(K_X);P(K_R);P(K_R);assert(mode==BAG&&bagTab==2);F(0,2);shot("aa_tui_do_que");P(K_B);bagTab=0;
   assert(!dknown(D_CHESEN)&&dknown(D_CANHMANG));
   /* mã lưu giữ bậc bụi tre, chè đã trồng, liềm rìu, vò rượu */
   {S.nd[tn]=2;S.brew[0]=3;typeof(S) sv=S;mkcode();assert(loadcode());assert(S.nd[tn]==2&&S.gear==sv.gear&&S.tea==sv.tea&&S.hseen==sv.hseen&&S.brew[0]==3&&S.pan[P_TRE]==sv.pan[P_TRE]&&S.pan[P_RUOU]==sv.pan[P_RUOU]);mode=PLAY;}
   puts("tre, sen, che, thuoc, ruou ok");}
  {/* truyện xưa: mọi trang vừa khung; mỗi nhân vật ra mặt đúng mùa, đi tới được, nhờ việc, kể đoạn truyện rồi giới thiệu sách */
   for(int k=0;k<NTALE;k++){const Tale*t=&tale[k];const char*x[5]={t->ask,t->wait,t->done,t->after,t->intro};for(int j=0;j<5;j++){fits(x[j],224,4);assert(strlen(x[j])<899);}
     assert(t->s<=t->e&&t->e<120&&textw(t->name)+12+54<236&&textw(t->book)+12+54<236);sbeg();sadd("Có người lạ ghé làng: ");sadd(t->name);sadd(". Ở ");addlow(t->where);sadd(".");fits(sb,224,2);}
   fits("Em là An. Chị Liên bảo phải thức đợi tàu... mà em buồn ngủ quá!",224,4);fits("Gâu gâu! (Cậu Vàng vẫy đuôi rối rít, rồi chạy lại nằm dưới chân lão Hạc.)",224,4);
   for(int k=0;k<NTALE;k++){const Tale*t=&tale[k];int i=t->npc;newgame();mode=PLAY;S.quest=6;S.money=500;S.day=t->s?t->s-1:119;morning();assert(npc[i].z==255);
     S.day=t->s;morning();assert(npc[i].z<NZONE&&npc[i].kind==0);{int z0=zone;setzone(npc[i].z);assert(!solidAt(npc[i].x,npc[i].y-2));setzone(z0);}
     assert(taleNews());
     assert(near(i));P(K_A);assert(mode==DLG&&S.tale[k]==1&&!strcmp(dlgName,t->name));if(i==N_LAOHAC){F(0,40);shot("b0_lao_hac");}skip();mode=PLAY;
     P(K_A);assert(mode==DLG&&!strncmp(dlgAll,t->wait,20));skip();mode=PLAY;
     if(t->type==TK_ITEM)S.item[t->a]=t->need;if(t->type==TK_PAN)S.pan[t->a]=t->need;if(t->type==TK_TIME)tmin=t->need*10+10;if(t->type==TK_TALK)for(int j=0;j<t->need;j++)talked[j]=1;
     int m=S.money;P(K_A);assert(mode==DLG&&S.tale[k]==2&&S.money==m+t->pay);if(i==N_LIEN){F(0,40);shot("b1_hai_dua_tre");}
     for(int g=0;g<400&&mode==DLG&&strcmp(dlgName,"Truyện gốc");g++)P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Truyện gốc"));if(i==N_SON){F(0,40);shot("b2_truyen_goc");}skip();assert(mode==PLAY);
     if(t->type==TK_ITEM)assert(!S.item[t->a]);if(t->type==TK_PAN)assert(!S.pan[t->a]);if(t->rk==TR_DISH)assert(S.dsh[t->ri]==t->rc);
     P(K_A);assert(mode==DLG&&!strcmp(dlgAll,t->after));skip();mode=PLAY;
     typeof(S) sv=S;mkcode();assert(loadcode());for(int j=0;j<NTALE;j++)assert(S.tale[j]==sv.tale[j]);}
   {S.day=tale[taleOf(N_LAOHAC)].s+5;morning();assert(npc[N_VANG].z==Z_VILLAGE&&npc[N_AN].z==255);npc[N_VANG].t=9999;npc[N_VANG].mv=0;assert(near(N_VANG));P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Cậu Vàng"));skip();mode=PLAY;}   /* cậu Vàng quanh quẩn bên lão Hạc; đứng yên để thử */
   for(int k=0;k<NTALE;k++)S.tale[k]=k%3?2:0;mode=PLAY;bookTab=1;openBook();sel=NPPL*5+12+NHERB+1;F(0,2);shot("b3_so_tay_sach");P(K_A);assert(mode==DLG&&!strcmp(dlgName,tale[1].book));skip();assert(mode==BOOK);mode=PLAY;
   puts("truyen xua ok");}
  {/* góp ý của chủ dự án (2026-12-20): thời tiết lưu được, sương không vào nhà, câu cá dễ hơn, tối mọi người đi ngủ, chợ đông, trẻ con chơi */
   newgame();mode=PLAY;S.quest=6;int dw=-1;for(int d=2;d<120&&dw<0;d++){S.day=d;morning();if(wx==2)dw=d;}assert(dw>0);
   {mkcode();int r0=rain,w0=wx;assert(loadcode());assert(rain==r0&&wx==w0&&wx==2);}      /* mưa phùn sáng nay, nạp lại vẫn mưa phùn */
   for(int d=2;d<120;d++){S.day=d;morning();int r0=rain,w0=wx;morning();assert(rain==r0&&wx==w0);}
   {int d=2;for(;d<120;d++){S.day=d;morning();if(wx==4)break;}assert(wx==4);mode=PLAY;tmin=420;setzone(Z_INSIDE);px=8*16;py=8*16;F(0,2);assert(tintColor!=C_L2);
    setzone(Z_FARM);px=SPOT_HOME_X;py=SPOT_HOME_Y;F(0,2);assert(tintColor==C_L2&&tintAmt<=24);dialog("Thử","Sương mù",PLAY);F(0,2);assert(tintAmt<=12);skip();mode=PLAY;}
   /* câu cá: người chơi phản ứng chậm (nhìn cá rồi mới bấm, trễ 10 khung) vẫn câu được phần lớn */
   {int ok=0,N=300;for(int t=0;t<N;t++){fishSt=2;fishKind=t%NFISH;fishGot=120;fishPos=60<<4;fishV=0;barPos=50<<4;barV=0;mode=FISH;int hist[12]={0};
      for(int f=0;f<2000&&mode==FISH;f++){int want=(fishPos>>4)+5<(barPos>>4)+fishBar()/2;hist[f%12]=want;game_frame(hist[(f+2)%12]?K_A:0,0,0);}
      if(S.item[NC+fishKind]){ok++;S.item[NC+fishKind]=0;}}fishToday=0;mode=PLAY;printf("cau ca: nguoi cham tay cau duoc %d/%d lan\n",ok,N);assert(ok*10>=N*7);}
   /* chợ phiên đông người: người bán, người mua, trẻ con; đi tới được, ai cũng có lời */
   {int d=0;for(;d<120;d++){S.day=d;morning();if(market()&&!rain)break;}assert(market());mode=PLAY;tmin=600;S.energy=100;
    for(int i=N_KID0;i<NNPC;i++){const Crowd*c=&crowd[crowdOf(i)];for(int j=0;j<3;j++)fits(c->line[j],224,4);assert(textw(c->name)+12+54<236);
      int on=c->where==CW_PHIEN?1:!rain;assert(on==(npc[i].z<NZONE));if(!on)continue;{int z0=zone;setzone(npc[i].z);assert(!solidAt(npc[i].x,npc[i].y-2));setzone(z0);}
      assert(near(i));P(K_A);assert(mode==DLG&&!strcmp(dlgName,c->name));skip();mode=PLAY;tmin=600;}
    travel(Z_VILLAGE,38,24);F(0,30);shot("c0_cho_phien_dong");go(38,28);assert((px>>4)==38&&((py-2)>>4)==28);   /* vẫn tới được trước sạp cô Lụa */
    travel(Z_DIKE,22,9);F(0,40);shot("c1_tre_con_bai_song");
    /* 6 giờ chiều chợ tan: dỡ lều, người bán người mua về hết; 8 giờ tối ai cũng vào nhà ngủ */
    tmin=1090;travel(Z_VILLAGE,38,24);assert(!marketOpen()&&!npcOn(N_LUA)&&!npcOn(N_KHACH0)&&!npcOn(N_KID3)&&!solidAt(36*16,26*16+8));assert(npcOn(N_CHIEF)||npc[N_CHIEF].z!=zone);
    tmin=1210;F(0,2);for(int i=0;i<NNPC;i++)if(npc[i].kind!=2&&i!=N_LIEN&&i!=N_AN)assert(!awake(i));F(0,30);shot("c2_dem_lang_vang");tmin=600;}
   /* đêm rước đèn Trung thu bé Tí vẫn ra chơi */
   {int k=0;while(VT[k].type!=VG_NIGHT)k++;S.vq=k;S.vst=1;S.day=VT[k].e;morning();tmin=1150;assert(awake(N_TI));tmin=600;}
   puts("gop y 20/12 ok");}
  {/* chơi thử lần 2 (21/12): chợ tan dần, trời tối dần, lối đi giữa các lều, nói chuyện khi đứng cạnh */
   int d=0;for(;d<120;d++){S.day=d;morning();if(market()&&!rain)break;}assert(market());mode=PLAY;tmin=600;S.energy=100;
   /* lối đi giữa các lều: ra sau lều rồi quay lại được, không kẹt */
   travel(Z_VILLAGE,37,24);for(int x=33;x<=44;x++)assert(solidAt(x*16+8,26*16+8)==(x==34||x==35||x==38||x==39||x==42||x==43));assert((px>>4)==37&&((py-2)>>4)==24);go(37,28);assert((px>>4)==37&&((py-2)>>4)==28);
   go(40,24);assert((px>>4)==40&&((py-2)>>4)==24);go(40,28);assert((px>>4)==40&&((py-2)>>4)==28);
   /* 17:50 đứng giữa chợ; 18:00 chợ tan: không ai biến mất trước mắt, mọi người đi bộ về, lều khuất mắt mới dỡ */
   go(38,29);tmin=1070;ttick=0;F(0,2);int seen[NNPC],n0=0;for(int i=0;i<NNPC;i++){seen[i]=npcOn(i)&&onCam(npc[i].x,npc[i].y);n0+=seen[i];}assert(n0>=6&&stallUp(0)&&stallUp(1)&&stallUp(2));
   tmin=1080;ttick=0;F(0,1);for(int i=0;i<NNPC;i++)if(seen[i])assert(npcOn(i));assert(stallUp(0)&&stallUp(1)&&stallUp(2));
   {int x0=npc[N_KHACH1].x,y0=npc[N_KHACH1].y;F(0,40);assert(npc[N_KHACH1].x!=x0||npc[N_KHACH1].y!=y0||!npcOn(N_KHACH1));}
   F(0,30);shot("d0_cho_tan_dan");
   {int f=0;for(;f<900;f++){int on=0;for(int i=N_KHACH0;i<NNPC;i++)on+=npcOn(i);if(!on&&!npcOn(N_LUA))break;F(0,1);}printf("cho tan: %d khung hinh moi ve het\n",f);for(int i=N_LUA;i<NNPC;i++)if(npcOn(i)&&(i==N_LUA||i>=N_KHACH0)){int cx=npc[i].x>>4,cy=(npc[i].y-2)>>4;printf("  con %d o %d,%d d=%d mv=%d\n",i,cx,cy,exitD[cy*MAPW+cx],npc[i].mv);}assert(f<900);}
   assert(stallUp(1));travel(Z_DIKE,22,9);travel(Z_VILLAGE,38,24);assert(!stallUp(0)&&!stallUp(1)&&!stallUp(2)&&!npcOn(N_KHACH0)&&!solidAt(38*16+8,26*16+8));
   /* trẻ con 17:30 cũng chạy về chứ không biến mất */
   S.day=d;morning();mode=PLAY;travel(Z_DIKE,22,9);tmin=1040;ttick=0;F(0,2);assert(npcOn(N_KID1)&&onCam(npc[N_KID1].x,npc[N_KID1].y));tmin=1050;F(0,1);assert(npcOn(N_KID1));
   {int f=0;for(;f<900&&(npcOn(N_KID0)||npcOn(N_KID1)||npcOn(N_KID2));f++)F(0,1);printf("tre con ve nha sau %d khung hinh\n",f);assert(f<900);}
   /* trời tối dần: từ 16:50 tới 19:10, độ sáng mỗi khung hình đổi rất ít, không có bước nhảy; 19:00 tối hơn 17:00 */
   {S.day=d;morning();rain=0;setWx();mode=PLAY;travel(Z_VILLAGE,30,19);tmin=1010;ttick=0;double prev=-1,mx=0,l17=0,l19=0;
    for(int f=0;f<120*14;f++){F(0,1);double L=0;static const u8 ref[3]={C_G2,C_D3,C_W1};   /* màu cỏ, đất, nước (không nhấp nháy) */
      for(int k=0;k<3;k++){u16 p=palTop[ref[k]];L+=(p&31)+(p>>5&31)+(p>>10&31);}
      if(prev>=0&&fabs(L-prev)>mx)mx=fabs(L-prev);prev=L;if(!ttick&&tmin%40==20){char nm[32];sprintf(nm,"d1_chieu_%02d%02d",tmin/60,tmin%60);shot(nm);}if(tmin==1020&&!ttick)l17=L;if(tmin==1140&&!ttick)l19=L;}
    printf("chieu ta: buoc lon nhat %.0f (mau 5 bit), sang 17h %.0f, 19h %.0f\n",mx,l17,l19);assert(mx<=5&&l19<l17*0.75);}   /* mỗi khung hình mỗi kênh màu đổi nhiều nhất 1 nấc */
   /* đứng bên phải bác Trưởng thôn, giữ ← rồi bấm A: nói chuyện được, không trượt lệch */
   {tmin=600;setzone(SPOT_CHIEF_Z);Npc*c=&npc[N_CHIEF];px=c->x+16;py=c->y+3;dir=2;int y0=py;for(int k=0;k<30;k++)F(K_LEFT,1);assert(py==y0);P(K_A);assert(mode==DLG);skip();mode=PLAY;
    px=c->x-15;py=c->y-9;dir=3;tool=3;P(K_A);assert(mode==DLG);skip();mode=PLAY;}
   /* chạm bản đồ khi đứng sát người: lần nào cũng đi được */
   {int bad=0,tot=0;static const s8 ox[8]={-14,14,0,0,-12,12,-12,12},oy[8]={0,0,10,-9,8,8,-8,-8};
    for(int i=0;i<NPPL;i++){if(npc[i].z>=NZONE||npc[i].kind)continue;for(int k=0;k<8;k++){S.energy=100;tmin=600;mode=PLAY;setzone(npc[i].z);px=npc[i].x+ox[k];py=npc[i].y+oy[k];
      if(wallAt(px,py)||blocked(px,py))continue;int sx=px,sy=py,gx=-1,gy=-1;
      for(int r=6;r<20&&gx<0;r++)for(int t=0;t<4&&gx<0;t++){int x=(px>>4)+(t==0?r:t==1?-r:0),y=((py-2)>>4)+(t==2?r:t==3?-r:0);if(x>0&&y>0&&x<MAPW-1&&y<MAPH-1&&!solidAt(x*16+8,y*16+8)){route(x,y);if(!route1(x,y,0)){gx=x;gy=y;}}}
      if(gx<0)continue;px=sx;py=sy;autoN=0;int mx,my;mmxy(gx,gy,&mx,&my);touch(mx,my);for(int f=0;f<900&&autoN&&mode==PLAY;f++)F(0,1);tot++;
      if((px>>4)!=gx||((py-2)>>4)!=gy){bad++;printf("  ket canh nguoi %d (%d,%d) huong %d: toi %d,%d thay vi %d,%d\n",i,npc[i].x,npc[i].y,k,px>>4,(py-2)>>4,gx,gy);}}}
    printf("di tu canh nguoi: %d/%d lan khong toi\n",bad,tot);assert(!bad);}
   /* đợt 2: hàng sau lều chợ làng và sạp chợ huyện cũng chắn (không đứng khuất sau mái); đứng chồng lên người vẫn nói chuyện được */
   {S.day=d;morning();mode=PLAY;tmin=600;travel(Z_VILLAGE,37,24);for(int x=34;x<=43;x++)assert(solidAt(x*16+8,25*16+8)==(x==34||x==35||x==38||x==39||x==42||x==43));
    travel(Z_TOWN,20,27);for(int k=0;k<4;k++){static const u8 sx[4]={9,14,33,38};int y=(k==0||k==3)?21:24;assert(solidAt(sx[k]*16+8,y*16+8));}
    tmin=600;setzone(SPOT_SAT_Z);Npc*c=&npc[N_SAT];px=c->x;py=c->y+8;dir=2;tool=3;P(K_A);assert(mode==DLG);skip();mode=PLAY;}
   /* chùa làng: thắp hương mỗi ngày một lần, đánh chuông */
   {S.day=d;morning();mode=PLAY;tmin=600;travel(Z_PAGODA,23,9);assert((px>>4)==23&&((py-2)>>4)==9);face(1);int e0=S.energy=50;P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Chùa làng"));fits(dlgAll,224,4);skip();mode=PLAY;assert(S.energy>e0);
    e0=S.energy;P(K_A);assert(S.energy==e0&&mode==PLAY);F(0,2);
    travel(Z_PAGODA,13,10);face(1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Gác chuông"));fits(dlgAll,224,4);skip();mode=PLAY;}
   /* chạm lệch một ô cạnh lối ra vẫn sang khu bên kia */
   {tmin=600;mode=PLAY;travel(Z_FARM,20,10);int n=0;for(int i=0;i<Z->nwarp;i++){const Warp*w=&Z->warp[i];int z0=zone,x=w->x0,y=w->y0;x+=x==0?1:x==MAPW-1?-1:0;y+=y==0?1:y==MAPH-1?-1:0;
      if(x==w->x0&&y==w->y0)continue;go(x,y);for(int f=0;f<40&&zone==z0;f++)F(0,1);assert(zone==w->to);n++;travel(Z_FARM,20,10);}assert(n);}
   puts("choi thu lan 2 ok");}
  {/* lưu vào thẻ nhớ: tự lưu mỗi sáng, "Chơi tiếp" ở màn tiêu đề, hỏi lại trước khi chơi mới, tệp hỏng thì bỏ qua */
   hostSaveOn=1;hostSavN=0;mode=PLAY;int n0=hostSaves;nextday();assert(hostSaves==n0+1&&savedNow&&hostSavN>12);
   int d=S.day,m=S.money,hl=S.hlv,x0=S.xp[0],g=S.girl;game_init(99);assert(hasSave&&mode==TITLE);F(0,2);shot("88_tieu_de_luu");
   P(K_A);assert(mode==PLAY&&S.day==d&&S.money==m&&S.hlv==hl&&S.xp[0]==x0&&S.girl==g);
   game_init(99);P(K_DOWN);P(K_A);assert(mode==TITLE&&askNew);F(0,2);shot("89_hoi_choi_moi");P(K_UP);assert(!askNew);P(K_DOWN);P(K_A);P(K_A);assert(mode==NEWC);
   assert(textw("Bấm lần nữa: chơi mới, xóa bài cũ")<240&&textw("Tạm dừng · đã lưu vào thẻ nhớ")<240);
   hostSav[3]=hostSav[3]=='A'?'B':'A';game_init(99);P(K_A);assert(mode==TITLE&&!hasSave);
   hostSavN=0;game_init(99);assert(!hasSave);hostSaveOn=0;puts("luu the ok");}
  printf("ngau nhien ok, ngay %d\n",S.day);return 0;}
