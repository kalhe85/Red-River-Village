/* Bot chơi hết cốt truyện để đo độ dài game. gcc như test.sh, thay host.c bằng pace.c
   Phần 1: chương mở đầu (tới khi sửa xong đình). Phần 2: chơi trọn năm đầu, làm việc làng như người chơi thật. */
#define HOST
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#define main unused_main
#include "game.c"
#undef main
static int fishSold,cropSold,caught,fishOn=1;static int planted[NC];static long fr0;static int farmOn,animSold;
static void mins(const char*s){printf("  ngay %2d %02d:%02d  %-26s tien %4d thoc %2d | %.0f phut\n",S.day+1,tmin/60,tmin%60,s,S.money,S.item[RICE],frame/30./60);}
static int keepFor(int it){int k=vcur(),h=farmOn&&it==RICE&&S.hlv<3&&!S.hb?hRice[S.hlv]:0;if(k<0)return h;const VTask*v=&VT[k];
  if(v->type==VG_GIVE&&v->a==it)return v->need; if(v->type==VG_RELEASE&&v->a==it)return 1; return h;}
static void toPlot(int i){int g=i<NG,x=g?G0X+i%GW:P0X+(i-NG)%PW,y=g?G0Y+i/GW:P0Y+(i-NG)/PW;travel(Z_FARM,x,y+1);face(1);}
static void need(int c){if(S.energy<c)for(sel=0;sel<NI;sel++)while(S.energy<c&&S.item[sel]>keepFor(sel)&&sel!=DO&&sel!=RICE)eat();mode=PLAY;}
static void water_(void){for(int i=0;i<NG;i++)if(S.p[i].st==2&&!S.p[i].wet&&S.p[i].age<crop[S.p[i].crop].days){if(!S.water){travel(Z_FARM,10,9);face(3);tool=1;act();}need(1);toPlot(i);tool=1;act();if(mode!=PLAY)return;}}
static void reap(void){for(int i=0;i<NP;i++)if(S.p[i].st==2&&S.p[i].age>=crop[S.p[i].crop].days){toPlot(i);act();}}
static void sow(int c,int n){for(int i=c==RICE?NG:0;i<(c==RICE?NP:NG)&&n&&S.seed[c]&&inseason(c);i++)if(S.p[i].st<2&&S.energy>8){toPlot(i);if(!S.p[i].st){tool=0;act();}tool=3+c;act();n--;}}
static void chief(void){int q=S.quest;toChief();P(K_A);if(mode==DLG)skip();if(S.quest!=q)mins(qtext[q]);}
static void fish_(int until){travel(Z_FARM,14,13);face(0);tool=2;while(S.energy>=4&&tmin<until&&mode==PLAY&&fishToday<FISHMAX){P(K_A);int n=0,b=fishc();while(mode==FISH&&n++<3000){if(fishSt<2){if(fishSt==1)F(0,9),P(K_A);else F(0,1);}else{int f=(fishPos>>4)+5,bb=(barPos>>4)+15+barV/2;F(f<bb?K_A:0,1);}}caught+=fishc()>b;}}
static int srow(int c){u16 o[64];int n=sellList(o);for(int r=0;r<n;r++)if(o[r]==c)return r;return 0;}
static int brow(int b){u16 o[64];int n=buyList(o);for(int r=0;r<n;r++)if(o[r]==b)return r;return 0;}
static void buySeed(int b,int upto,int reserve){while(inseason(b)&&S.seed[b]<upto&&S.money>=itscost(b)+reserve){sel=brow(b);int m=S.money;buysell(1);if(S.money==m)break;}}
/* bot chọn cây lời nhất còn kịp lớn trong vụ: cây mọc lại tính theo số lứa hái được */
static int bestCrop(void){int best=-1;long bv=-1;for(int c=1;c<NC;c++){if(!inseason(c))continue;int D=0;for(int d=dayi;d<120&&crop[c].season>>(d/10+1)&1;d++)D++;if(D<crop[c].days)continue;
    long n=crop[c].regrow?1+(D-crop[c].days)/crop[c].regrow:D/crop[c].days;long v=(n*crop[c].yield*crop[c].sell-(crop[c].regrow?1:n)*crop[c].cost)*100/D;if(v>bv)bv=v,best=c;}return best;}
static void sell(int keepFish){if(market())travel(SPOT_STALL1_Z,36,27);else travel(SPOT_BACA_Z,SPOT_BACA_X>>4,((SPOT_BACA_Y-2)>>4)+1);face(1);P(K_A);if(mode==DLG)skip();if(mode!=SHOP){printf("ban hut %d %d\n",px,py);return;}
  shopTab=1;for(int it=0;it<NI;it++){int keep=it==DO&&S.quest<=2?4:it==RICE&&S.quest<=4?12:0;if(S.quest>=6){keep=keepFor(it);if(it==RICE&&keep<12)keep=12;}while(S.item[it]>keep&&!(it>=NC&&it!=CHEP&&fishc()<=keepFish)){sel=srow(it);int m=S.money;buysell(1);if(S.money==m)break;if(it<NC)cropSold+=S.money-m;else fishSold+=S.money-m;}}F(0,30);
  if(farmOn){int m=S.money;shopTab=1;for(sel=0;sel<shopRows();sel++){int c=sellAt(sel);if(c==300)while(S.pan[P_TRUNG]>4)buysell(1);if(c==301)while(S.pan[P_TRUNGVIT])buysell(1);if(c==302)while(grownPigs())buysell(1);if(c==100+P_RUOU||c==100+P_MANG||c==100+P_CO)while(S.pan[c-100])buysell(1);}animSold+=S.money-m;
    shopTab=0;for(sel=0;sel<shopRows();sel++){int b=buyAt(sel);if(b>=200){int k=b-200;while(S.pen>>k&1&&S.na[k]<amax[k]&&S.money>=aprice[k]+600)buysell(1);}if(b==100+P_CAM)while(S.pan[P_CAM]<99&&S.money>300)buysell(1);}}
  shopTab=0;if(S.quest<6){int b=month<4?DO:month==4?NGO:RAU;int free_=0;for(int i=0;i<NG;i++)free_+=S.p[i].st<2;buySeed(b,free_,0);}
  else{int free_=0,fr=0;for(int i=0;i<NG;i++)free_+=S.p[i].st<2;for(int i=NG;i<NP;i++)fr+=S.p[i].st<2;
    {int b=bestCrop();if(b>=0){buySeed(b,free_,250);if(planted[b]++==0)printf("  ngay %2d trong lan dau: %s\n",S.day+1,crop[b].prod);}}
    buySeed(RICE,fr<20?fr:20,250);}P(K_B);mode=PLAY;}
static void talkTo(int i){for(int t=0;t<8&&mode==PLAY;t++){   /* đứng dưới, trái, phải, trên người cần gặp */
    int s=t&3,x=npc[i].x>>4,y=(npc[i].y-2)>>4;if(i==N_CHIEF&&!s)toChief();else if(i==N_BACA&&!s){travel(SPOT_BACA_Z,SPOT_BACA_X>>4,((SPOT_BACA_Y-2)>>4)+1);face(1);}
    else{static const s8 ox[4]={0,-1,1,0},oy[4]={1,0,0,-1},fd[4]={1,3,2,0};travel(npc[i].z,x+ox[s],y+oy[s]);face(fd[s]);}P(K_A);}
  if(mode==DLG)skip();if(mode==SHOP)P(K_B);mode=PLAY;}
static int vcount;
static void vcheck(void){if(S.vdone>vcount){vcount=S.vdone;mins(VT[S.vq-1].title);}}  /* in ra mỗi việc làng vừa xong */
static void village(void){int k=vcur();if(k<0||mode!=PLAY)return;const VTask*v=&VT[k];
  if(!S.vst)talkTo(v->who);
  if(vcur()==k&&S.vst){
    if(v->type==VG_DIKE&&!dikeToday&&S.vprog<v->need){need(15);travel(Z_DIKE,20,13);face(1);tool=0;act();}
    if(v->type==VG_GRAVE)for(int j=0;j<3&&S.vprog<v->need&&mode==PLAY;j++){need(3);travel(Z_NGHIA,22,11);face(1);tool=0;act();if(mode==DLG)skip(),mode=PLAY;}
    if(v->type==VG_RELEASE&&S.item[v->a]){travel(Z_FARM,14,13);face(0);tool=1;act();if(mode==DLG)skip();}
    if(v->type==VG_NIGHT&&dayi==v->e){while(tmin<1090&&mode==PLAY)F(0,30);talkTo(v->who);}
    else if(v->type!=VG_RELEASE&&vready(k))talkTo(v->who);}
  if(vcur()==k&&S.vst&&v->type==VG_PLANT&&v->a!=RICE&&inseason(v->a)){int fr=0;for(int i=0;i<NG;i++)fr+=S.p[i].st<2;   /* vườn đầy thì nhổ bớt */
    for(int i=0;i<NG&&fr+vplanted(v->a)<v->need;i++)if(S.p[i].st==2&&S.p[i].crop!=v->a){toPlot(i);tool=0;P(K_A);P(K_A);F(0,12);fr++;}}
}
/* thăm dân làng một khu mỗi ngày (xoay vòng 4 khu), trò chuyện, biếu món họ thích nếu có dư */
static int friendsOn;
static void friends(void){static const u8 zs[4]={Z_VILLAGE,Z_DIKE,Z_FIELD,Z_PAGODA};int z=zs[S.day%4];
  for(int i=0;i<NPPL&&mode==PLAY;i++){if(npc[i].z!=z||tmin>1150)continue;if(!near(i))continue;int fl=S.fl[i];P(K_A);if(mode==DLG)skip();if(mode==SHOP)P(K_B);mode=PLAY;
    if(S.fl[i]>fl)mins(ppl[i].st[fl].title);
    int best=-1,bv=0;for(int it=0;it<NI;it++)if(S.item[it]>keepFor(it)+(it==RICE&&S.quest<6?12:0)){int v=ppl[i].mlove>>it&1?2:ppl[i].mlike>>it&1?1:0;if(v>bv)bv=v,best=it;}
    if(best>=0&&!gifted[i]){P(K_X);sel=best;P(K_A);if(mode==DLG)skip();mode=PLAY;}}}
/* ngày lễ: mua đồ bếp (đi tới quán, trừ tiền như mua thật), về bếp nấu một món cúng đã học, rồi cúng ở bàn thờ */
static int cungN;
static void cung(void){int f=festToday();if(f<0||S.fcung>>f&1||mode!=PLAY)return;
  for(int d=0;d<ND;d++){if(!(festDish[f]>>d&1)||!dknown(d))continue;int ok=1,cost=0;
    for(int k=0;k<4&&dish[d].ing[k][1];k++){int c=dish[d].ing[k][0],m=dish[d].ing[k][1]-ihave(c);if(m<=0)continue;if(c<NI)ok=0;else cost+=m*pan[c-NI].cost;}
    if(!ok||S.money<cost+100)continue;
    if(cost){travel(SPOT_BACA_Z,SPOT_BACA_X>>4,((SPOT_BACA_Y-2)>>4)+1);S.money-=cost;for(int k=0;k<4&&dish[d].ing[k][1];k++){int c=dish[d].ing[k][0];if(c>=NI&&S.pan[c-NI]<dish[d].ing[k][1])S.pan[c-NI]=dish[d].ing[k][1];}}
    travel(Z_INSIDE,1,5);face(1);P(K_A);sel=d;P(K_A);P(K_B);mode=PLAY;travel(Z_INSIDE,7,5);face(1);P(K_A);if(mode==DLG)skip();mode=PLAY;
    if(S.fcung>>f&1){cungN++;sbeg();sadd("Cúng ");sadd(fest[f].n);mins(sb);}return;}}
/* gà vịt lợn: sửa chuồng khi dư tiền, nhặt trứng, cho ăn, vuốt ve từng con */

static void animals(void){if(!farmOn||S.quest<6||mode!=PLAY||tmin>1150)return;static const u8 st[3][2]={{24,6},{14,23},{33,16}},tr[3][3]={{27,7,3},{14,24,2},{35,18,3}};
  for(int k=0;k<3&&mode==PLAY;k++){
    if(!(S.pen>>k&1)){if(S.money>=pcost[k]+800){travel(Z_FARM,st[k][0],st[k][1]);face(1);P(K_A);skip();P(K_A);skip();mode=PLAY;if(S.pen>>k&1)mins(penName[k]);}continue;}
    if(k<2&&S.egg[k]){travel(Z_FARM,st[k][0],st[k][1]);face(1);P(K_A);}
    if(S.na[k]&&!fed[k]){travel(Z_FARM,tr[k][0],tr[k][1]);face(tr[k][2]);P(K_A);}
    for(int j=0;j<nan&&mode==PLAY;j++)if(an[j].k==k&&!(petted[k]>>an[j].i&1)){int x=an[j].x>>4,y=(an[j].y-2)>>4;travel(Z_FARM,x,y+1);face(1);P(K_A);}}
  mode=PLAY;}
/* làm nhà: dư tiền và thóc thì nhờ bác Thiết (lần đầu nghe giá, lần sau trả tiền) */
/* thắp hương cho bà ngày mồng một, ngày rằm; giàu thì lên phố mua đồ nghề */
static int memN,toolN;
static void spirit(void){if(mode!=PLAY||!(ngay==1||ngay==15)||S.bamem>>(month-1)&1||tmin>1000)return;travel(Z_NGHIA,22,11);face(1);for(int j=0;j<2&&!(S.bamem>>(month-1)&1);j++){P(K_A);if(mode==DLG)skip();mode=PLAY;}if(S.bamem>>(month-1)&1){memN++;mins(bamem[month-1].title);}}
static void tools(void){if(mode!=PLAY||tmin>1000)return;for(int k=0;k<3;k++)if(S.tlv[k]<2&&S.money>=tlCost[S.tlv[k]]+4000){travel(Z_TOWN,12,14);face(2);P(K_A);if(mode==DLG)skip();if(mode!=SHOP){mode=PLAY;return;}
    F(0,AGUARD);sel=k;P(K_A);P(K_B);mode=PLAY;toolN++;mins(tlName[k][S.tlv[k]]);return;}}
static void house(void){if(!farmOn||mode!=PLAY||!houseCan()||S.money<hMoney[S.hlv]+600||tmin>1100)return;
  for(int t=0;t<3&&!S.hb&&mode==PLAY;t++){if(!near(N_THIET))return;P(K_A);if(mode==DLG)skip();if(mode==SHOP)P(K_B);mode=PLAY;}
  if(S.hb){sbeg();sadd("Lam nha len cap ");snum(S.hlv+2);mins(sb);}}
/* tre, rượu: mua rìu liềm ở lò rèn, chặt tre trong vườn để làm nhà, nấu rượu gạo đem bán */
static int treN,ruouN;
static void nature_(void){if(!farmOn||mode!=PLAY||S.quest<6||tmin>1050)return;
  if((S.gear&3)!=3&&S.money>=900&&!houseCan()){if(!near(N_THIET))return;P(K_A);if(mode==DLG)skip();if(mode==SHOP&&shopMkt==4){for(sel=0;sel<2;sel++)buysell(1);mins("Mua liem, riu");}if(mode==DLG)skip();mode=PLAY;}
  if(S.gear&G_RIU&&S.hlv<3)for(int i=0;i<NNODE;i++)if(nodes[i].z==Z_FARM&&nodes[i].k==K_TRE&&treStage(i)>=2&&S.pan[P_TRE]<hTre[S.hlv]+4){
    below(Z_FARM,nodes[i].x,nodes[i].y);for(int t=0;t<4&&treStage(i)>=2&&S.energy>=12;t++)act();if(mode==DLG)skip();mode=PLAY;}
  if(S.brew[0]==1){below(Z_FARM,8,10);act();ruouN+=2;}
  if(!S.brew[0]&&S.pan[P_CUI]>=2&&S.item[RICE]>=keepFor(RICE)+16&&S.energy>=12){below(Z_FARM,8,10);act();if(mode==DLG)skip();mode=PLAY;}
  if(S.pan[P_TRE]>treN)treN=S.pan[P_TRE];}
static void bed(void){if(mode==DLG)skip();if(mode!=PLAY&&mode!=NIGHT)mode=PLAY;if(mode==PLAY){travel(Z_INSIDE,13,5);face(1);P(K_A);}F(0,70);if(mode!=PLAY)mode=PLAY;}
static void run(int seed,int fishing,int year){fishOn=fishing;vcount=0;cungN=0;memN=toolN=0;animSold=0;frame=0;caught=fishSold=cropSold=0;memset(planted,0,sizeof planted);game_init(seed);F(0,2);P(K_A);if(mode==NEWC)P(K_START);F(0,2);skip();chief();sow(DO,6);sow(KHOAI,4);sow(RICE,6);water_();
  for(int d=0;year?S.day<120:d<130&&S.quest<6;d++){if(d>200)break;
    if(d){reap();water_();}
    if(mode==PLAY)chief();vcheck();if(mode==PLAY)village();vcheck();if(mode==PLAY){if(year)for(int c=1;c<NC;c++)sow(c,24);else{sow(DO,9);sow(RAU,24);sow(NGO,24);}sow(RICE,12);water_();}
    if(mode==PLAY&&friendsOn)friends();
    if(year)cung();
    if(year)animals();
    if(year)nature_();
    if(year)house();
    if(year&&farmOn){spirit();tools();}
    if(year){static int lv[NSK];if(!S.day&&tmin<400)for(int k=0;k<NSK;k++)lv[k]=0;for(int k=0;k<NSK;k++)if(sklv(k)>lv[k]){lv[k]=sklv(k);sbeg();sadd(skName[k]);sadd(" cap ");snum(lv[k]);mins(sb);}}
    if(mode==PLAY&&(fishOn||S.quest==3))fish_(1080);
    if(mode==PLAY&&(market()||S.day%3==0))sell(S.quest<=3?2:0);
    if(mode==PLAY)chief();vcheck();if(mode==PLAY)village();vcheck();if(year&&S.day%10==9)mins("het thang");bed();}
  mins("KET THUC");{int k=0;for(int i=0;i<NFISH;i++)k+=S.fcaught>>i&1;int t=0;for(int c=0;c<NC;c++)t+=planted[c]>0;printf("  loai ca da cau %d/%d, loai cay bot tu chon %d\n",k,NFISH,t);}if(year)printf("  viec lang xong %d/%d, cung %d/%d ngay le, nho ba %d/12, do nghe %d/6\n",vcount,NV,cungN,NFEST,memN,toolN);if(farmOn)printf("  tre: co riu %d, ruou nau %d chai, tre con %d\n",S.gear>>1&1,ruouN,S.pan[P_TRE]);printf("  chuong %d, ga %d vit %d lon %d, ban trung va lon %dd, nha cap %d (thoc %d), ky nang %d %d %d %d\n",S.pen,S.na[0],S.na[1],S.na[2],animSold,S.hlv,S.item[RICE],sklv(0),sklv(1),sklv(2),sklv(3));if(friendsOn){int h=0,st=0;for(int i=0;i<NPPL;i++)h+=hearts(i),st+=S.fl[i];printf("  tham dan lang: %d/50 tim, nghe %d/50 chuyen\n",h,st);}printf("  ca cau %d con, ban ca %d, ban nong san %d, ca chiem %d%% tien ban\n",caught,fishSold,cropSold,fishSold+cropSold?fishSold*100/(fishSold+cropSold):0);}
int main(int argc,char**argv){if(argc>2){friendsOn=1;farmOn=1;run(atoi(argv[2]),1,1);return 0;}if(argc>1){puts("== ca nam, co cau ca, tham dan lang, nuoi ga vit lon");friendsOn=1;farmOn=1;run(11,1,1);run(77,1,1);friendsOn=0;farmOn=0;puts("== ca nam, co cau ca");run(11,1,1);puts("== ca nam, chi trong trot");run(11,0,1);return 0;}
  puts("== co cau ca moi ngay");run(11,1,0);run(77,1,0);puts("== chi trong trot");run(11,0,0);run(77,0,0);return 0;}
