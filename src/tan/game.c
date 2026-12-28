/* Trường Mây - lõi trò chơi, không phụ thuộc phần cứng. Dùng chung src/core.h, src/plat.h với Làng Ven Đê.
   Chương 1: tới bến mây, tìm 10 chỗ lạ, nhập học và chọn nhà, lớp vẽ bùa (Gọi mưa, Gọi nắng),
   mảnh vườn cỏ sao trước nhà sàn, hang Đom Đóm (đèn đá, Đốm lửa, đẩy đá kê suối, rùa đá).
   Đời sống ở trường: life.h. Chương 2-5 (bốn hang thử thách, đoạn kết): cave.h, story2.h. */
#include "plat.h"
#include "gfx.h"
#include "core.h"
#include "story.h"

enum{TITLE,NEWC,PLAY,DLG,TRANS,HELP,HOUSE,RUNE,ASK,NIGHT,END,QUIZ,STIR,SHOP,GIFT,BOOK,BREW,DONATE};
/* việc chính của chương 1, theo thứ tự */
enum{Q_ARRIVE=1,Q_FIND,Q_REST,Q_ENROLL,Q_CLASS1,Q_SEED,Q_PLANT,Q_CLASS2,Q_GROW,Q_CAVE,Q_REPORT,Q_DONE};
enum{NP=8,GW=4,GH=2,EMAX=100,CASTCOST=4,TICK=240};   /* TICK: số khung cho 10 phút trong game; một ngày 6:00-23:00 dài gần 14 phút */
#define G0X (SPOT_GARDEN_X>>4)
#define G0Y (SPOT_GARDEN_Y>>4)
typedef struct{u8 st,age,wet,sun;}Plot;   /* st 1: đã gieo; age 3 là hái được; sun: hôm nay đã sưởi nắng */
/* mọi thứ được lưu. Chỉ dùng u8/u16 xếp chẵn để máy DS và máy tính xếp bộ nhớ giống nhau */
static struct{u16 seen,pts,br;u8 girl,quest,house,day,spells,seeds,leaf,lamps,flags,energy,d1,pad;Plot p[NP];
  /* thêm từ mã lưu TM2 (giai đoạn 3); phần trên giữ nguyên để nạp được mã TM1 */
  u16 money,talked,gifted;u8 it[10],heart[10],told[10],les[5],lesDay,pet,bond,petf,recipes,pad2[2];
  /* thêm từ mã lưu TM3 (giai đoạn 4): cv = trạng thái bốn hang, played = số ngày đã chơi, ch/cq = chương và bước, d2 = ngày xong chương trước */
  u16 cv[4],played;u8 ch,cq,d2,fl2,pad3[2];
  /* thêm từ mã lưu TM4 (giai đoạn 6): sec = 30 bí mật đã mở, erToday = hôm nay đã xong việc với ai, sp2 = phép 6..11, dayf = việc mỗi ngày một lần, er = việc nhờ của 10 người */
  u16 sec[3],erToday;u8 sp2,dayf,er[10],fest,tet;
  u16 deco;u8 gdn,pad5;}S;   /* thêm từ mã lưu TM5 (giai đoạn 8): deco = đồ trang trí đã mua, gdn = số lần góp 50đ đắp đê */
  /* fest, tet (giai đoạn 7) nằm ở hai byte trước đây để trống nên mã lưu vẫn là TM4 */
  /* cỡ S phải chia hết cho 4: cpy chép từng 4 byte */
enum{OLDSZ=50,OLDSZ2=98,OLDSZ3=114,OLDSZ4=136};typedef char chkS[sizeof S==140?1:-1];
static int hasSp(int k){return k<6?S.spells>>k&1:S.sp2>>(k-6)&1;}
static void learnSp(int k){if(k<6)S.spells|=1<<k;else S.sp2|=1<<(k-6);}
static int manySp(void){return S.spells>7||S.sp2;}   /* có phép thứ tư trở đi: thanh phép chia ô nhỏ, mỗi lần hiện 6 ô */
enum{FL_DOM=1,FL_KHAI=2,FL_CAVEIN=4,FL_PUSH=8,FL_FAINT=16,FL_LATE=32};
/* ------------------------------------------------------------ khu đang đứng */
static int zone;static const ZoneDef*Z=&zones[0];
#define MAPW (Z->w)
#define MAPH (Z->h)
static int mmox(void){return 8+(120-MAPW*Z->ms)/2;} static int mmoy(void){return 50+(90-MAPH*Z->ms)/2;}
static void mmxy(int cx,int cy,int*x,int*y){*x=mmox()+cx*Z->ms+Z->ms/2;*y=mmoy()+cy*Z->ms+Z->ms/2;}
static char tileCh(int cx,int cy){return cx>=0&&cy>=0&&cx<MAPW&&cy<MAPH?Z->ch[cy*MAPW+cx]:'#';}

static int mode,sel,started,hasSave,askNew,px,py,dir,walk,moving,autoN,camx,camy,toastT,transT,aGuard,actT,cur;static u8 autoP[300];static char toast[200];
static int tmin,ttick,nightT,nightKind,castT,castK,castX,castY,pushT,bumpT;
static const Warp*transW;
static void sfx(int s){sfxReq=s;}
static void say_(const char*t){int i=0;for(;t[i]&&i<199;i++)toast[i]=t[i];while(i&&t[i]&&((u8)t[i]&0xC0)==0x80)i--;toast[i]=0;toastT=95;
#ifdef HOST
  if(wrap(0,0,226,toast,0,14,0)>2||t[i]){printf("thong bao qua dai: %s\n",t);assert(0);}
#endif
}
static void pts(int n){S.pts+=n;botDirty=1;}
/* ------------------------------------------------------------ ngày tháng âm lịch: như Làng Ven Đê, mỗi tháng 10 ngày chơi. Truyện bắt đầu mồng 5 tháng Giêng, ngày thứ tư là Rằm */
static const u8 dates[10]={1,3,5,8,10,15,18,21,23,28};
static const char*const mon[13]={"","Giêng","Hai","Ba","Tư","Năm","Sáu","Bảy","Tám","Chín","Mười","Mười một","Chạp"};
static int ngay(void){return dates[(S.day+2)%10];} static int month(void){return (S.day+2)/10%12+1;}
static void dateline(void){int n=ngay();sbeg();if(n<=10)sadd("Mồng ");else if(n==15)sadd("Rằm ");if(n!=15){snum(n);sadd(" ");}sadd("tháng ");sadd(mon[month()]);}
static int isNight(void){return tmin>=1140||tmin<300;}
static int indoor(void){return zone==Z_PHONG||zone==Z_LOP||zone==Z_TVIEN||zone==Z_THUOC;}
static const s8 DX[4]={0,0,-1,1},DY[4]={1,-1,0,0};  /* 0 xuống 1 lên 2 trái 3 phải */
/* ------------------------------------------------------------ lời thoại nhiều trang (dấu | ngăn trang, dấu @ là tên nhà) */
enum{A_NONE,A_HOUSE,A_RUNE0,A_RUNE1,A_END,A_RESET,A_LRUNE,A_QUIZ,A_STIR,A_GIFT,A_SHOP,A_CHAP,A_CRUNE,A_CHEND,A_FINAL,A_FIN1,A_FIN2,A_FIN3,A_FIN4,A_WELL,A_FEST};
static const char*dlgName,*dlgText,*dlgRest;static int dlgPos,dlgLen,dlgAfter;static char dlgBuf[400],dlgAll[1700];
static void dlgPage(void){int i=0;while(*dlgRest&&*dlgRest!='|'&&i<399)dlgBuf[i++]=*dlgRest++;dlgBuf[i]=0;if(*dlgRest=='|')dlgRest++;
  dlgText=dlgBuf;dlgPos=0;dlgLen=0;int c;for(const char*s=dlgBuf;*s;){s=u8dec(s,&c);if(c!=' '&&c!='\n')dlgLen++;}}
static void dialog(const char*n,const char*t,int after){dlgName=n;int i=0;
  for(;*t&&i<1690;t++){if(*t=='@'){for(const char*h=houseName[S.house&3];*h;)dlgAll[i++]=*h++;}else dlgAll[i++]=*t;}
#ifdef HOST
  assert(!*t);
#endif
  dlgAll[i]=0;dlgRest=dlgAll;dlgPage();dlgAfter=after;mode=DLG;sfx(SFX_TALK);}

/* ------------------------------------------------------------ người và con vật */
enum{N_BAY,N_TUNG,N_SIM,N_HAC,N_HAC2,N_VAN,N_SAM,N_KHAI,N_MO,N_THU,N_LOC,N_MAN,N_NGHE,N_CHIEF,N_BACA,N_LUA,N_CUDO,N_TI,NNPC};
typedef struct{int sp,x,y,dir,kind,z;}Npc;static Npc npc[NNPC];   /* kind 0 người, 2 con vật (hình 2 khung); z=255 là vắng mặt */
static const char*const npcName[NNPC]={"Ông Bảy","Thầy Tùng","Bạn Sim","Hạc đưa thư","Hạc trắng","Cô Vân","Thầy Sâm","Anh Khải","Bà Mơ","Cụ Thư","Chú Lộc","Cô Mận","Nghê con","Bác Trưởng thôn","Bà Cả","Cô Lụa","Cụ Đồ","Bé Tí"};
static void nset(int i,int sp,int x,int y,int kind,int z){npc[i]=(Npc){sp,x,y,0,kind,z};}
static int inTet;   /* đang về làng ăn Tết: ông Bảy đợi ở bến làng */
static void placeNpcs(void){
  nset(N_BAY,SP_BAY_D0,SPOT_BAY_X,SPOT_BAY_Y,0,SPOT_BAY_Z);npc[N_BAY].dir=1;if(inTet)nset(N_BAY,SP_BAY_D0,SPOT_BAYLANG_X,SPOT_BAYLANG_Y,0,SPOT_BAYLANG_Z);
  nset(N_CHIEF,SP_CHIEF_D0,SPOT_CHIEF_X,SPOT_CHIEF_Y,0,SPOT_CHIEF_Z);nset(N_BACA,SP_BACA_D0,SPOT_BACA_X,SPOT_BACA_Y,0,SPOT_BACA_Z);nset(N_LUA,SP_LUA_D0,SPOT_LUA_X,SPOT_LUA_Y,0,SPOT_LUA_Z);
  nset(N_CUDO,SP_CUDO_D0,SPOT_CUDO_X,SPOT_CUDO_Y,0,SPOT_CUDO_Z);nset(N_TI,SP_TI_D0,SPOT_TI_X,SPOT_TI_Y,0,SPOT_TI_Z);
  nset(N_TUNG,SP_TUNG_D0,SPOT_TUNG_X,SPOT_TUNG_Y,0,SPOT_TUNG_Z);nset(N_SIM,SP_SIM_D0,SPOT_SIM_X,SPOT_SIM_Y,0,SPOT_SIM_Z);
  nset(N_HAC,SP_CRANE0,SPOT_CRANE_X,SPOT_CRANE_Y,2,SPOT_CRANE_Z);nset(N_HAC2,SP_CRANE0,SPOT_CRANE2_X,SPOT_CRANE2_Y,2,SPOT_CRANE2_Z);npc[N_HAC2].dir=3;
  nset(N_VAN,SP_COVAN_D0,SPOT_VAN_X,SPOT_VAN_Y,0,SPOT_VAN_Z);nset(N_SAM,SP_SAM_D0,SPOT_SAM_X,SPOT_SAM_Y,0,SPOT_SAM_Z);
  nset(N_MO,SP_BAMO_D0,SPOT_MO_X,SPOT_MO_Y,0,SPOT_MO_Z);nset(N_THU,SP_CUTHU_D0,SPOT_THU_X,SPOT_THU_Y,0,SPOT_THU_Z);nset(N_LOC,SP_LOC_D0,SPOT_LOC_X,SPOT_LOC_Y,0,SPOT_LOC_Z);
  nset(N_MAN,SP_COMAN_D0,SPOT_MAN_X,SPOT_MAN_Y,0,SPOT_MAN_Z);nset(N_NGHE,SP_NGHE0,SPOT_NGHE_X,SPOT_NGHE_Y,2,S.pet?SPOT_NGHE_Z:255);
  if(S.quest==Q_REPORT)nset(N_KHAI,SP_KHAI_D0,SPOT_KHAI_X,SPOT_KHAI_Y,0,SPOT_KHAI_Z);
  else nset(N_KHAI,SP_KHAI_D0,SPOT_KHAI2_X,SPOT_KHAI2_Y,0,S.quest>=Q_DONE?SPOT_KHAI2_Z:255);
  if(S.quest==Q_DONE){int c=(S.ch<2?2:S.ch)-2;   /* chương 2-4: xong hang thì anh Khải đợi ở cửa hang; chương 5: anh ở dưới hang Long */
    if(c<3&&S.cq==3){static const s16 k[3][3]={{SPOT_KHAI2C_X,SPOT_KHAI2C_Y,SPOT_KHAI2C_Z},{SPOT_KHAI3_X,SPOT_KHAI3_Y,SPOT_KHAI3_Z},{SPOT_KHAI4_X,SPOT_KHAI4_Y,SPOT_KHAI4_Z}};nset(N_KHAI,SP_KHAI_D0,k[c][0],k[c][1],0,k[c][2]);}
    if(c==3&&S.cq>=2){nset(N_KHAI,SP_KHAI_D0,SPOT_KHAI5_X,SPOT_KHAI5_Y,0,SPOT_KHAI5_Z);npc[N_KHAI].dir=2;}}}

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
#include "life.h"

/* ------------------------------------------------------------ hang Đom Đóm: đèn đá, cửa đá, Đốm, đá đẩy, đá kê suối */
#define DOORX (SPOT_DOOR_X>>4)
#define DOORY (SPOT_DOOR_Y>>4)
#define DOMX (SPOT_DOM_X>>4)
#define DOMY (SPOT_DOM_Y>>4)
#define WX SPOT_WATER_X
#define WY SPOT_WATER_Y
static const s16 lampXY[3][2]={{SPOT_LAMP0_X,SPOT_LAMP0_Y},{SPOT_LAMP1_X,SPOT_LAMP1_Y},{SPOT_LAMP2_X,SPOT_LAMP2_Y}};
static struct{u8 on,x,y;}da[2];   /* hai tảng đá đẩy được; vị trí không lưu, vào hang là về chỗ cũ */
static int daAt(int cx,int cy){for(int i=0;i<2;i++)if(da[i].on&&da[i].x==cx&&da[i].y==cy)return i;return -1;}
static int brBit(int cx,int cy){return cx>=WX&&cx<WX+8&&cy>=WY&&cy<WY+2?1<<((cy-WY)*8+cx-WX):0;}   /* suối ngầm rộng 8 ô, sâu 2 ô */
static int bridged(void){return (S.br&S.br>>8&255)!=0;}   /* có một cột đủ hai tảng đá kê */
static void daReset(void){if(bridged()){da[0].on=da[1].on=0;return;}S.br=0;da[0].on=da[1].on=1;da[0].x=SPOT_DA0_X;da[0].y=SPOT_DA0_Y;da[1].x=SPOT_DA1_X;da[1].y=SPOT_DA1_Y;}
static int domBlocks(void){return S.lamps==7&&!(S.flags&FL_DOM);}
static int fogOff;   /* đã gọi gió thổi tan sương ở rừng trúc */
static int endT;
#include "cave.h"
static void setzone(int z){zone=z;Z=&zones[z];fogOff=0;if(z==Z_HANG)daReset();cvi=z>=Z_HPHUONG&&z<=Z_HLONG?z-Z_HPHUONG:-1;if(cvi>=0)caveEnter();}

/* ------------------------------------------------------------ va chạm, tìm đường */
static int decoSolid(int cx,int cy);
static int solidAt(int x,int y){int cx=x>>4,cy=y>>4;if(x<0||y<0||cx>=MAPW||cy>=MAPH)return 1;
  if(cvi>=0){u8 v=cov[cy*MAPW+cx];if(v)return v==1;}
  if(zone==Z_HANG){int b=brBit(cx,cy);if(daAt(cx,cy)>=0)return 1;if(b)return !(S.br&b);if(cx==DOORX&&cy==DOORY&&S.lamps!=7)return 1;if(daAt(cx,cy)>=0)return 1;if(domBlocks()&&cx==DOMX&&cy==DOMY)return 1;}
  if(zone==Z_PHONG&&S.deco&&decoSolid(cx,cy))return 1;
  return Z->sol[cy*MAPW+cx];}
static int wallAt(int x,int y){return solidAt(x-5,y-5)||solidAt(x+4,y-5)||solidAt(x-5,y)||solidAt(x+4,y);}
static int blocked(int x,int y){
  if(wallAt(x,y))return 1;
  for(int i=0;i<NNPC;i++)if(npc[i].z==zone){int dx=iabs(npc[i].x-x),dy=iabs(npc[i].y-y);if(dx<11&&dy<8&&(dx<iabs(npc[i].x-px)||dy<iabs(npc[i].y-py)))return 1;}
  return 0;}
static int agx,agy,autoStall;
static int edgeHit(int x,int y,int k){
  for(int i=0;i<NNPC;i++){Npc*n=&npc[i];if(n->z!=zone)continue;
    if(iabs(n->x-x-DX[k]*8)>30||iabs(n->y-y-DY[k]*8)>30)continue;
    int pdx=iabs(n->x-x),pdy=iabs(n->y-y);
    for(int t=1;t<=16;t++){int dx=iabs(n->x-x-DX[k]*t),dy=iabs(n->y-y-DY[k]*t);if(dx<12&&dy<9&&(dx<pdx||dy<pdy))return 1;pdx=dx;pdy=dy;}}
  return 0;}
/* tìm đường theo ô tới ô (gx,gy); không tới được thì tới ô gần nhất */
static int route(int gx,int gy){
  static u8 fr[ZMAXW*ZMAXH];static s16 q[ZMAXW*ZMAXH];int a=0,b=0,sx=px>>4,sy=(py-2)>>4;autoN=0;autoStall=0;
  agx=sx*16+8;agy=sy*16+10;
#define from(y,x) fr[(y)*MAPW+(x)]
  if(gx<0||gy<0||gx>=MAPW||gy>=MAPH)return 999;
  for(int y=0;y<MAPH;y++)for(int x=0;x<MAPW;x++)from(y,x)=9;
  from(sy,sx)=8;q[b++]=sy*MAPW+sx;int best=sy*MAPW+sx,bd=999;
  while(a<b){int c=q[a++],x=c%MAPW,y=c/MAPW,d=iabs(x-gx)+iabs(y-gy);if(d<bd){bd=d;best=c;if(!d)break;}
    for(int k=0;k<4;k++){int nx=x+DX[k],ny=y+DY[k];if(nx<0||ny<0||nx>=MAPW||ny>=MAPH||from(ny,nx)!=9||solidAt(nx*16+8,ny*16+8)||edgeHit(x*16+8,y*16+10,k))continue;from(ny,nx)=k;q[b++]=ny*MAPW+nx;}}
  int c=best,n=0;static u8 t[300];while(n<300){int k=from(c/MAPW,c%MAPW);if(k>3)break;t[n++]=k;c-=DY[k]*MAPW+DX[k];}
  for(int i=0;i<n;i++)autoP[i]=t[i];autoN=n;return bd;
#undef from
}
/* chạm bản đồ đúng ô có người đứng: tới ô cạnh người đó, gần nhất; ưu tiên đứng phía trước hoặc hai bên, phía sau (bị che) chỉ khi đường khác xa hơn hẳn */
static int npcTile(int gx,int gy){for(int i=0;i<NNPC;i++)if(npc[i].z==zone&&(npc[i].x>>4)==gx&&((npc[i].y-2)>>4)==gy)return i;return -1;}
static void routeNpc(int gx,int gy){static const s8 ox[4]={0,-1,1,0},oy[4]={1,0,0,-1};int best=-1,bc=999;
  for(int t=0;t<4;t++){int x=gx+ox[t],y=gy+oy[t];if(x<0||y<0||x>=MAPW||y>=MAPH||solidAt(x*16+8,y*16+8)||npcTile(x,y)>=0)continue;
    if(route(x,y))continue;int c=autoN+(t==3?3:0);if(c<bc){bc=c;best=t;}}
  if(best>=0)route(gx+ox[best],gy+oy[best]);else route(gx,gy);}
/* người đứng sát bên (ô kề trên, dưới, trái, phải): quay mặt về phía người đó */
static int faceNpc(void){int best=-1,bd=23;
  for(int i=0;i<NNPC;i++)if(npc[i].z==zone){int dx=iabs(npc[i].x-px),dy=iabs(npc[i].y-py);if(dx+dy<bd){bd=dx+dy;best=i;}}
  if(best>=0){int dx=npc[best].x-px,dy=npc[best].y-py;dir=iabs(dx)>iabs(dy)?(dx<0?2:3):(dy<0?1:0);}
  return best;}
/* ------------------------------------------------------------ vườn cỏ sao trước nhà sàn */
static int plotAt(int cx,int cy){return zone==Z_NHA&&cx>=G0X&&cx<G0X+GW&&cy>=G0Y&&cy<G0Y+GH?(cy-G0Y)*GW+cx-G0X:-1;}
static int nearGarden(int cx,int cy){return zone==Z_NHA&&cx>=G0X-1&&cx<=G0X+GW&&cy>=G0Y-1&&cy<=G0Y+GH;}
static int nplanted(void){int n=0;for(int i=0;i<NP;i++)n+=!!S.p[i].st;return n;}
static int nwet(void){int n=0;for(int i=0;i<NP;i++)n+=S.p[i].st&&S.p[i].wet;return n;}
static int nripe(void){int n=0;for(int i=0;i<NP;i++)n+=ripe(&S.p[i]);return n;}
static int pickSeed(void){for(int t=0;t<NCROP;t++){int k=(seedSel+t)%NCROP;if(*itp(cropSeed[k]))return k;}return -1;}
static void harvest(Plot*q){int k=q->st-1;give(cropOut[k],S.dayf&16?2:1);   /* hôm nay đã gọi ong (DF_ONG): được thêm một */
  if(!k)give(I_HATSAO,1);*q=(Plot){0,0,0,0};}
static int plotAct(int i){Plot*q=&S.p[i];
  if(!q->st){int k=pickSeed();if(S.quest<Q_PLANT||k<0)return 0;(*itp(cropSeed[k]))--;*q=(Plot){k+1,0,0,0};sfx(SFX_PLANT);actT=8;botDirty=1;
    if(nplanted()==1&&S.quest==Q_PLANT)say_("Gieo được một hạt cỏ sao! Gieo xong thì bấm X gọi mưa tưới.");return 1;}
  if(ripe(q)){int k=q->st-1;harvest(q);sfx(SFX_PICK);actT=8;
    if(S.quest==Q_GROW&&S.leaf>=3){S.quest=Q_CAVE;say_("Đủ 3 lá cỏ sao rồi! Mang vào hang Đom Đóm xem sao.");}
    else if(!k)say_("Hái được một lá cỏ sao, lại được thêm một hạt.");else{sbeg();sadd("Hái được: ");sadd(item[cropOut[k]].name);sadd("!");say_(sb);}
    return 1;}
  return 0;}
/* ------------------------------------------------------------ phép: 0 Gọi mưa (Thủy), 1 Gọi nắng (Hỏa). Bấm X, hoặc A vào ô vườn đã gieo */
enum{NSP=12};   /* 3 Gọi mầm (Mộc), 4 Rung chuông (Kim), 5 Đắp đất (Thổ): học ở chương 2, 3, 4; 6..11: học thêm ở lớp Bùa chú */
static const char*const spName[NSP]={"Gọi mưa","Gọi nắng","Gọi gió","Gọi mầm","Rung chuông","Đắp đất","Thắp đom đóm","Gọi hạc","Nghe đất","Gọi ong","Gọi sấm","Hát ru"};
static const char*const spHint[NSP]={"Mưa: tưới vườn, dịu lửa","Nắng: sưởi cây, thắp đèn","Gió: hái vườn, tan sương","Mầm: gieo vườn, mọc cầu","Chuông: vỡ pha lê, gọi nghê","Đất: giữ ẩm, lấp bãi cạn",
  "Đom đóm: soi chữ cổ","Hạc: về nhà, lấy đồ trên cao","Nghe đất: tìm đồ chôn","Ong: hái thêm, tìm mật","Sấm: bật mầm, nứt đá","Hát ru: dỗ con vật, nghỉ sức"};
/* ghi trong sổ tay: phép làm gì ở vườn và khi khám phá */
static const char*const spNote[NSP]={"Tưới cả luống, dịu tinh linh lửa.","Sưởi cây, thắp đèn, dịu chuông.","Hái cả luống, thổi tan sương.",
  "Gieo kín luống, mọc cầu, dịu đất.","Gọi nghê, vỡ pha lê, dịu cây.","Giữ ẩm, lấp bãi cạn, dịu nước.",
  "Soi chữ cổ. Tối bên vườn: cây lớn.","Chở về nhà, lấy đồ cao, cho hạt.","Tìm đồ chôn, đếm dấu phép.","Hái được thêm, tìm mật, tìm hoa.","Bật mầm hạt mới, nứt đá rỗng.","Dỗ con vật. Mỗi ngày nghỉ lấy sức."};
static const s16 spIcon[NSP]={SP_I_MUA,SP_I_NANG,SP_I_GIO,SP_I_MAM,SP_I_CHUONG,SP_I_DAT,SP_I_DOMDOM,SP_I_HAC,SP_I_NGHE,SP_I_ONG,SP_I_SAM2,SP_I_RU};
static int nspell(void){int n=0;for(int k=0;k<NSP;k++)n+=hasSp(k);return n;}
#include "more.h"
#include "fest.h"
#include "home.h"
#define T_MISS "Phép chưa trúng gì. Hãy đứng sát, quay mặt vào chỗ cần dùng phép."
static void faint(void){mode=NIGHT;nightT=0;nightKind=2;autoN=0;}
static void cast(void){
  if(!nspell())return;
  while(!hasSp(cur))cur=(cur+1)%NSP;
  if(S.energy<CASTCOST){say_("Mệt quá rồi. Về nhà sàn ngủ một giấc đã.");sfx(SFX_BAD);return;}
  S.energy-=CASTCOST;castT=26;castK=cur;castX=px+DX[dir]*22;castY=py-6+DY[dir]*20;actT=16;sfx(cur==0?SFX_WATER:cur==1||cur==4?SFX_BELL:cur==3||cur==9?SFX_PLANT:cur==5||cur==10?SFX_HOE:cur==7||cur==11?SFX_PICK:SFX_MOVE);botDirty=1;
  int cx=(px+DX[dir]*14)>>4,cy=(py-2+DY[dir]*12)>>4,cx2=cx+DX[dir],cy2=cy+DY[dir];
  if(markCast(px>>4,(py-2)>>4,cx,cy,cx2,cy2))return;   /* bí mật và việc nhờ ở chỗ đánh dấu */
  if(cur==11){lullaby();return;}
  if(cur==4&&zone==Z_NHA&&S.pet){   /* nghê con nghe chuông là chạy lại: tính như một lần vuốt ve */
    if(!(S.petf&PF_PET)){S.petf|=PF_PET;if(S.bond<5*HP)S.bond++;say_("Nghê con nghe tiếng chuông, vẫy đuôi chạy vòng quanh mừng rỡ!");}else say_("Nghê con dỏng tai nghe chuông, đuôi ngoáy tít.");return;}
  if(cur!=4&&(nearGarden(cx,cy)||nearGarden(px>>4,(py-2)>>4))){
    if(cur>=6){newGarden();return;}
    if(cur==3){int n=0;for(int i=0;i<NP;i++)if(!S.p[i].st){int k=pickSeed();if(k<0)break;(*itp(cropSeed[k]))--;S.p[i]=(Plot){k+1,0,0,0};n++;}
      if(n){sbeg();sadd("Mầm xanh nhú lên. Gieo được ");snum(n);sadd(" hạt vào luống!");say_(sb);}else say_(pickSeed()<0?"Hết hạt giống rồi. Mua thêm ở chợ chân núi nhé.":"Luống kín cây rồi, không còn chỗ gieo.");}
    else if(cur==5){if(!nplanted())say_("Chưa có cây nào để đắp gốc.");else{S.fl2|=F2_MULCH;say_("Đắp đất quanh gốc. Luống ướt sẽ giữ ẩm tới hôm sau.");}}
    else if(cur==0){int n=0;for(int i=0;i<NP;i++)if(S.p[i].st&&!S.p[i].wet){S.p[i].wet=1;n++;}
      if(n)say_("Mưa rơi đều khắp luống. Đất ướt rồi!");else say_(nplanted()?"Luống đã ướt đẫm, mai tưới tiếp nhé.":"Mưa rơi xuống luống đất trống. Gieo hạt đã nhé.");}
    else if(cur==1){int n=0,dry=0;for(int i=0;i<NP;i++)if(S.p[i].st&&!ripe(&S.p[i])){if(!S.p[i].wet)dry++;else if(!S.p[i].sun){S.p[i].sun=1;S.p[i].age++;n++;}}
      if(n)say_("Nắng ấm lên. Cây trong vườn lớn thêm một chút!");else say_(dry?"Đất còn khô. Tưới trước rồi mới sưởi nắng.":"Hôm nay sưởi đủ rồi, mai sưởi tiếp.");}
    else{int n=0;for(int i=0;i<NP;i++)if(ripe(&S.p[i])){harvest(&S.p[i]);n++;}
      if(n){sfx(SFX_PICK);sbeg();sadd("Gió rung nhẹ. Hái được ");snum(n);sadd(" cây chín trong vườn!");say_(sb);}else say_("Gió thổi qua vườn. Chưa có cây nào chín.");}
    return;}
  if(zone==Z_HANG){
    for(int l=0;l<3;l++){int lx=lampXY[l][0]>>4,ly=lampXY[l][1]>>4;if((lx==cx&&ly==cy)||(lx==cx2&&ly==cy2)){
      if(cur!=1){say_(cur?"Gió lùa qua đèn đá. Muốn thắp đèn phải gọi nắng.":"Mưa rơi lộp độp trên đèn đá. Muốn thắp đèn phải gọi nắng.");return;}
      if(S.lamps>>l&1){say_("Ngọn đèn này sáng rồi.");return;}
      S.lamps|=1<<l;if(S.lamps==7){say_("Ba đèn cùng sáng. Cửa đá ì ầm mở ra!");sfx(SFX_WIN);}else say_("Đèn đá sáng lên! Hang bớt tối rồi.");return;}}
    if(domBlocks()&&((cx==DOMX&&cy==DOMY)||(cx2==DOMX&&cy2==DOMY))){
      if(cur==0){S.flags|=FL_DOM;pts(5);dialog("Đốm",T_DOM_CALM,A_NONE);sfx(SFX_WIN);}
      else say_("Đốm thích quá, cháy to hơn! Lửa nghịch thì phải gọi mưa.");
      return;}}
  if(cvi>=0&&caveCast(cx,cy,cx2,cy2))return;
  if(cur==2&&zone==Z_RUNG&&!fogOff){fogOff=1;say_("Gió thổi vi vu. Sương tan dần, rừng trúc sáng hẳn ra.");}
  else if(cur==4)say_("Tiếng chuông ngân xa, vọng vào vách núi.");
  else if(cur>=6)newFree();
  else{S.energy+=CASTCOST;say_(T_MISS);}   /* phép không trúng gì: báo một câu, không mất sức */
}
/* đẩy tảng đá i theo hướng d: chỉ lăn trong phòng suối; rơi xuống suối thì thành đá kê chân */
static void tryPush(int i,int d){int nx=da[i].x+DX[d],ny=da[i].y+DY[d],b=brBit(nx,ny);
  if(b&&!(S.br&b)){S.br|=b;da[i].on=0;sfx(SFX_SPLASH);
    say_(bridged()?"Tõm! Hai tảng đá thẳng hàng, qua suối được rồi!":"Tõm! Tảng đá nằm im dưới suối. Cần thêm một tảng nữa.");if(bridged())pts(5);return;}
  if(ny>9||ny<WY||daAt(nx,ny)>=0||(!b&&Z->sol[ny*MAPW+nx])){sfx(SFX_BAD);return;}
  da[i].x=nx;da[i].y=ny;sfx(SFX_HOE);}
/* ------------------------------------------------------------ bấm A: nói chuyện, xem, gieo hái */
static int facing(void){int best=-1,bd=999;
  for(int i=0;i<NNPC;i++)if(npc[i].z==zone){int dx=npc[i].x-px,dy=npc[i].y-py,al=dx*DX[dir]+dy*DY[dir],sd=iabs(dx*DY[dir])+iabs(dy*DX[dir]);
    int ok=(al>=2&&al<=26&&sd<=17)||(iabs(dx)<12&&iabs(dy)<10);if(ok&&iabs(dx)+iabs(dy)<bd){bd=iabs(dx)+iabs(dy);best=i;}}
  return best;}
static void found(int k){if(!(S.seen>>k&1)){S.seen|=1<<k;botDirty=1;if(S.quest==Q_FIND)sfx(SFX_PICK);}}
static void talk(int i){
  Npc*n=&npc[i];if(n->kind==0){int dx=px-n->x,dy=py-n->y;n->dir=iabs(dx)>iabs(dy)?(dx<0?2:3):(dy<0?1:0);}
  const char*nm=npcName[i];int q=S.quest;
  if(i==N_NGHE){petTalk();return;}
  if(i>=N_CHIEF){tetTalk(i);return;}
  if(i==N_BAY&&tetBay())return;
  if(storyTalk(i)){botDirty=1;return;}
  if(q==Q_DONE&&pid[i]>=0){lifeTalk(i);botDirty=1;return;}
  greet(pid[i]);
  switch(i){
  case N_BAY:dialog(nm,q<Q_FIND?T_BAY1:T_BAY2,A_NONE);break;
  case N_TUNG:
    if(q==Q_ARRIVE){S.quest=Q_FIND;dialog(nm,T_TUNG0,A_NONE);}
    else if(q==Q_FIND&&nseen()>=NFIND){S.quest=Q_REST;pts(10);sfx(SFX_WIN);dialog(nm,T_TUNG_FOUND,A_NONE);}
    else if(q==Q_FIND){sbeg();sadd("Con tìm được ");snum(nseen());sadd(" chỗ rồi. Còn ");snum(NFIND-nseen());sadd(" chỗ nữa.|Cứ thong thả. Chỗ nào lấp lánh thì lại gần, bấm A mà xem.");dialog(nm,sb,A_NONE);}
    else if(q==Q_REST)dialog(nm,T_TUNG_REST,A_NONE);
    else if(q==Q_ENROLL)dialog(nm,T_TUNG_ENROLL,A_HOUSE);
    else if(q==Q_REPORT){S.quest=Q_DONE;S.d2=S.day;S.money+=30;pts(20);placeNpcs();sfx(SFX_WIN);dialog(nm,T_TUNG_END,A_END);}
    else dialog(nm,q==Q_DONE?T_TUNG_DONE:T_TUNG_STUDY,A_NONE);
    break;
  case N_SIM:
    if(q<Q_REST)dialog(nm,T_SIM0,A_NONE);else if(q==Q_REST)dialog(nm,T_SIM_REST,A_NONE);else if(q==Q_ENROLL)dialog(nm,T_SIM_ENROLL,A_NONE);
    else if(q>=Q_REPORT)dialog(nm,T_SIM_END,A_NONE);
    else if(ngay()==15&&!(frame&64))dialog(nm,T_SIM_RAM,A_NONE);
    else if(q>=Q_CLASS2)dialog(nm,T_SIM_CAVE,A_NONE);
    else dialog(nm,S.house==2?T_SIM_SAME:T_SIM_OTHER,A_NONE);
    break;
  case N_VAN:
    if(q==Q_CLASS1)dialog(nm,T_VAN_INTRO,A_RUNE0);
    else if(q==Q_SEED||q==Q_PLANT)dialog(nm,T_VAN_BUSY,A_NONE);
    else if(q==Q_CLASS2)dialog(nm,S.day>S.d1?T_VAN_INTRO2:T_VAN_WAIT,S.day>S.d1?A_RUNE1:A_NONE);
    else dialog(nm,T_VAN_DONE,A_NONE);
    break;
  case N_SAM:
    if(q<Q_SEED)dialog(nm,T_SAM_HI,A_NONE);
    else if(q==Q_SEED){S.quest=Q_PLANT;S.seeds+=8;sfx(SFX_PICK);dialog(nm,T_SAM_SEED,A_NONE);}
    else if(q==Q_PLANT&&nwet()>=3){S.quest=Q_CLASS2;S.d1=S.day;pts(5);sfx(SFX_WIN);dialog(nm,T_SAM_GOOD,A_NONE);}
    else if(q==Q_PLANT)dialog(nm,T_SAM_PLANT,A_NONE);
    else dialog(nm,q>=Q_REPORT?T_SAM_DONE:T_SAM_GROW,A_NONE);
    break;
  case N_KHAI:dialog(nm,q>=Q_DONE?T_KHAI_DONE:T_KHAI_WAIT,A_NONE);break;
  case N_MO:dialog(nm,T_MO_HI,A_NONE);break;
  case N_THU:dialog(nm,T_THU_HI,A_NONE);break;
  case N_LOC:dialog(nm,T_LOC_HI,A_NONE);break;
  case N_MAN:dialog(nm,person[9].day[1],A_NONE);break;
  case N_HAC:found(F_HAC);
    dialog(nm,"Con hạc nghiêng đầu nhìn cháu, kêu “kíu” một tiếng. Chính nó đã mang thư mời về làng.|Người xưa quý chim hạc lắm. Trong đình, chùa hay có tượng hạc đứng trên lưng rùa.",A_NONE);break;
  default:dialog(nm,"Hạc trắng rỉa lông bên giếng. Nó chờ thư để mang xuống núi.",A_NONE);}
  botDirty=1;
}
static int findAt(int cx,int cy){for(int k=0;k<NFIND-1;k++){const Find*f=&finds[k];if(f->z==zone&&cx>=f->x0&&cx<=f->x1&&cy>=f->y0&&cy<=f->y1)return k;}return -1;}
static int in(int cx,int cy,int x0,int y0,int x1,int y1){return cx>=x0&&cx<=x1&&cy>=y0&&cy<=y1;}
static void action(void){
  int i=facing();if(i>=0){talk(i);return;}
  int cx=(px+DX[dir]*14)>>4,cy=(py-2+DY[dir]*12)>>4,k=findAt(cx,cy);
  if(markAct(cx,cy)||markAct(px>>4,(py-2)>>4))return;
  if(tetAct(cx,cy))return;
  if(zone==Z_SAN&&cx==SPOT_BEDA_X&&cy==SPOT_BEDA_Y){tableAct();return;}
  if(zone==Z_SAN&&cx==SPOT_HOMQUY_X&&cy==SPOT_HOMQUY_Y){donOpen();return;}   /* dấu phép ở ô trước mặt hoặc ngay dưới chân */
  if(k<0&&dir>=2)k=findAt(cx+DX[dir],cy);   /* con đò đậu cách cầu một quãng */
  if(k==8&&caveOpen(3)){dialog("Giếng mây",T_WELL_GO,A_WELL);return;}   /* chương 5: xuống hang Long qua giếng mây */
  if(k==8&&nseal()==3){dialog("Giếng mây",T_WELL_WAIT,A_NONE);return;}
  if(k>=0){found(k);dialog(finds[k].name,finds[k].text,A_NONE);return;}
  if(cvi>=0&&caveAct(cx,cy))return;
  if(zone==Z_DINH&&cx==SPOT_BIADINH_X&&cy==SPOT_BIADINH_Y){dialog("Bia đá đỉnh núi",T_BIADINH,A_NONE);return;}
  if(zone==Z_PHONG){
    if(in(cx,cy,12,3,14,4)){mode=ASK;sel=0;botDirty=1;sfx(SFX_MOVE);return;}
    if(in(cx,cy,3,3,4,4)){dialog("Bàn học",T_DESK,A_NONE);return;}
    if(in(cx,cy,8,3,9,3)){dialog("Hòm gỗ",T_CHEST,A_NONE);return;}
    if(dir==1&&cy<=2&&cx>=3&&cx<=4){dialog("Cửa sổ",T_WINDOW,A_NONE);return;}
    if(decoAct(cx,cy))return;
    if(cx==SPOT_POT_X&&cy==SPOT_POT_Y){if(!S.recipes)dialog("Nồi đất","Nồi đất nhỏ trên bếp. Học lớp Bào chế của bà Mơ rồi mới biết nấu trà, nấu cao.",A_NONE);else{mode=BREW;sel=0;botDirty=1;sfx(SFX_MOVE);}return;}}
  if(zone==Z_TVIEN&&(cy==3||cy==9)&&Z->sol[cy*MAPW+cx]&&cx!=10&&cx!=11){dialog("Giá sách","Sách xếp kín giá: truyện vua Hùng, sách thuốc, sách vẽ bùa. Thơm mùi giấy dó.",A_NONE);return;}
  if(zone==Z_THUOC&&in(cx,cy,3,3,9,4)){dialog("Giường bệnh","Chăn gối thơm mùi lá sả. Ai mệt thì bà Mơ cho nằm nghỉ ở đây.",A_NONE);return;}
  if(zone==Z_LOP){
    if(dir==1&&cy<=2&&cx>=6&&cx<=10){dialog("Hoành phi",T_HOANH,A_NONE);return;}
    if(in(cx,cy,1,3,2,3)||in(cx,cy,13,3,14,3)){dialog("Giá sách",T_SHELF,A_NONE);return;}}
  if(zone==Z_RUNG&&cx==SPOT_BIEN_X&&cy==SPOT_BIEN_Y){dialog("Biển gỗ",T_BIEN,A_NONE);return;}
  if(zone==Z_HANG){
    if(cx==DOORX&&cy==DOORY&&S.lamps!=7){dialog("Cửa đá",T_CUADA,A_NONE);return;}
    if(domBlocks()&&((cx==DOMX&&cy==DOMY)||(cx==DOMX&&cy+DY[dir]==DOMY))){dialog("Đốm lửa",T_DOM_SEE,A_NONE);return;}
    if(cx==SPOT_RESET_X&&cy==SPOT_RESET_Y){dialog("Bia đá",T_BIA_HANG,bridged()?A_NONE:A_RESET);return;}
    if(in(cx,cy,12,2,13,2)){
      if(S.quest>=Q_REPORT)dialog("Rùa Con",T_RUA_AGAIN,A_NONE);
      else if(S.leaf>=3){S.leaf-=3;S.quest=Q_REPORT;pts(10);placeNpcs();sfx(SFX_WIN);dialog("Rùa Con",T_RUA_WAKE,A_NONE);}
      else dialog("Rùa đá",T_RUA_SLEEP,A_NONE);
      return;}
    if(dir==1&&cy<=1&&cx>=10&&cx<=15){dialog("Bích họa",T_BICHHOA,A_NONE);return;}}
  {int p=plotAt(cx,cy);if(p>=0&&plotAct(p))return;
   if(p>=0&&!nspell()){say_(S.quest<Q_PLANT?"Mảnh vườn nhỏ trước nhà sàn. Chưa có hạt để gieo.":"Hết hạt rồi.");return;}
   if(p>=0){cast();return;}}   /* A vào ô vườn đã gieo: dùng phép đang chọn. Chỗ khác thì A không gọi phép (phép là nút X) */
  i=faceNpc();if(i>=0)talk(i);   /* trước mặt không có gì mà có người đứng sát bên: quay lại nói chuyện */
}
/* ------------------------------------------------------------ ngủ, sang ngày mới, lưu game */
static int saved,savedQ,savedC;
static void save(void){static const char H[]="0123456789ABCDEF";static char b[3+sizeof S*2+3];int n=0;b[n++]='T';b[n++]='M';b[n++]='5';u8 ck=0x5a;const u8*p=(const u8*)&S;
  for(unsigned i=0;i<sizeof S;i++){b[n++]=H[p[i]>>4];b[n++]=H[p[i]&15];ck=ck*31+p[i];}b[n++]=H[ck>>4];b[n++]=H[ck&15];b[n]=0;saved=plat_save(b,n);}
static int hexv(int c){return c>='0'&&c<='9'?c-'0':c>='A'&&c<='F'?c-'A'+10:-1;}
/* mã TM4: cả S. Mã TM3 (hết truyện): OLDSZ3 byte đầu. Mã TM2 (đời sống ở trường): OLDSZ2 byte đầu. Mã TM1 (chương 1): OLDSZ byte đầu. Phần mới để 0 */
static int load(void){static char b[3+sizeof S*2+8];int n=plat_load(b,sizeof b-1);if(n<5||b[0]!='T'||b[1]!='M')return 0;
  int sz=b[2]=='5'?(int)sizeof S:b[2]=='4'?OLDSZ4:b[2]=='3'?OLDSZ3:b[2]=='2'?OLDSZ2:b[2]=='1'?OLDSZ:0;if(!sz||n<3+sz*2+2)return 0;
  u8 t[sizeof S],ck=0x5a;for(unsigned i=0;i<sizeof S;i++)t[i]=0;
  for(int i=0;i<sz;i++){int h=hexv(b[3+i*2]),l=hexv(b[4+i*2]);if(h<0||l<0)return 0;t[i]=h<<4|l;ck=ck*31+t[i];}
  if(hexv(b[3+sz*2])!=ck>>4||hexv(b[4+sz*2])!=(ck&15))return 0;
  if(t[7]<Q_ARRIVE||t[7]>Q_DONE||t[8]>3)return 0;   /* quest, house */
  if(b[2]>='3'&&(t[OLDSZ2+10]>6||t[OLDSZ2+11]>3))return 0;   /* ch, cq */
  cpy(&S,t,sizeof S);S.spells&=b[2]>='3'?63:7;S.sp2&=63;if(b[2]<'3')S.played=S.day;for(int p=0;p<10;p++)if((S.er[p]&3)==3)S.er[p]=3;return 1;}
static void applySeason(void){int k=season();for(int i=0;i<256;i++)palNow[i]=pals[k][i];}
static void wake(void){inTet=0;setzone(Z_PHONG);px=SPOT_BED_X;py=SPOT_BED_Y;dir=0;autoN=0;tmin=360;ttick=0;placeNpcs();applySeason();botDirty=1;}
static void nextday(void){
  S.day++;if(S.day>=240)S.day-=120;if(S.played<60000)S.played++;   /* mỗi năm 120 ngày chơi; hết năm thứ hai thì lịch quay lại đầu năm thứ hai */
  {int keep=S.fl2&F2_MULCH;S.fl2&=~F2_MULCH;for(int i=0;i<NP;i++){Plot*q=&S.p[i];if(q->st&&q->wet&&!ripe(q))q->age++;if(!keep||!q->st)q->wet=0;q->sun=0;}}
  lifeMorning();
  S.energy=nightKind==2?60:EMAX;if(S.quest==Q_REST)S.quest=Q_ENROLL;
  wake();if(nightKind==2){setzone(Z_THUOC);px=SPOT_THUOCBED_X;py=SPOT_THUOCBED_Y;}   /* ngủ gục thì tỉnh dậy ở phòng thuốc */
  save();}
/* ------------------------------------------------------------ lớp vẽ bùa: vẽ theo nét mờ ở màn dưới bằng bút cảm ứng. Giữ A thì cô cầm tay vẽ giúp */
typedef struct{u8 n;u8 p[8][2];}Rune;
static const char*const runeXName[3]={"Đèn lồng","Đèn ông sao","Chữ Nhân"};   /* ba hình vẽ ngày hội, không phải phép */
static const Rune runes[NSP+3]={
 {7,{{64,104},{92,66},{128,84},{164,66},{192,104},{128,104},{128,152}}},      /* Gọi mưa: đám mây hai ngọn, một nét mưa rơi */
 {6,{{128,48},{180,100},{128,152},{76,100},{128,48},{128,100}}},
 {6,{{70,66},{186,66},{186,146},{100,146},{100,104},{152,104}}},             /* Gọi gió: vòng xoáy vuông */
 {5,{{128,156},{128,108},{84,70},{172,70},{128,108}}},                        /* Gọi mầm: một thân, hai lá xòe */
 {6,{{76,140},{98,76},{128,52},{158,76},{180,140},{76,140}}},                 /* Rung chuông: hình quả chuông */
 {6,{{60,150},{98,72},{128,118},{158,72},{196,150},{60,150}}},                /* Đắp đất: núi hai ngọn, một nét đáy */
 {5,{{64,70},{96,140},{128,80},{160,140},{192,70}}},                          /* Thắp đom đóm: lượn lên lượn xuống */
 {4,{{80,60},{172,60},{84,144},{176,144}}},                                   /* Gọi hạc: cổ hạc uốn */
 {6,{{180,60},{76,60},{76,104},{180,104},{180,148},{76,148}}},                /* Nghe đất: ba tầng đất */
 {7,{{128,52},{176,78},{176,130},{128,156},{80,130},{80,78},{128,52}}},       /* Gọi ong: lỗ tổ ong sáu cạnh */
 {4,{{152,48},{96,104},{152,104},{100,160}}},                                 /* Gọi sấm: tia chớp */
 {5,{{70,64},{70,120},{128,152},{186,120},{186,64}}},                         /* Hát ru: cái võng */
 {5,{{128,48},{182,100},{128,152},{74,100},{128,48}}},                        /* đèn lồng */
 {6,{{128,46},{161,150},{74,86},{182,86},{95,150},{128,46}}},                 /* đèn ông sao năm cánh */
 {3,{{72,152},{128,58},{184,152}}}};                                          /* chữ Nhân */
static int runeK,runeP,runeRound,runeStray,runeFail,runeT,runeDone,trailN;static u8 trail[700][2];
static int isq(int v){int s=0;while((s+1)*(s+1)<=v)s++;return s;}
static int runeLen(int k){int l=0;for(int i=1;i<runes[k].n;i++){int dx=runes[k].p[i][0]-runes[k].p[i-1][0],dy=runes[k].p[i][1]-runes[k].p[i-1][1];l+=isq(dx*dx+dy*dy);}return l;}
static void runePt(int k,int d,int*x,int*y){const Rune*r=&runes[k];
  for(int i=1;i<r->n;i++){int dx=r->p[i][0]-r->p[i-1][0],dy=r->p[i][1]-r->p[i-1][1],l=isq(dx*dx+dy*dy);if(d<=l||i==r->n-1){if(d>l)d=l;*x=r->p[i-1][0]+dx*d/l;*y=r->p[i-1][1]+dy*d/l;return;}d-=l;}}
static void runeStart(int k){mode=RUNE;runeMode=0;runeK=k;runeP=0;runeRound=0;runeStray=0;runeFail=0;runeT=0;runeDone=0;trailN=0;botDirty=1;}
static void runeStep(void){
  int len=runeLen(runeK);runeT++;botDirty=1;
  if(runeDone){if(++runeDone>36){runeDone=0;runeP=0;trailN=0;
      if(++runeRound>=(runeMode==2||runeMode>=4?1:2)){sfx(SFX_WIN);if(runeMode>=4)festRuneDone();else if(runeMode==3)chapRuneDone();else if(runeMode)lessonRuneDone();else{learnSp(runeK);cur=runeK;pts(10);}
        if(runeMode){}else if(runeK==0){S.quest=Q_SEED;dialog(npcName[N_VAN],T_VAN_MUA,A_NONE);}else{S.quest=S.leaf>=3?Q_CAVE:Q_GROW;dialog(npcName[N_VAN],T_VAN_NANG,A_NONE);}}}
    return;}
  if(held&K_A){runeP+=3;int x,y;runePt(runeK,runeP,&x,&y);if(trailN<700){trail[trailN][0]=x;trail[trailN][1]=y;trailN++;}}
  else if(held&K_TOUCH){
    int hit=-1;for(int d=runeP;d<=runeP+30&&d<=len;d+=3){int x,y;runePt(runeK,d,&x,&y);if(iabs(tx-x)<15&&iabs(ty-y)<15)hit=d;}
    if(hit>=0){runeP=hit;runeStray=0;if(trailN<700){trail[trailN][0]=tx;trail[trailN][1]=ty;trailN++;}}
    else if(runeP>0){int near=0;for(int d=0;d<=len;d+=6){int x,y;runePt(runeK,d,&x,&y);if(iabs(tx-x)<26&&iabs(ty-y)<26)near=1;}
      if(!near&&++runeStray>8){runeP=0;trailN=0;runeStray=0;runeFail++;sfx(SFX_BAD);}}}
  if(runeP>=len-4){runeDone=1;sfx(SFX_PICK);}
}
/* ------------------------------------------------------------ đi lại */
static void trans(void){if(++transT==10){const Warp*w=transW;setzone(w->to);if(inTet&&zone!=Z_LANG){inTet=0;placeNpcs();}   /* rời làng bằng đường nào thì ông Bảy cũng về bến mây */
    px=w->tx*16+8;py=w->ty*16+10;dir=w->d;autoN=0;botDirty=1;
    if(zone==Z_HANG&&!(S.flags&FL_CAVEIN)){S.flags|=FL_CAVEIN;say_("Tối quá! Thử gọi nắng vào mấy ngọn đèn đá xem.");}}
  if(transT>=20){mode=PLAY;if(zone==Z_RUNG&&S.quest==Q_REPORT&&!(S.flags&FL_KHAI)){S.flags|=FL_KHAI;npc[N_KHAI].dir=2;dialog(npcName[N_KHAI],T_KHAI_MEET,A_NONE);}
    if(S.quest==Q_DONE&&S.cq==CQ_REPORT&&chap()<5&&npc[N_KHAI].z==zone&&!(S.fl2>>(chap()-2)&1)){S.fl2|=1<<(chap()-2);npc[N_KHAI].dir=2;dialog(npcName[N_KHAI],T_KHAI_CH[chap()-2],A_NONE);}}}
/* lối chưa được vào: giảng đường trước lễ nhập học, hang khi chưa biết thắp đèn */
static int warpShut(const Warp*w){
  if(w->to==Z_LOP&&S.quest<Q_CLASS1){dialog("Giảng đường",T_DOOR_HALL,A_NONE);return 1;}
  if(w->to==Z_CHO&&S.quest<Q_DONE){npc[N_BAY].dir=2;dialog(npcName[N_BAY],T_BAY_CHO,A_NONE);return 1;}
  if(w->to==Z_HANG&&!(S.spells&2)){dialog("Hang Đom Đóm",T_CAVE_DARK,A_NONE);return 1;}
  return caveShut(w);}
static int spW(void){return manySp()?20:24;}
static int spBase(void){return manySp()&&cur>=6?6:0;}   /* thanh phép hiện 6 ô một lần: phép 0..5 hoặc 6..11 */   /* có phép thứ tư trở đi thì ô phép nhỏ lại cho đủ 6 ô */
static void play(void){
  if(toastT)toastT--;if(castT)castT--;if(bumpT)bumpT--;
  if(++ttick>=TICK){ttick=0;tmin+=10;botDirty=1;if(tmin==1260)say_("Khuya rồi, về nhà sàn ngủ thôi!");if(tmin>=1380){mode=NIGHT;nightT=0;nightKind=1;return;}}
  for(int i=0;i<NNPC;i++)if(npc[i].kind==2&&!(rnd()%90))npc[i].dir=rnd()&1?3:2;
  if(actT){actT--;if(!(down&K_TOUCH))return;}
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
    else{agx=gx;agy=gy;autoN--;if(!autoN)faceNpc();}   /* tự đi tới nơi: có người đứng sát thì quay mặt vào */
  }else if(d>=0||v>=0){
    if(d>=0)dir=d;else dir=v;if(d>=0&&v>=0)sp=sp==3?2:(frame&1)+1;
    int ox=px,oy=py;
    for(int k=0;k<sp;k++){if(d>=0&&!blocked(px+DX[d],py))px+=DX[d];if(v>=0&&!blocked(px,py+DY[v]))py+=DY[v];}
    if(d>=0&&v<0&&px==ox&&wallAt(px+DX[d],py)){if(!blocked(px+DX[d],py-5))py--;else if(!blocked(px+DX[d],py+5))py++;}   /* trượt góc khi vướng tường */
    if(v>=0&&d<0&&py==oy&&wallAt(px,py+DY[v])){if(!blocked(px-5,py+DY[v]))px--;else if(!blocked(px+5,py+DY[v]))px++;}
    moving=1;walk++;
    if(cvi>=0&&px==ox&&py==oy&&(d<0||v<0)){int fx=(px+DX[dir]*8)>>4,fy=(py-2+DY[dir]*8)>>4,i=cstone(fx,fy);CObj*o=caveSpirit(fx,fy);   /* bốn hang thử thách: đẩy đá, chạm tinh linh */
      if(i>=0){if(++pushT>=10){pushT=0;cavePush(i,dir);}}
      else{pushT=0;if(o&&!bumpT){bumpT=45;sfx(SFX_BAD);S.energy=S.energy>15?S.energy-15:0;botDirty=1;
          if(!blocked(px-DX[dir]*6,py-DY[dir]*6)){px-=DX[dir]*6;py-=DY[dir]*6;}if(!S.energy){faint();return;}say_(elBump[o->q]);}}}
    else if(zone==Z_HANG&&px==ox&&py==oy&&(d<0||v<0)){int fx=(px+DX[dir]*8)>>4,fy=(py-2+DY[dir]*8)>>4,i=daAt(fx,fy);   /* đi mãi vào tảng đá thì đẩy; chạm Đốm thì nóng */
      if(i>=0){if(!(S.flags&FL_PUSH)){S.flags|=FL_PUSH;say_("Tảng đá nặng quá! Cứ giữ phím đi tới là đẩy được.");}if(++pushT>=10){pushT=0;tryPush(i,dir);}}
      else{pushT=0;if(domBlocks()&&fx==DOMX&&fy==DOMY&&!bumpT){bumpT=45;sfx(SFX_BAD);S.energy=S.energy>15?S.energy-15:0;botDirty=1;
          if(!blocked(px,py+6))py+=6;if(!S.energy){faint();return;}say_("Ối, nóng quá! Đốm đang nghịch lửa, đừng lại gần.");}}}
    else pushT=0;
  }else pushT=0;
  {int cx=px>>4,cy=(py-2)>>4;for(int i=0;i<Z->nwarp;i++){const Warp*w=&Z->warp[i];   /* bước vào lối sang khu khác */
    if(cx>=w->x0&&cx<=w->x1&&cy>=w->y0&&cy<=w->y1){autoN=0;
      if(warpShut(w)){if(w->to==Z_CHO){py=(w->y0-1)*16+10;dir=1;}else{py=(w->y1+1)*16+10;dir=0;}return;}
      mode=TRANS;transT=0;transW=w;return;}}}
  if(down&K_A)action();
  else if(down&K_X)cast();
  else if(down&(K_L|K_R)){if(nspell()>1){int st=down&K_R?1:NSP-1;do cur=(cur+st)%NSP;while(!hasSp(cur));sfx(SFX_MOVE);botDirty=1;if(manySp())say_(spHint[cur]);}}
  else if(down&K_Y){int k=pickSeed();if(k>=0){seedSel=(k+1)%NCROP;k=pickSeed();seedSel=k;sbeg();sadd("Hạt đang chọn: ");sadd(item[cropSeed[k]].name);say_(sb);sfx(SFX_MOVE);botDirty=1;}}
  else if(down&K_START){mode=BOOK;bookPage=0;bookSel=0;botDirty=1;sfx(SFX_MOVE);}
  else if(down&K_SELECT){mode=HELP;botDirty=1;sfx(SFX_MOVE);}
  if(down&K_TOUCH){
    if(tx>=mmox()&&tx<mmox()+MAPW*Z->ms&&ty>=mmoy()&&ty<mmoy()+MAPH*Z->ms){int gx=(tx-mmox())/Z->ms,gy=(ty-mmoy())/Z->ms;
      for(int i=0;i<Z->nwarp;i++){const Warp*w=&Z->warp[i];if(gx>=w->x0-1&&gx<=w->x1+1&&gy>=w->y0-1&&gy<=w->y1+1){gx=gx<w->x0?w->x0:gx>w->x1?w->x1:gx;gy=gy<w->y0?w->y0:gy>w->y1?w->y1:gy;break;}}
      if(npcTile(gx,gy)>=0){routeNpc(gx,gy);if(!autoN)faceNpc();}else route(gx,gy);
      sfx(SFX_MOVE);}
    else if(tx>=134&&ty>=122&&ty<142){mode=HELP;botDirty=1;sfx(SFX_MOVE);}
    else if(ty>=146&&ty<168&&tx>=8&&tx<8+spW()*6){int k=spBase()+(tx-8)/spW();if(hasSp(k)){cur=k;sfx(SFX_MOVE);botDirty=1;if(manySp())say_(spHint[cur]);}}
    else if(ty>=146&&ty<168&&tx>=128&&tx<134&&S.sp2&&(S.spells&63)){int st=cur<6?6:0;for(int k=0;k<6;k++)if(hasSp(st+k)){cur=st+k;sfx(SFX_MOVE);botDirty=1;say_(spHint[cur]);break;}}   /* chạm hai chấm: sang nửa kia của thanh phép */
  }
}
/* ------------------------------------------------------------ vẽ màn trên */
typedef struct{s16 sp,x,y;u8 fl;s16 sy;}Dr;
static Dr L[140];static int nL;
static void shadow(int x,int y,int rx){int ry=rx/3;if(ry<2)ry=2;if(ry>6)ry=6;
  for(int dy=-ry;dy<=ry;dy++){int Y=y+dy;if(Y<0||Y>=192)continue;int R=ry+1,q=(R*R-dy*dy)*64,s=0;while((s+1)*(s+1)<=q)s++;int w=rx*s/(R*8),x0=x-w,x1=x+w;if(x0<0)x0=0;if(x1>255)x1=255;
    u8*p=fbTop+Y*256;for(int i=x0;i<=x1;i++)p[i]=shadeLUT[p[i]];}}
static void push(int sp,int x,int y,int fl,int sy){
  int X=x-camx,Y=y-camy;const Spr*s=&sprs[sp];if(X-s->ox>255||Y-s->oy>191||X-s->ox+s->w+8<0||Y-s->oy+s->h<0||nL>=140)return;
  int i=nL++;while(i&&L[i-1].sy>sy){L[i]=L[i-1];i--;}L[i]=(Dr){sp,X,Y,fl,sy};}
static int psp(int base,int d,int f){return base+(d==0?0:d==1?3:6)+f;}
static int heroSp(void){return S.quest>=Q_CLASS1?SP_HS00_D0+(S.house*2+S.girl)*9:S.girl?SP_HEROF_D0:SP_HERO_D0;}
static void dot(int x,int y,int c){if(x>=0&&x<256&&y>=0&&y<192)fb[y*256+x]=c;}
/* dấu phép: ngôi sao nhỏ nhấp nháy ở chỗ lạ chưa xem */
static void spark(int x,int y,int ph){int t=(frame+ph*11)%48;if(t>=30)return;int r=t<9?t/3:t<21?3:(30-t)/3;
  dot(x,y,C_Z0);for(int k=1;k<=r;k++){int c=k==r?C_Q3:C_Q0;dot(x-k,y,c);dot(x+k,y,c);dot(x,y-k,c);dot(x,y+k,c);}
  if(r>=2){dot(x-1,y-1,C_Q3);dot(x+1,y-1,C_Q3);dot(x-1,y+1,C_Q3);dot(x+1,y+1,C_Q3);}}
static u32 hash(u32 a){a*=2654435761u;a^=a>>15;a*=2246822519u;return a^a>>13;}
/* hiệu ứng phép: mưa rơi xiên, hoặc đốm nắng tỏa tia */
static void castFx(void){int x0=castX-camx,y0=castY-camy,t=26-castT;
  if(castK==0){for(int i=0;i<3;i++)for(int j=-10+i*7;j<=10;j+=7)dot(x0+j+i*2,y0-30,C_X3),dot(x0+j+i*2+1,y0-30,C_X3),dot(x0+j+i*2,y0-31,C_Z0);
    for(int i=0;i<22;i++){u32 h=hash(i*7+1);int x=x0-22+(h&63)%45,y=y0-28+((h>>8)%40+t*5)%44;dot(x,y,C_W3);dot(x-1,y+1,C_W3);dot(x-1,y+2,C_Q3);}}
  else if(castK==3){for(int i=0;i<14;i++){u32 h=hash(i*5+3);int x=x0-18+h%37,y=y0-((h>>8)%10)-(t*(1+(h>>16)%2))%26;dot(x,y,C_V2);dot(x,y+1,C_V1);if(i&1){dot(x-1,y,C_V2);dot(x+1,y-1,C_Q2);}}}   /* mầm xanh bay lên */
  else if(castK==4){for(int r=4+t%13;r<30;r+=13)for(int a=0;a<24;a++){static const s8 c8[24]={8,8,7,6,4,2,0,-2,-4,-6,-7,-8,-8,-8,-7,-6,-4,-2,0,2,4,6,7,8};dot(x0+c8[a]*r/8,y0-8+c8[(a+18)%24]*r/10,a&1?C_Q1:C_Q0);}}   /* vòng âm thanh lan ra */
  else if(castK==5){for(int i=0;i<18;i++){u32 h=hash(i*9+5);int x=x0-16+h%33,y=y0+2-((h>>8)%8)-(t<13?t:26-t)*((h>>16)%3)/2;dot(x,y,C_K3);dot(x+1,y,C_K2);dot(x,y+1,C_K1);}}   /* đất dồn lên */
  else if(castK==2){for(int i=0;i<6;i++){int y=y0-30+i*7,ph=(t*4+i*11)%34;for(int j=0;j<12;j++)dot(x0-24+ph+j,y-(j>8?j-8:0),j>9?C_Z0:C_X3);}}
  else{int r=t<8?t:t<18?8:26-t;for(int a=0;a<8;a++){static const s8 cx[8]={8,6,0,-6,-8,-6,0,6},cy[8]={0,6,8,6,0,-6,-8,-6};
      for(int k=r/2;k<=r+4;k++)dot(x0+cx[a]*k/8,y0-8+cy[a]*k/8,k>r?C_Q1:C_Q0);}
    for(int j=-3;j<=3;j++)for(int i=-3;i<=3;i++)if(i*i+j*j<=10)dot(x0+i,y0-8+j,i*i+j*j<4?C_Z0:C_Q0);}}
static void drawWorld(void){
  fb=fbTop;camx=px-128;camy=py-104;if(camx<0)camx=0;if(camy<0)camy=0;if(camx>MAPW*16-256)camx=MAPW*16-256;if(camy>MAPH*16-192)camy=MAPH*16-192;
  for(int ty=camy>>4;ty<=(camy+191)>>4&&ty<MAPH;ty++)for(int tx=camx>>4;tx<=(camx+255)>>4&&tx<MAPW;tx++){
    const u8*t=gfx_bin+TILE_OFF+Z->map[ty*MAPW+tx]*256;int X=tx*16-camx,Y=ty*16-camy,x0=X<0?-X:0,x1=X+16>256?256-X:16,y0=Y<0?-Y:0,y1=Y+16>192?192-Y:16;
    for(int j=y0;j<y1;j++){const u8*q=t+j*16;u8*d=fbTop+(Y+j)*256+X;if(!x0&&x1==16&&!((X)&3))cpy(d,q,16);else for(int i=x0;i<x1;i++)d[i]=q[i];}}
  nL=0;
  if(zone==Z_NHA)for(int i=0;i<NP;i++){Plot*q=&S.p[i];int x=(G0X+i%GW)*16,y=(G0Y+i/GW)*16;
    spr(q->wet?SP_SOIL1:SP_SOIL0,x-camx,y-camy,0);if(q->st){int k=q->st-1;push(cropSp[k]+(ripe(q)?3:q->age*3/cropNeed[k]),x,y,0,y+14);}}
  if(zone==Z_HANG){
    for(int b=0;b<16;b++)if(S.br>>b&1)spr(SP_DAKE,(WX+b%8)*16-camx,(WY+b/8)*16-camy,0);
    for(int l=0;l<3;l++)push(S.lamps>>l&1?SP_LANTERN:SP_LANTERN0,lampXY[l][0],lampXY[l][1],0,lampXY[l][1]);
    if(S.lamps!=7)push(SP_CUADA,SPOT_DOOR_X,SPOT_DOOR_Y,0,SPOT_DOOR_Y);
    for(int i=0;i<2;i++)if(da[i].on)push(SP_DA,da[i].x*16+8,da[i].y*16+15,0,da[i].y*16+15);
    if(S.flags&FL_DOM)push(frame>>4&1?SP_DOMN1:SP_DOMN0,SPOT_DOM_X-34+(frame>>5&3),SPOT_DOM_Y-40-(frame>>4&1),0,999);
    else push(frame>>3&1?SP_DOM1:SP_DOM0,SPOT_DOM_X+((frame>>3)%4==1?2:(frame>>3)%4==3?-2:0),SPOT_DOM_Y-((frame>>2)%6<3?(frame>>2)%3*2:0),0,SPOT_DOM_Y);
    push(S.quest>=Q_REPORT?SP_RUA1:SP_RUA0,SPOT_RUA_X,SPOT_RUA_Y,0,SPOT_RUA_Y);}
  if(cvi>=0)caveDraw();
  for(int i=0;i<Z->nobj;i++)push(Z->obj[i].s,Z->obj[i].x,Z->obj[i].y,0,Z->obj[i].y);
  markDraw();
  if(zone==Z_PHONG)decoDraw();
  if(zone==Z_SAN&&festToday()>=0)push(SP_MAMCO,SPOT_BEDA_X*16+8,SPOT_BEDA_Y*16+6,0,SPOT_BEDA_Y*16+15);   /* ngày hội: mâm cỗ trên bệ đá */
  for(int i=0;i<NNPC;i++)if(npc[i].z==zone){Npc*n=&npc[i];int bang=0;
    if(n->kind==2)push(n->sp+((frame+i*23)%70<8),n->x,n->y,n->dir==3,n->y);else push(psp(n->sp,n->dir,0),n->x,n->y,n->dir==3,n->y);
    if(i==N_TUNG)bang=S.quest==Q_ARRIVE||(S.quest==Q_FIND&&nseen()>=NFIND)||S.quest==Q_ENROLL||S.quest==Q_REPORT;
    if(i==N_VAN)bang=S.quest==Q_CLASS1||(S.quest==Q_CLASS2&&S.day>S.d1);
    if(i==N_SAM)bang=S.quest==Q_SEED||(S.quest==Q_PLANT&&nwet()>=3);
    if(S.quest==Q_DONE){int p=pid[i];if(p>=0)bang=(lessonOpen()&&sjNpc[sjToday()]==i)||(S.told[p]<NTALE&&hearts(p)>S.told[p])||erReady(p)||erOffer(p);
      for(int q=0;q<NPP;q++){const Errand*e=erCur(q);if(e&&e->type==E_TELL&&e->a==i&&!(S.er[q]&ER_MID))bang=1;}if(i==N_NGHE)bang=S.petf&PF_GIFT;
      if(i==N_TUNG&&(chReady()||(S.cq==CQ_REPORT&&chap()<=5)))bang=1;if(i==N_VAN&&S.cq==CQ_RUNE&&chap()<=4)bang=1;}
    if(bang)push(SP_BANG,n->x,n->y-27-(frame>>4&1),0,999);}
  int hf=moving&&mode==PLAY?((walk>>2)&3):0;hf=hf==1?1:hf==3?2:0;
  push(psp(heroSp(),dir,hf),px,py,dir==3,py);
  for(int i=0;i<nL;i++){int w=sprs[L[i].sp].sh;if(w&&L[i].sy!=999)shadow(L[i].x,L[i].y,w);}
  for(int i=0;i<nL;i++)spr(L[i].sp,L[i].x,L[i].y,L[i].fl);
  if(S.quest==Q_FIND){
    for(int k=0;k<NFIND-1;k++)if(finds[k].z==zone&&!(S.seen>>k&1)){const Find*f=&finds[k];spark((f->x0+f->x1+1)*8-camx,f->y0*16-10-camy,k);spark((f->x0+f->x1+1)*8-camx+5,f->y0*16-3-camy,k+3);}
    if(npc[N_HAC].z==zone&&!(S.seen>>F_HAC&1))spark(npc[N_HAC].x-camx+6,npc[N_HAC].y-camy-28,5);}
  if(cvi>=0)caveSparks();
  markSparks();
  if(zone==Z_HANG||cvi>=0){   /* đom đóm bám vách hang, nhấp nháy */
    for(int i=0;i<90;i++){u32 h=hash(i+77);int x=h%(MAPW*16),y=(h>>12)%(MAPH*16);if(tileCh(x>>4,y>>4)!='h'||((frame+(h>>24))&63)>40)continue;dot(x-camx,y-camy,C_Q2);if(h&1<<30)dot(x-camx+1,y-camy,C_Q2);}
    if(zone==Z_HANG&&S.quest==Q_CAVE&&S.leaf>=3)spark(SPOT_RUA_X-camx,SPOT_RUA_Y-22-camy,2);}
  if(zone==Z_NHA&&nripe())for(int i=0;i<NP;i++)if(ripe(&S.p[i]))spark((G0X+i%GW)*16+8-camx,(G0Y+i/GW)*16-camy,i);
  if(castT)castFx();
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
/* hình phóng to k lần trên màn trên (chọn nhân vật, chọn nhà) */
static void big(int s,int x,int y,int k){const Spr*sp=&sprs[s];u8*fbTop=fb;   /* vẽ vào màn đang chọn */
  for(int j=0;j<sp->h*k;j++)for(int i=0;i<sp->w*k;i++){u8 c=gfx_bin[sp->off+(j/k)*sp->w+i/k];int X=x+i,Y=y+j;if(c&&X>=0&&X<256&&Y>=0&&Y<192)fbTop[Y*256+X]=c;}}
static void topHouse(void){fb=fbTop;panel(10,22,236,150);sbeg();sadd("Nhà ");sadd(houseName[sel]);textc(128,28,sb,C_E0);textc(129,28,sb,C_E0);
  big(SP_BANNER0+sel,34,46,2);big(psp(SP_HS00_D0+(sel*2+S.girl)*9,0,(frame>>3)%4==1?1:(frame>>3)%4==3?2:0),78,58,2);
  wrap(122,50,116,houseDesc[sel],C_K0,14,999);}
static void topRune(void){fb=fbTop;panel(8,126,240,60);sbeg();if(runeK<NSP){sadd("Bùa ");sadd(spName[runeK]);}else sadd(runeXName[runeK-NSP]);text(16,130,sb,C_E0);text(17,130,sb,C_E0);
  wrap(16,145,224,runeDone?"Đẹp lắm!":runeMode==2?"Lần này không có nét mờ. Bắt đầu từ chấm đỏ, nối các chấm theo nét con đã học.":runeRound?"Lần nữa nhé. Lần này con tự nhớ nét, chỉ còn mấy chấm dẫn đường.":"Đặt bút vào chấm đỏ ở màn dưới, vẽ theo nét mờ. Đừng vội nhấc bút.",C_K0,14,999);}
static void topEnd(void){cpy(fbTop,gfx_bin+sprs[SP_TITLE].off,256*192);fb=fbTop;panel(20,60,216,122);textc(128,66,cardA,C_E0);textc(129,66,cardA,C_E0);textc(128,82,cardB,C_H0);
  if(cardPts){sbeg();sadd("Nhà ");sadd(houseName[S.house]);sadd(": ");snum(S.pts);sadd(" điểm");textc(128,98,sb,C_K0);}
  wrap(30,cardPts?116:104,196,cardC,C_K1,14,999);}
/* ------------------------------------------------------------ vẽ màn dưới */
static void paper(void){fb=fbBot;cpy(fbBot,gfx_bin+sprs[SP_PAPER].off,256*192);}
static void hint(const char*s){textc(128,171,s,C_K2);}
static const char*todo(void){
  switch(S.quest){
  case Q_ARRIVE:return "Theo lối đá lên sân trường, gặp thầy Tùng.";
  case Q_FIND:return nseen()<NFIND?"Tìm 10 chỗ lạ đang lấp lánh. Lại gần rồi bấm A.":"Đủ 10 chỗ rồi! Về kể thầy Tùng nghe.";
  case Q_REST:return "Qua cầu mây phía tây sân trường, về nhà sàn ngủ.";
  case Q_ENROLL:return "Ra sân trường dự lễ nhập học với thầy Tùng.";
  case Q_CLASS1:return "Vào giảng đường, học lớp Bùa chú của cô Vân.";
  case Q_SEED:return "Sang xóm nhà sàn, gặp thầy Sâm ở vườn thuốc.";
  case Q_PLANT:return nwet()>=3?"Luống ướt rồi! Báo với thầy Sâm.":nplanted()>=3?"Đứng cạnh vườn, bấm X gọi mưa tưới.":"Gieo ít nhất 3 hạt ở vườn trước nhà sàn (bấm A).";
  case Q_CLASS2:return S.day>S.d1?"Vào giảng đường, học phép mới với cô Vân.":"Hôm nay xong việc rồi. Về nhà sàn ngủ, mai học phép mới.";
  case Q_GROW:return nripe()?"Cỏ sao chín rồi, hái thôi (bấm A)!":"Mỗi ngày tưới, sưởi nắng cỏ sao. Cần 3 lá. Chờ cây lớn thì thử vào hang.";
  case Q_CAVE:return "Mang 3 lá cỏ sao vào hang Đom Đóm ở rừng trúc phía đông.";
  case Q_REPORT:return "Về sân trường, kể thầy Tùng nghe lời Rùa Con.";
  default:{static char tb[160];int n=0;if(festTodo()&&!(chap()<=5&&(S.cq!=CQ_CALL||chReady())&&zone!=Z_LANG))return festTodo();const char*a[4]={"Hôm nay có lớp ",sjName[sjToday()]," của ",sjWhere[sjToday()]};
    if(chap()<=5&&(S.cq!=CQ_CALL||chReady()))return T_TODO[chap()-2][S.cq];   /* đang có việc của truyện */
    if(!lessonOpen()){for(int p=0;p<NPP;p++)if(erCur(p)){const Errand*e=erCur(p);int i=0;if(erReady(p)){const char*h="Xong việc rồi! Về gặp ";for(;*h;)tb[i++]=*h++;for(h=npcName[pnpc[p]];*h;)tb[i++]=*h++;}else for(const char*h=e->brief;*h;)tb[i++]=*h++;tb[i++]='.';tb[i]=0;return tb;}
      if(tetTime()&&!(S.dayf&DF_TET))return "Tết rồi! Ra Bến mây, ông Bảy chở về Làng Ven Đê ăn Tết.";
      return "Hôm nay học xong rồi. Chăm vườn, giúp bạn bè, tìm dấu phép lấp lánh.";}
    for(int k=0;k<4;k++)for(const char*c=a[k];*c;)tb[n++]=*c++;tb[n++]='.';tb[n]=0;return tb;}}}
static void botPlay(void){
  paper();spr(SP_MOON0+((ngay()+1)*8/30&7),9,8,0);dateline();text(42,8,sb,C_E0);text(43,8,sb,C_E0);
  sbeg();snum(tmin/60);sadd(":");if(tmin%60<10)sadd("0");snum(tmin%60);textr(246,8,sb,C_K0);
  text(42,21,seasonName[season()],C_K2);
  sbeg();if(S.quest>=Q_CLASS1){sadd("Nhà ");sadd(houseName[S.house]);sadd(": ");}else sadd("Điểm: ");snum(S.pts);if(S.quest>=Q_CLASS1)sadd(" điểm");textr(246,21,sb,C_H0);
  text(9,35,"Sức",C_K2);fill(34,37,94,9,C_K1);fill(35,38,92,7,C_L0);{int w=S.energy*92/EMAX;fill(35,38,w,7,S.energy>50?C_V1:S.energy>20?C_Z2:C_E2);fill(35,38,w,2,S.energy>50?C_V2:S.energy>20?C_Z1:C_E3);}
  if(S.quest>=Q_PLANT){int sk=pickSeed();sk=cropSeed[sk<0?0:sk];spr(item[sk].icon,136,33,0);sbeg();snum(*itp(sk));text(154,36,sb,C_K0);
    if(S.quest<Q_DONE){spr(SP_I_LA,186,33,0);sbeg();snum(S.leaf);text(204,36,sb,C_K0);}else{sbeg();snum(S.money);sadd("đ");textr(246,36,sb,C_H0);}}
  int ms=Z->ms,ox=mmox(),oy=mmoy();fill(7,49,122,92,C_K1);fill(8,50,120,90,zone==Z_HANG||cvi>=0?C_O1:indoor()?C_K0:C_X2);spr(Z->mini,ox,oy,0);
  if(zone==Z_NHA)for(int i=0;i<NP;i++)if(S.p[i].st){int x=G0X+i%GW,y=G0Y+i/GW;fill(ox+x*ms,oy+y*ms,2,2,ripe(&S.p[i])?C_Z1:C_V2);}
  if(S.quest==Q_DONE)for(int i=0;i<NMARK;i++){const Node*m=&marks[i];int p;if(m->z!=zone)continue;   /* việc đang nhận: chấm đỏ; sau khi nghe đất: bí mật chưa mở chấm vàng */
    if(m->k<NSEC?(secShow==S.played+1&&!secGot(m->k)):!!erMark(m->x,m->y,&p))fill(ox+m->x*ms+ms/2-1,oy+m->y*ms+ms/2-1,3,3,m->k<NSEC?C_Z1:C_E2);}
  static const u8 nc[NNPC]={C_U1,C_U2,C_H2,C_Z0,C_Z0,C_P2,C_V1,C_U3,C_E2,C_L0,C_S3,C_E1,C_Z2,C_U1,C_P2,C_V1,C_L0,C_E2};for(int i=0;i<NNPC;i++)if(npc[i].z==zone)fill(ox-1+npc[i].x*ms/16,oy-1+npc[i].y*ms/16-2,3,3,nc[i]);
  if(frame&8){fill(ox-2+px*ms/16,oy-2+py*ms/16-2,5,5,C_O1);fill(ox-1+px*ms/16,oy-1+py*ms/16-2,3,3,C_Z0);}
  {int w=textw(Z->name);fill(8,128,w+6,12,C_K1);text(11,126,Z->name,C_Z0);}
  text(134,50,"Việc cần làm",C_E0);text(135,50,"Việc cần làm",C_E0);wrap(134,63,114,todo(),C_K1,13,999);
  if(S.quest==Q_FIND){sbeg();sadd("Chỗ lạ: ");snum(nseen());sadd("/");snum(NFIND);text(134,102,sb,C_H0);
    for(int k=0;k<NFIND;k++){int x=134+k*11,on=S.seen>>k&1;fill(x,115,9,5,C_K1);fill(x+1,116,7,3,on?C_H2:C_L0);}}   /* mỗi chỗ lạ một ô, tìm được thì sáng màu ngọc */
  fill(134,122,112,18,C_K1);fill(135,123,110,16,C_S3);textc(190,124,"Cách chơi",C_K0);
  if(manySp()){int b0=spBase();for(int j=0;j<6;j++){int k=b0+j,x=8+j*20,on=k==cur,have=hasSp(k);fill(x,146,19,22,on?C_E1:C_K2);fill(x+(on?2:1),146+(on?2:1),on?15:17,on?18:20,have?(on?C_S4:C_L1):C_L0);if(have)spr(spIcon[k],x+1,149,0);}   /* đủ chỗ cho 6 phép: tên phép bên phải, công dụng hiện ở màn trên khi đổi phép */
    if(S.sp2){fill(129,150,4,4,b0?C_K2:C_E1);fill(129,159,4,4,b0?C_E1:C_K2);}   /* hai chấm: đang xem nửa nào của 12 phép */
    text(136,144,spName[cur],C_E0);text(137,144,spName[cur],C_E0);text(136,157,"X: dùng · L/R: đổi",C_K2);}
  else if(S.spells){int ns=S.spells&4?3:2;for(int k=0;k<ns;k++){int x=8+k*24,on=k==cur,have=hasSp(k);fill(x,146,23,22,on?C_E1:C_K2);fill(x+(on?2:1),146+(on?2:1),on?19:21,on?18:20,have?(on?C_S4:C_L1):C_L0);if(have)spr(spIcon[k],x+3,149,0);}
    text(14+ns*24,144,spHint[cur],C_K1);text(14+ns*24,157,nspell()>1?"X: dùng phép · L/R: đổi":"X: dùng phép",C_K2);}
  else text(9,150,"Chạm bản đồ để tự đi tới đó",C_K2);
  hint(S.quest>=Q_DONE?"START: túi đồ, sổ tay · Y: đổi hạt giống":saved&&S.quest<Q_CLASS1?"Game tự lưu khi xong việc và mỗi sáng":"A: nói chuyện, xem, gieo, hái · B: chạy");
}
static int mX=48,mW=160;   /* bảng chọn: lề trái và bề rộng; câu hỏi, quà, nấu thì rộng hơn */
static void msize(void){int wide=mode==QUIZ||mode==GIFT||mode==BREW||mode==DONATE;mX=wide?18:48;mW=wide?220:160;}
static void menu(const char*const*it,int n,const char*head){paper();textc(128,16,head,C_H0);
  for(int i=0;i<n;i++){int y=(n>3?36:44)+i*(n>3?26:28);fill(mX,y,mW,22,C_K1);fill(mX+1,y+1,mW-2,20,i==sel?C_S3:C_L3);textc(mX+mW/2,y+4,it[i],i==sel?C_E0:C_K1);}hint("Chọn bằng phím hoặc chạm màn hình");}
static int menuIn(int n){int r=-1,y0=n>3?36:44,st=n>3?26:28;if(rep&K_DOWN)sel=(sel+1)%n,sfx(SFX_MOVE);if(rep&K_UP)sel=(sel+n-1)%n,sfx(SFX_MOVE);if(down&K_A)r=sel;
  if(down&K_TOUCH&&tx>=mX&&tx<mX+mW&&ty>=y0&&(ty-y0)%st<22&&(ty-y0)/st<n)r=sel=(ty-y0)/st;if(down|rep)botDirty=1;return r;}
static const char*const helpText="Phím mũi tên: đi. Giữ B: chạy. Chạm bản đồ nhỏ: tự đi.|A: nói chuyện, xem, gieo hạt, hái lá.|X: dùng phép. L, R: đổi phép. Y: đổi hạt giống.|START: túi đồ và sổ tay.|Tới bên giường bấm A để ngủ. Game tự lưu mỗi sáng và khi xong một việc.";
static void botHelp(void){paper();textc(128,12,"Cách chơi",C_H0);int y=36;static char b[200];
  for(const char*t=helpText;*t;){int i=0;while(*t&&*t!='|')b[i++]=*t++;b[i]=0;if(*t)t++;fill(22,y+5,4,4,C_H1);y+=wrap(32,y,200,b,C_K0,14,999)*14+6;}
  hint("Bấm A hoặc chạm để chơi tiếp");}
static void pix(int x,int y,int r,int c){fill(x-r,y-r,r*2+1,r*2+1,c);}
static void botRune(void){paper();const Rune*r=&runes[runeK];int len=runeLen(runeK);
  sbeg();if(runeK<NSP){sadd("Vẽ bùa ");sadd(spName[runeK]);sadd(runeRound?" (lần 2)":" (lần 1)");}else{sadd("Vẽ ");sadd(runeXName[runeK-NSP]);}textc(128,8,sb,C_H0);
  if(!runeRound)for(int d=0;d<=len;d+=5){int x,y;runePt(runeK,d,&x,&y);pix(x,y,1,d<runeP?C_H2:C_A3);}
  for(int i=0;i<r->n;i++)pix(r->p[i][0],r->p[i][1],2,C_A2);
  for(int i=0;i<trailN;i++)pix(trail[i][0],trail[i][1],2,runeDone?C_H1:C_U1);
  if(!runeDone){int x,y;runePt(runeK,runeP,&x,&y);pix(x,y,5,C_E0);pix(x,y,4,(frame&8)?C_E2:C_E3);}
  hint(runeFail>=2||runeT>450?"Khó quá thì giữ A, cô cầm tay con vẽ":"Vẽ từ chấm đỏ, theo nét mờ");}
#include "lifeui.h"
static const char*const titleIt[3]={"Chơi tiếp","Chơi mới","Cách chơi"};
static const char*const newIt[2]={"Bạn gái","Bạn trai"};
static const char*const askIt[2]={"Đi ngủ","Chưa ngủ"};
static const char*const houseIt[4]={"Nhà Long","Nhà Lân","Nhà Quy","Nhà Phượng"};
/* ------------------------------------------------------------ bắt đầu */
static void newgame(void){
  int g=S.girl;u8*p=(u8*)&S;for(unsigned i=0;i<sizeof S;i++)p[i]=0;S.girl=g;started=1;S.energy=EMAX;S.quest=savedQ=Q_ARRIVE;savedC=0;cur=0;applySeason();
  setzone(SPOT_START_Z);px=SPOT_START_X;py=SPOT_START_Y;dir=1;autoN=0;toastT=0;tmin=840;ttick=0;placeNpcs();botDirty=1;
  dialog(npcName[N_BAY],T_BAY0,A_NONE);
}
void game_init(u32 seed){rs=seed|1;mode=TITLE;started=0;sel=0;botDirty=1;askNew=0;zone=0;Z=&zones[0];S.girl=1;musicOn=1;musicSong=0;
  for(int i=0;i<256;i++)palNow[i]=palTop[i]=pals[0][i];
  {u8 keep[sizeof S];cpy(keep,&S,sizeof S);hasSave=load();cpy(&S,keep,sizeof S);}}
/* nhuộm màn trên theo giờ và theo khu: chiều tà, đêm, sương rừng trúc, hang tối. Ánh đèn (màu Q) không bị nhuộm */
static void tint(void){
  tintAmt=0;tintRGB=-1;tintDim=0;tintColor=C_U0;
  if(zone==Z_HANG){tintRGB=1|2<<5|6<<10;tintAmt=38-7*((S.lamps&1)+(S.lamps>>1&1)+(S.lamps>>2&1))-(S.flags&FL_DOM?3:0);if((mode==DLG||toastT)&&tintAmt>28)tintAmt=28;}   /* có chữ thì bớt tối cho dễ đọc */
  else if(cvi>=0){static const u16 cc[4]={15|5<<5|3<<10,13|10<<5|3<<10,2|10<<5|13<<10,7|5<<5|16<<10};int lit=0;for(int i=0;i<nco;i++)lit+=co[i].t==CN_LAMP&&cbit(&co[i]);   /* mỗi hang một màu: đỏ lửa, vàng đất, xanh nước, chàm */
    tintRGB=cc[cvi];tintAmt=22-3*lit-(CV>>15?4:0);if(tintAmt<8)tintAmt=8;}
  else if(!indoor()){int tm=tmin*12+ttick*120/TICK,na=28-(ngay()==15?8:0);
    if(tm<420*12){tintColor=C_T6;tintAmt=(420*12-tm)*4/(15*12);}
    else if(tm>=1140*12){tintColor=ngay()==15?C_U1:C_U0;tintAmt=na+(tm-1140*12)*8/1200;if(tintAmt>na+8)tintAmt=na+8;}
    else if(tm>=1020*12){int t=tm-1020*12,w=t*t/1440,nc=ngay()==15?C_U1:C_U0;
      tintColor=w<720?C_T5:nc;tintAmt=na*t/1440;
      u16 a=palNow[C_T5],b=palNow[nc];int r=((a&31)*(1440-w)+(b&31)*w)/1440,g=((a>>5&31)*(1440-w)+(b>>5&31)*w)/1440,bl=((a>>10&31)*(1440-w)+(b>>10&31)*w)/1440;
      tintRGB=r|g<<5|bl<<10;tintDim=t<720?t*6/720:(1440-t)*6/720;}
    else if(zone==Z_RUNG&&!fogOff){tintColor=C_L2;tintAmt=mode==DLG?6:11;}}
  u16 k=tintRGB>=0?tintRGB:palNow[tintColor];int a=tintAmt,m=64-a-tintDim,kc[3]={(k&31)*a,(k>>5&31)*a,(k>>10&31)*a};
  for(int i=0;i<256;i++){u16 p=palNow[i];if(!a||(i>=C_Q0&&i<=C_Q3)){palTop[i]=p;continue;}
    int r=((p&31)*m+kc[0])>>6,g=((p>>5&31)*m+kc[1])>>6,b=((p>>10&31)*m+kc[2])>>6;palTop[i]=r|g<<5|b<<10;}
}
void game_frame(u32 h,int x,int y){
  static int rt;frame++;down=h&~held;rep=down;if(h&&h==held){if(++rt>12&&!(rt&3))rep=h&(K_UP|K_DOWN|K_LEFT|K_RIGHT|K_A);}else rt=0;held=h;tx=x;ty=y;rnd();
  if(aGuard){aGuard--;down&=~K_A;rep&=~K_A;}   /* vừa đóng lời thoại: bấm A dư không nói lại từ đầu */
  fadeAmt=0;int m0=mode;msize();
  switch(mode){
  case TITLE:{int n=hasSave?3:2,r=menuIn(n);if(rep&(K_UP|K_DOWN)&&askNew){askNew=0;botDirty=1;}
    if(r>=0&&!hasSave)r++;
    if(r==0){if(load()){started=1;cur=0;toastT=0;savedQ=S.quest;savedC=S.cq;wake();mode=PLAY;sfx(SFX_WIN);dateline();say_(sb);}else{hasSave=0;sel=0;}}
    else if(r==1){if(hasSave&&!askNew){askNew=1;botDirty=1;sfx(SFX_BAD);}else{mode=NEWC;sel=0;askNew=0;sfx(SFX_MOVE);}}
    else if(r==2){mode=HELP;sfx(SFX_MOVE);}}break;
  case NEWC:{int r=menuIn(2);S.girl=sel==0;if(r>=0){S.girl=r==0;newgame();sfx(SFX_WIN);}else if(down&K_B){mode=TITLE;sel=0;}}break;
  case PLAY:play();break;
  case DLG:
    if(dlgPos<dlgLen){dlgPos+=held&K_A?4:2;if(down&(K_A|K_TOUCH))dlgPos=dlgLen;}
    else if(down&(K_A|K_B|K_TOUCH)){if(*dlgRest){dlgPage();sfx(SFX_MOVE);}else{mode=PLAY;aGuard=6;actT=0;
        switch(dlgAfter){
        case A_HOUSE:mode=HOUSE;sel=0;break;
        case A_RUNE0:runeStart(0);break;
        case A_RUNE1:runeStart(1);break;
        case A_END:card(T_END1,T_END2,T_END3,1,"Từ nay mỗi ngày có một môn học. Thầy Tùng thưởng 30 đồng tiêu chợ.");save();break;
        case A_CHAP:chapStart();break;
        case A_CRUNE:runeStart(chap()+1);runeMode=3;break;
        case A_CHEND:chapEnd();break;
        case A_FINAL:storyEnd();break;
        case A_FIN1:sfx(SFX_BELL);dialog("Cây sáo trúc",T_FIN_SAO,A_FIN2);break;
        case A_FIN2:sfx(SFX_WIN);dialog("Rồng",T_FIN_LONG,A_FIN3);break;
        case A_FIN3:npc[N_KHAI].dir=0;dialog(npcName[N_KHAI],T_FIN_KHAI2,A_FIN4);break;
        case A_FIN4:CV|=1<<15;S.cq=CQ_REPORT;pts(30);sfx(SFX_WIN);dialog("Rồng",T_FIN_LONG2,A_NONE);break;
        case A_WELL:mode=TRANS;transT=0;transW=&wellW;sfx(SFX_MOVE);break;
        case A_LRUNE:lessonRune();break;
        case A_FEST:festGo();break;
        case A_QUIZ:mode=QUIZ;sel=0;break;
        case A_STIR:stirStart(0,lesK);break;
        case A_GIFT:giftOpen();break;
        case A_SHOP:mode=SHOP;shopTab=0;shopSel=0;break;
        case A_RESET:sfx(SFX_HOE);if(cvi>=0){caveStones();caveRefresh();say_("Bia đá rung nhẹ. Các tảng đá lăn về chỗ cũ.");}else{daReset();say_("Bia đá rung nhẹ. Hai tảng đá lăn về chỗ cũ.");}break;}}}
    break;
  case TRANS:trans();break;
  case HELP:if(down&(K_A|K_B|K_START|K_SELECT|K_TOUCH)){mode=started?PLAY:TITLE;sel=0;aGuard=6;}break;
  case HOUSE:{int r=menuIn(4);if(r>=0){S.house=r;S.quest=Q_CLASS1;sfx(SFX_WIN);dialog(npcName[N_TUNG],T_TUNG_HOUSE,A_NONE);}}break;
  case RUNE:runeStep();break;
  case ASK:{int r=menuIn(2);if(r==0){mode=NIGHT;nightT=0;nightKind=0;}else if(r==1||down&K_B){mode=PLAY;aGuard=6;}}break;
  case NIGHT:if(++nightT==30)nextday();
    if(nightT>=64){mode=PLAY;if(nightKind==2){npc[N_MO].dir=2;dialog(npcName[N_MO],T_FAINT_MO,A_NONE);}else if(nightKind==1)dialog("Sáng hôm sau",T_LATE,A_NONE);
      else{dateline();if(ngay()==15)sadd(". Đêm nay trăng tròn!");say_(sb);}}
    break;
  case END:if(++endT>40&&down&(K_A|K_B|K_TOUCH|K_START)){mode=PLAY;aGuard=6;if(cardToast)say_(cardToast);}break;
  case QUIZ:{int r=menuIn(3);if(r>=0)quizAnswer(r);}break;
  case STIR:stirStep();break;
  case SHOP:shopStep();break;
  case DONATE:{int r=menuIn(3);if(r>=0)donPick(r);else if(down&K_B)donPick(2);}break;
  case GIFT:{int r=menuIn(giftN+1);if(r>=0)giftPick(r);else if(down&K_B)giftPick(giftN);}break;
  case BOOK:bookStep();break;
  case BREW:{int r=menuIn(4);if(r>=0)brewPick(r);else if(down&K_B)brewPick(3);}break;
  }
  if(started&&mode==PLAY&&(S.quest!=savedQ||S.cq!=savedC)){savedQ=S.quest;savedC=S.cq;if(S.quest>Q_ARRIVE)save();}   /* xong một việc chính (hay một bước của chương) thì lưu luôn, không chờ tới sáng */
  musicSong=mode==END?(cardFest?2:0):started&&zone==Z_LANG?2:started&&(zone==Z_HANG||cvi>=0)?3:started&&isNight()?1:0;   /* 0 sáng núi Tản, 1 đêm trên mây, 2 vui hội, 3 trong hang */
  if(mode!=m0){botDirty=1;msize();}
  int title=mode==TITLE||mode==NEWC||(mode==HELP&&!started);
  if(title){tintAmt=0;for(int i=0;i<256;i++)palTop[i]=palNow[i];cpy(fbTop,gfx_bin+sprs[SP_TITLE].off,256*192);
    if(mode==NEWC){fb=fbTop;panel(72,66,112,106);big(psp(S.girl?SP_HEROF_D0:SP_HERO_D0,0,(frame>>3)%4==1?1:(frame>>3)%4==3?2:0),104,72,3);textc(128,154,S.girl?"Bạn gái":"Bạn trai",C_K0);}}
  else if(mode==END){tintAmt=0;for(int i=0;i<256;i++)palTop[i]=palNow[i];topEnd();}
  else{drawWorld();hudTop();tint();if(mode==DLG)drawDlg();if(mode==HOUSE)topHouse();if(mode==RUNE)topRune();if(mode==QUIZ)topQuiz();if(mode==STIR)topStir();
    if(mode==TRANS)fadeAmt=transT<10?transT*16/10:(20-transT)*16/10;
    if(mode==NIGHT){fadeAmt=nightT<30?nightT*16/30:nightT<46?16:(64-nightT)*16/18;if(fadeAmt>16)fadeAmt=16;}}
  if(mode==PLAY&&(frame&7)==0)botDirty=1;
  if(botDirty){   /* phần máy chép màn dưới xong thì tự xóa cờ botDirty */
    if(mode==TITLE)menu(titleIt+!hasSave,hasSave?3:2,askNew?"Bấm lần nữa: chơi mới, xóa bài cũ":"Học trò núi Tản");else if(mode==NEWC)menu(newIt,2,"Bạn là ai?");
    else if(mode==HELP)botHelp();else if(mode==HOUSE)menu(houseIt,4,"Chọn nhà của bạn");else if(mode==RUNE)botRune();
    else if(mode==ASK)menu(askIt,2,"Ngủ một giấc tới sáng mai?");else if(mode==QUIZ)menu(quizCur->a,3,"Chọn câu trả lời");else if(mode==STIR)botStir();
    else if(mode==SHOP)botShop();else if(mode==GIFT)menu(giftIt,giftN+1,giftHead);else if(mode==BOOK)botBook();else if(mode==BREW)menu(brewIt,4,"Nấu món gì?");else if(mode==DONATE)menu(donIt,3,"Góp tiền giúp làng đắp đê?");else if(mode==END){paper();textc(128,80,"Bấm A để chơi tiếp",C_K1);}
    else botPlay();}
}
#ifdef HOST
#include "tan_test.h"
#endif
