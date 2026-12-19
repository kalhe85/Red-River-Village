/* ARM7 (BlocksDS): phím, cảm ứng, thẻ nhớ do thư viện lo; ở đây thêm nhạc và tiếng động */
#include <nds.h>
#include "plat.h"
#define R16(a) (*(volatile u16*)(a))
#define R32(a) (*(volatile u32*)(a))
/* ---- âm thanh: kênh 8-13 là sóng vuông, 14-15 là tiếng ồn */
static const u16 semi[12]={4186,4435,4699,4978,5274,5588,5920,6272,6645,7040,7459,7902}; /* C8..B8 */
static void tone(int ch,int f8,int vol,int duty){ /* f8: tần số x8 */
  if(vol<=0||f8<200){R32(0x04000400+ch*16)=0;return;}
  R16(0x04000408+ch*16)=-(16756991u/(u32)f8);
  R32(0x04000400+ch*16)=0xE0000000u|duty<<24|64<<16|(vol>127?127:vol);}
static int nf8(int n){return (semi[n%12]*8)>>(9-n/12);}   /* nốt MIDI -> tần số x8 */
static void noise(int ch,int f,int vol){if(vol<=0){R32(0x04000400+ch*16)=0;return;}R16(0x04000408+ch*16)=-(16756991u/(u32)f);R32(0x04000400+ch*16)=0xE0000000u|64<<16|vol;}
/* giai điệu ngũ cung tự viết: {nốt, số móc đơn}, 0 = lặng */
static const u8 mel[][2]={
 {72,2},{74,1},{77,1},{79,2},{77,1},{74,1}, {72,3},{74,1},{69,2},{0,2}, {67,2},{69,1},{72,1},{74,2},{77,1},{74,1}, {72,6},{0,2},
 {79,2},{81,1},{79,1},{77,2},{74,2}, {77,1},{79,1},{77,1},{74,1},{72,4}, {74,2},{77,1},{74,1},{72,1},{69,1},{67,2}, {69,1},{72,1},{69,1},{67,1},{65,4},
 {72,2},{74,1},{77,1},{79,2},{81,2}, {84,3},{81,1},{79,2},{77,2}, {79,1},{81,1},{79,1},{77,1},{74,2},{77,2}, {79,6},{0,2},
 {84,3},{81,1},{79,2},{81,2}, {79,1},{77,1},{74,2},{77,4}, {74,1},{77,1},{79,2},{77,1},{74,1},{72,2}, {69,1},{72,1},{67,1},{69,1},{65,4}, {0,8}};
static const u8 bass[17]={53,50,48,53, 53,50,55,53, 53,53,50,48, 53,50,55,53,53};
#define NM (int)(sizeof mel/2)
#define STEP 17
static int mi,mt,mn,mage,st,beat; static int sid,sage;
static void music(int on){
  if(!on){tone(8,0,0,0);tone(9,0,0,0);tone(10,0,0,0);return;}
  if(mt<=0){mn=mel[mi][0];mt=mel[mi][1]*STEP;mage=0;mi=(mi+1)%NM;} mt--;
  if(mn){int v=mage<3?14+mage*7:34-(mage>>2);if(v<7)v=7;if(mt<3)v=v*mt/3;int f=nf8(mn);
    if(mage<5)f-=f*(5-mage)>>7; else if(mage>18){static const int vb[8]={0,2,3,2,0,-2,-3,-2};f+=f*vb[mage>>1&7]>>10;}
    tone(8,f,v,2);}else tone(8,0,0,0); mage++;
  int s8=beat&7,b=bass[(beat>>3)%17];int n=s8==0?b:s8==3?b+7+5:s8==4?b+7:s8==6?b+12:0;static int bn,ba;
  if(st==0&&n){bn=n;ba=0;} tone(9,bn?nf8(bn):0,26-(ba>>1),4);tone(10,bn?nf8(bn+12):0,12-ba,1);ba++;
  if(++st>=STEP){st=0;beat++;if(beat>=136)beat=0;}
}
static void sfx(void){
  if(!sid)return;int t=sage++,v=0,f=0,d=3,nz=0,nf=0;
  switch(sid){
  case SFX_HOE:nz=60-t*9;nf=9000-t*700;if(t>7)sid=0;break;
  case SFX_WATER:nz=34-t*2;nf=40000+((t*7)&3)*6000;if(t>16)sid=0;break;
  case SFX_SPLASH:nz=50-t*3;nf=22000-t*900;if(t>16)sid=0;break;
  case SFX_PLANT:f=2400+t*350;v=46-t*6;if(t>7)sid=0;break;
  case SFX_PICK:f=nf8(t<3?79:t<6?84:91);v=56-t*4;if(t>13)sid=0;break;
  case SFX_COIN:f=nf8(t<4?95:100);v=50-t*2;if(t>22)sid=0;break;
  case SFX_TALK:f=nf8(76);v=36-t*7;if(t>5)sid=0;break;
  case SFX_MOVE:f=nf8(84);v=28-t*8;if(t>3)sid=0;break;
  case SFX_BAD:f=nf8(t<6?55:51);v=44-t*3;d=1;if(t>14)sid=0;break;
  case SFX_BITE:f=nf8(t&4?96:91);v=64-t*2;if(t>24)sid=0;break;
  case SFX_WIN:{static const u8 w[6]={77,79,81,84,86,89};int i=t/6;f=nf8(w[i>5?5:i]);v=60-(i>5?(t-36)*2:t%6*3);if(t>62)sid=0;break;}
  default:sid=0;}
  if(!sid)v=nz=0; tone(11,f,v,d);if(nf)noise(14,nf,nz);else noise(14,1000,0);
}
static volatile int musOn=1,newSfx=0,mute=1;
/* ARM9 gửi: bit 0-7 tiếng động, bit 8 nhạc bật, bit 9 = đang chơi (0 là đóng nắp) */
static void onFifo(u32 v,void*u){(void)u;mute=!(v>>9&1);musOn=v>>8&1;if(v&255)newSfx=v&255;}
static void onVbl(void){
  inputGetAndSend();
  if(newSfx){sid=newSfx;sage=0;newSfx=0;}
  if(mute){for(int i=8;i<16;i++)R32(0x04000400+i*16)=0;return;}
  music(musOn);sfx();}
int main(void){
  enableSound();readUserSettings();touchInit();irqInit();fifoInit();
  installSoundFIFO();installSystemFIFO();initClockIRQTimer(3);
  fifoSetValue32Handler(FIFO_USER_01,onFifo,0);
  irqSet(IRQ_VBLANK,onVbl);irqEnable(IRQ_VBLANK);
  for(;;)cothread_yield_irq(IRQ_VBLANK);
}
