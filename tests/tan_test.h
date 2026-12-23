/* Trường Mây: tự chơi thử trên PC hết chương 1. Ảnh chụp ở build/tan/shots */
#pragma once
/* thẻ nhớ giả */
static char hostSav[400];static int hostSavN,hostSaves;
int plat_save(const char*s,int n){assert(n<400);memcpy(hostSav,s,n);hostSavN=n;hostSaves++;return 1;}
int plat_load(char*s,int max){int n=hostSavN<max?hostSavN:max;memcpy(s,hostSav,n);s[n]=0;return n;}
static void shot(const char*n){char f[99];sprintf(f,"build/tan/shots/%s.ppm",n);FILE*o=fopen(f,"wb");fprintf(o,"P6 256 384 255\n");
  for(int i=0;i<256*384;i++){int t=i<256*192;int c=t?fbTop[i]:fbBot[i-256*192];int p=t?palTop[c]:palNow[c];int q[3]={p&31,p>>5&31,p>>10&31};
    for(int j=0;j<3;j++){int v=q[j];if(t)v=v*(16-fadeAmt)/16;fputc(v<<3|v>>2,o);}}fclose(o);}
static void F(u32 k,int n){while(n--)game_frame(k,0,0);}
static void P(u32 k){F(k,1);F(0,1);}
static void touch(int x,int y){game_frame(K_TOUCH,x,y);F(0,1);}
/* mọi trang lời thoại phải vừa khung 4 dòng */
static int pages;
static void fits(const char*t,int w,int n){static char a[1700],b[400];int k=0;for(;*t;t++){if(*t=='@'){strcpy(a+k,"Phượng");k+=strlen("Phượng");}else a[k++]=*t;}a[k]=0;
  for(const char*s=a;*s;){int i=0;while(*s&&*s!='|')b[i++]=*s++;b[i]=0;if(*s)s++;fb=fbTop;int l=wrap(0,0,w,b,0,14,0);if(l>n){printf("qua dai (%d dong): %s\n",l,b);assert(0);}pages++;}}
static void skip(void){assert(mode==DLG);for(int i=0;i<900&&mode==DLG;i++)P(K_A);assert(mode!=DLG);F(0,8);}
static void face(int d){dir=d;F(0,1);}
static void go(int cx,int cy){int x,y;mmxy(cx,cy,&x,&y);touch(x,y);int n=0;while(autoN&&n++<900)F(0,1);while(mode==TRANS)F(0,1);}
/* đi sang khu z rồi tới ô (cx,cy): tìm lối qua các khu như người chơi đi bộ */
static void travel(int z,int cx,int cy){
  for(int hop=0;hop<8&&zone!=z;hop++){int prev[NZONE],wi[NZONE],qq[NZONE],a=0,b=0;for(int i=0;i<NZONE;i++)prev[i]=-1;prev[zone]=zone;qq[b++]=zone;
    while(a<b){int u=qq[a++];for(int i=0;i<zones[u].nwarp;i++){int v=zones[u].warp[i].to;if(prev[v]<0){prev[v]=u;wi[v]=i;qq[b++]=v;}}}
    assert(prev[z]>=0);int v=z;while(prev[v]!=zone)v=prev[v];const Warp*w=&Z->warp[wi[v]];
    int z0=zone;for(int t=0;t<3&&zone==z0&&mode==PLAY;t++){go(w->x0,w->y0);for(int n=0;n<40&&zone==z0&&mode==PLAY;n++)F(0,1);}
    if(zone==z0){printf("khong sang duoc khu %d tu khu %d, dung o %d,%d mode %d\n",v,zone,px>>4,(py-2)>>4,mode);assert(0);}}
  go(cx,cy);}
static void at(int z,int cx,int cy,int d){travel(z,cx,cy);if((px>>4)!=cx||((py-2)>>4)!=cy){printf("khong toi duoc o %d,%d khu %d; dang o %d,%d khu %d\n",cx,cy,z,px>>4,(py-2)>>4,zone);assert(0);}face(d);}
static int near(int i){static const s8 ox[4]={0,-1,1,0},oy[4]={1,0,0,-1},fd[4]={1,3,2,0};
  for(int t=0;t<4;t++){int x=(npc[i].x>>4)+ox[t],y=((npc[i].y-2)>>4)+oy[t];travel(npc[i].z,x,y);if((px>>4)!=x||((py-2)>>4)!=y)continue;face(fd[t]);if(facing()==i)return 1;}
  printf("khong toi duoc nguoi %d\n",i);return 0;}
static void talkTo(int i){assert(near(i));P(K_A);assert(mode==DLG&&dlgName==npcName[i]);}
/* tới đứng cạnh chỗ lạ k rồi bấm A */
static void see(int k){const Find*f=&finds[k];static const s8 ox[4]={0,-1,1,0},oy[4]={1,0,0,-1},fd[4]={1,3,2,0};
  for(int yy=f->y0;yy<=f->y1;yy++)for(int xx=f->x0;xx<=f->x1;xx++)for(int t=0;t<4;t++){int x=xx+ox[t],y=yy+oy[t];if(x<0||y<0||x>=zones[f->z].w||y>=zones[f->z].h||zones[f->z].sol[y*zones[f->z].w+x])continue;
    travel(f->z,x,y);if((px>>4)!=x||((py-2)>>4)!=y)continue;face(fd[t]);if(facing()>=0)continue;P(K_A);if(mode==DLG&&dlgName==f->name){assert(S.seen>>k&1);return;}if(mode==DLG)skip();}
  printf("khong xem duoc cho la %d (%s)\n",k,f->name);assert(0);}
static void sleep_(void){at(Z_PHONG,13,5,1);P(K_A);assert(mode==ASK);P(K_A);assert(mode==NIGHT);F(0,70);if(mode==DLG)skip();assert(mode==PLAY&&zone==Z_PHONG);}
static void spell(int k){if(cur!=k)P(K_R);assert(cur==k);P(K_X);F(0,30);}
/* vẽ một lượt bùa bằng bút: đi dọc nét mẫu */
static void drawRune(void){int len=runeLen(runeK);for(int d=0;d<=len;d+=3){int x,y;runePt(runeK,d,&x,&y);game_frame(K_TOUCH,x+(d%7)-3,y+(d%5)-2);}F(0,45);}
int main(void){
  setvbuf(stdout,0,_IONBF,0);
  /* mọi lời thoại vừa khung 4 dòng (224 điểm), mô tả nhà vừa khung chọn nhà */
  {static const char*const all[]={T_BAY0,T_BAY1,T_BAY2,T_TUNG0,T_TUNG_FOUND,T_TUNG_REST,T_TUNG_ENROLL,T_TUNG_HOUSE,T_TUNG_STUDY,T_TUNG_END,T_TUNG_DONE,T_SIM0,T_SIM_REST,T_SIM_ENROLL,T_SIM_SAME,T_SIM_OTHER,T_SIM_CAVE,T_SIM_RAM,T_SIM_END,
     T_VAN_INTRO,T_VAN_MUA,T_VAN_WAIT,T_VAN_BUSY,T_VAN_INTRO2,T_VAN_NANG,T_VAN_DONE,T_SAM_HI,T_SAM_SEED,T_SAM_PLANT,T_SAM_GOOD,T_SAM_GROW,T_SAM_DONE,T_DOOR_HALL,T_CAVE_DARK,T_BIEN,T_CUADA,T_DOM_SEE,T_DOM_CALM,T_DOM_FRIEND,
     T_BIA_HANG,T_RUA_SLEEP,T_RUA_WAKE,T_RUA_AGAIN,T_BICHHOA,T_KHAI_MEET,T_KHAI_WAIT,T_KHAI_DONE,T_FAINT,T_LATE,T_DESK,T_CHEST,T_WINDOW,T_HOANH,T_SHELF};
   for(unsigned i=0;i<sizeof all/sizeof all[0];i++)fits(all[i],224,4);for(int k=0;k<NFIND-1;k++)fits(finds[k].text,224,4);
   for(int k=0;k<4;k++)fits(houseDesc[k],116,8);fits(T_END3,196,4);printf("loi thoai: %d trang, deu vua khung\n",pages);}
  game_init(1234);F(0,2);shot("01_tieu_de");assert(mode==TITLE&&!hasSave);
  P(K_DOWN);P(K_A);assert(mode==HELP);F(0,2);shot("02_cach_choi");P(K_A);F(0,8);assert(mode==TITLE);
  touch(128,50);assert(mode==NEWC&&S.girl);F(0,2);shot("03_ban_gai");P(K_DOWN);assert(!S.girl);P(K_UP);assert(S.girl);
  P(K_A);assert(mode==DLG&&zone==Z_BEN&&S.quest==Q_ARRIVE);F(0,60);shot("05_ong_bay");skip();assert(mode==PLAY);
  /* ---- ngày đầu: đi bằng phím lên sân trường, gặp thầy, tìm 10 chỗ lạ */
  {int n=0;while(zone==Z_BEN&&n++<400)F(K_UP,1);assert(zone==Z_SAN);while(mode==TRANS)F(0,1);F(0,5);}
  {int y0=py;F(K_UP,10);int a=y0-py;y0=py;F(K_UP|K_B,10);assert(y0-py>a);}   /* giữ B chạy nhanh hơn */
  at(Z_SAN,19,11,1);F(K_UP,30);assert(mode==DLG&&!strcmp(dlgName,"Giảng đường")&&zone==Z_SAN);F(0,30);shot("08_giang_duong_dong");skip();   /* chưa nhập học: cửa lớp đóng */
  talkTo(N_SIM);skip();talkTo(N_TUNG);assert(S.quest==Q_FIND);skip();F(0,3);shot("11_dau_phep");
  P(K_A);assert(mode==DLG);skip();
  for(int k=2;k<NFIND-1;k++){see(k);skip();}
  talkTo(N_HAC2);skip();see(0);skip();see(1);skip();talkTo(N_HAC);assert(S.seen>>F_HAC&1);skip();assert(nseen()==NFIND);talkTo(N_BAY);skip();
  talkTo(N_TUNG);assert(S.quest==Q_REST&&S.pts==10);skip();
  /* hang chưa vào được khi chưa biết thắp đèn */
  at(Z_RUNG,20,5,1);F(0,3);shot("18_rung_truc");F(K_UP,40);assert(mode==DLG&&zone==Z_RUNG&&!strcmp(dlgName,"Hang Đom Đóm"));skip();
  at(Z_RUNG,20,9,3);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Biển gỗ"));skip();
  talkTo(N_SAM);skip();F(0,3);shot("19_xom_nha_san");
  /* về nhà sàn: bàn, hòm, cửa sổ, giường */
  at(Z_PHONG,4,5,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bàn học"));F(0,30);shot("20_gian_nha_san");skip();
  at(Z_PHONG,8,4,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Hòm gỗ"));skip();
  {int h=hostSaves;assert(h==2);sleep_();assert(S.day==1&&S.quest==Q_ENROLL&&hostSaves>h&&tmin==360);}F(0,3);shot("21_sang_hom_sau");
  /* ---- ngày 2: nhập học, chọn nhà, lớp Gọi mưa, gieo hạt, tưới */
  talkTo(N_TUNG);skip();assert(mode==HOUSE);F(0,2);shot("22_chon_nha_long");P(K_DOWN);P(K_DOWN);P(K_DOWN);F(0,2);shot("23_chon_nha_phuong");P(K_A);
  assert(mode==DLG&&S.house==3&&S.quest==Q_CLASS1&&heroSp()==SP_HS00_D0+7*9);F(0,40);shot("24_ao_hoc_tro");skip();
  talkTo(N_VAN);F(0,30);shot("25_lop_bua_chu");skip();assert(mode==RUNE&&runeK==0);F(0,3);shot("26_ve_bua_mua");
  /* vẽ lệch xa thì phải vẽ lại; giữ A thì cô cầm tay vẽ giúp */
  {int x,y;runePt(0,0,&x,&y);for(int i=0;i<5;i++)game_frame(K_TOUCH,x+i*3,y-i*3);assert(runeP>0);for(int i=0;i<12;i++)game_frame(K_TOUCH,20,170);assert(runeP==0&&runeFail==1);F(0,2);}
  {int len=runeLen(0),n=0;while(!runeDone&&n++<400)F(K_A,1);assert(runeDone&&n<len);F(0,45);assert(runeRound==1&&mode==RUNE);}
  {int len=runeLen(0);for(int d=0;d<=len/2;d+=3){int x,y;runePt(0,d,&x,&y);game_frame(K_TOUCH,x,y);}shot("27_ve_bua_lan_2");}runeP=0;trailN=0;
  drawRune();assert(mode==DLG&&(S.spells&1)&&S.quest==Q_SEED&&S.pts==20);F(0,40);shot("28_hoc_duoc_goi_mua");skip();
  at(Z_LOP,8,4+1,1);F(0,2);at(Z_LOP,8,3,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Hoành phi"));skip();
  at(Z_LOP,2,4,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Giá sách"));skip();
  at(Z_SAN,20,20,0);{int e=S.energy;P(K_X);F(0,6);shot("29_goi_mua");F(0,30);assert(S.energy==e-CASTCOST);}   /* gọi mưa ở chỗ trống */
  talkTo(N_VAN);skip();assert(mode==PLAY);
  talkTo(N_SAM);assert(S.quest==Q_PLANT&&S.seeds==8);skip();
  for(int x=G0X;x<G0X+GW;x++){at(Z_NHA,x,G0Y+GH,1);P(K_A);F(0,12);}assert(nplanted()==4&&S.seeds==4);
  talkTo(N_SAM);skip();assert(S.quest==Q_PLANT);
  at(Z_NHA,G0X+1,G0Y+GH,1);P(K_A);F(0,8);shot("30_tuoi_vuon");F(0,30);assert(nwet()==4);   /* bấm A vào ô đã gieo: dùng phép đang chọn */
  talkTo(N_SAM);assert(S.quest==Q_CLASS2&&S.pts==25);skip();
  talkTo(N_VAN);skip();assert(mode==PLAY&&S.spells==1);   /* cùng ngày: chưa học phép mới */
  talkTo(N_SIM);skip();
  sleep_();assert(S.day==2&&S.p[4].age==1&&!S.p[4].wet);
  /* ---- ngày 3: lớp Gọi nắng, sưởi cây, vào hang */
  talkTo(N_VAN);skip();assert(mode==RUNE&&runeK==1);F(0,3);shot("31_ve_bua_nang");drawRune();assert(mode==RUNE&&runeRound==1);drawRune();
  assert(mode==DLG&&S.spells==3&&S.quest==Q_GROW);skip();
  at(Z_NHA,G0X+1,G0Y+GH,1);spell(1);assert(S.p[4].age==1);   /* đất khô: sưởi chưa có tác dụng */
  spell(0);assert(nwet()==4);spell(1);assert(S.p[4].age==2&&S.p[4].sun);F(0,3);shot("32_suoi_nang");spell(1);assert(S.p[4].age==2);
  travel(Z_HANG,12,17);assert(zone==Z_HANG&&(S.flags&FL_CAVEIN));F(0,3);shot("33_hang_toi");
  {int a0;tint();a0=tintAmt;at(Z_HANG,12,12,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Cửa đá"));skip();
   at(Z_HANG,7,14,1);spell(0);assert(!S.lamps);spell(1);assert(S.lamps==1);at(Z_HANG,18,14,1);spell(1);at(Z_HANG,15,16,1);spell(1);assert(S.lamps==7);tint();assert(tintAmt<=a0-10);}
  F(0,3);shot("34_ba_den_sang");
  at(Z_HANG,12,12,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Đốm lửa"));F(0,30);shot("35_dom_lua");skip();
  spell(1);assert(!(S.flags&FL_DOM));
  {int e=S.energy;F(K_UP,60);assert(S.energy<e&&(py>>4)>=11);}   /* chạm vào Đốm thì nóng, mất sức */
  /* hết sức thì ngủ gục, sáng hôm sau tỉnh dậy ở nhà sàn */
  S.energy=10;{int n=0;while(mode==PLAY&&n++<200)F(K_UP,1);}assert(mode==NIGHT&&nightKind==2);F(0,70);assert(mode==DLG&&zone==Z_PHONG&&S.day==3&&S.energy==60);F(0,30);shot("36_ngu_guc");skip();
  /* ---- ngày 4 (Rằm tháng Giêng): hái cỏ sao, dỗ Đốm, đẩy đá, rùa đá */
  assert(ngay()==15&&S.p[4].age==3);
  for(int x=G0X;x<G0X+GW;x++){at(Z_NHA,x,G0Y+GH,1);if(x==G0X){F(0,3);shot("37_co_sao_chin");}P(K_A);F(0,12);}assert(S.leaf==4&&S.seeds==8&&S.quest==Q_CAVE);
  talkTo(N_SIM);skip();
  at(Z_HANG,12,12,1);assert(S.lamps==7);spell(0);assert(mode==DLG&&(S.flags&FL_DOM)&&!strcmp(dlgName,"Đốm"));F(0,30);shot("38_dom_diu");skip();
  at(Z_HANG,12,9,1);assert(da[0].on&&da[1].on);F(0,3);shot("39_phong_suoi");
  at(Z_HANG,12,3+4,1);   /* chưa kê đá: không qua suối được */
  {int x,y;mmxy(12,3,&x,&y);touch(x,y);int n=0;while(autoN&&n++<300)F(0,1);assert(((py-2)>>4)>=6);}
  /* kê lệch hàng: chưa qua được; chạm bia thì đá về chỗ cũ */
  at(Z_HANG,9,8,1);{int n=0;while(da[0].on&&n++<200)F(K_UP,1);}assert(!da[0].on&&(S.br&1<<8)&&!bridged());
  at(Z_HANG,16,9,1);{int n=0;while(da[1].on&&n++<300)F(K_UP,1);}assert(!da[1].on&&!bridged());
  at(Z_HANG,8,9,2);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bia đá"));skip();assert(da[0].on&&da[1].on&&!S.br);
  /* kê thẳng hàng: đẩy tảng thứ nhất xuống suối, đẩy tảng thứ hai sang cùng cột rồi đẩy lên */
  at(Z_HANG,9,8,1);{int n=0;while(da[0].on&&n++<200)F(K_UP,1);}assert(S.br==1<<8);
  at(Z_HANG,17,8,2);{int n=0;while(da[1].x>9&&n++<700)F(K_LEFT,1);}assert(da[1].x==9&&da[1].y==8);
  at(Z_HANG,9,9,1);{int n=0;while(!bridged()&&n++<400)F(K_UP,1);}assert(bridged());F(0,3);shot("40_ke_da");
  at(Z_HANG,12,3,1);F(0,3);shot("41_rua_da");P(K_A);assert(mode==DLG&&S.quest==Q_REPORT&&S.leaf==1&&!strcmp(dlgName,"Rùa Con"));F(0,30);shot("42_rua_con");skip();
  at(Z_HANG,11,2,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bích họa"));skip();
  /* ra khỏi hang: anh Khải đợi ở cửa */
  {int x,y;mmxy(12,19,&x,&y);touch(x,y);int n=0;while(zone==Z_HANG&&n++<900)F(0,1);while(mode==TRANS)F(0,1);}
  assert(zone==Z_RUNG&&mode==DLG&&dlgName==npcName[N_KHAI]&&(S.flags&FL_KHAI));F(0,30);shot("43_anh_khai");skip();
  talkTo(N_KHAI);skip();
  talkTo(N_TUNG);assert(S.quest==Q_DONE);skip();assert(mode==END);F(0,50);shot("44_het_chuong_1");P(K_A);F(0,8);assert(mode==PLAY);
  /* dòng "Việc cần làm" nào cũng vừa 4 dòng ở màn dưới */
  {int q=S.quest,d1=S.d1;for(int k=Q_ARRIVE;k<=Q_DONE;k++)for(int v=0;v<2;v++){S.quest=k;S.d1=v?S.day:0;fb=fbBot;if(wrap(0,0,114,todo(),0,13,0)>4){printf("viec can lam qua dai: %s\n",todo());assert(0);}}S.quest=q;S.d1=d1;}
  printf("chuong 1 xong: ngay %d, nha %s %d diem, luu %d lan\n",S.day+1,houseName[S.house],S.pts,hostSaves);
  talkTo(N_KHAI);skip();talkTo(N_SIM);skip();talkTo(N_VAN);skip();talkTo(N_SAM);skip();talkTo(N_TUNG);skip();
  at(Z_HANG,12,3,1);P(K_A);skip();
  /* thức khuya quá thì được đưa về nhà */
  travel(Z_SAN,20,20);tmin=1250;ttick=TICK-2;F(0,5);assert(toastT);shot("45_dem_ram");tmin=1370;ttick=TICK-2;F(0,5);assert(mode==NIGHT&&nightKind==1);F(0,70);assert(mode==DLG&&zone==Z_PHONG);skip();
  /* ---- tắt máy, mở lại: Chơi tiếp */
  {int d=S.day,p=S.pts,l=S.leaf;game_init(99);assert(hasSave&&mode==TITLE);F(0,2);shot("46_choi_tiep");P(K_A);assert(mode==PLAY&&zone==Z_PHONG&&S.day==d&&S.pts==p&&S.leaf==l&&S.quest==Q_DONE&&S.house==3&&bridged());
   hostSav[10]^=1;game_init(99);assert(!hasSave);hostSav[10]^=1;game_init(99);assert(hasSave);P(K_A);assert(mode==PLAY);}
  /* đi lung tung 30.000 khung: không kẹt trong tường, không văng khỏi bản đồ, qua lại được các khu */
  {int seen[NZONE]={0},k=0;u32 r=7;for(int i=0;i<30000;i++){if(i%37==0){r=r*1103515245u+12345u;static const u32 ks[8]={K_UP,K_DOWN,K_LEFT,K_RIGHT,K_UP|K_B,K_LEFT|K_UP,K_A,K_X};k=ks[r>>16&7];}
      if(i%900==0&&mode==PLAY){int x,y;r=r*1103515245u+12345u;if(i%1800==0){const Warp*w=&Z->warp[(r>>9)%Z->nwarp];mmxy(w->x0,w->y0,&x,&y);}else mmxy((r>>8)%MAPW,(r>>20)%MAPH,&x,&y);touch(x,y);while(autoN&&mode==PLAY)F(0,1);}
      F(mode==PLAY?k:(i&1?K_A:0),1);seen[zone]=1;if(mode==PLAY)assert(!wallAt(px,py)&&px>=0&&py>=0&&px<MAPW*16&&py<MAPH*16);}
    int n=0;for(int z=0;z<NZONE;z++)n+=seen[z];printf("di lung tung: qua %d/%d khu, ngay %d\n",n,NZONE,S.day+1);assert(n>=5);}
  printf("truong may ok\n");return 0;}
