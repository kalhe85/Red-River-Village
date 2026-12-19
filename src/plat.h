#pragma once
#include <stdint.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef int8_t s8; typedef int16_t s16;
enum{K_A=1,K_B=2,K_SELECT=4,K_START=8,K_RIGHT=16,K_LEFT=32,K_UP=64,K_DOWN=128,K_R=256,K_L=512,K_X=1024,K_Y=2048,K_TOUCH=4096};
enum{SFX_NONE,SFX_HOE,SFX_WATER,SFX_PLANT,SFX_PICK,SFX_COIN,SFX_TALK,SFX_BAD,SFX_BITE,SFX_WIN,SFX_MOVE,SFX_SPLASH,SFX_BELL};
/* do phần lõi ghi, phần máy đọc */
extern u8 fbTop[256*192], fbBot[256*192];
extern u16 palNow[256],palTop[256]; extern int botDirty;
extern int tintColor,tintAmt,fadeAmt;   /* tintAmt 0..16, fadeAmt 0..16 (tối dần) */
extern int sfxReq; extern int musicOn; extern int musicSong;   /* bài nhạc: 0 ban ngày, 1 đêm, 2 chợ phiên và ngày hội */
void game_init(u32 seed);
void game_frame(u32 held,int tx,int ty); /* 30 lần/giây */
/* lưu vào thẻ nhớ (phần máy làm): ghi được thì trả 1; đọc trả số ký tự, 0 là chưa có */
int plat_save(const char*s,int n);
int plat_load(char*s,int max);
