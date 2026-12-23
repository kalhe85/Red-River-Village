/* ARM9 (BlocksDS): hiện hình, đọc phím và cảm ứng, lưu game vào thẻ nhớ, chạy lõi game */
#include <nds.h>
#include <fat.h>
#include <stdio.h>
#include "plat.h"
#include "waves.h"
volatile u32 dbgTicks;
static volatile u32 vbl;
static void onVbl(void){vbl++;}
/* lưu game: một tệp chữ (chính là mã lưu) nằm cạnh tệp .nds trên thẻ nhớ */
static int fsOk;
#ifndef SAVE   /* game khác (Trường Mây) đặt tên tệp lưu riêng khi biên dịch */
#define SAVE "lang-ven-de.sav"
#define TMP  "lang-ven-de.tmp"
#endif
int plat_save(const char*s,int n){
  if(!fsOk)return 0;FILE*f=fopen(TMP,"wb");if(!f)return 0;
  int ok=(int)fwrite(s,1,n,f)==n;ok&=fclose(f)==0;if(!ok){remove(TMP);return 0;}
  remove(SAVE);return rename(TMP,SAVE)==0;}
int plat_load(char*s,int max){
  if(!fsOk)return 0;FILE*f=fopen(SAVE,"rb");if(!f){f=fopen(TMP,"rb");if(!f)return 0;}
  int n=(int)fread(s,1,max,f);fclose(f);if(n<0)n=0;s[n]=0;return n;}
static void bgSetup(volatile u16*cnt,volatile s16*pa){*cnt=0x4080;pa[0]=0x100;pa[1]=0;pa[2]=0;pa[3]=0x100;((volatile s32*)(pa+4))[0]=0;((volatile s32*)(pa+4))[1]=0;}
int main(void){
  if(isDSiMode())setCpuClock(true);              /* DSi: chạy nhanh gấp đôi */
  REG_MASTER_BRIGHT=0x8010;REG_MASTER_BRIGHT_SUB=0x8010; /* tối màn trong lúc chuẩn bị */
  videoSetMode(MODE_5_2D|DISPLAY_BG3_ACTIVE);videoSetModeSub(MODE_5_2D|DISPLAY_BG3_ACTIVE);
  vramSetBankA(VRAM_A_MAIN_BG_0x06000000);vramSetBankC(VRAM_C_SUB_BG_0x06200000);lcdMainOnTop();
  bgSetup(&REG_BG3CNT,(volatile s16*)&REG_BG3PA);bgSetup(&REG_BG3CNT_SUB,(volatile s16*)&REG_BG3PA_SUB);
  TIMER_DATA(2)=0;TIMER_CR(2)=TIMER_ENABLE|TIMER_DIV_256;    /* đồng hồ 131 kHz để đo tốc độ */
  irqSet(IRQ_VBLANK,onVbl);irqEnable(IRQ_VBLANK);
  fsOk=fatInitDefault();
  fifoSendValue32(FIFO_USER_02,(u32)waves);       /* bảng sóng mẫu cho nhạc */
  game_init(0x1234567u^(u32)TIMER_DATA(2)*2654435761u^REG_VCOUNT);
  int page=0,tx=0,ty=0,lastSfx=-1;u32 lastV=vbl;
  for(;;){
    u32 k=0;do{scanKeys();k|=keysHeld();if(vbl-lastV<2)swiWaitForVBlank();}while(vbl-lastV<2);lastV=vbl;
    if(k&KEY_LID){fifoSendValue32(FIFO_USER_01,0);lastSfx=-1;continue;}  /* đóng nắp: tạm dừng, tắt nhạc */
    if(k&KEY_TOUCH){touchPosition t;touchRead(&t);tx=t.px;ty=t.py;}
    u16 t0=TIMER_DATA(2);
    sfxReq=0;game_frame(k&0x1FFF,tx,ty);
    {int ms=musicOn|musicSong<<1;if(sfxReq||lastSfx!=ms){fifoSendValue32(FIFO_USER_01,(u32)sfxReq|(u32)musicOn<<8|1u<<9|(u32)musicSong<<10);lastSfx=ms;}}
    page^=1;DC_FlushRange(fbTop,256*192);dmaCopyWords(3,fbTop,(void*)(0x06000000+page*0x10000),256*192);
    dbgTicks=(u16)(TIMER_DATA(2)-t0);
    if(botDirty)DC_FlushRange(fbBot,256*192);
    while(REG_VCOUNT>=192);while(REG_VCOUNT<192);
    REG_BG3CNT=0x4080|(page*4)<<8;
    for(int i=0;i<256;i++){BG_PALETTE[i]=palTop[i];BG_PALETTE_SUB[i]=palNow[i];}   /* màn trên: bảng màu đã nhuộm sáng tối (game.c) */
    REG_BLDCNT=0;
    REG_MASTER_BRIGHT=fadeAmt?0x8000|fadeAmt:0;REG_MASTER_BRIGHT_SUB=0;
    if(botDirty){dmaCopyWords(3,fbBot,(void*)0x06200000,256*192);botDirty=0;}
  }
}
