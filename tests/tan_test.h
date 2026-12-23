/* Trường Mây: tự chơi thử trên PC. Ảnh chụp ở build/tan/shots */
#pragma once
int plat_save(const char*s,int n){return 0;}
int plat_load(char*s,int max){return 0;}
static void shot(const char*n){char f[99];sprintf(f,"build/tan/shots/%s.ppm",n);FILE*o=fopen(f,"wb");fprintf(o,"P6 256 384 255\n");
  for(int i=0;i<256*384;i++){int t=i<256*192;int c=t?fbTop[i]:fbBot[i-256*192];int p=t?palTop[c]:palNow[c];int q[3]={p&31,p>>5&31,p>>10&31};
    for(int j=0;j<3;j++){int v=q[j];if(t)v=v*(16-fadeAmt)/16;fputc(v<<3|v>>2,o);}}fclose(o);}
static void F(u32 k,int n){while(n--)game_frame(k,0,0);}
static void P(u32 k){F(k,1);F(0,1);}
static void touch(int x,int y){game_frame(K_TOUCH,x,y);F(0,1);}
/* mọi trang lời thoại phải vừa khung 4 dòng */
static int pages;
static void pagefit(void){fb=fbTop;int l=wrap(0,0,224,dlgBuf,0,14,0);if(l>4){printf("qua dai (%d dong): %s\n",l,dlgBuf);assert(0);}pages++;}
static void skip(void){assert(mode==DLG);const char*last=0;for(int i=0;i<600&&mode==DLG;i++){if(dlgRest!=last){last=dlgRest;pagefit();}P(K_A);}assert(mode!=DLG);F(0,8);}
static void face(int d){dir=d;F(0,1);}
static void go(int cx,int cy){int x,y;mmxy(cx,cy,&x,&y);touch(x,y);int n=0;while(autoN&&n++<900)F(0,1);while(mode==TRANS)F(0,1);}
static void travel(int z,int cx,int cy){
  if(zone!=z){const Warp*w=0;for(int i=0;i<Z->nwarp;i++)if(Z->warp[i].to==z)w=&Z->warp[i];assert(w);go(w->x0,w->y0);for(int n=0;n<40&&zone!=z;n++)F(0,1);assert(zone==z);}
  go(cx,cy);}
static int near(int i){static const s8 ox[4]={0,-1,1,0},oy[4]={1,0,0,-1},fd[4]={1,3,2,0};
  for(int t=0;t<4;t++){int x=(npc[i].x>>4)+ox[t],y=((npc[i].y-2)>>4)+oy[t];travel(npc[i].z,x,y);if((px>>4)!=x||((py-2)>>4)!=y)continue;face(fd[t]);if(facing()==i)return 1;}
  printf("khong toi duoc nguoi %d\n",i);return 0;}
/* tới đứng cạnh chỗ lạ k rồi bấm A */
static void see(int k){const Find*f=&finds[k];static const s8 ox[4]={0,-1,1,0},oy[4]={1,0,0,-1},fd[4]={1,3,2,0};
  for(int yy=f->y0;yy<=f->y1;yy++)for(int xx=f->x0;xx<=f->x1;xx++)for(int t=0;t<4;t++){int x=xx+ox[t],y=yy+oy[t];if(x<0||y<0||x>=zones[f->z].w||y>=zones[f->z].h||zones[f->z].sol[y*zones[f->z].w+x])continue;
    travel(f->z,x,y);if((px>>4)!=x||((py-2)>>4)!=y)continue;face(fd[t]);if(facing()>=0)continue;P(K_A);if(mode==DLG&&dlgName==f->name){assert(S.seen>>k&1);return;}if(mode==DLG)skip();}
  printf("khong xem duoc cho la %d (%s)\n",k,f->name);assert(0);}
int main(void){
  setvbuf(stdout,0,_IONBF,0);game_init(1234);F(0,2);shot("01_tieu_de");assert(mode==TITLE);
  P(K_DOWN);P(K_A);assert(mode==HELP);F(0,2);shot("02_cach_choi");P(K_A);F(0,8);assert(mode==TITLE);
  touch(128,50);assert(mode==NEWC&&S.girl);F(0,2);shot("03_ban_gai");P(K_DOWN);assert(!S.girl);F(0,2);shot("04_ban_trai");P(K_UP);assert(S.girl);
  P(K_A);assert(mode==DLG&&zone==Z_BEN&&S.quest==1);F(0,60);shot("05_ong_bay");skip();assert(mode==PLAY);shot("06_ben_may");
  /* đi bằng phím: giữ lên là theo lối đá sang sân trường */
  {int n=0;while(zone==Z_BEN&&n++<400)F(K_UP,1);assert(zone==Z_SAN);while(mode==TRANS)F(0,1);F(0,5);shot("07_san_truong");}
  /* giữ B thì chạy nhanh hơn */
  {int y0=py;F(K_UP,10);int a=y0-py;y0=py;F(K_UP|K_B,10);assert(y0-py>a);}
  /* cửa giảng đường */
  travel(Z_SAN,19,10);face(1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Giảng đường"));F(0,40);shot("08_giang_duong");skip();
  /* chưa gặp thầy thì chưa có dấu phép; gặp thầy rồi mới đi tìm */
  assert(near(N_SIM));P(K_A);assert(mode==DLG);F(0,40);shot("09_ban_sim");skip();
  assert(near(N_TUNG));P(K_A);assert(mode==DLG&&S.quest==2);F(0,40);shot("10_thay_tung");skip();F(0,3);shot("11_dau_phep");
  P(K_A);assert(mode==DLG);skip();   /* hỏi lại thầy: còn mấy chỗ */
  for(int k=2;k<NFIND-1;k++){see(k);if(k==2){F(0,40);shot("12_co_nha_long");}if(k==7){F(0,40);shot("13_cay_da");}skip();}
  assert(nseen()==NFIND-3);assert(near(N_HAC2));P(K_A);skip();
  travel(Z_BEN,11,10);F(0,3);shot("14_ben_may_dau_phep");
  see(0);skip();see(1);F(0,40);shot("15_con_do");skip();
  assert(near(N_HAC));P(K_A);assert(mode==DLG&&(S.seen>>F_HAC&1));skip();assert(nseen()==NFIND);F(0,3);shot("16_du_10");
  assert(near(N_BAY));P(K_A);skip();
  assert(near(N_TUNG));P(K_A);assert(S.quest==3);F(0,40);shot("17_xong");skip();P(K_A);skip();
  assert(near(N_SIM));P(K_A);skip();
  printf("loi thoai: %d trang, deu vua khung\n",pages);
  /* đi lung tung 20.000 khung: không kẹt trong tường, không văng khỏi bản đồ, hai khu qua lại được */
  {int seen[NZONE]={0},k=0;u32 r=7;for(int i=0;i<20000;i++){if(i%37==0){r=r*1103515245u+12345u;static const u32 ks[8]={K_UP,K_DOWN,K_LEFT,K_RIGHT,K_UP|K_B,K_LEFT|K_UP,K_A,K_DOWN|K_B};k=ks[r>>16&7];}
      if(i%900==0&&mode==PLAY){int x,y;r=r*1103515245u+12345u;if(i%3600==0)mmxy(Z->warp[0].x0,Z->warp[0].y0,&x,&y);else mmxy((r>>8)%MAPW,(r>>20)%MAPH,&x,&y);touch(x,y);while(autoN&&mode==PLAY)F(0,1);}
      F(mode==DLG?K_A*(i&1):k,1);seen[zone]=1;if(mode==PLAY)assert(!wallAt(px,py)&&px>=0&&py>=0&&px<MAPW*16&&py<MAPH*16);}
    for(int z=0;z<NZONE;z++)assert(seen[z]);}
  printf("truong may ok\n");return 0;}
