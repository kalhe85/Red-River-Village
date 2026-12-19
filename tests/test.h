#pragma once
static void shot(const char*n){char f[99];sprintf(f,"build/shots/%s.ppm",n);FILE*o=fopen(f,"wb");fprintf(o,"P6 256 384 255\n");
  for(int i=0;i<256*384;i++){int t=i<256*192;int c=t?fbTop[i]:fbBot[i-256*192];int p=palNow[c];int q[3]={p&31,p>>5&31,p>>10&31};int k=palNow[tintColor];int b[3]={k&31,k>>5&31,k>>10&31};
    for(int j=0;j<3;j++){int v=q[j];if(t){v=(v*(16-tintAmt)+b[j]*tintAmt)/16;v=v*(16-fadeAmt)/16;}fputc(v<<3|v>>2,o);}}fclose(o);}
static void F(u32 k,int n){while(n--)game_frame(k,0,0);}
static void P(u32 k){F(k,1);F(0,1);}
static void touch(int x,int y){game_frame(K_TOUCH,x,y);F(0,1);}
static void skip(void){for(int i=0;i<400&&mode==DLG;i++)P(K_A);assert(mode!=DLG);}
static void face(int d){u32 k[4]={K_DOWN,K_UP,K_LEFT,K_RIGHT};dir=d;(void)k;F(0,1);}
static void go(int cx,int cy){int x,y;mmxy(cx,cy,&x,&y);touch(x,y);int n=0;while(autoN&&n++<900)F(0,1);while(mode==TRANS)F(0,1);}
/* đi sang khu z rồi tới ô (cx,cy): tìm lối qua các khu như người chơi đi bộ */
static void travel(int z,int cx,int cy){
  for(int hop=0;hop<8&&zone!=z;hop++){int prev[NZONE],wi[NZONE],qq[NZONE],a=0,b=0;for(int i=0;i<NZONE;i++)prev[i]=-1;prev[zone]=zone;qq[b++]=zone;
    while(a<b){int u=qq[a++];for(int i=0;i<zones[u].nwarp;i++){int v=zones[u].warp[i].to;if(prev[v]<0){prev[v]=u;wi[v]=i;qq[b++]=v;}}}
    assert(prev[z]>=0);int v=z;while(prev[v]!=zone)v=prev[v];const Warp*w=&Z->warp[wi[v]];
    for(int t=0;t<3&&zone!=v;t++){go(w->x0,w->y0);for(int n=0;n<40&&zone!=v;n++)F(0,1);}
    if(zone!=v){printf("khong sang duoc khu %d tu khu %d, dung o %d,%d\n",v,zone,px>>4,(py-2)>>4);assert(0);}}
  go(cx,cy);}
static void toChief(void){travel(SPOT_CHIEF_Z,SPOT_CHIEF_X>>4,((SPOT_CHIEF_Y-2)>>4)+1);face(1);}
static void sleep_(void){travel(Z_FARM,5,9);face(1);P(K_A);assert(mode==NIGHT);F(0,70);assert(mode==PLAY);}
static void act(void){P(K_A);F(0,14);}
/* kiểm tra từng trang (cách nhau bởi |) xuống dòng không quá n dòng */
static void fits(const char*t,int w,int n){static char b[400];while(*t){int i=0;while(*t&&*t!='|')b[i++]=*t++;b[i]=0;if(*t)t++;fb=fbTop;int l=wrap(0,0,w,b,0,14,0);if(l>n){printf("qua dai (%d dong): %s\n",l,b);assert(0);}}}
int main(void){
  setvbuf(stdout,0,_IONBF,0);game_init(1234);F(0,2);shot("01_title");touch(128,80);F(0,2);shot("02_nhapma");P(K_B);P(K_A);F(0,60);shot("03_thu");skip();F(0,30);shot("04_nha");
  P(K_SELECT);F(0,1);shot("05_help");P(K_A);
  toChief();printf("den dinh %d,%d\n",px>>4,py>>4);assert(S.quest==0);F(0,2);shot("06_dinh");P(K_A);if(mode!=DLG){printf("khong noi duoc, tai %d %d\n",px,py);return 1;}F(0,150);shot("07_truongthon");skip();assert(S.quest==1);
  /* vườn */
  travel(Z_FARM,3,14);
  for(int i=0;i<6;i++){go(3+i,14);if((px>>4)!=3+i||(py>>4)!=14)printf("lech %d: %d %d\n",i,px,py);face(1);tool=0;act();assert(S.p[i].st==1);tool=3+DO;act();assert(S.p[i].st==2);tool=1;act();assert(S.p[i].wet);}
  shot("08_vuon");for(int i=0;i<4;i++){go(3+i,15);face(1);tool=0;act();tool=3+KHOAI;act();if(!S.water){go(10,9);face(3);tool=1;act();assert(S.water==12);go(3+i,15);face(1);}tool=1;act();assert(S.p[6+i].wet);}
  printf("suc %d nuoc %d\n",S.energy,S.water);
  for(int i=0;i<4;i++){go(3+i,21);face(0);tool=0;act();tool=3+RICE;act();assert(S.p[NG+PW+i].st==2);}shot("09_ruong");
  sleep_();assert(S.day==1);assert(S.p[0].age==1);shot("10_ngay2");toChief();P(K_A);skip();printf("quest %d tien %d\n",S.quest,S.money);assert(S.quest==2);
  travel(SPOT_STALL1_Z,36,27);face(1);F(0,2);shot("11_cho");P(K_A);F(0,80);skip();assert(mode==SHOP);F(0,2);shot("12_ban");P(K_L);F(0,2);shot("13_mua");int m=S.money;P(K_A);printf("mua: %d->%d\n",m,S.money);P(K_B);
  /* câu cá */
  travel(Z_FARM,14,13);face(0);tool=2;int got=0;for(int t=0;t<12&&S.energy>4;t++){P(K_A);int n=0;while(mode==FISH&&n++<3000){if(fishSt==0)F(0,1);else if(fishSt==1){if(!t)shot("14_can");P(K_A);}else{int f=(fishPos>>4)+5,b=(barPos>>4)+15+barV/2;F(f<b?K_A:0,1);if(t==0&&n==150)shot("15_cau");}}}
  got=fishc();printf("ca %d\n",got);assert(got>0);
  tmin=1150;F(0,10);shot("16_dem");P(K_X);F(0,2);shot("17_tui");P(K_B);
  P(K_START);F(0,1);shot("18_dung");P(K_DOWN);P(K_A);F(0,1);shot("19_ma");char c[160];strcpy(c,code);int d0=S.day,mo=S.money;typeof(S) sv=S;P(K_A);printf("ma %d ky tu %s\n",codeN,c);
  mode=TITLE;S.money=0;strcpy(code,c);codeN=strlen(c);assert(loadcode());assert(S.day==d0&&S.money==mo);for(int i=0;i<NP;i++)assert(S.p[i].st==sv.p[i].st&&S.p[i].crop==sv.p[i].crop&&S.p[i].age==sv.p[i].age);
  for(int i=0;i<NI;i++)assert(S.item[i]==sv.item[i]);c[5]=c[5]=='A'?'B':'A';strcpy(code,c);assert(!loadcode());mode=PLAY;
  /* kiểm tra ngẫu nhiên mã lưu */
  int mx=0;for(int r=0;r<3000;r++){S.day=rn(2047);S.money=rn(2)?rn(1023):rn(999999);S.quest=rn(7);for(int i=0;i<NC;i++)S.seed[i]=rn(3)?0:rn(99);for(int i=0;i<NI;i++)S.item[i]=rn(99);Plot pl={0};for(int i=0;i<NP;i++){if(i==NG||!rn(r%9+1)){pl.st=rn(3);pl.crop=pl.st==2&&i<NG?1+rn(NC-1):0;pl.age=pl.st==2?rn(crop[pl.crop].days+1):0;}S.p[i]=pl;}sv=S;mkcode();if(codeN>mx)mx=codeN;assert(codeN<=144);assert(loadcode());assert(S.day==sv.day&&S.money==sv.money);for(int i=0;i<NP;i++)assert(S.p[i].st==sv.p[i].st&&S.p[i].crop==sv.p[i].crop&&S.p[i].age==sv.p[i].age);}
  printf("ma dai nhat %d\n",mx);
  /* chơi qua cốt truyện */
  newgame();mode=PLAY;S.quest=5;S.money=1500;S.day=44;morning();S.trau=1;for(int i=0;i<NP;i++){S.p[i].st=2;S.p[i].crop=i<NG?(i%6)+1:0;S.p[i].age=i<NG?crop[S.p[i].crop].days-(i/6==0?0:i/6*2-1):i%13;}F(0,9);go(6,18);F(0,3);shot("20_he");go(7,20);F(0,3);shot("21_lua");
  toChief();P(K_A);F(0,5);skip();P(K_A);skip();printf("quest %d\n",S.quest);F(0,3);shot("22_hoi");S.day=74;morning();F(0,9);go(20,14);F(0,3);shot("23_thu");
  /* đi một vòng các khu, chụp ảnh từng khu */
  {static const char*const nm[NZONE]={"30_nha","31_xom","32_de","33_dong","34_chua"};static const u8 at[NZONE][2]={{20,11},{30,19},{31,9},{27,11},{20,13}};
   for(int z=1;z<NZONE;z++){travel(z,at[z][0],at[z][1]);assert(zone==z);F(0,3);shot(nm[z]);printf("khu %s: o %d,%d\n",Z->name,px>>4,(py-2)>>4);}travel(Z_FARM,20,11);}
  /* lối sang khu nào cũng có lối về, chỗ đến không bị chắn */
  for(int z=0;z<NZONE;z++)for(int i=0;i<zones[z].nwarp;i++){const Warp*w=&zones[z].warp[i];const ZoneDef*t=&zones[w->to];assert(!t->sol[w->ty*t->w+w->tx]);int back=0;for(int j=0;j<t->nwarp;j++)back|=t->warp[j].to==z;assert(back);}
  /* mã lưu của bản 0.1.0 vẫn nạp được, việc làng bắt đầu từ đầu */
  strcpy(code,"AAUDV4GKAAE4GT7XA4GGAAAAAGPJAAAAA99D");codeN=strlen(code);assert(loadcode());printf("ma 0.1.0: ngay %d tien %d\n",S.day,S.money);assert(S.day==1&&S.vq==0&&S.vst==0&&S.vdone==0);mode=PLAY;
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
    int busy=0;for(int i=0;i<9;i++)if(npcOn(i)&&npc[i].kind!=2&&iabs(gx*16+8-npc[i].x)<16&&iabs(gy*16+10-npc[i].y)<12)busy=1;  /* đích có người đứng thì chỉ cần tới sát */
    if(!ok[gy][gx]||busy)continue;tries++;int z0=zone;go(gx,gy);if(zone!=z0){tmin=600;S.energy=100;continue;}  /* chạm lối sang khu: sang khu khác là đúng */
    if((px>>4)!=gx||((py-2)>>4)!=gy){miss++;printf("tu di ket: toi %d,%d nhung dung o %d,%d\n",gx,gy,px>>4,(py-2)>>4);}
    tmin=600;S.energy=100;}
   printf("tu di: %d lan, ket %d\n",tries,miss);assert(!miss);}
  /* phá phách: bấm ngẫu nhiên lâu */
  newgame();mode=PLAY;u32 k=0;for(int i=0;i<60000;i++){if(!rn(6))k=rnd()&0x1FFF&rnd()&~K_START;game_frame(k,rn(256),rn(192));assert(px>0&&py>0&&px<MAPW*16&&py<MAPH*16&&S.energy>=0&&S.energy<=100&&S.money>=0);if(solidAt(px,py)&&tileCh(px>>4,py>>4)!='T'){printf("ket tuong %d %d\n",px,py);return 1;}}
  printf("ngau nhien ok, ngay %d\n",S.day);return 0;}
