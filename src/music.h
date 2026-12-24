/* Nhạc và tiếng động (chạy trên ARM7, 60 lần/giây). Dùng chung cho máy DS (ds7.c) và bản nghe thử trên PC (tools/nhac.c).
   Phần máy cung cấp: hw_wave(ch,w,f8,vol) phát/đổi một kênh sóng mẫu w (f8 = tần số x8), hw_stop(ch), hw_noise(ch,f,vol).
   Nhạc phát bằng sóng mẫu mềm (gần sóng sin) thay cho sóng vuông, nghe tròn tiếng, không chói, không rè trên loa nhỏ.
   Giai điệu ngũ cung tự sáng tác theo phong cách dân ca quan họ (gợi không khí "Bèo dạt mây trôi"). */
enum{W_BAU,W_SAO,W_TRANH,W_BASS,W_SINE,NWAVE};      /* đàn bầu, sáo trúc, đàn tranh, trầm, sin */
enum{WLEN=32};
static const u16 semi[12]={4186,4435,4699,4978,5274,5588,5920,6272,6645,7040,7459,7902}; /* C8..B8 */
static int nf8(int n){return (semi[n%12]*8)>>(9-n/12);}   /* nốt MIDI -> tần số x8 */

/* bài hát: {nốt, độ dài theo móc đơn}, 0 = lặng; hợp âm: một nốt gốc mỗi ô nhịp (4 móc đơn) */
typedef struct{const u8(*mel)[2];int n;const u8*root;int nr;int step,lead,lv,acc;}Song;
/* Mây trôi (ban ngày): đàn bầu dẫn giai điệu, đàn tranh rải, trầm nhẹ. Nhịp chậm, ngân dài */
static const u8 melDay[][2]={
 {76,2},{74,1},{76,1},{79,4}, {76,2},{74,2},{72,4}, {74,2},{72,1},{69,1},{72,2},{74,2}, {76,8},
 {79,2},{81,2},{79,2},{76,2}, {74,3},{76,1},{74,2},{72,2}, {69,2},{72,1},{74,1},{72,2},{69,2}, {67,8},
 {72,2},{74,2},{76,4}, {74,2},{72,1},{74,1},{76,2},{79,2}, {76,3},{74,1},{72,2},{69,2}, {72,8},
 {69,2},{72,2},{74,2},{76,2}, {79,3},{76,1},{74,4}, {72,2},{69,1},{67,1},{69,2},{72,2}, {67,6},{0,2},
 {79,4},{81,2},{84,2}, {81,2},{79,2},{76,4}, {79,2},{76,1},{74,1},{76,2},{79,2}, {81,8},
 {84,2},{81,2},{79,3},{76,1}, {74,2},{76,2},{79,4}, {76,2},{74,1},{72,1},{69,2},{72,2}, {74,6},{0,2},
 {76,2},{74,1},{76,1},{79,4}, {76,2},{74,2},{72,4}, {69,2},{72,1},{74,1},{72,2},{69,2}, {67,8},{0,8}};
static const u8 rootDay[]={48,45,50,48, 43,50,45,43, 48,43,45,43, 48,45,50,43, 43,48,43,45, 43,48,45,50, 48,48,45,43,43};
/* Đêm trăng: sáo trúc thổi chậm, chỉ có trầm ngân và vài tiếng đàn tranh */
static const u8 melNight[][2]={
 {72,4},{74,2},{76,2}, {79,6},{76,2}, {74,3},{72,1},{69,4}, {72,8},
 {67,2},{69,2},{72,4}, {74,2},{76,2},{74,2},{72,2}, {69,6},{67,2}, {69,8},
 {76,4},{79,2},{81,2}, {79,3},{76,1},{74,4}, {72,2},{74,2},{76,2},{74,2}, {72,8},
 {69,2},{72,2},{74,4}, {72,2},{69,1},{67,1},{69,4}, {67,8},{0,8}};
static const u8 rootNight[]={48,43,45,48, 43,50,45,45, 48,43,45,48, 45,45,43,43,43};
/* Chợ phiên, hội làng: điệu vui, đàn tranh dẫn (giai điệu tự viết từ bản 0.1) */
static const u8 melFest[][2]={
 {72,2},{74,1},{77,1},{79,2},{77,1},{74,1}, {72,3},{74,1},{69,2},{0,2}, {67,2},{69,1},{72,1},{74,2},{77,1},{74,1}, {72,6},{0,2},
 {79,2},{81,1},{79,1},{77,2},{74,2}, {77,1},{79,1},{77,1},{74,1},{72,4}, {74,2},{77,1},{74,1},{72,1},{69,1},{67,2}, {69,1},{72,1},{69,1},{67,1},{65,4},
 {72,2},{74,1},{77,1},{79,2},{81,2}, {84,3},{81,1},{79,2},{77,2}, {79,1},{81,1},{79,1},{77,1},{74,2},{77,2}, {79,6},{0,2},
 {84,3},{81,1},{79,2},{81,2}, {79,1},{77,1},{74,2},{77,4}, {74,1},{77,1},{79,2},{77,1},{74,1},{72,2}, {69,1},{72,1},{67,1},{69,1},{65,4}, {0,8}};
static const u8 rootFest[]={53,50,48,53, 53,50,55,53, 53,53,50,48, 53,50,55,53,53};
#define SONG(m,r,st,ld,lv,ac) {m,(int)(sizeof m/2),r,(int)sizeof r,st,ld,lv,ac}
#ifdef TAN      /* Trường Mây có bốn bài riêng; kiểu đệm 3 chỉ rải nốt gốc và quãng năm nên hợp mọi nốt gốc */
#include "tan/music_tan.h"
enum{NSONG=4};
static const Song songs[NSONG]={SONG(melNui,rootNui,22,W_SAO,48,3),SONG(melMay,rootMay,32,W_BAU,46,0),SONG(melHoi,rootHoi,15,W_TRANH,46,2),SONG(melHang,rootHang,34,W_SAO,38,0)};
#else
enum{NSONG=3};
static const Song songs[NSONG]={SONG(melDay,rootDay,24,W_BAU,52,1),SONG(melNight,rootNight,32,W_SAO,44,0),SONG(melFest,rootFest,16,W_TRANH,46,2)};
#endif
enum{SONG_DAY,SONG_NIGHT,SONG_FEST};

static int mi,mt,mn,mage,mstep,mbeat,msong=-1;
static int accN,accA,bassN,bassA;
static void music_off(void){hw_stop(0);hw_stop(1);hw_stop(2);}
/* một lần mỗi 1/60 giây */
static void music_tick(int song,int on){
  if(!on){music_off();msong=-1;return;}
  if(song!=msong){msong=song;mi=mt=mstep=mbeat=0;mn=0;mage=0;accN=bassN=0;}
  const Song*S_=&songs[song];
  /* giai điệu: vào nốt thì luyến từ dưới lên (kiểu nhấn đàn bầu), ngân lâu thì rung nhẹ, hết nốt thì tắt dần */
  if(mt<=0){int pn=mn;mn=S_->mel[mi][0];mt=S_->mel[mi][1]*S_->step;mage=pn&&mn?0:-1;if(mage<0)mage=0;mi=(mi+1)%S_->n;}
  mt--;
  if(mn){int L=S_->lv,v;
    v=mage<6?L*(mage+2)/8:L-(mage-6)/(S_->lead==W_SAO?10:6);if(v<L/3)v=L/3;
    if(mt<6)v=v*mt/6;
    int f=nf8(mn);
    if(mage<8)f-=f*(8-mage)>>8;                                       /* luyến lên */
    else if(mage>20){static const s8 vb[16]={0,2,4,5,6,5,4,2,0,-2,-4,-5,-6,-5,-4,-2};f+=f*vb[(mage>>1)&15]>>(S_->lead==W_SAO?11:10);}
    hw_wave(0,S_->lead,f,v);}
  else hw_stop(0);
  mage++;
  /* đệm: đàn tranh rải hợp âm ngũ cung, trầm ngân nốt gốc */
  if(mstep==0){int r=S_->root[(mbeat>>2)%S_->nr],b=mbeat&3,n=0;
    if(S_->acc==1){static const s8 ar[4]={12,19,24,26};n=r+ar[b];if((mbeat>>2)&1&&b==3)n=r+28;}
    else if(S_->acc==2){static const s8 ar[4]={12,24,19,24};n=r+ar[b];}
#ifdef TAN
    else if(S_->acc==3){static const s8 ar[4]={12,19,24,19};n=r+ar[b];}
#endif
    else{if(b==0&&!((mbeat>>2)&1))n=r+24;}
    if(n){accN=n;accA=0;}
    if(b==0){bassN=r;bassA=0;} else if(b==2&&S_->acc){bassN=r+7;bassA=0;}}
  if(accN){int v=(S_->acc==2?30:24)-accA/3;if(v<=0){accN=0;hw_stop(1);}else hw_wave(1,W_TRANH,nf8(accN),v);accA++;}
  if(bassN){int v=30-bassA/6;if(v<10)v=10;hw_wave(2,W_BASS,nf8(bassN),v);bassA++;}
  if(++mstep>=S_->step){mstep=0;mbeat++;}
}
/* tiếng động: kênh 3 sóng sin, kênh 14 tiếng ồn */
static int sid,sage;
static void sfx_start(int s){sid=s;sage=0;}
static void sfx_tick(void){
  if(!sid){hw_stop(3);hw_noise(14,1000,0);return;}
  int t=sage++,v=0,f=0,nz=0,nf=0,w=W_SINE;
  switch(sid){
  case SFX_HOE:nz=60-t*9;nf=9000-t*700;if(t>7)sid=0;break;
  case SFX_WATER:nz=34-t*2;nf=40000+((t*7)&3)*6000;if(t>16)sid=0;break;
  case SFX_SPLASH:nz=50-t*3;nf=22000-t*900;if(t>16)sid=0;break;
  case SFX_PLANT:f=nf8(t<3?72:79);v=60-t*7;if(t>7)sid=0;break;
  case SFX_PICK:f=nf8(t<3?79:t<6?84:91);v=64-t*4;w=W_TRANH;if(t>14)sid=0;break;
  case SFX_COIN:f=nf8(t<4?95:100);v=56-t*2;if(t>24)sid=0;break;
  case SFX_TALK:f=nf8(76);v=44-t*7;w=W_TRANH;if(t>5)sid=0;break;
  case SFX_MOVE:f=nf8(84);v=34-t*8;if(t>3)sid=0;break;
  case SFX_BAD:f=nf8(t<6?62:58);v=50-t*3;w=W_BASS;if(t>15)sid=0;break;
  case SFX_BITE:f=nf8(t&4?96:91);v=64-t*2;if(t>24)sid=0;break;
  case SFX_WIN:{static const u8 wn[6]={72,74,76,79,81,84};int i=t/6;f=nf8(wn[i>5?5:i]);v=64-(i>5?(t-36)*2:t%6*4);w=W_TRANH;if(t>62)sid=0;break;}
  case SFX_BELL:f=nf8(t<2?57:55);v=70-t;w=W_TRANH;if(t>66)sid=0;break;     /* chuông chùa ngân dài */
  default:sid=0;}
  if(!sid||v<=0)hw_stop(3);else hw_wave(3,w,f,v);
  hw_noise(14,nf?nf:1000,nf?nz:0);
}
