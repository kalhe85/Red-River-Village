/* Phần lõi dùng chung cho các game (Làng Ven Đê, Trường Mây): khung hình, bảng màu, số ngẫu nhiên, vẽ hình, vẽ chữ.
   Không phụ thuộc phần cứng. Tệp game phải #include "plat.h" và "gfx.h" (của riêng game đó) trước tệp này. */
#pragma once
u8 fbTop[256*192] __attribute__((aligned(32))), fbBot[256*192] __attribute__((aligned(32)));
u16 palNow[256],palTop[256]; int botDirty=1,tintColor,tintAmt,tintRGB=-1,tintDim,fadeAmt,sfxReq,musicOn=1,musicSong;
static u32 rs=1,held,down,rep; static int tx,ty,frame;
static u32 rnd(void){rs^=rs<<13;rs^=rs>>17;rs^=rs<<5;return rs;}
static int rn(int n){return (rnd()>>8)%n;}
static int iabs(int x){return x<0?-x:x;}
static int strcmp0(const char*a,const char*b){while(*a&&*a==*b)a++,b++;return *a-*b;}
static void cpy(void*d,const void*s,int n){u32*a=d;const u32*b=s;for(n>>=2;n>0;n--)*a++=*b++;}

/* ------------------------------------------------------------ vẽ */
static u8*fb;
static void fill(int x,int y,int w,int h,int c){
  if(x<0){w+=x;x=0;} if(y<0){h+=y;y=0;} if(x+w>256)w=256-x; if(y+h>192)h=192-y;
  for(;h>0;h--,y++){u8*p=fb+y*256+x;for(int i=0;i<w;i++)p[i]=c;}
}
static void spr(int id,int x,int y,int flip){
  const Spr*s=&sprs[id]; x-=flip?s->w-1-s->ox:s->ox; y-=s->oy;
  int x0=x<0?-x:0,x1=x+s->w>256?256-x:s->w,y0=y<0?-y:0,y1=y+s->h>192?192-y:s->h;
  for(int j=y0;j<y1;j++){
    const u8*q=gfx_bin+s->off+j*s->w; u8*p=fb+(y+j)*256+x;
    if(flip){const u8*e=q+s->w-1;for(int i=x0;i<x1;i++){u8 c=e[-i];if(c)p[i]=c;}}
    else{int i=x0;
      for(;i<x1&&(i&3);i++){u8 c=q[i];if(c)p[i]=c;}
      for(;i+4<=x1;i+=4){u32 w=*(const u32*)(q+i);if(!w)continue;           /* bỏ qua nhanh 4 điểm trong suốt */
        u8*d=p+i;if(((w-0x01010101u)&~w&0x80808080u)==0){                    /* 4 điểm đều đặc */
          u32 a=(u32)(unsigned long)d&3;if(!a)*(u32*)d=w;else if(a==2){*(u16*)d=w;*(u16*)(d+2)=w>>16;}else{d[0]=w;d[1]=w>>8;d[2]=w>>16;d[3]=w>>24;}}
        else{if(w&255)d[0]=w;if(w&0xFF00)d[1]=w>>8;if(w&0xFF0000)d[2]=w>>16;if(w>>24)d[3]=w>>24;}}
      for(;i<x1;i++){u8 c=q[i];if(c)p[i]=c;}}
  }
}
static const char*u8dec(const char*s,int*cp){
  int c=(u8)*s++; if(c<0x80){*cp=c;return s;}
  int n=c>=0xE0?2:1; c&=n==2?15:31; while(n--)c=c<<6|((u8)*s++&63); *cp=c;return s;
}
static const Glyph*glyph(int cp){
  int a=0,b=NGLYPH-1; while(a<=b){int m=(a+b)>>1;if(font[m].cp==cp)return&font[m];if(font[m].cp<cp)a=m+1;else b=m-1;} return&font[31];
}
static int textw(const char*s){int w=0,c;while(*s){s=u8dec(s,&c);w+=glyph(c)->w;}return w;}
static int textn(int x,int y,const char*s,const char*e,int col){
  int c; while(*s&&s!=e){s=u8dec(s,&c);const Glyph*g=glyph(c);
    for(int j=0;j<17;j++){int r=g->r[j],yy=y+j-2;if(!r||yy<0||yy>191)continue;u8*p=fb+yy*256;for(int i=0;r;i++,r>>=1)if((r&1)&&(u32)(x+i-1)<256)p[x+i-1]=col;}
    x+=g->w;} return x;
}
static int text(int x,int y,const char*s,int col){return textn(x,y,s,0,col);}
static void textc(int x,int y,const char*s,int col){text(x-textw(s)/2,y,s,col);}
static void textr(int x,int y,const char*s,int col){text(x-textw(s),y,s,col);}
static void texto(int x,int y,const char*s,int col,int o){text(x-1,y,s,o);text(x+1,y,s,o);text(x,y-1,s,o);text(x,y+1,s,o);text(x,y,s,col);}
/* xuống dòng theo từ; trả về số dòng. limit: số ký tự được hiện (chữ chạy) */
static int wrap(int x,int y,int w,const char*s,int col,int lh,int limit){
  int lines=1,cx=0; 
  while(*s){
    const char*e=s;int ww=0,c,n=0; while(*e&&*e!=' '&&*e!='\n'){e=u8dec(e,&c);ww+=glyph(c)->w;n++;}
    if(cx&&cx+ww>w){cx=0;y+=lh;lines++;}
    if(limit>0){const char*q=s;int k=n<limit?n:limit;while(k--)q=u8dec(q,&c); if(q!=s)textn(x+cx,y,s,q,col);limit-=n;}
    cx+=ww; if(*e==' '){cx+=5;e++;} else if(*e=='\n'){cx=0;y+=lh;lines++;e++;} s=e;
  } return lines;
}
enum{SBN=900};static char sb[SBN];static int sl;
static void sbeg(void){sl=0;sb[0]=0;}
static void sadd(const char*s){while(*s&&sl<SBN-1)sb[sl++]=*s++;sb[sl]=0;}
static void snum(int n){char t[12];int i=0;if(n<0){sadd("-");n=-n;}do t[i++]='0'+n%10;while(n/=10);while(i&&sl<SBN-1)sb[sl++]=t[--i];sb[sl]=0;}
static void panel(int x,int y,int w,int h){fill(x,y,w,h,C_K1);fill(x+1,y+1,w-2,h-2,C_S1);fill(x+2,y+2,w-4,h-4,C_S3);fill(x+3,y+3,w-6,h-6,C_K1);fill(x+4,y+4,w-8,h-8,C_L2);}
