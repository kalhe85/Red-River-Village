/* ARM7 (BlocksDS): phím, cảm ứng, thẻ nhớ do thư viện lo; ở đây phát nhạc và tiếng động (src/music.h) */
#include <nds.h>
#include "plat.h"
#define R8(a)  (*(volatile u8*)(a))
#define R16(a) (*(volatile u16*)(a))
#define R32(a) (*(volatile u32*)(a))
#define SND(ch,o) (0x04000400+(ch)*16+(o))
static volatile u32 waveBase;     /* địa chỉ bảng sóng mẫu (ARM9 gửi sang, nằm ở bộ nhớ chính) */
static u8 chWave[16];             /* kênh đang phát sóng nào (+1), 0 là đang tắt */
static void hw_stop(int ch){if(chWave[ch]){R32(SND(ch,0))=0;chWave[ch]=0;}}
/* kênh PCM 8 bit lặp 32 mẫu: tần số mẫu = f*32, bộ đếm = -(16756991/(f*32)) */
static void hw_wave(int ch,int w,int f8,int vol){
  if(vol<=0||f8<200||!waveBase){hw_stop(ch);return;}
  if(vol>127)vol=127;
  R16(SND(ch,8))=(u16)-(int)(4189247u/(u32)f8);
  if(chWave[ch]!=w+1){R32(SND(ch,0))=0;R32(SND(ch,4))=waveBase+w*32;R16(SND(ch,10))=0;R32(SND(ch,12))=8;
    R32(SND(ch,0))=0x88000000u|64u<<16|(u32)vol;chWave[ch]=w+1;}
  else R8(SND(ch,0))=(u8)vol;}   /* chỉ đổi âm lượng, không phát lại từ đầu nên không có tiếng lách tách */
static void hw_noise(int ch,int f,int vol){
  if(vol<=0){hw_stop(ch);return;}
  R16(SND(ch,8))=(u16)-(int)(16756991u/(u32)f);
  if(!chWave[ch]){R32(SND(ch,0))=0xE0000000u|64u<<16|(u32)vol;chWave[ch]=1;}else R8(SND(ch,0))=(u8)vol;}
#include "music.h"
static volatile int musOn=1,song=0,newSfx=0,mute=1;
/* ARM9 gửi: bit 0-7 tiếng động, bit 8 nhạc bật, bit 9 = đang chơi (0 là đóng nắp), bit 10-11 bài nhạc */
static void onFifo(u32 v,void*u){(void)u;mute=!(v>>9&1);musOn=v>>8&1;song=v>>10&3;if(song>=NSONG)song=0;if(v&255)newSfx=v&255;}
static void onWaves(u32 v,void*u){(void)u;waveBase=v;}
static void onVbl(void){
  inputGetAndSend();
  if(newSfx){sfx_start(newSfx);newSfx=0;}
  if(mute){music_tick(0,0);for(int i=0;i<16;i++)hw_stop(i);return;}
  music_tick(song,musOn);sfx_tick();}
int main(void){
  enableSound();readUserSettings();touchInit();irqInit();fifoInit();
  installSoundFIFO();installSystemFIFO();initClockIRQTimer(3);
  fifoSetValue32Handler(FIFO_USER_01,onFifo,0);fifoSetValue32Handler(FIFO_USER_02,onWaves,0);
  irqSet(IRQ_VBLANK,onVbl);irqEnable(IRQ_VBLANK);
  for(;;)cothread_yield_irq(IRQ_VBLANK);
}
