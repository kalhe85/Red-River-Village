/* Trường Mây - lõi trò chơi, không phụ thuộc phần cứng. Dùng chung src/core.h, src/plat.h với Làng Ven Đê.
   Giai đoạn 1 (nền móng): màn tiêu đề, chọn bạn gái/bạn trai, đi lại ở Bến mây và Sân trường,
   trò chuyện, tìm 10 chỗ lạ có dấu phép. */
#include "plat.h"
#include "gfx.h"
#include "core.h"

enum{TITLE,NEWC,PLAY,DLG,TRANS,HELP};
/* ------------------------------------------------------------ khu đang đứng */
static int zone;static const ZoneDef*Z=&zones[0];
#define MAPW (Z->w)
#define MAPH (Z->h)
static void setzone(int z){zone=z;Z=&zones[z];}
static int mmox(void){return 8+(120-MAPW*Z->ms)/2;} static int mmoy(void){return 50+(90-MAPH*Z->ms)/2;}
static void mmxy(int cx,int cy,int*x,int*y){*x=mmox()+cx*Z->ms+Z->ms/2;*y=mmoy()+cy*Z->ms+Z->ms/2;}

static int mode,sel,started,px,py,dir,walk,moving,autoN,camx,camy,toastT,transT,aGuard;static u8 autoP[300];static char toast[200];
static const Warp*transW;
static struct{u8 girl,quest;u16 seen;}S;   /* quest: 0 mới tới bến, 1 lên gặp thầy Tùng, 2 đi tìm chỗ lạ, 3 xong */
static void sfx(int s){sfxReq=s;}
static void say_(const char*t){int i=0;for(;t[i]&&i<199;i++)toast[i]=t[i];while(i&&t[i]&&((u8)t[i]&0xC0)==0x80)i--;toast[i]=0;toastT=85;
#ifdef HOST
  if(wrap(0,0,226,toast,0,14,0)>2||t[i]){printf("thong bao qua dai: %s\n",t);assert(0);}
#endif
}
/* ------------------------------------------------------------ lời thoại nhiều trang (dấu | ngăn trang) */
static const char*dlgName,*dlgText,*dlgRest;static int dlgPos,dlgLen,dlgNext;static char dlgBuf[400],dlgAll[900];
static void dlgPage(void){int i=0;while(*dlgRest&&*dlgRest!='|'&&i<399)dlgBuf[i++]=*dlgRest++;dlgBuf[i]=0;if(*dlgRest=='|')dlgRest++;
  dlgText=dlgBuf;dlgPos=0;dlgLen=0;int c;for(const char*s=dlgBuf;*s;){s=u8dec(s,&c);if(c!=' '&&c!='\n')dlgLen++;}}
static void dialog(const char*n,const char*t,int next){dlgName=n;int i=0;for(;t[i]&&i<899;i++)dlgAll[i]=t[i];dlgAll[i]=0;dlgRest=dlgAll;dlgPage();dlgNext=next;mode=DLG;sfx(SFX_TALK);}

/* ------------------------------------------------------------ người và con vật */
enum{N_BAY,N_TUNG,N_SIM,N_HAC,N_HAC2,NNPC};
typedef struct{int sp,x,y,dir,kind,z;}Npc;static Npc npc[NNPC];   /* kind 0 người, 2 con vật (hình 2 khung) */
static const char*const npcName[NNPC]={"Ông Bảy","Thầy Tùng","Bạn Sim","Hạc đưa thư","Hạc trắng"};
static void nset(int i,int sp,int x,int y,int kind,int z){npc[i]=(Npc){sp,x,y,0,kind,z};}

/* ------------------------------------------------------------ chỗ lạ: nơi có dấu phép cổ, chỉ bạn nhỏ nghe được "tiếng đất" mới thấy.
   Mỗi chỗ là một ô (hoặc vài ô) trước mặt; bấm A để xem. Con hạc đưa thư (N_HAC) là chỗ lạ cuối cùng. */
typedef struct{u8 z,x0,y0,x1,y1;const char*name,*text;}Find;
static const Find finds[]={
 {Z_BEN,8,6,8,6,"Bia đá bến mây","Bia đá đặt trên lưng rùa, khắc chữ: “Trường Mây, núi Tản.”|Ngày xưa các cụ dựng bia trên lưng rùa đá. Rùa sống rất lâu, nên điều ghi trên bia sẽ còn mãi."},
 {Z_BEN,13,13,15,15,"Con đò mây","Con đò của ông Bảy đậu trên mây, nhẹ như chiếc lá tre.|Ở dưới kia là sông Đà, sông Hồng. Lên tới đây thì nước sông hóa thành mây."},
 {Z_SAN,13,11,13,11,"Cờ nhà Long","Cờ nhà Long, màu chàm. Rồng bay trong mây, làm mưa cho ruộng đồng.|Học trò nhà Long dũng cảm, hay giúp bạn."},
 {Z_SAN,15,11,15,11,"Cờ nhà Lân","Cờ nhà Lân, màu đỏ. Kỳ lân hiền lành, đi không giẫm lên cỏ non.|Học trò nhà Lân tốt bụng và công bằng."},
 {Z_SAN,25,11,25,11,"Cờ nhà Quy","Cờ nhà Quy, màu ngọc. Rùa đi chậm mà chắc, cõng được cả bia đá.|Học trò nhà Quy chăm chỉ, ham đọc sách."},
 {Z_SAN,27,11,27,11,"Cờ nhà Phượng","Cờ nhà Phượng, màu vàng. Chim phượng múa thì trời yên, gió lặng.|Học trò nhà Phượng khéo tay, yêu cái đẹp."},
 {Z_SAN,23,21,23,21,"Bia đá sân trường","Bia ghi: “Học phép để giữ đất, giữ nước, giữ rừng. Không dùng phép để hơn thua.”|Rồng, lân, rùa, phượng là bốn con vật thiêng. Người xưa gọi chung là tứ linh."},
 {Z_SAN,7,11,8,12,"Cây đa cổ","Cây đa già lắm rồi, rễ buông như rèm. Áp tai vào gốc, cháu nghe tiếng rì rầm.|Giống hệt lời bà kể: đất cũng biết nói, chỉ cần mình chịu lắng nghe."},
 {Z_SAN,32,11,32,12,"Giếng mây","Nhìn xuống giếng không thấy nước, chỉ thấy mây trôi.|Xa xa dưới đáy mây có một làng nhỏ ven đê. Làng mình đấy!"}};
enum{NFIND=sizeof finds/sizeof finds[0]+1,F_HAC=NFIND-1};
static int nseen(void){int n=0;for(int i=0;i<NFIND;i++)n+=S.seen>>i&1;return n;}

/* ------------------------------------------------------------ va chạm, tìm đường */
static int solidAt(int x,int y){int cx=x>>4,cy=y>>4;if(x<0||y<0||cx>=MAPW||cy>=MAPH)return 1;return Z->sol[cy*MAPW+cx];}
static int wallAt(int x,int y){return solidAt(x-5,y-5)||solidAt(x+4,y-5)||solidAt(x-5,y)||solidAt(x+4,y);}
static int blocked(int x,int y){
  if(wallAt(x,y))return 1;
  for(int i=0;i<NNPC;i++)if(npc[i].z==zone){int dx=iabs(npc[i].x-x),dy=iabs(npc[i].y-y);if(dx<11&&dy<8&&(dx<iabs(npc[i].x-px)||dy<iabs(npc[i].y-py)))return 1;}
  return 0;}
static const s8 DX[4]={0,0,-1,1},DY[4]={1,-1,0,0};  /* 0 xuống 1 lên 2 trái 3 phải */
static int agx,agy,autoStall;
static int edgeHit(int x,int y,int k){
  for(int i=0;i<NNPC;i++){Npc*n=&npc[i];if(n->z!=zone)continue;
    if(iabs(n->x-x-DX[k]*8)>30||iabs(n->y-y-DY[k]*8)>30)continue;
    int pdx=iabs(n->x-x),pdy=iabs(n->y-y);
    for(int t=1;t<=16;t++){int dx=iabs(n->x-x-DX[k]*t),dy=iabs(n->y-y-DY[k]*t);if(dx<12&&dy<9&&(dx<pdx||dy<pdy))return 1;pdx=dx;pdy=dy;}}
  return 0;}
/* tìm đường theo ô tới ô (gx,gy); không tới được thì tới ô gần nhất */
static void route(int gx,int gy){
  static u8 fr[ZMAXW*ZMAXH];static s16 q[ZMAXW*ZMAXH];int a=0,b=0,sx=px>>4,sy=(py-2)>>4;autoN=0;autoStall=0;
  agx=sx*16+8;agy=sy*16+10;
#define from(y,x) fr[(y)*MAPW+(x)]
  if(gx<0||gy<0||gx>=MAPW||gy>=MAPH)return;
  for(int y=0;y<MAPH;y++)for(int x=0;x<MAPW;x++)from(y,x)=9;
  from(sy,sx)=8;q[b++]=sy*MAPW+sx;int best=sy*MAPW+sx,bd=999;
  while(a<b){int c=q[a++],x=c%MAPW,y=c/MAPW,d=iabs(x-gx)+iabs(y-gy);if(d<bd){bd=d;best=c;if(!d)break;}
    for(int k=0;k<4;k++){int nx=x+DX[k],ny=y+DY[k];if(nx<0||ny<0||nx>=MAPW||ny>=MAPH||from(ny,nx)!=9||solidAt(nx*16+8,ny*16+8)||edgeHit(x*16+8,y*16+10,k))continue;from(ny,nx)=k;q[b++]=ny*MAPW+nx;}}
  int c=best,n=0;static u8 t[300];while(n<300){int k=from(c/MAPW,c%MAPW);if(k>3)break;t[n++]=k;c-=DY[k]*MAPW+DX[k];}
  for(int i=0;i<n;i++)autoP[i]=t[i];autoN=n;
#undef from
}
/* ------------------------------------------------------------ bấm A: nói chuyện, xem chỗ lạ */
static int facing(void){int best=-1,bd=999;
  for(int i=0;i<NNPC;i++)if(npc[i].z==zone){int dx=npc[i].x-px,dy=npc[i].y-py,al=dx*DX[dir]+dy*DY[dir],sd=iabs(dx*DY[dir])+iabs(dy*DX[dir]);
    int ok=(al>=2&&al<=26&&sd<=17)||(iabs(dx)<12&&iabs(dy)<10);if(ok&&iabs(dx)+iabs(dy)<bd){bd=iabs(dx)+iabs(dy);best=i;}}
  return best;}
static void found(int k){if(!(S.seen>>k&1)){S.seen|=1<<k;botDirty=1;if(S.quest==2)sfx(SFX_PICK);}}
static void talk(int i){
  Npc*n=&npc[i];if(n->kind==0){int dx=px-n->x,dy=py-n->y;n->dir=iabs(dx)>iabs(dy)?(dx<0?2:3):(dy<0?1:0);}
  switch(i){
  case N_BAY:
    dialog(npcName[i],S.quest<2?"Cứ theo lối đá mà lên, cháu ạ. Thầy Tùng đang đợi ở sân trường.|Ông chở đò ở bến sông làng mình bao năm, mà ít ai biết đò ông còn lên được tới đây.":
      "Ngày xưa bà cháu cũng ngồi đò của ông lên núi học đấy. Bà cháu nghe được tiếng đất, giỏi nhất trường.|Tết ông lại chở cháu về thăm làng.",PLAY);break;
  case N_TUNG:
    if(S.quest<=1){S.quest=2;botDirty=1;dialog(npcName[i],"Chào con! Thầy là Tùng, trông nom Trường Mây. Thầy đã nghe hạc kể về con.|Ngày mai mới làm lễ nhập học. Hôm nay con cứ đi một vòng cho quen.|Con nghe được tiếng đất như bà con ngày trước. Chỗ nào có dấu phép cổ sẽ lấp lánh trước mắt con.|Ở bến mây và sân trường có 10 chỗ như thế. Tìm đủ rồi về kể thầy nghe nhé.",PLAY);}
    else if(S.quest==2&&nseen()>=NFIND){S.quest=3;botDirty=1;sfx(SFX_WIN);dialog(npcName[i],"Con tìm đủ cả 10 chỗ rồi! Tai con thính thật, giống hệt bà con.|Sáng mai làm lễ nhập học. Con sẽ chọn một trong bốn nhà: Long, Lân, Quy, Phượng.|Giờ con về nghỉ đi. Ngủ trên núi, mây ghé cửa sổ, đừng sợ nhé.",PLAY);}
    else if(S.quest==2){sbeg();sadd("Con tìm được ");snum(nseen());sadd(" chỗ rồi. Còn ");snum(NFIND-nseen());sadd(" chỗ nữa.|Cứ thong thả. Chỗ nào lấp lánh thì lại gần, bấm A mà xem.");dialog(npcName[i],sb,PLAY);}
    else dialog(npcName[i],"Hẹn con sáng mai ở lễ nhập học. Thầy trò mình còn nhiều điều để học lắm.",PLAY);
    break;
  case N_SIM:
    dialog(npcName[i],S.quest<3?"Bạn là học trò mới à? Tớ là Sim, ở bản dưới chân núi. Tớ lên trước bạn có một hôm thôi.|Tớ thích nhà Quy, vì nhà Quy có nhiều sách. Còn bạn thích nhà nào?":
      "Mai nhập học rồi, hồi hộp quá! Tối nay bạn nhớ ngủ sớm nhé.",PLAY);break;
  case N_HAC:found(F_HAC);
    dialog(npcName[i],"Con hạc nghiêng đầu nhìn cháu, kêu “kíu” một tiếng. Chính nó đã mang thư mời về làng.|Người xưa quý chim hạc lắm. Trong đình, chùa hay có tượng hạc đứng trên lưng rùa.",PLAY);break;
  default:
    dialog(npcName[i],"Hạc trắng rỉa lông bên giếng. Nó chờ thư để mang xuống núi.",PLAY);}
}
static int findAt(int cx,int cy){for(int k=0;k<NFIND-1;k++){const Find*f=&finds[k];if(f->z==zone&&cx>=f->x0&&cx<=f->x1&&cy>=f->y0&&cy<=f->y1)return k;}return -1;}
static void action(void){
  int i=facing();if(i>=0){talk(i);return;}
  int cx=(px+DX[dir]*14)>>4,cy=(py-2+DY[dir]*12)>>4,k=findAt(cx,cy);
  if(k<0&&dir>=2)k=findAt(cx+DX[dir],cy);   /* con đò đậu cách cầu một quãng */
  if(k>=0){found(k);dialog(finds[k].name,finds[k].text,PLAY);return;}
  if(zone==Z_SAN&&cy==9&&cx>=18&&cx<=21){dialog("Giảng đường","Cửa gỗ lim khép kín, thơm mùi trầm. Bên trong vọng ra tiếng lật sách.|Sáng mai, lễ nhập học mới mở cửa.",PLAY);return;}
}
/* ------------------------------------------------------------ đi lại */
static void trans(void){if(++transT==10){const Warp*w=transW;setzone(w->to);px=w->tx*16+8;py=w->ty*16+10;dir=w->d;autoN=0;botDirty=1;}if(transT>=20)mode=PLAY;}
static void play(void){
  if(toastT)toastT--;
  for(int i=0;i<NNPC;i++)if(npc[i].kind==2&&!(rnd()%90))npc[i].dir=rnd()&1?3:2;
  int sp=held&K_B?3:2;moving=0;int d=-1;
  if(held&K_LEFT)d=2;else if(held&K_RIGHT)d=3;
  int v=held&K_UP?1:held&K_DOWN?0:-1;
  if(d>=0||v>=0)autoN=0;
  if(autoN){int k=autoP[autoN-1],gx=agx+DX[k]*16,gy=agy+DY[k]*16,ex=gx-px,ey=gy-py;sp=3;
    if(iabs(ex)>=2||iabs(ey)>=2){int ok=0,hx=iabs(ex)>=2;
      for(int tr=0;tr<2&&!ok;tr++){int h=tr?!hx:hx,e=h?ex:ey;if(!e)continue;int s=iabs(e)<sp?iabs(e):sp,dd=h?(e<0?2:3):(e<0?1:0);if(!tr)dir=dd;
        int nx=px+DX[dd]*s,ny=py+DY[dd]*s;if(!blocked(nx,ny)){px=nx;py=ny;dir=dd;ok=1;}}
      if(ok)autoStall=0;else if(++autoStall>30)autoN=0;
      moving=1;walk++;}
    else{agx=gx;agy=gy;autoN--;}
  }else if(d>=0||v>=0){
    if(d>=0)dir=d;else dir=v;if(d>=0&&v>=0)sp=sp==3?2:(frame&1)+1;
    int ox=px,oy=py;
    for(int k=0;k<sp;k++){if(d>=0&&!blocked(px+DX[d],py))px+=DX[d];if(v>=0&&!blocked(px,py+DY[v]))py+=DY[v];}
    if(d>=0&&v<0&&px==ox&&wallAt(px+DX[d],py)){if(!blocked(px+DX[d],py-5))py--;else if(!blocked(px+DX[d],py+5))py++;}   /* trượt góc khi vướng tường */
    if(v>=0&&d<0&&py==oy&&wallAt(px,py+DY[v])){if(!blocked(px-5,py+DY[v]))px--;else if(!blocked(px+5,py+DY[v]))px++;}
    moving=1;walk++;
  }
  {int cx=px>>4,cy=(py-2)>>4;for(int i=0;i<Z->nwarp;i++){const Warp*w=&Z->warp[i];   /* bước vào lối sang khu khác */
    if(cx>=w->x0&&cx<=w->x1&&cy>=w->y0&&cy<=w->y1){mode=TRANS;transT=0;transW=w;autoN=0;return;}}}
  if(down&K_A)action();
  else if(down&(K_SELECT|K_START)){mode=HELP;botDirty=1;sfx(SFX_MOVE);}
  if(down&K_TOUCH){
    if(tx>=mmox()&&tx<mmox()+MAPW*Z->ms&&ty>=mmoy()&&ty<mmoy()+MAPH*Z->ms){int gx=(tx-mmox())/Z->ms,gy=(ty-mmoy())/Z->ms;
      for(int i=0;i<Z->nwarp;i++){const Warp*w=&Z->warp[i];if(gx>=w->x0-1&&gx<=w->x1+1&&gy>=w->y0-1&&gy<=w->y1+1){gx=gx<w->x0?w->x0:gx>w->x1?w->x1:gx;gy=gy<w->y0?w->y0:gy>w->y1?w->y1:gy;break;}}
      route(gx,gy);sfx(SFX_MOVE);}
    else if(tx>=134&&ty>=122&&ty<142){mode=HELP;botDirty=1;sfx(SFX_MOVE);}
  }
}
/* ------------------------------------------------------------ vẽ màn trên */
typedef struct{s16 sp,x,y;u8 fl;s16 sy;}Dr;
static Dr L[120];static int nL;
static void shadow(int x,int y,int rx){int ry=rx/3;if(ry<2)ry=2;if(ry>6)ry=6;
  for(int dy=-ry;dy<=ry;dy++){int Y=y+dy;if(Y<0||Y>=192)continue;int R=ry+1,q=(R*R-dy*dy)*64,s=0;while((s+1)*(s+1)<=q)s++;int w=rx*s/(R*8),x0=x-w,x1=x+w;if(x0<0)x0=0;if(x1>255)x1=255;
    u8*p=fbTop+Y*256;for(int i=x0;i<=x1;i++)p[i]=shadeLUT[p[i]];}}
static void push(int sp,int x,int y,int fl,int sy){
  int X=x-camx,Y=y-camy;const Spr*s=&sprs[sp];if(X-s->ox>255||Y-s->oy>191||X-s->ox+s->w+8<0||Y-s->oy+s->h<0||nL>=120)return;
  int i=nL++;while(i&&L[i-1].sy>sy){L[i]=L[i-1];i--;}L[i]=(Dr){sp,X,Y,fl,sy};}
static int psp(int base,int d,int f){return base+(d==0?0:d==1?3:6)+f;}
static void dot(int x,int y,int c){if(x>=0&&x<256&&y>=0&&y<192)fbTop[y*256+x]=c;}
/* dấu phép: ngôi sao nhỏ nhấp nháy ở chỗ lạ chưa xem */
static void spark(int x,int y,int ph){int t=(frame+ph*11)%48;if(t>=30)return;int r=t<9?t/3:t<21?3:(30-t)/3;
  dot(x,y,C_Z0);for(int k=1;k<=r;k++){int c=k==r?C_Q3:C_Q0;dot(x-k,y,c);dot(x+k,y,c);dot(x,y-k,c);dot(x,y+k,c);}
  if(r>=2){dot(x-1,y-1,C_Q3);dot(x+1,y-1,C_Q3);dot(x-1,y+1,C_Q3);dot(x+1,y+1,C_Q3);}}
static void drawWorld(void){
  fb=fbTop;camx=px-128;camy=py-104;if(camx<0)camx=0;if(camy<0)camy=0;if(camx>MAPW*16-256)camx=MAPW*16-256;if(camy>MAPH*16-192)camy=MAPH*16-192;
  if(MAPW*16<256)camx=(MAPW*16-256)/2;
  for(int ty=camy>>4;ty<=(camy+191)>>4&&ty<MAPH;ty++)for(int tx=camx>>4;tx<=(camx+255)>>4&&tx<MAPW;tx++){
    const u8*t=gfx_bin+TILE_OFF+Z->map[ty*MAPW+tx]*256;int X=tx*16-camx,Y=ty*16-camy,x0=X<0?-X:0,x1=X+16>256?256-X:16,y0=Y<0?-Y:0,y1=Y+16>192?192-Y:16;
    for(int j=y0;j<y1;j++){const u8*q=t+j*16;u8*d=fbTop+(Y+j)*256+X;if(!x0&&x1==16&&!((X)&3))cpy(d,q,16);else for(int i=x0;i<x1;i++)d[i]=q[i];}}
  nL=0;
  for(int i=0;i<Z->nobj;i++)push(Z->obj[i].s,Z->obj[i].x,Z->obj[i].y,0,Z->obj[i].y);
  for(int i=0;i<NNPC;i++)if(npc[i].z==zone){Npc*n=&npc[i];
    if(n->kind==2)push(n->sp+((frame+i*23)%70<8),n->x,n->y,n->dir==3,n->y);else push(psp(n->sp,n->dir,0),n->x,n->y,n->dir==3,n->y);
    if(i==N_TUNG&&(S.quest<=1||(S.quest==2&&nseen()>=NFIND)))push(SP_BANG,n->x,n->y-27-(frame>>4&1),0,999);}
  int hf=moving&&mode==PLAY?((walk>>2)&3):0;hf=hf==1?1:hf==3?2:0;
  push(psp(S.girl?SP_HEROF_D0:SP_HERO_D0,dir,hf),px,py,dir==3,py);
  for(int i=0;i<nL;i++){int w=sprs[L[i].sp].sh;if(w&&L[i].sy!=999)shadow(L[i].x,L[i].y,w);}
  for(int i=0;i<nL;i++)spr(L[i].sp,L[i].x,L[i].y,L[i].fl);
  if(S.quest==2){
    for(int k=0;k<NFIND-1;k++)if(finds[k].z==zone&&!(S.seen>>k&1)){const Find*f=&finds[k];spark((f->x0+f->x1+1)*8-camx,f->y0*16-10-camy,k);spark((f->x0+f->x1+1)*8-camx+5,f->y0*16-3-camy,k+3);}
    if(npc[N_HAC].z==zone&&!(S.seen>>F_HAC&1))spark(npc[N_HAC].x-camx+6,npc[N_HAC].y-camy-28,5);}
}
static void hudTop(void){
  fb=fbTop;
  if(toastT&&mode==PLAY){int w=textw(toast);if(w<236){fill(128-w/2-6,172,w+12,17,C_O0);fill(128-w/2-5,173,w+10,15,C_L2);textc(128,174,toast,C_K0);}
    else{panel(8,152,240,38);wrap(16,157,226,toast,C_K0,14,999);}}
}
static void drawDlg(void){
  fb=fbTop;panel(6,118,244,72);int w=textw(dlgName);fill(14,110,w+12,16,C_K1);fill(15,111,w+10,14,C_H0);text(20,111,dlgName,C_Q0);
  wrap(16,128,224,dlgText,C_K0,14,dlgPos);if(dlgPos>=dlgLen&&(frame&16))text(234,174,"▼",C_H1);
}
/* ------------------------------------------------------------ vẽ màn dưới */
static void paper(void){fb=fbBot;cpy(fbBot,gfx_bin+sprs[SP_PAPER].off,256*192);}
static void hint(const char*s){textc(128,171,s,C_K2);}
static const char*todo(void){
  if(S.quest<=1)return "Theo lối đá lên sân trường, gặp thầy Tùng.";
  if(S.quest==2&&nseen()<NFIND)return "Tìm 10 chỗ lạ đang lấp lánh. Lại gần rồi bấm A.";
  if(S.quest==2)return "Đủ 10 chỗ rồi! Về kể thầy Tùng nghe.";
  return "Mai làm lễ nhập học. (Phần sau đang làm.)";}
static void botPlay(void){
  paper();text(9,8,"Trường Mây",C_H0);text(10,8,"Trường Mây",C_H0);text(9,21,"Núi Tản, ngày đầu tiên",C_K2);
  textr(246,8,Z->name,C_K0);
  int ms=Z->ms,ox=mmox(),oy=mmoy();fill(7,49,122,92,C_K1);fill(8,50,120,90,C_X2);spr(Z->mini,ox,oy,0);
  static const u8 nc[NNPC]={C_U1,C_U2,C_H2,C_Z0,C_Z0};for(int i=0;i<NNPC;i++)if(npc[i].z==zone)fill(ox-1+npc[i].x*ms/16,oy-1+npc[i].y*ms/16-2,3,3,nc[i]);
  if(frame&8){fill(ox-2+px*ms/16,oy-2+py*ms/16-2,5,5,C_O1);fill(ox-1+px*ms/16,oy-1+py*ms/16-2,3,3,C_Z0);}
  {int w=textw(Z->name);fill(8,128,w+6,12,C_K1);text(11,126,Z->name,C_Z0);}
  text(134,36,"Việc cần làm",C_E0);text(135,36,"Việc cần làm",C_E0);wrap(134,50,114,todo(),C_K1,13,999);
  if(S.quest>=2){sbeg();sadd("Chỗ lạ: ");snum(nseen());sadd("/");snum(NFIND);text(134,100,sb,C_H0);
    for(int k=0;k<NFIND;k++){int x=134+k*11,on=S.seen>>k&1;fill(x,114,9,5,C_K1);fill(x+1,115,7,3,on?C_H2:C_L0);}}   /* mỗi chỗ lạ một ô, tìm được thì sáng màu ngọc */
  fill(134,122,112,18,C_K1);fill(135,123,110,16,C_S3);textc(190,124,"Cách chơi",C_K0);
  hint("Chạm bản đồ để tự đi tới đó");
}
static void menu(const char*const*it,int n,const char*head){paper();textc(128,16,head,C_H0);
  for(int i=0;i<n;i++){int y=44+i*28;fill(48,y,160,22,C_K1);fill(49,y+1,158,20,i==sel?C_S3:C_L3);textc(128,y+4,it[i],i==sel?C_E0:C_K1);}hint("Chọn bằng phím hoặc chạm màn hình");}
static int menuIn(int n){int r=-1;if(rep&K_DOWN)sel=(sel+1)%n,sfx(SFX_MOVE);if(rep&K_UP)sel=(sel+n-1)%n,sfx(SFX_MOVE);if(down&K_A)r=sel;
  if(down&K_TOUCH&&tx>=48&&tx<208&&ty>=44&&(ty-44)%28<22&&(ty-44)/28<n)r=sel=(ty-44)/28;if(down|rep)botDirty=1;return r;}
static const char*const helpText="Phím mũi tên: đi. Giữ B: chạy.|A: nói chuyện, xem chỗ lạ.|Chạm bản đồ nhỏ: tự đi tới chỗ đó.|Đi vào lối ở mép bản đồ để sang khu khác.";
static void botHelp(void){paper();textc(128,12,"Cách chơi",C_H0);int y=38;static char b[200];
  for(const char*t=helpText;*t;){int i=0;while(*t&&*t!='|')b[i++]=*t++;b[i]=0;if(*t)t++;fill(22,y+5,4,4,C_H1);y+=wrap(32,y,200,b,C_K0,14,999)*14+8;}
  hint("Bấm A hoặc chạm để chơi tiếp");}
static const char*const titleIt[2]={"Bắt đầu","Cách chơi"};
static const char*const newIt[2]={"Bạn gái","Bạn trai"};
/* màn chọn nhân vật: hình bạn nhỏ phóng to gấp ba trên màn trên */
static void big(int s,int x,int y,int k){const Spr*sp=&sprs[s];
  for(int j=0;j<sp->h*k;j++)for(int i=0;i<sp->w*k;i++){u8 c=gfx_bin[sp->off+(j/k)*sp->w+i/k];int X=x+i,Y=y+j;if(c&&X>=0&&X<256&&Y>=0&&Y<192)fbTop[Y*256+X]=c;}}
/* ------------------------------------------------------------ bắt đầu */
static void newgame(void){
  started=1;S.seen=0;setzone(SPOT_START_Z);px=SPOT_START_X;py=SPOT_START_Y;dir=1;autoN=0;toastT=0;
  nset(N_BAY,SP_BAY_D0,SPOT_BAY_X,SPOT_BAY_Y,0,SPOT_BAY_Z);npc[N_BAY].dir=1;
  nset(N_TUNG,SP_TUNG_D0,SPOT_TUNG_X,SPOT_TUNG_Y,0,SPOT_TUNG_Z);nset(N_SIM,SP_SIM_D0,SPOT_SIM_X,SPOT_SIM_Y,0,SPOT_SIM_Z);
  nset(N_HAC,SP_CRANE0,SPOT_CRANE_X,SPOT_CRANE_Y,2,SPOT_CRANE_Z);nset(N_HAC2,SP_CRANE0,SPOT_CRANE2_X,SPOT_CRANE2_Y,2,SPOT_CRANE2_Z);npc[N_HAC2].dir=3;
  S.quest=1;botDirty=1;
  dialog(npcName[N_BAY],"Tới bến mây rồi cháu ạ! Trường Mây ở ngay trên kia, trên đỉnh núi Tản.|Người làng kể: thần núi Tản Viên dạy dân trồng lúa, đắp đê. Trường này giữ những phép ấy.|Cháu cầm chắc cây sáo trúc của bà nhé. Cứ theo lối đá mà lên, thầy Tùng đang đợi.",PLAY);
}
void game_init(u32 seed){rs=seed|1;mode=TITLE;started=0;sel=0;botDirty=1;setzone(0);S.girl=1;musicOn=1;musicSong=0;
  for(int i=0;i<256;i++)palNow[i]=palTop[i]=pals[0][i];}
void game_frame(u32 h,int x,int y){
  static int rt;frame++;down=h&~held;rep=down;if(h&&h==held){if(++rt>12&&!(rt&3))rep=h&(K_UP|K_DOWN|K_LEFT|K_RIGHT|K_A);}else rt=0;held=h;tx=x;ty=y;rnd();
  if(aGuard){aGuard--;down&=~K_A;rep&=~K_A;}   /* vừa đóng lời thoại: bấm A dư không nói lại từ đầu */
  tintAmt=0;fadeAmt=0;int m0=mode;
  switch(mode){
  case TITLE:{int r=menuIn(2);if(r==0){mode=NEWC;sel=0;sfx(SFX_MOVE);}else if(r==1){mode=HELP;sfx(SFX_MOVE);}}break;
  case NEWC:{int r=menuIn(2);S.girl=sel==0;if(r>=0){S.girl=r==0;newgame();sfx(SFX_WIN);}else if(down&K_B){mode=TITLE;sel=0;}}break;
  case PLAY:play();break;
  case DLG:
    if(dlgPos<dlgLen){dlgPos+=held&K_A?4:2;if(down&(K_A|K_TOUCH))dlgPos=dlgLen;}
    else if(down&(K_A|K_B|K_TOUCH)){if(*dlgRest){dlgPage();sfx(SFX_MOVE);}else{mode=dlgNext;aGuard=6;}}
    break;
  case TRANS:trans();break;
  case HELP:if(down&(K_A|K_B|K_START|K_SELECT|K_TOUCH)){mode=started?PLAY:TITLE;sel=0;aGuard=6;}break;
  }
  if(mode!=m0)botDirty=1;
  int title=mode==TITLE||mode==NEWC||(mode==HELP&&!started);
  if(title){cpy(fbTop,gfx_bin+sprs[SP_TITLE].off,256*192);
    if(mode==NEWC){fb=fbTop;panel(72,66,112,106);big(psp(S.girl?SP_HEROF_D0:SP_HERO_D0,0,(frame>>3)%4==1?1:(frame>>3)%4==3?2:0),104,72,3);textc(128,154,S.girl?"Bạn gái":"Bạn trai",C_K0);}}
  else{drawWorld();hudTop();if(mode==DLG)drawDlg();if(mode==TRANS)fadeAmt=transT<10?transT*16/10:(20-transT)*16/10;}
  if(mode==PLAY&&(frame&7)==0)botDirty=1;
  if(botDirty){   /* phần máy chép màn dưới xong thì tự xóa cờ botDirty */
    if(mode==TITLE)menu(titleIt,2,"Học trò núi Tản");else if(mode==NEWC)menu(newIt,2,"Bạn là ai?");
    else if(mode==HELP)botHelp();else botPlay();}
}
#ifdef HOST
#include "tan_test.h"
#endif
