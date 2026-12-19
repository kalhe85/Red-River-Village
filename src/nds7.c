/* ARM7: cảm ứng, nút X/Y, nắp máy, nhạc và tiếng động */
#include "ipc.h"
static void spiwait(void){while(R16(0x040001C0)&0x80);}
static int spi(int cnt,int v){spiwait();R16(0x040001C0)=cnt;R16(0x040001C2)=v;spiwait();return R16(0x040001C2)&255;}
static int tsc(int cmd){spi(0x8A01,cmd);int h=spi(0x8A01,0);int l=spi(0x8201,0);return (h&0x7F)<<5|l>>3;}
static int pmr(int r){spi(0x8802,r|0x80);return spi(0x8002,0);}
static void pmw(int r,int v){spi(0x8802,r);spi(0x8002,v);}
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
int main(void){
  R16(0x04000304)|=1;R16(0x04000504)=0x200;R16(0x04000500)=0x807F;
  for(int i=0;i<16;i++)R32(0x04000400+i*16)=0;
  pmw(0,(pmr(0)&~2)|0x0D);
  const u8*ud=(const u8*)0x02FFFC80;int c[8];
  c[0]=ud[0x58]|ud[0x59]<<8;c[1]=ud[0x5A]|ud[0x5B]<<8;c[2]=ud[0x5C];c[3]=ud[0x5D];c[4]=ud[0x5E]|ud[0x5F]<<8;c[5]=ud[0x60]|ud[0x61]<<8;c[6]=ud[0x62];c[7]=ud[0x63];
  if(c[4]<=c[0]||c[5]<=c[1]||c[6]<=c[2]||c[7]<=c[3]){c[0]=0x200;c[1]=0x200;c[2]=0x20;c[3]=0x20;c[4]=0xE00;c[5]=0x800;c[6]=0xE0;c[7]=0x80;}
  u32 seq=IPC->sfxSeq,pen=0,lid=0;
  for(;;){
    while(R16(0x04000006)!=192);
    u32 e=R16(0x04000136),k=0;if(!(e&1))k|=K_X;if(!(e&2))k|=K_Y;
    if(e&0x80){k|=0x8000;if(!lid){lid=1;pmw(0,pmr(0)&~0x0C);}}else if(lid){lid=0;pmw(0,pmr(0)|0x0C);}
    if(!(e&0x40)){
      int x=tsc(0xD1),y=tsc(0x91),x2=tsc(0xD1),y2=tsc(0x90);int dx=x-x2,dy=y-y2;
      if(dx<60&&dx>-60&&dy<60&&dy>-60&&x>0&&y>0){
        x=((x+x2)/2-c[0])*(c[6]-c[2])/(c[4]-c[0])+c[2]-1;y=((y+y2)/2-c[1])*(c[7]-c[3])/(c[5]-c[1])+c[3]-1;
        if(x<0)x=0;if(x>255)x=255;if(y<0)y=0;if(y>191)y=191;
        if(pen<9)pen++;IPC->tx=x;IPC->ty=y;if(pen>=2)k|=K_TOUCH;}
    }else{pen=0;tsc(0x80);}
    IPC->xkeys=k;
    if(IPC->ready==0x4C56){if(IPC->sfxSeq!=seq){seq=IPC->sfxSeq;if(seq){sid=IPC->sfxId;sage=0;}}
      if(!lid){music(IPC->music);sfx();}else{for(int i=8;i<16;i++)R32(0x04000400+i*16)=0;}}
    IPC->vbl++;
    while(R16(0x04000006)==192);
  }
}
