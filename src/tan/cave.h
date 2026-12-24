/* Trường Mây - chương 2-5 (giai đoạn 4): bốn hang thử thách và các bước của từng chương.
   Mỗi chương: thầy Tùng gọi -> cô Vân dạy phép mới -> vào hang, giải đố, đặt lễ vật ở tượng linh vật -> về báo thầy.
   Đồ vật trong hang khai trong bảng nodes (tools/zones_tan.py vẽ hang bằng chữ): k = loại*16 + tham số.
   Trạng thái mỗi hang là 16 bit trong S.cv[hang]: mỗi đèn, cửa, tinh linh, dây leo, pha lê, chỗ kê đá, bãi cạn một bit; bit 15 là đã nhận dấu ấn.
   Tảng đá đẩy không lưu: vào hang là về chỗ cũ. */
#include "story2.h"
enum{CQ_CALL,CQ_RUNE,CQ_CAVE,CQ_REPORT};
enum{F2_MULCH=8};   /* S.fl2: bit 0..2 đã gặp anh Khải ở cửa hang chương 2, 3, 4; bit 3 vườn được đắp gốc giữ ẩm */
static void wake(void);static int housePts(int h);static void applySeason(void);
static int chap(void){return S.ch<2?2:S.ch;}   /* 2..5: chương đang chơi; 6: hết truyện */
static int chReady(void){return S.quest==Q_DONE&&chap()<=5&&S.cq==CQ_CALL&&(u8)(S.day-S.d2)>=2;}
static int caveOpen(int c){return S.quest==Q_DONE&&(chap()>c+2||(chap()==c+2&&S.cq>=CQ_CAVE));}
static int nseal(void){int n=0;for(int c=0;c<4;c++)n+=S.cv[c]>>15;return n;}
static int season(void){return (month()-1)/3;}
static const char*const seasonName[4]={"Mùa xuân","Mùa hạ","Mùa thu","Mùa đông"};
/* ------------------------------------------------------------ đồ vật trong hang */
enum{CN_LAMP=1,CN_PLATE,CN_DOOR,CN_SPIRIT,CN_VINE,CN_CRYSTAL,CN_SLOT,CN_SHOAL,CN_STONE,CN_ALTAR,CN_RESET,CN_SIGN};
typedef struct{u8 t,q,x,y,bit;}CObj;
enum{NCO=28,NCS=4};
static CObj co[NCO];static int nco,cvi=-1;
static struct{u8 on,x,y;}cs[NCS];
static u8 cov[ZMAXW*ZMAXH];   /* 1: ô bị chắn (cửa, tinh linh, pha lê, tảng đá); 2: ô đi qua được dù là khe hay nước (cầu dây leo, đá kê, đất đắp) */
#define CV S.cv[cvi]
static int cbit(const CObj*o){return o->bit<16&&(CV>>o->bit&1);}
static void cset(const CObj*o){if(o->bit<16)CV|=1<<o->bit;}
static CObj*cnode(int cx,int cy){for(int i=0;i<nco;i++){CObj*o=&co[i];if(o->y==cy&&(o->x==cx||(o->t==CN_ALTAR&&o->x+1==cx)))return o;}return 0;}
static int cstone(int cx,int cy){for(int i=0;i<NCS;i++)if(cs[i].on&&cs[i].x==cx&&cs[i].y==cy)return i;return -1;}
static int vlen(const CObj*o){return (o->q>>2)+1;}
static void caveStones(void){int n=0,filled=0;for(int i=0;i<nco;i++)if(co[i].t==CN_SLOT&&cbit(&co[i]))filled=1;
  for(int i=0;i<NCS;i++)cs[i].on=0;
  for(int i=0;i<NNODE&&n<NCS;i++){const Node*d=&nodes[i];if(d->z!=zone||d->k>>4!=CN_STONE)continue;if((d->k&15)&&filled)continue;cs[n].on=1;cs[n].x=d->x;cs[n].y=d->y;n++;}}
/* cửa nhóm g mở khi mọi đèn nhóm g đã sáng và mọi bệ đá nhóm g có tảng đá đè lên. Mở rồi thì mở luôn */
static int groupHasPlate(int g){for(int i=0;i<nco;i++)if(co[i].t==CN_PLATE&&co[i].q==g)return 1;return 0;}
static int caveDoors(void){int opened=0;
  for(int i=0;i<nco;i++){CObj*d=&co[i];if(d->t!=CN_DOOR||cbit(d))continue;int ok=1,n=0;
    for(int j=0;j<nco;j++){CObj*o=&co[j];if(o->q!=d->q)continue;if(o->t==CN_LAMP){n++;if(!cbit(o))ok=0;}if(o->t==CN_PLATE){n++;if(cstone(o->x,o->y)<0)ok=0;}}
    if(ok&&n){cset(d);opened=1;}}
  return opened;}
static void caveRefresh(void){for(int i=0;i<MAPW*MAPH;i++)cov[i]=0;
  for(int i=0;i<nco;i++){CObj*o=&co[i];int at=o->y*MAPW+o->x;
    switch(o->t){
    case CN_DOOR:case CN_SPIRIT:case CN_CRYSTAL:if(!cbit(o))cov[at]=1;break;
    case CN_SLOT:case CN_SHOAL:if(cbit(o))cov[at]=2;break;
    case CN_VINE:if(cbit(o))for(int k=0;k<vlen(o);k++)cov[(o->y+DY[o->q&3]*k)*MAPW+o->x+DX[o->q&3]*k]=2;break;}}
  for(int i=0;i<NCS;i++)if(cs[i].on)cov[cs[i].y*MAPW+cs[i].x]=1;}
static void caveEnter(void){nco=0;int b=0;
  for(int i=0;i<NNODE&&nco<NCO;i++){const Node*d=&nodes[i];int t=d->k>>4;if(d->z!=zone||t==CN_STONE)continue;
    int st=t==CN_LAMP||t==CN_DOOR||t==CN_SPIRIT||t==CN_VINE||t==CN_CRYSTAL||t==CN_SLOT||t==CN_SHOAL;
    co[nco++]=(CObj){t,d->k&15,d->x,d->y,st?b++:255};}
#ifdef HOST
  assert(b<=15);
#endif
  caveStones();caveRefresh();}
/* tinh linh năm hành (0 Thủy, 1 Hỏa, 2 Mộc, 3 Kim, 4 Thổ) và phép dỗ được: đất, mưa, chuông, nắng, mầm */
static const u8 elSpell[5]={5,0,4,1,3};
static const s16 elSp[5][2]={{SP_TLNUOC0,SP_TLNUOC1},{SP_DOM0,SP_DOM1},{SP_TLMOC0,SP_TLMOC1},{SP_TLKIM0,SP_TLKIM1},{SP_TLTHO0,SP_TLTHO1}};
static const s16 elSpN[5][2]={{SP_TLNUOCN0,SP_TLNUOCN1},{SP_DOMN0,SP_DOMN1},{SP_TLMOCN0,SP_TLMOCN1},{SP_TLKIMN0,SP_TLKIMN1},{SP_TLTHON0,SP_TLTHON1}};
/* phép cur trúng đồ vật o. Trả 1 nếu đồ vật có phản ứng (kể cả chỉ nhắc) */
static int caveCast1(CObj*o){
  if(!o||cbit(o))return o&&o->t==CN_LAMP?(say_("Ngọn đèn này sáng rồi."),1):0;
  switch(o->t){
  case CN_LAMP:if(cur!=1){say_("Đèn đá không sáng. Muốn thắp đèn phải gọi nắng.");return 1;}
    cset(o);if(caveDoors()){say_("Đèn sáng đủ rồi. Cửa đá ì ầm mở ra!");sfx(SFX_WIN);}else say_("Đèn đá sáng lên!");return 1;
  case CN_SPIRIT:if(cur!=elSpell[o->q]){say_(elWrong[o->q]);return 1;}
    cset(o);pts(5);sfx(SFX_WIN);dialog(elName[o->q],elCalm[o->q],A_NONE);return 1;
  case CN_VINE:if(cur!=3){say_("Hạt mầm vẫn ngủ. Phải gọi mầm nó mới dậy.");return 1;}
    cset(o);pts(3);sfx(SFX_PLANT);say_("Hạt mầm nứt vỏ. Dây leo vươn dài thành cây cầu xanh!");return 1;
  case CN_CRYSTAL:if(cur!=4){say_("Đá pha lê trơ trơ. Tiếng chuông ngân mới làm nó vỡ.");return 1;}
    cset(o);pts(3);say_("Coong! Đá pha lê rung lên rồi vỡ tan thành bụi sáng.");return 1;
  case CN_SHOAL:if(cur!=5){say_("Bãi cạn vẫn ngập nước. Phải đắp đất lên.");return 1;}
    cset(o);pts(3);sfx(SFX_HOE);say_("Đất dồn lại thành lối đi qua bãi cạn.");return 1;
  case CN_SLOT:if(cur!=5)return 0;say_("Chỗ này sâu hơn bãi cạn, đất trôi mất. Phải đẩy tảng đá xuống.");return 1;}
  return 0;}
static int caveCast(int cx,int cy,int cx2,int cy2){CObj*a=cnode(cx,cy),*b=cnode(cx2,cy2);
  if(caveCast1(a)){if(cur==5&&a->t==CN_SHOAL&&b&&b->t==CN_SHOAL)cset(b);caveRefresh();return 1;}
  if(tileCh(cx,cy)!='h'&&cstone(cx,cy)<0&&caveCast1(b)){caveRefresh();return 1;}   /* phép bay xa được hai ô, nhưng không xuyên vách đá */
  return 0;}
/* đẩy tảng đá i theo hướng d: lăn trên nền hang, đè lên bệ đá, hoặc rơi xuống chỗ nước nông thành đá kê */
static void cavePush(int i,int d){int nx=cs[i].x+DX[d],ny=cs[i].y+DY[d];CObj*o=cnode(nx,ny);
  if(cstone(nx,ny)>=0){sfx(SFX_BAD);return;}
  if(o&&o->t==CN_SLOT&&!cbit(o)){cset(o);cs[i].on=0;pts(3);sfx(SFX_SPLASH);caveRefresh();say_("Tõm! Tảng đá nằm im dưới nước, thành chỗ kê chân.");return;}
  if(tileCh(nx,ny)!='e'||Z->sol[ny*MAPW+nx]||(o&&o->t!=CN_PLATE)){sfx(SFX_BAD);return;}
  cs[i].x=nx;cs[i].y=ny;sfx(SFX_HOE);
  if(caveDoors()){sfx(SFX_WIN);say_("Bệ đá lún xuống. Cửa đá ì ầm mở ra!");}
  else if(o)say_("Bệ đá lún xuống. Còn một bệ nữa cần tảng đá.");
  caveRefresh();}
/* chạm vào tinh linh đang nghịch ở ô (fx,fy): mất sức */
static CObj*caveSpirit(int fx,int fy){CObj*o=cnode(fx,fy);return o&&o->t==CN_SPIRIT&&!cbit(o)?o:0;}
/* ------------------------------------------------------------ lễ vật, dấu ấn, đoạn kết */
static const u8 altItem[3]={I_HOADEN,I_COM,I_SAM},altNeed[3]={2,2,1};
static void finale(void){npc[N_KHAI].dir=2;dialog(npcName[N_KHAI],T_FIN_KHAI,A_FIN1);}
static void altar(void){int c=cvi;
  if(CV>>15){dialog(altName[c],altAgain[c],A_NONE);return;}
  if(c==3){finale();return;}
  if(*itp(altItem[c])<altNeed[c]){dialog(altName[c],altWant[c],A_NONE);return;}
  *itp(altItem[c])-=altNeed[c];CV|=1<<15;S.cq=CQ_REPORT;pts(15);placeNpcs();sfx(SFX_WIN);dialog(altName[c],altTalk[c],A_NONE);}
static int caveAct(int cx,int cy){
  if(cstone(cx,cy)>=0){dialog("Tảng đá",T_C_STONE,A_NONE);return 1;}
  if(zone==Z_HLONG&&cx==(SPOT_NGOC_X>>4)&&cy==(SPOT_NGOC_Y>>4)){altar();return 1;}
  CObj*o=cnode(cx,cy);if(o&&cbit(o)&&o->t!=CN_SPIRIT)o=0;   /* cửa đã mở, cầu đã mọc...: coi như ô trống */
  if(!o){o=caveSpirit(cx+DX[dir],cy+DY[dir]);if(!o)return 0;}
  switch(o->t){
  case CN_LAMP:if(cbit(o))return 0;dialog("Đèn đá",T_C_LAMP,A_NONE);return 1;
  case CN_PLATE:dialog("Bệ đá",T_C_PLATE,A_NONE);return 1;
  case CN_DOOR:if(cbit(o))return 0;dialog("Cửa đá",groupHasPlate(o->q)?T_C_DOORP:T_C_DOORL,A_NONE);return 1;
  case CN_SPIRIT:dialog(elName[o->q],cbit(o)?elFriend[o->q]:elSee[o->q],A_NONE);return 1;
  case CN_VINE:if(cbit(o))return 0;dialog("Hạt mầm",T_C_SEED,A_NONE);return 1;
  case CN_CRYSTAL:if(cbit(o))return 0;dialog("Đá pha lê",T_C_CRYSTAL,A_NONE);return 1;
  case CN_SLOT:if(cbit(o))return 0;dialog("Chỗ nước nông",T_C_SLOT,A_NONE);return 1;
  case CN_SHOAL:if(cbit(o))return 0;dialog("Bãi cạn",T_C_SHOAL,A_NONE);return 1;
  case CN_RESET:dialog("Bia đá",T_C_RESET,A_RESET);return 1;
  case CN_SIGN:dialog("Biển gỗ",T_SIGN[cvi][o->q],A_NONE);return 1;
  case CN_ALTAR:altar();return 1;}
  return 0;}
/* ------------------------------------------------------------ các bước của chương */
/* tấm bìa mở chương, hết chương: dùng màn END */
static const char*cardA="",*cardB="",*cardC="",*cardToast;static int cardPts,cardFest;static char cardBuf[200];
static void card(const char*a,const char*b,const char*c,int showPts,const char*toastAfter){cardA=a;cardB=b;cardC=c;cardPts=showPts;cardToast=toastAfter;cardFest=0;mode=END;endT=0;}
static void ripenAll(void){for(int i=0;i<NP;i++){Plot*q=&S.p[i];if(q->st&&q->age<cropNeed[q->st-1])q->age=cropNeed[q->st-1];q->wet=q->sun=0;}}
static const u8 chDay[4]={28,58,88,108};   /* ngày đầu mùa hạ, thu, đông và mồng 1 tháng Chạp (mỗi năm 120 ngày chơi) */
/* thầy Tùng gọi xong: nếu lịch chưa tới mùa của chương thì thời gian trôi tới đầu mùa, bạn nhỏ thức dậy ở nhà sàn */
static void chapStart(void){int c=chap()-2,td=S.day%120,jump=td<chDay[c];
  S.cq=c==3?CQ_CAVE:CQ_RUNE;
  if(jump){S.day+=chDay[c]-td;ripenAll();lifeMorning();S.energy=EMAX;wake();}
  placeNpcs();card(T_CARD1[c],T_CARD2[c],jump?T_CARD3[c]:T_CARD_NOJUMP,0,c==3?"Giếng mây ở góc đông bắc sân trường.":"Cô Vân đang đợi ở giảng đường.");save();}
static void chapRuneDone(void){int c=chap()-2,gio=c==1&&!(S.spells&4);if(gio&&!S.les[SJ_BUA])S.les[SJ_BUA]=1;   /* được tặng kèm Gọi gió thì coi như xong bài Bùa chú đầu */
  S.spells|=1<<(3+c);if(gio)S.spells|=4;cur=3+c;pts(10);S.cq=CQ_CAVE;sfx(SFX_WIN);
  if(c==0)give(I_HATDEN,3);if(c==2)give(I_HATSAM,2);
  sbeg();sadd(T_VAN_CHDONE[c]);if(gio){sadd("|");sadd(T_VAN_GIO);}dialog(npcName[N_VAN],sb,A_NONE);}
static void chapEnd(void){int c=chap()-2;S.money+=30;pts(20);S.ch=c+3;S.cq=CQ_CALL;S.d2=S.day;placeNpcs();
  static const char*const t[3]={T_ENDCH1,T_ENDCH2,T_ENDCH3};card(t[c],T_ENDSUB[c],T_ENDTXT[c],1,"Thầy Tùng thưởng 30 đồng. Vài hôm nữa thầy sẽ gọi.");save();}
/* hết truyện: về làng ăn Tết, rồi sang năm mới ở trường */
static void storyEnd(void){pts(50);S.money+=50;S.ch=6;S.cq=CQ_CALL;S.day=(S.day/120+1)*120;if(S.day>=240)S.day-=120;S.d2=S.day;
  ripenAll();lifeMorning();S.energy=EMAX;wake();
  int r=1;for(int h=0;h<4;h++)if(h!=S.house&&housePts(h)>S.pts)r++;
  sbeg();sadd("Năm mới! Nhà ");sadd(houseName[S.house]);if(r==1)sadd(" nhiều điểm nhất, được giữ cờ của trường!");else{sadd(" đứng thứ ");snum(r);sadd(". Sang năm cố lên nhé!");}
  cpy(cardBuf,sb,sl+1);card(T_FINAL1,T_FINAL2,T_FINAL3,1,cardBuf);cardFest=1;save();}
/* nói chuyện theo bước truyện. Trả 0 thì để lifeTalk lo (lớp học, truyện kể, quà) */
static int storyTalk(int i){int c=chap()-2;const char*nm=npcName[i];
  if(S.quest!=Q_DONE)return 0;
  if(i==N_KHAI&&zone==Z_HLONG){if(S.cq==CQ_CAVE&&c==3)finale();else dialog(nm,T_KHAI_FIN,A_NONE);return 1;}
  if(c>3){if((i==N_KHAI||i==N_TUNG)&&!(S.talked>>pid[i]&1)){greet(pid[i]);dialog(nm,i==N_KHAI?T_KHAI_AFTER:T_TUNG_AFTER,A_NONE);return 1;}return 0;}   /* hết truyện: câu chào đầu ngày, rồi như mọi người */
  if(i==N_TUNG){
    if(S.cq==CQ_CALL){if(!chReady()){if(!(S.talked>>pid[i]&1))return 0;dialog(nm,T_TUNG_REST2,A_NONE);return 1;}greet(pid[i]);S.ch=c+2;sfx(SFX_WIN);dialog(nm,T_CALL[c],A_CHAP);return 1;}
    if(S.cq==CQ_REPORT){greet(pid[i]);sfx(SFX_WIN);dialog(nm,c==3?T_TUNG_FIN:T_TUNG_CHEND[c],c==3?A_FINAL:A_CHEND);return 1;}
    if(S.cq==CQ_CAVE&&(S.talked>>pid[i]&1)){dialog(nm,T_TUNG_CHWAIT[c],A_NONE);return 1;}
    return 0;}
  if(i==N_VAN&&c<3){
    if(S.cq==CQ_RUNE){greet(pid[i]);dialog(nm,T_VAN_CH[c],A_CRUNE);return 1;}
    if(S.cq==CQ_CAVE&&(S.talked>>pid[i]&1)&&!(lessonOpen()&&sjNpc[sjToday()]==i)){dialog(nm,T_VAN_CHWAIT,A_NONE);return 1;}}
  if(i==N_KHAI&&S.cq==CQ_REPORT&&c<3){dialog(nm,T_KHAI_CHWAIT[c],A_NONE);return 1;}
  return 0;}
/* lối vào các hang, đỉnh núi */
static int caveShut(const Warp*w){
  if(w->to==Z_DINH&&S.quest<Q_DONE){dialog("Lối lên đỉnh núi","Lối mòn dốc lắm, mây che kín. Thầy Tùng dặn: học trò mới chưa được lên.",A_NONE);return 1;}
  if(w->to==Z_HPHUONG&&!caveOpen(0)){dialog("Hang Phượng",T_SHUT_PHUONG,A_NONE);return 1;}
  if(w->to==Z_HLAN){if(!caveOpen(1)){dialog("Hang Lân",T_SHUT_LAN,A_NONE);return 1;}if(!fogOff){dialog("Hang Lân",T_FOG_LAN,A_NONE);return 1;}}
  if(w->to==Z_HQUY&&!caveOpen(2)){dialog("Hang Quy",T_SHUT_QUY,A_NONE);return 1;}
  return 0;}
static const Warp wellW={0,0,0,0,Z_HLONG,11,23,1};
/* ------------------------------------------------------------ vẽ đồ vật trong hang */
static void push(int sp,int x,int y,int fl,int sy);static void spark(int x,int y,int ph);
static void caveDraw(void){
  for(int i=0;i<nco;i++){CObj*o=&co[i];int X=o->x*16,Y=o->y*16,on=cbit(o);
    switch(o->t){
    case CN_LAMP:push(on?SP_LANTERN:SP_LANTERN0,X+8,Y+14,0,Y+14);break;
    case CN_PLATE:spr(cstone(o->x,o->y)>=0?SP_BEDA1:SP_BEDA0,X-camx,Y-camy,0);break;
    case CN_DOOR:if(!on)push(SP_CUADA,X+8,Y+14,0,Y+14);break;
    case CN_SPIRIT:{int f=frame+i*13;
      if(on)push(elSpN[o->q][f>>4&1],X+24,Y+11-(f>>4&1),0,Y+11);
      else push(elSp[o->q][f>>3&1],X+8+((f>>3)%4==1?2:(f>>3)%4==3?-2:0),Y+12-((f>>2)%6<3?(f>>2)%3*2:0),0,Y+12);}break;
    case CN_VINE:if(on)for(int k=0;k<vlen(o);k++)spr((o->q&3)<2?SP_DAYLEOV:SP_DAYLEOH,X+DX[o->q&3]*k*16-camx,Y+DY[o->q&3]*k*16-camy,0);
      else spr(SP_MAMNON,X-camx,Y-camy,0);break;
    case CN_CRYSTAL:if(!on)push(SP_PHALE,X+8,Y+14,0,Y+14);break;
    case CN_SLOT:spr(on?SP_DAKE:SP_CHODA,X-camx,Y-camy,0);break;
    case CN_SHOAL:spr(on?SP_DATDAP:SP_BAICAN,X-camx,Y-camy,0);break;}}
  for(int i=0;i<NCS;i++)if(cs[i].on)push(SP_DA,cs[i].x*16+8,cs[i].y*16+15,0,cs[i].y*16+15);
  if(zone==Z_HLONG)push(SP_NGOCNUOC,SPOT_NGOC_X,SPOT_NGOC_Y-13-(frame>>4&1),0,SPOT_NGOC_Y+1);}
/* lấp lánh: hạt mầm chưa mọc, tượng đã nhận lễ vật hoặc đang chờ */
static void caveSparks(void){
  for(int i=0;i<nco;i++){CObj*o=&co[i];int X=o->x*16-camx,Y=o->y*16-camy;
    if(o->t==CN_VINE&&!cbit(o))spark(X+8,Y+2,i);
    if(o->t==CN_ALTAR){if(CV>>15){spark(X+6,Y-18,1);spark(X+26,Y-10,4);spark(X+16,Y-26,7);}else if(S.cq==CQ_CAVE)spark(X+16,Y-22,2);}}
  if(zone==Z_HLONG){spark(SPOT_NGOC_X-camx-7,SPOT_NGOC_Y-camy-24,3);spark(SPOT_NGOC_X-camx+8,SPOT_NGOC_Y-camy-16,6);}}
