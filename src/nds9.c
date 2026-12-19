/* ARM9: hiện hình, đọc phím, chạy lõi game */
#include "ipc.h"
void copy32(void*d,const void*s,u32 n);
static u32 lastV; 
volatile u32 dbgTicks;
static u32 keys(void){return (~R16(0x04000130)&0x3FF)|(IPC->xkeys&(K_X|K_Y|K_TOUCH));}
int main(void){
  IPC->sfxSeq=0;IPC->sfxId=0;IPC->music=1;IPC->ready=0x4C56;
  R16(0x04000304)=0x8203;                       /* nguồn LCD, 2D A+B, màn chính ở trên */
  for(int i=0;i<4;i++)R32(0x040000B8+i*12)=0;     /* dừng DMA còn sót của trình nạp */
  for(u32 v=0x04000241;v<=0x04000249;v++)if(v!=0x04000247&&v!=0x04000242)R8(v)=0; /* tắt VRAM không dùng */
  R8(0x04000240)=0x81;R8(0x04000242)=0x84;       /* VRAM A: nền trên, C: nền dưới */
  R16(0x0400006C)=0x8010;R16(0x0400106C)=0x8010; /* tối màn trong lúc chuẩn bị */
  R32(0x04000000)=0x00010805;R32(0x04001000)=0x00010805; /* mode 5, BG3 */
  for(u32 b=0x04000000;b<=0x04001000;b+=0x1000){R16(b+0xE)=0x4080;R16(b+0x30)=0x100;R16(b+0x32)=0;R16(b+0x34)=0;R16(b+0x36)=0x100;R32(b+0x38)=0;R32(b+0x3C)=0;R16(b+0x50)=0;}
  R16(0x04000102)=0;R16(0x04000100)=0;R16(0x04000102)=0x82;  /* đồng hồ 131 kHz để đo tốc độ */
  game_init(0x1234567u^IPC->vbl*2654435761u); int page=0; u32 seq=0; lastV=IPC->vbl;
  for(;;){
    u32 k=keys(); while(IPC->vbl-lastV<2)k|=keys(); lastV=IPC->vbl;
    if(IPC->xkeys&0x8000)continue;               /* đóng nắp: tạm dừng */
    u16 t0=R16(0x04000100);
    sfxReq=0; game_frame(k,IPC->tx,IPC->ty);
    if(sfxReq){IPC->sfxId=sfxReq;IPC->sfxSeq=++seq;} IPC->music=musicOn;
    page^=1; copy32((void*)(0x06000000+page*0x10000),fbTop,256*192);
    u32 dt=(u16)(R16(0x04000100)-t0); dbgTicks=dt;
    while(R16(0x04000006)>=192);while(R16(0x04000006)<192);
    R16(0x0400000E)=0x4080|(page*4)<<8;
    for(int i=1;i<256;i++){((volatile u16*)0x05000000)[i]=palNow[i];((volatile u16*)0x05000400)[i]=palNow[i];}
    *(volatile u16*)0x05000000=palNow[tintColor];
    if(tintAmt){R16(0x04000050)=0x2048;R16(0x04000052)=(16-tintAmt)|tintAmt<<8;}else R16(0x04000050)=0;
    R16(0x0400006C)=fadeAmt?0x8000|fadeAmt:0;R16(0x0400106C)=0;
    if(botDirty){copy32((void*)0x06200000,fbBot,256*192);botDirty=0;}
  }
}
