/* Nghe thử nhạc trên PC: giả lập 4 kênh sóng mẫu của máy DS, ghi build/nhac_<bai>.wav (32768 Hz, mono)
   gcc -O2 -Isrc tools/nhac.c -o build/nhac && ./build/nhac */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "plat.h"
#include "waves.h"
#define RATE 32768
typedef struct{int w,on,noise;double ph,inc;int vol;}Ch;static Ch ch[16];static unsigned lfsr=0x7FFF;
static void hw_stop(int c){ch[c].on=0;}
static void hw_wave(int c,int w,int f8,int vol){if(vol<=0||f8<200){ch[c].on=0;return;}int t=(int)(4189247u/(unsigned)f8);
  double rate=16756991.0/t;ch[c].w=w;ch[c].on=1;ch[c].noise=0;ch[c].inc=rate/RATE;ch[c].vol=vol>127?127:vol;}
static void hw_noise(int c,int f,int vol){if(vol<=0){ch[c].on=0;return;}ch[c].noise=1;ch[c].on=1;ch[c].inc=f/(double)RATE;ch[c].vol=vol;}
#include "music.h"
static void wav(const char*fn,int song,int secs,int withSfx){
  int n=RATE*secs;short*buf=malloc(n*2);memset(ch,0,sizeof ch);msong=-1;double peak=0;int k=0;
  for(int fr=0;k<n;fr++){
    if(withSfx&&fr%40==0)sfx_start(1+fr/40%12);
    music_tick(song,!withSfx);if(withSfx)sfx_tick();
    for(int i=0;i<RATE/60+(fr%3==0)&&k<n;i++,k++){double s=0;
      for(int c=0;c<16;c++)if(ch[c].on){Ch*h=&ch[c];double v;
        if(h->noise){h->ph+=h->inc;while(h->ph>=1){h->ph-=1;lfsr=lfsr&1?(lfsr>>1)^0x6000:lfsr>>1;}v=lfsr&1?-127:127;}
        else{v=waves[h->w][(int)h->ph&31];h->ph+=h->inc;if(h->ph>=32)h->ph-=32;}
        s+=v*h->vol/128.0;}
      if(s>peak)peak=s;if(-s>peak)peak=-s;double o=s*64;if(o>32767)o=32767;if(o<-32768)o=-32768;buf[k]=(short)o;}}
  FILE*f=fopen(fn,"wb");int ds=n*2,hd[11]={0x46464952,36+ds,0x45564157,0x20746d66,16,0x10001,RATE,RATE*2,0x100002,0x61746164,ds};
  fwrite(hd,4,11,f);fwrite(buf,2,n,f);fclose(f);free(buf);printf("%s: dinh %.0f / 508 (4 kenh x 127)\n",fn,peak);}
#ifdef TAN     /* gcc -O2 -DTAN -Isrc tools/nhac.c -o build/tan/nhac && ./build/tan/nhac */
int main(void){wav("build/tan/nhac_nui.wav",0,95,0);wav("build/tan/nhac_dem.wav",1,105,0);wav("build/tan/nhac_hoi.wav",2,50,0);wav("build/tan/nhac_hang.wav",3,75,0);return 0;}
#else
int main(void){wav("build/nhac_ngay.wav",0,90,0);wav("build/nhac_dem.wav",1,75,0);wav("build/nhac_cho.wav",2,40,0);wav("build/tieng_dong.wav",0,10,1);return 0;}
#endif
