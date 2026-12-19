/* Bot chơi hết cốt truyện để đo độ dài game. gcc như test.sh, thay host.c bằng pace.c */
#define HOST
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#define main unused_main
#include "game.c"
#undef main
static int fishSold,cropSold,caught,fishOn=1;static long fr0;
static void mins(const char*s){printf("  ngay %2d %02d:%02d  %-26s tien %4d  | %.0f phut\n",S.day+1,tmin/60,tmin%60,s,S.money,frame/30./60);}
static void toPlot(int i){int g=i<NG,x=g?G0X+i%GW:P0X+(i-NG)%PW,y=g?G0Y+i/GW:P0Y+(i-NG)/PW;go(x,y+1);face(1);}
static void need(int c){if(S.energy<c)for(sel=0;sel<NI;sel++)while(S.energy<c&&S.item[sel]&&sel!=DO&&sel!=RICE)eat();mode=PLAY;}
static void water_(void){for(int i=0;i<NG;i++)if(S.p[i].st==2&&!S.p[i].wet&&S.p[i].age<crop[S.p[i].crop].days){if(!S.water){go(10,9);face(3);tool=1;act();}need(1);toPlot(i);tool=1;act();if(mode!=PLAY)return;}}
static void reap(void){for(int i=0;i<NP;i++)if(S.p[i].st==2&&S.p[i].age>=crop[S.p[i].crop].days){toPlot(i);act();}}
static void sow(int c,int n){for(int i=c==RICE?NG:0;i<(c==RICE?NP:NG)&&n&&S.seed[c]&&inseason(c);i++)if(S.p[i].st<2&&S.energy>8){toPlot(i);if(!S.p[i].st){tool=0;act();}tool=3+c;act();n--;}}
static void chief(void){int q=S.quest;go(31,10);face(1);P(K_A);if(mode==DLG)skip();if(S.quest!=q)mins(qtext[q]);}
static void fish_(int until){go(14,13);face(0);tool=2;while(S.energy>=4&&tmin<until&&mode==PLAY&&fishToday<FISHMAX){P(K_A);int n=0,b=fishc();while(mode==FISH&&n++<3000){if(fishSt<2){if(fishSt==1)F(0,9),P(K_A);else F(0,1);}else{int f=(fishPos>>4)+5,bb=(barPos>>4)+15+barV/2;F(f<bb?K_A:0,1);}}caught+=fishc()>b;}}
static void sell(int keepFish){go(market()?31:23,market()?16:10);if(market())face(1);else{go(23,11);face(1);}P(K_A);if(mode==DLG)skip();if(mode!=SHOP){printf("ban hut %d %d\n",px,py);return;}
  shopTab=1;for(sel=0;sel<NI;sel++){int keep=sel==DO&&S.quest<=2?4:sel==RICE&&S.quest<=4?12:0;while(S.item[sel]>keep&&!(sel>=NC&&fishc()<=keepFish)){int m=S.money;buysell(1);if(sel<NC)cropSold+=S.money-m;else fishSold+=S.money-m;}}F(0,30);
  shopTab=0;if(S.quest<6){int b=month<4?DO:month==4?NGO:RAU;int free_=0;for(int i=0;i<NG;i++)free_+=S.p[i].st<2;for(sel=b;inseason(b)&&S.seed[b]<free_&&S.money>=crop[b].cost;)buysell(1);}P(K_B);mode=PLAY;}
static void bed(void){if(mode==PLAY){go(5,9);face(1);P(K_A);}F(0,70);if(mode!=PLAY)mode=PLAY;}
static void run(int seed,int fishing){fishOn=fishing;frame=0;caught=fishSold=cropSold=0;game_init(seed);F(0,2);P(K_A);skip();chief();sow(DO,6);sow(KHOAI,4);sow(RICE,6);water_();
  for(int d=0;d<130&&S.quest<6;d++){
    if(d){reap();water_();}
    if(mode==PLAY)chief();if(mode==PLAY){sow(DO,9);sow(RAU,24);sow(NGO,24);sow(RICE,12);water_();}
    if(mode==PLAY&&(fishOn||S.quest==3))fish_(1080);
    if(mode==PLAY&&(market()||S.day%3==0))sell(S.quest<=3?2:0);
    if(mode==PLAY)chief();bed();}
  mins("KET THUC");printf("  ca cau %d con, ban ca %d, ban nong san %d, ca chiem %d%% tien ban\n",caught,fishSold,cropSold,fishSold+cropSold?fishSold*100/(fishSold+cropSold):0);}
int main(void){puts("== co cau ca moi ngay");run(11,1);run(77,1);puts("== chi trong trot");run(11,0);run(77,0);return 0;}
