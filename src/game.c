/* Làng Ven Đê - lõi trò chơi, không phụ thuộc phần cứng */
#include "plat.h"
#include "gfx.h"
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

/* ------------------------------------------------------------ dữ liệu */
enum{RICE,RAU,KHOAI,DO,CA,NGO,SUHAO,NC0,            /* 7 cây có từ 0.1, giữ thứ tự để mã lưu cũ đọc đúng */
     LAC=NC0,BIDO,MUOP,DUAHAU,MONGTOI,BAU,DUACHUOT,OT,CAI,BAPCAI,HANHLA,KHOAITAY,CACHUA,NC};
enum{RO=NC,CHEP,TRE,TRAM,NF0,DIEC=NF0,ME,BONG,QUA,LUON,NGANH,LANG,CHIEN,NI,NFISH=NI-NC};   /* nông sản rồi cá */
#define M(a) (1u<<(a))
static const struct{const char*name,*prod,*months;u8 days,regrow,yield;u16 season;u8 cost,sell;int seed,icon,sp;}crop[NC]={
 {"Mạ lúa","Thóc","tháng 1–3, 6–8",12,0,3,M(1)|M(2)|M(3)|M(6)|M(7)|M(8),8,13,SP_S_RICE,SP_P_RICE,SP_RICE0},
 {"Hạt rau muống","Rau muống","tháng 3–9",4,2,1,M(3)|M(4)|M(5)|M(6)|M(7)|M(8)|M(9),8,9,SP_S_RAU,SP_P_RAU,SP_RAU0},
 {"Dây khoai lang","Khoai lang","tháng 12–2, 8–9",7,0,2,M(12)|M(1)|M(2)|M(8)|M(9),10,14,SP_S_KHOAI,SP_P_KHOAI,SP_KHOAI0},
 {"Hạt đỗ","Đỗ","tháng 1–3",6,0,2,M(1)|M(2)|M(3),8,12,SP_S_DO,SP_P_DO,SP_DO0},
 {"Hạt cà","Cà pháo","tháng 2–5",7,3,1,M(2)|M(3)|M(4)|M(5),14,14,SP_S_CA,SP_P_CA,SP_CA0},
 {"Hạt ngô","Ngô","tháng 2–4, 8–9",8,0,2,M(2)|M(3)|M(4)|M(8)|M(9),14,20,SP_S_NGO,SP_P_NGO,SP_NGO0},
 {"Hạt su hào","Su hào","tháng 9–12",6,0,1,M(9)|M(10)|M(11)|M(12),12,30,SP_S_SUHAO,SP_P_SUHAO,SP_SUHAO0},
 {"Hạt lạc","Lạc","tháng 1–3",9,0,3,M(1)|M(2)|M(3),14,10,SP_S_LAC,SP_P_LAC,SP_LAC0},
 {"Hạt bí đỏ","Bí đỏ","tháng 1–3, 8–9",11,0,1,M(1)|M(2)|M(3)|M(8)|M(9),16,46,SP_S_BIDO,SP_P_BIDO,SP_BIDO0},
 {"Hạt mướp","Mướp","tháng 3–7",7,3,1,M(3)|M(4)|M(5)|M(6)|M(7),18,15,SP_S_MUOP,SP_P_MUOP,SP_MUOP0},
 {"Hạt dưa hấu","Dưa hấu","tháng 2–5",12,0,1,M(2)|M(3)|M(4)|M(5),24,66,SP_S_DUAHAU,SP_P_DUAHAU,SP_DUAHAU0},
 {"Hạt mồng tơi","Mồng tơi","tháng 4–8",5,2,1,M(4)|M(5)|M(6)|M(7)|M(8),8,8,SP_S_MONGTOI,SP_P_MONGTOI,SP_MONGTOI0},
 {"Hạt bầu","Quả bầu","tháng 4–8",9,3,1,M(4)|M(5)|M(6)|M(7)|M(8),18,20,SP_S_BAU,SP_P_BAU,SP_BAU0},
 {"Hạt dưa chuột","Dưa chuột","tháng 2–5",6,2,1,M(2)|M(3)|M(4)|M(5),14,9,SP_S_DUACHUOT,SP_P_DUACHUOT,SP_DUACHUOT0},
 {"Hạt ớt","Ớt","tháng 3–8",8,2,1,M(3)|M(4)|M(5)|M(6)|M(7)|M(8),16,10,SP_S_OT,SP_P_OT,SP_OT0},
 {"Hạt cải","Cải bẹ","tháng 9–12",5,0,1,M(9)|M(10)|M(11)|M(12),8,16,SP_S_CAI,SP_P_CAI,SP_CAI0},
 {"Hạt bắp cải","Bắp cải","tháng 10–1",9,0,1,M(10)|M(11)|M(12)|M(1),18,40,SP_S_BAPCAI,SP_P_BAPCAI,SP_BAPCAI0},
 {"Hành giống","Hành lá","tháng 9–1",5,3,1,M(9)|M(10)|M(11)|M(12)|M(1),10,8,SP_S_HANHLA,SP_P_HANHLA,SP_HANHLA0},
 {"Khoai tây giống","Khoai tây","tháng 10–12",10,0,2,M(10)|M(11)|M(12),22,22,SP_S_KHOAITAY,SP_P_KHOAITAY,SP_KHOAITAY0},
 {"Hạt cà chua","Cà chua","tháng 9–12",9,3,1,M(9)|M(10)|M(11)|M(12),18,16,SP_S_CACHUA,SP_P_CACHUA,SP_CACHUA0}};
/* cá: chỗ câu (bit 0 ao nhà, 1 ao làng, 2 sông Hồng, 3 đầm sen), tháng có cá, giờ (0 cả ngày, 1 chỉ đêm hoặc mưa), độ hiếm, tốc độ */
enum{W_AO=1,W_LANG=2,W_SONG=4,W_DAM=8};
static const struct{const char*n;u8 sell;s16 icon;u8 eat,where;u16 months;u8 night,w,spd;const char*where_,*t;}fishd[NFISH]={
 {"Cá rô",6,SP_P_RO,14,W_AO|W_LANG|W_DAM,0x1FFE,0,30,14,"ao, đầm, cả năm","Cá rô đồng nhỏ mà khỏe, mưa đầu mùa còn lóp ngóp bò lên bờ. Có câu: “Rô đồng chiên giòn, ăn cơm mới ngon.”"},
 {"Cá chép",12,SP_P_CHEP,24,W_AO|W_LANG|W_SONG,0x1FFE,0,20,20,"ao, sông, cả năm","Chuyện kể cá chép vượt Vũ Môn hóa rồng, nên người ta ví học trò chăm chỉ như cá chép.|Ngày ông Táo thì thả cá chép."},
 {"Cá trê",18,SP_P_TRE,28,W_AO|W_DAM,0x1FFE,1,10,27,"ao, đầm, ban đêm","Cá trê da trơn, có râu, ban ngày rúc bùn, đêm mới đi kiếm ăn. Cẩn thận ngạnh trê đâm đau tay."},
 {"Cá trắm",30,SP_P_TRAM,40,W_AO|W_LANG,0x1FFE,0,7,33,"ao, cả năm","Cá trắm ăn cỏ, lớn rất nhanh. Cá trắm kho niêu đất là món ngon nổi tiếng của làng Vũ Đại."},
 {"Cá diếc",7,SP_P_DIEC,14,W_AO|W_LANG|W_DAM,0x1FFE,0,26,16,"ao, đầm, cả năm","Cá diếc giống cá chép con nhưng không có râu. Cháo cá diếc ngày xưa nấu cho người ốm, người già."},
 {"Cá mè",10,SP_P_ME,18,W_AO|W_LANG,0x07F8,0,16,18,"ao, tháng 3–10","Cá mè đầu to, vảy trắng bạc. Có câu “Cá mè một lứa” để nói những người giống nhau như đúc."},
 {"Cá bống",8,SP_P_BONG,14,W_SONG,0x1FFE,0,30,15,"sông, cả năm","Cá bống nhỏ, hay nằm sát đáy cát.|Chuyện Tấm Cám có con cá bống Tấm nuôi trong giếng: “Bống bống bang bang, lên ăn cơm vàng cơm bạc nhà ta.”"},
 {"Cá quả",22,SP_P_QUA,30,W_DAM,0x07F0,0,14,30,"đầm sen, tháng 4–10","Cá quả còn gọi là cá chuối, thân dài khoang đen. Cá quả bố mẹ canh giữ đàn con rất kỹ."},
 {"Lươn",26,SP_P_LUON,30,W_DAM,0x03F0,1,12,30,"đầm sen, tháng 4–9, đêm, mưa","Lươn sống trong hang bùn bờ ruộng, trơn tuột khó bắt.|Có câu “Lươn ngắn lại chê chạch dài”: mình có lỗi mà lại chê người."},
 {"Cá ngạnh",20,SP_P_NGANH,26,W_SONG,0x03F8,0,14,26,"sông, tháng 3–9","Cá ngạnh sống ở sông nước chảy, có ngạnh nhọn hai bên mang. Ông Bảy bảo cá ngạnh nấu canh chua là ngon nhất."},
 {"Cá lăng",40,SP_P_LANG,40,W_SONG,0x1FFE,0,6,36,"sông, cả năm, hiếm","Cá lăng to, da trơn, sống ở chỗ nước sâu sông Hồng. Ai câu được cá lăng là cả bến khen."},
 {"Cá chiên",60,SP_P_CHIEN,50,W_SONG,0x01E0,0,3,40,"sông, tháng 5–8, rất hiếm","Cá chiên là cá quý của sông Hồng, sống nơi nước xiết, đá ngầm. Mùa lũ nước đỏ phù sa mới có người câu được."}};
enum{FISHMAX=3};  /* mỗi ngày ao chỉ cho câu chừng ấy con, để câu cá là nghề phụ */
static const u8 eatv[NC]={6,10,18,8,6,14,12, 10,26,10,30,6,12,8,4,8,16,4,18,10};
static const char*itname(int i){return i<NC?crop[i].prod:fishd[i-NC].n;}
static int iticon(int i){return i<NC?crop[i].icon:fishd[i-NC].icon;}
static int itsell(int i){return i<NC?crop[i].sell:fishd[i-NC].sell;}
static int iteat(int i){return i<NC?eatv[i]:fishd[i-NC].eat;}
static const u8 dates[10]={1,3,5,8,10,15,18,21,23,28};
static const char*const mon[13]={"","Giêng","Hai","Ba","Tư","Năm","Sáu","Bảy","Tám","Chín","Mười","Mười một","Chạp"};
static const char*const seaname[4]={"Mùa xuân","Mùa hạ","Mùa thu","Mùa đông"};
/* ngày lễ. Trong lời thoại, dấu | là sang trang mới */
static const struct{u8 d,m;const char*n,*t;}fest[]={
 {1,1,"Tết Nguyên Đán","Mồng một Tết! Sáng nay ai cũng mặc áo mới, chúc nhau năm mới an khang. Người lớn mừng tuổi trẻ con bằng phong bao đỏ.|Mâm cỗ Tết có bánh chưng xanh, giò lụa, thịt đông, dưa hành. Người đầu tiên bước vào nhà gọi là người “xông đất”."},
 {15,1,"Rằm tháng Giêng","Rằm tháng Giêng là đêm trăng tròn đầu tiên của năm. “Lễ Phật quanh năm không bằng rằm tháng Giêng.”|Nhà nhà lên chùa thắp hương, cầu cả năm bình an. Bà Cả nấu xôi, chè để cúng."},
 {10,2,"Hội làng","Hôm nay hội làng! Trống chiêng vang cả xóm. Các cụ mặc áo the, rước kiệu từ đình đi quanh làng.|Sân đình có đánh đu, kéo co, đấu vật, thổi cơm thi. Bên ao có múa rối nước, chú Tễu cười toe toét."},
 {3,3,"Tết Hàn thực","Hôm nay Tết Hàn thực. Nhà nhà nặn bánh trôi, bánh chay để cúng tổ tiên.|Bánh trôi có viên đường ở giữa. Bánh chay nhân đỗ xanh, chan nước đường gừng, rắc vừng trắng."},
 {10,3,"Giỗ Tổ Hùng Vương","“Dù ai đi ngược về xuôi, nhớ ngày Giỗ Tổ mồng mười tháng ba.”|Hôm nay cả nước nhớ các vua Hùng, những người đầu tiên dựng nước Văn Lang."},
 {5,5,"Tết Đoan Ngọ","Tết Đoan Ngọ, Tết diệt sâu bọ! Sáng sớm cả nhà ăn rượu nếp, mận, vải, bánh tro.|Giữa trưa người ta hái lá ngải, lá mơ về phơi làm thuốc. Trẻ con được nhuộm móng tay đỏ bằng lá móng."},
 {15,7,"Rằm tháng Bảy","Rằm tháng bảy là lễ Vu Lan, ngày nhớ ơn cha mẹ, ông bà.|Tháng bảy hay có mưa ngâu. Chuyện kể Ngưu Lang, Chức Nữ mỗi năm gặp nhau một lần trên cầu ô thước, khóc thành mưa."},
 {15,8,"Tết Trung thu","Tết Trung thu, Tết của thiếu nhi! Trăng rằm tháng tám tròn và sáng nhất năm.|Tối nay trẻ con rước đèn ông sao, xem múa lân, phá cỗ. Nhìn kỹ trăng sẽ thấy chú Cuội ngồi gốc cây đa."},
 {10,10,"Tết Cơm mới","Tết Cơm mới! Gặt xong vụ mùa, nồi cơm gạo mới đầu tiên được dâng lên tổ tiên.|Rồi cả nhà mới cùng ăn cơm mới thơm phức, với cá kho, rau luộc, cà muối."},
 {23,12,"Ông Công ông Táo","Hai mươi ba tháng chạp, tiễn ông Công ông Táo về trời.|Nhà nhà thả cá chép ra ao, ra sông để ông Táo cưỡi cá bay lên kể chuyện cả năm cho Ngọc Hoàng nghe."},
 {28,12,"Tất niên","Hôm nay tất niên, bữa cơm cuối năm cả nhà sum họp.|Nhà nhà gói bánh chưng, thức đêm canh nồi bánh, kể chuyện bên bếp lửa hồng. Sắp Tết rồi!"}};
enum{NFEST=sizeof fest/sizeof fest[0]};
#include "people.h"
#include "food.h"
#include "spirit.h"
#include "tales.h"

/* ------------------------------------------------------------ trạng thái */
enum{G0X=3,G0Y=13,GW=6,GH=4,P0X=3,P0Y=21,PW=8,PH=5,NG=GW*GH,NP=NG+PW*PH};
typedef struct{u8 st,crop,age,wet;}Plot;     /* st:0 trống 1 đã cuốc 2 có cây */
static struct{int day,money,energy,water,quest,sown,trau,giftDay,vq,vst,vprog,vdone,fseen;u8 seed[NC],item[NI],fr[NPPL],fl[NPPL],pan[NPAN],dsh[ND];u16 fcung;u8 pen,na[3],pigd[2],egg[2],girl,pet,nm[2][8],petl,hlv,hb;u16 xp[4],fcaught,bamem;u8 tlv[3];u8 gear,tea,hseen,brew[2],nd[NNODE],tale[12];unsigned long long weed;Plot p[NP];}S;   /* bamem: bit 0-11 kỷ niệm về bà, bit 12 đã ra mộ bà; tlv: cấp cuốc, gáo, cần câu */
/* gear: bit 0 liềm, bit 1 rìu; tea: chỗ trồng chè đã trồng; hseen: cây thuốc đã biết; brew: vò rượu, chum trà; nd: chỗ khai thác (src/nature.h); weed: cỏ dại trên ô đất */
static void natureMorning(void);
/* vq: việc làng đang tới (bảng VT), vst: 1 là đã nhận việc, vprog: tiến độ (số ngày đắp đê), vdone: số việc làm xong trong năm */
enum{AGUARD=10};
#define CODEMSG1 "Đã lưu vào thẻ nhớ, lần sau chọn “Chơi tiếp”. Mã này để dự phòng. Vào lại thì bắt đầu từ sáng."
#define CODEMSG0 "Vào lại thì chọn “Nhập mã lưu” ở màn tiêu đề. Mã giữ ngày, tiền, đồ đạc; vào lại thì bắt đầu từ sáng."
#define QUITMSG "Từ sáng chưa lưu! Bấm lần nữa để thoát"
static int aGuard,askQuit;
static int dayi,month,year,seas,ngay,rain,tmin,ttick,mult=10; static int wx,flashT;   /* thời tiết: 0 nắng 1 mưa 2 mưa phùn 3 mưa giông 4 sương sớm */ static int fishToday,dikeToday;
enum{TITLE,PLAY,DLG,SHOP,BAG,FISH,NIGHT,PAUSE,CODE,ENTRY,HELP,TRANS,BOOK,COOK,NEWC,NAMEK};
/* khu (bản đồ) đang đứng */
static int zone;static const ZoneDef*Z=&zones[0];
#define MAPW (Z->w)
#define MAPH (Z->h)
static void zoneGone(void);static int awake(int i);static u8 stallGone;
static void setzone(int z){zone=z;Z=&zones[z];zoneGone();}
/* bản đồ nhỏ của khu: tỉ lệ ms điểm ảnh mỗi ô, canh giữa ô 120x90 */
static int mmox(void){return 8+(120-MAPW*Z->ms)/2;} static int mmoy(void){return 50+(90-MAPH*Z->ms)/2;}
static void mmxy(int cx,int cy,int*x,int*y){*x=mmox()+cx*Z->ms+Z->ms/2;*y=mmoy()+cy*Z->ms+Z->ms/2;}

static char tileCh(int cx,int cy){return cx>=0&&cy>=0&&cx<MAPW&&cy<MAPH?Z->ch[cy*MAPW+cx]:'#';}
static int mode,sel,top_,tool; static int px,py,dir,walk,moving,autoN; static u8 autoP[300];
static int actT,camx,camy,toastT; static char toast[200];
static const char*dlgThen,*dlgThenName;   /* trang nói tiếp sau lời thoại (giới thiệu truyện gốc) */
static const char*dlgName,*dlgText;static int dlgPos,dlgLen,dlgNext;static char dlgBuf[400],dlgAll[900];static const char*dlgRest;
static int shopTab,shopMkt; static int fishSt,fishT,fishPos,fishV,barPos,barV,fishGot,fishKind,floX,floY; static int nightT,nightKind; static char code[520];static int codeN,codeMax;static const char*codeMsg;
typedef struct{int sp,x,y,dir,kind,hx,hy,t,mv,f,z,gone;}Npc; static Npc npc[NNPC];   /* z: khu người đó ở */
static u8 talked[NPPL],gifted[NPPL];   /* trong ngày đã trò chuyện, đã biếu quà chưa */
static int market(void){int d=ngay%10;return d==3||d==8;}
static int marketOpen(void){return market()&&tmin<1080;}   /* chợ phiên họp đến 6 giờ chiều thì tan, dỡ lều */
/* ba lều chợ: lều k chiếm ô 34+4k, 35+4k. Chợ tan thì lều nào khuất khỏi màn hình mới dỡ, không biến mất trước mắt */
static int stallOf(int cx){return cx<37?0:cx<41?1:2;}
static int stallUp(int k){return market()&&zone==SPOT_STALL1_Z&&(marketOpen()||!(stallGone>>k&1));}
static int festToday(void){for(int i=0;i<NFEST;i++)if(fest[i].d==ngay&&fest[i].m==month)return i;return -1;}
static int inseason(int c){return crop[c].season>>month&1;}
static void say_(const char*t){int i=0;for(;t[i]&&i<199;i++)toast[i]=t[i];while(i&&t[i]&&((u8)t[i]&0xC0)==0x80)i--;toast[i]=0;toastT=85;   /* không cắt giữa một chữ có dấu */
#ifdef HOST
  if(wrap(0,0,226,toast,0,14,0)>2||t[i]){printf("thong bao qua dai: %s\n",t);assert(0);}   /* thông báo hiện tối đa 2 dòng */
#endif
}
static void sfx(int s){sfxReq=s;}
static const char*const wxName[5]={"Nắng","Mưa","Mưa phùn","Mưa giông","Sương mù"};
static void setWx(void){wx=0;if(rain)wx=(month<=3||month==12)?2:(month>=5&&month<=8&&S.day%3==0)?3:1;else if((month>=10||month<=2)&&S.day%2==0)wx=4;}
static int isNight(void){return tmin>=1110||tmin<300;}
static int moonLv(void){int d=ngay-15;if(d<0)d=-d;d=4-d/2;return d<0?0:d;}   /* 4: trăng rằm, 0: không trăng */
static void setday(void){
  dayi=S.day%120;month=dayi/10+1;ngay=dates[dayi%10];year=S.day/120+1;seas=(month-1)/3;
  for(int i=0;i<256;i++)palNow[i]=pals[seas][i];
}
static int plotAt(int cx,int cy){
  if(zone!=Z_FARM)return -1;
  if(cx>=G0X&&cx<G0X+GW&&cy>=G0Y&&cy<G0Y+GH)return(cy-G0Y)*GW+cx-G0X;
  if(cx>=P0X&&cx<P0X+PW&&cy>=P0Y&&cy<P0Y+PH)return NG+(cy-P0Y)*PW+cx-P0X; return -1;}
static void dlgPage(void){int i=0;while(*dlgRest&&*dlgRest!='|'&&i<399)dlgBuf[i++]=*dlgRest++;dlgBuf[i]=0;if(*dlgRest=='|')dlgRest++;
  dlgText=dlgBuf;dlgPos=0;dlgLen=0;int c;for(const char*s=dlgBuf;*s;){s=u8dec(s,&c);if(c!=' '&&c!='\n')dlgLen++;}}
static void dialog(const char*n,const char*t,int next){dlgName=n;int i=0;for(;t[i]&&i<899;i++)dlgAll[i]=t[i];dlgAll[i]=0;dlgRest=dlgAll;dlgPage();dlgNext=next;mode=DLG;sfx(SFX_TALK);}
static void nset(int i,int sp,int x,int y,int kind,int z){npc[i]=(Npc){sp,x,y,0,kind,x,y,30+i*13,0,0,z};}
static const char*vgiver(void);static void taleMorning(void);static void crowdMorning(void);static int taleNews(void);
static void animMorning(void);static void push(int sp,int x,int y,int fl,int sy);static int petDay;
/* ------------------------------------------------------------ kỹ năng: trồng trọt, câu cá, chăn nuôi, nấu ăn. Làm việc nào lên kỹ năng ấy, 5 cấp */
enum{SK_FARM,SK_FISH,SK_ANIM,SK_COOK,NSK};
static const char*const skName[NSK]={"Trồng trọt","Câu cá","Chăn nuôi","Nấu ăn"};
static const u16 skNeed[6]={0,100,350,900,1800,3200};
static const char*const skPerk[NSK][5]={
 {"Gáo đựng được 18 lần tưới","Cuốc bớt 1 sức","Thu hoạch có lúc được gấp đôi","Tưới cây không tốn sức","Thu hoạch hay được gấp đôi"},
 {"Cá cắn câu nhanh hơn","Thanh câu dài hơn","Mỗi ngày câu thêm 1 con","Thanh câu dài hơn nữa","Câu thêm 1 con, cá cắn lâu hơn"},
 {"Gà vịt ăn no là đẻ trứng","Lợn lớn nhanh hơn","Có lúc nhặt được trứng đôi","Lợn lớn bán thêm 200đ","Trứng bán thêm 2đ một quả"},
 {"Món ăn hồi thêm sức","Nấu nhanh, chỉ mất 5 phút","Có lúc nấu được hai phần","Món ăn hồi thêm sức nữa","Hay nấu được hai phần"}};
static int sklv(int k){int l=0;while(l<5&&S.xp[k]>=skNeed[l+1])l++;return l;}
static void gainxp(int k,int n){int l=sklv(k),v=S.xp[k]+n;S.xp[k]=v>4000?4000:v;int l2=sklv(k);
  if(l2>l){sbeg();sadd(skName[k]);sadd(" lên cấp ");snum(l2);sadd("! ");sadd(skPerk[k][l2-1]);say_(sb);sfx(SFX_WIN);botDirty=1;}}
static int fishBar(void){int l=sklv(SK_FISH);return 42+(l>=2?6:0)+(l>=4?6:0)+(S.tlv[2]>=1?6:0);}
static int wcap(void){return (sklv(SK_FARM)>=1?18:12)+(S.tlv[1]>=1?12:0);}
/* ------------------------------------------------------------ nhà: 4 cấp, nhờ bác Thiết gọi phường thợ làm */
static const char*const houseName[4]={"Nhà tranh vách đất","Nhà ngói ba gian","Nhà ngói năm gian","Nhà gỗ lim"};
static const u16 hMoney[3]={2000,5000,12000};static const u8 hRice[3]={20,30,40},hTre[3]={6,12,20};
static const char*const hPerk[4]={"","Mái ngói không dột: ngủ muộn vẫn dậy đủ sức","Sân gạch phơi thóc: bán thóc được giá hơn","Khách quý hay ghé: trò chuyện thân nhanh gấp đôi"};
static const char*const hDone[3]={
 "Lễ cất nóc nhà ngói ba gian! Ngày xưa làm nhà phải chọn ngày lành, lúc gác nóc thì đốt pháo, mời họ hàng làng xóm đến chung vui.|Nhà ba gian: gian giữa đặt bàn thờ tổ tiên, hai gian bên để ở. Mái ngói đỏ không dột nữa rồi.|Sức tối đa thêm 10. Ngủ muộn vẫn dậy đủ sức.",
 "Nhà ngói năm gian, có sân gạch rộng! Mùa gặt, cả nhà phơi thóc trên sân, tối quây quần hóng mát.|Treo tranh Đông Hồ lên vách: tranh lợn, tranh gà in trên giấy điệp, màu lấy từ lá cây, sỏi son, than lá tre.|Sức tối đa thêm 10. Thóc phơi sân bán được giá hơn.",
 "Nhà gỗ lim hai tầng mái, cột to, cửa chạm hoa lá! Gỗ lim rất cứng, nhà làm bằng lim để được hàng trăm năm.|Trên bàn thờ treo hoành phi, hai bên cột treo câu đối, chữ do cụ Đồ viết.|Ăn mừng nhà mới, cả làng tới chúc. Sức tối đa thêm 10, dân làng hay ghé chơi nên thân nhanh hơn."};
static int emax(void){return 100+10*S.hlv;}
static int hDoneMsg,incDay;static int houseCan(void);static int fishSpot(void);
/* ------------------------------------------------------------ tên nhân vật và thú cưng
   Mỗi chữ một byte: số thứ tự chữ cái (1..30, 30 là dấu cách) cộng dấu thanh nhân 32 (0 không dấu, 1 huyền, 2 sắc, 3 hỏi, 4 ngã, 5 nặng) */
enum{NLET=30,NAMEMAX=8};
static const char*const VB[NLET]={"a","ă","â","b","c","d","đ","e","ê","g","h","i","k","l","m","n","o","ô","ơ","p","q","r","s","t","u","ư","v","x","y"," "};
static const char*const VBU[NLET]={"A","Ă","Â","B","C","D","Đ","E","Ê","G","H","I","K","L","M","N","O","Ô","Ơ","P","Q","R","S","T","U","Ư","V","X","Y"," "};
static const s8 VI[NLET]={0,1,2,-1,-1,-1,-1,3,4,-1,-1,5,-1,-1,-1,-1,6,7,8,-1,-1,-1,-1,-1,9,10,-1,-1,11,-1};
static const char*const TL[12][6]={{"a","à","á","ả","ã","ạ"},{"ă","ằ","ắ","ẳ","ẵ","ặ"},{"â","ầ","ấ","ẩ","ẫ","ậ"},{"e","è","é","ẻ","ẽ","ẹ"},{"ê","ề","ế","ể","ễ","ệ"},{"i","ì","í","ỉ","ĩ","ị"},
 {"o","ò","ó","ỏ","õ","ọ"},{"ô","ồ","ố","ổ","ỗ","ộ"},{"ơ","ờ","ớ","ở","ỡ","ợ"},{"u","ù","ú","ủ","ũ","ụ"},{"ư","ừ","ứ","ử","ữ","ự"},{"y","ỳ","ý","ỷ","ỹ","ỵ"}};
static const char*const TU[12][6]={{"A","À","Á","Ả","Ã","Ạ"},{"Ă","Ằ","Ắ","Ẳ","Ẵ","Ặ"},{"Â","Ầ","Ấ","Ẩ","Ẫ","Ậ"},{"E","È","É","Ẻ","Ẽ","Ẹ"},{"Ê","Ề","Ế","Ể","Ễ","Ệ"},{"I","Ì","Í","Ỉ","Ĩ","Ị"},
 {"O","Ò","Ó","Ỏ","Õ","Ọ"},{"Ô","Ồ","Ố","Ổ","Ỗ","Ộ"},{"Ơ","Ờ","Ớ","Ở","Ỡ","Ợ"},{"U","Ù","Ú","Ủ","Ũ","Ụ"},{"Ư","Ừ","Ứ","Ử","Ữ","Ự"},{"Y","Ỳ","Ý","Ỷ","Ỹ","Ỵ"}};
static int nmLen(int w){int n=0;while(n<NAMEMAX&&S.nm[w][n])n++;return n;}
/* tên viết hoa chữ đầu mỗi tiếng; chưa đặt thì dùng tên mặc định */
static const char*nameOf(int w){static char o[2][40];char*b=o[w];int l=0,up=1;b[0]=0;
  for(int i=0;i<nmLen(w);i++){int c=(S.nm[w][i]&31)-1,t=S.nm[w][i]>>5;if(c<0||c>=NLET)continue;const char*q=VI[c]>=0?(up?TU:TL)[VI[c]][t<6?t:0]:(up?VBU:VB)[c];while(*q&&l<38)b[l++]=*q++;b[l]=0;up=c==NLET-1;}
  if(!l)return w?(S.pet?"Mướp":"Vàng"):(S.girl?"Mai":"Nam");return b;}
/* thời tiết tính từ số ngày (không bốc thăm), nên tắt máy mở lại vẫn đúng như sáng hôm đó */
static int dayRoll(int d){u32 h=(u32)d*2654435761u;h^=h>>15;h*=2246822519u;h^=h>>13;return h%100;}
static void morning(void){
  setday(); animMorning(); tmin=360;ttick=0;fishToday=0;dikeToday=0;for(int i=0;i<NPPL;i++)talked[i]=gifted[i]=0; rain=S.day>1&&dayRoll(S.day)<((month>=5&&month<=8)?40:(month<=3?28:12));setWx();
  if(rain)for(int i=0;i<NG;i++)if(S.p[i].st)S.p[i].wet=1;
  setzone(SPOT_HOME_Z);px=SPOT_HOME_X;py=SPOT_HOME_Y;dir=0;autoN=0;actT=0;
#define NS(i,sp,n,k) nset(i,sp,SPOT_##n##_X,SPOT_##n##_Y,k,SPOT_##n##_Z)
  NS(N_CHIEF,SP_CHIEF_D0,CHIEF,0);NS(N_BACA,SP_BACA_D0,BACA,0);if(market())NS(N_LUA,SP_LUA_D0,LUA,0);else NS(N_LUA,SP_LUA_D0,LUAHOME,0);NS(N_CUDO,SP_CUDO_D0,CUDO,0);
  NS(N_SU,SP_SU_D0,MONK,0);NS(N_BAY,SP_BAY_D0,BAY,0);NS(N_MAN,SP_MAN_D0,MAN,0);NS(N_THIET,SP_THIET_D0,THIET,0);NS(N_MIT,SP_MIT_D0,MIT,0);
  NS(N_TI,SP_TI_D0,TI,1);NS(N_BUFF,SP_BUFF0,BUFF,2);NS(N_HEN,SP_HEN0,HEN,2);NS(N_HEN2,SP_HEN0,HEN2,2);NS(N_DOG,S.pet?SP_CAT0:SP_DOG0,DOG,2);
  NS(N_HANG,SP_HANG_D0,HANG,0);NS(N_SAT,SP_SAT_D0,SAT,0);NS(N_LANG,SP_LANG_D0,LANG,0);taleMorning();crowdMorning();incDay=0;
  int f=festToday(); sbeg(); if(f>=0)S.fseen|=1<<f;   /* ngày lễ đã qua thì sổ tay có trang đó */
  if(f>=0){sadd(fest[f].n);sadd("! Ra đình gặp bác Trưởng thôn.");}
  else if(market())sadd("Hôm nay chợ phiên họp, bán được giá!"); else if(wx==2)sadd("Mưa phùn lất phất, khỏi phải tưới vườn."); else if(wx==3)sadd("Hôm nay có mưa giông, khỏi phải tưới vườn."); else if(rain)sadd("Trời mưa, khỏi phải tưới vườn."); else if(wx==4)sadd("Sương mù giăng kín đồng. Lát nữa nắng lên."); else if(ngay==15)sadd("Hôm nay ngày rằm, tối nay trăng tròn!"); else {sadd(seaname[seas]);sadd(", trời nắng ráo.");}
  {const char*g=vgiver();if(f<0&&g){sbeg();sadd(g);sadd(" có việc nhờ cháu.");}else if(f<0&&!market()&&houseCan()){sbeg();sadd("Đủ tiền làm nhà mới rồi! Hỏi bác Thiết ở xóm làng.");}
   else if(f<0)taleNews();}
  say_(sb); botDirty=1;
}
static void autosave(void);
static void nextday(void){
  for(int i=0;i<NP;i++){Plot*p=&S.p[i];if(p->st==2&&(p->wet||i>=NG)&&p->age<crop[p->crop].days)p->age++;p->wet=0;}
  S.day++; if(S.hb&&!--S.hb){S.hlv++;hDoneMsg=1;} if(S.day%120==0){S.vq=S.vst=S.vprog=S.vdone=0;} morning();natureMorning();autosave();   /* tre, sen, chè lớn qua đêm (chỉ ở đây: nạp mã lưu cũng gọi morning) */
}
static void newgame(void){
  u8*z=(u8*)&S;for(u32 i=0;i<sizeof S;i++)z[i]=0;
  S.money=120;S.energy=100;S.water=12;S.giftDay=-1;S.seed[DO]=6;S.seed[KHOAI]=4;S.seed[RICE]=6;tool=0;morning();
}
/* ------------------------------------------------------------ mã lưu: 32 ký tự, 5 bit mỗi ký tự */
static const char AL[]="ABCDEFGHJKLNPQRSTUVXYZ0123456789";
enum{CODEMAX=270};   /* mã dài nhất nhập tay được: 9 dòng x 30 ký tự */
static u8 bits[2600];static int bn;
static void wb(int v,int n){for(int i=n-1;i>=0;i--)if(bn<2500)bits[bn++]=v>>i&1;}
static int rb(int n){int v=0;while(n--)v=v<<1|(bn<codeMax?bits[bn]:0),bn++;return v;}
static u32 csum(int n){u32 h=0x2F1B;for(int i=0;i<n;i++){h^=bits[i]+1;h*=16777619u;h^=h>>13;}return h&0x7FFF;}
static void wcount(int v){if(!v)wb(0,1);else{wb(1,1);if(v<16)wb(0,1),wb(v,4);else wb(1,1),wb(v,7);}}
static int rcount(void){if(!rb(1))return 0;return rb(1)?rb(7):rb(4);}
/* ô: 0 trống, 1 đã cuốc, 2+ cây; ruộng chỉ có lúa nên gọn 4 bit */
static u16 pv[NP];   /* cây mới (từ 0.2) ghi dạng 127 + loại cây 4 bit + tuổi 5 bit */
static int pval(int i){Plot*p=&S.p[i];return p->st==0?0:p->st==1?1:p->crop>=NC0?1000+p->crop*64+p->age:2+(i<NG?p->crop<<4:0)+p->age;}
static int pleft(int i){return i==0||i==NG?0:pv[i-1];}
static int pup(int i){int w=i<NG?GW:PW,j=i<NG?i:i-NG;return j<w?0:pv[i-w];}
static void mkcode(void){
  bn=0;wb(S.day,11);if(S.money<1024)wb(0,1),wb(S.money,10);else wb(1,1),wb(S.money>999999?999999:S.money,20);
  wb(S.quest,3);wb(S.sown>3?3:S.sown,2);wb(S.trau,1);for(int i=0;i<NC0;i++)wcount(S.seed[i]);for(int i=0;i<NC0;i++)wcount(S.item[i]);for(int i=RO;i<NF0;i++)wcount(S.item[i]);
  for(int i=0;i<NP;i++){int v=pv[i]=pval(i),a=pleft(i),b=pup(i);
    if(v==a)wb(0,1);else if(v==b)wb(2,2);else{wb(3,2);if(v>=1000)wb(127,7),wb(S.p[i].crop-NC0,4),wb(S.p[i].age,5);else wb(v,i<NG?7:4);}}
  wb(S.vq,5);wb(S.vst,1);wb(S.vprog,3);wb(S.vdone,5);  /* thêm ở 0.2; mã cũ không có phần này thì đọc ra 0 */
  for(int i=0;i<NPPL;i++){if(!S.fr[i]&&!S.fl[i])wb(0,1);else{wb(1,1);wb(S.fr[i],7);if(S.fl[i]==S.fr[i]/HEART)wb(0,1);else wb(1,1),wb(S.fl[i],3);}}wb(S.fseen,NFEST);  /* thân thiết, sổ tay */
  for(int i=0;i<NPAN0;i++)wcount(S.pan[i]);for(int i=0;i<ND0;i++)wcount(S.dsh[i]);wb(S.fcung,NFEST);  /* đồ bếp, món ăn, ngày lễ đã cúng */
  wb(S.pen,3);wb(S.na[0],3);wb(S.na[1],3);wb(S.na[2],2);for(int i=0;i<2;i++)wb(S.pigd[i],5);wb(S.egg[0],4);wb(S.egg[1],4);for(int i=NPAN0;i<NPAN1;i++)wcount(S.pan[i]);  /* gà vịt lợn */
  wb(S.girl,1);wb(S.pet,1);wb(S.petl,7);wb(S.hlv+1,3);wb(S.hb,2);for(int k=0;k<4;k++)wb(S.xp[k],12);for(int w=0;w<2;w++){int n=nmLen(w);wb(n,4);for(int i=0;i<n;i++){int c=(S.nm[w][i]&31)-1;wb(c,5);if(VI[c]>=0)wb(S.nm[w][i]>>5,3);}}  /* bạn gái hay trai, chó hay mèo, hai cái tên */
  for(int i=NC0;i<NC;i++)wcount(S.seed[i]);for(int i=NC0;i<NC;i++)wcount(S.item[i]);for(int i=NF0;i<NI;i++)wcount(S.item[i]);wb(S.fcaught,NFISH);  /* cây và cá mới */
  wb(S.bamem,13);for(int k=0;k<3;k++)wb(S.tlv[k],2);  /* nghĩa trang, đồ nghề phố huyện */
  wb(S.gear,2);wb(S.tea,6);wb(S.hseen,6);wb(S.brew[0],2);wb(S.brew[1],2);for(int i=NPAN1;i<NPAN;i++)wcount(S.pan[i]);for(int d=ND0;d<ND;d++)wcount(S.dsh[d]);for(int i=0;i<NNODE;i++)if(!nodes[i].k)wb(S.nd[i],2);  /* tre, sen, chè, thuốc, rượu */
  for(int k=0;k<NTALE;k++)wb(S.tale[k],2);  /* truyện xưa */
  while((bn+15)%5)wb(0,1); u32 h=csum(bn);wb(h,15);codeN=bn/5;
  for(int i=0;i<codeN;i++){int v=0;for(int k=0;k<5;k++)v=v<<1|bits[i*5+k];code[i]=AL[v];}code[codeN]=0;
}
static int loadcode(void){
  if(codeN<12)return 0;
  for(int i=0;i<codeN;i++){int v=0;while(AL[v]!=code[i])v++;for(int k=0;k<5;k++)bits[i*5+k]=v>>(4-k)&1;}
  int n=codeN*5-15;bn=n;codeMax=codeN*5;u32 h=rb(15);if(h!=csum(n))return 0;
  newgame();bn=0;codeMax=n;S.day=rb(11);S.money=rb(1)?rb(20):rb(10);S.quest=rb(3);S.sown=rb(2);S.trau=rb(1);
  for(int i=0;i<NC0;i++)S.seed[i]=rcount();for(int i=0;i<NC0;i++)S.item[i]=rcount();for(int i=RO;i<NF0;i++)S.item[i]=rcount();
  for(int i=0;i<NP;i++){int v=!rb(1)?pleft(i):!rb(1)?pup(i):rb(i<NG?7:4);if(v==127&&i<NG){int c=NC0+rb(4),a=rb(5);v=1000+c*64+a;}pv[i]=v;Plot*p=&S.p[i];p->crop=p->age=0;
    if(v>=1000){p->st=2;p->crop=(v-1000)/64;p->age=(v-1000)%64;if(p->crop>=NC)p->st=p->crop=p->age=0;else if(p->age>crop[p->crop].days)p->age=crop[p->crop].days;}
    else if(v<2)p->st=v;else{p->st=2;p->crop=i<NG?(v-2)>>4:0;p->age=i<NG?(v-2)&15:v-2;if(p->crop>=NC)p->st=p->crop=0;if(p->age>crop[p->crop].days)p->age=crop[p->crop].days;}}
  S.vq=rb(5);S.vst=rb(1);S.vprog=rb(3);S.vdone=rb(5);
  for(int i=0;i<NPPL;i++)if(rb(1)){int a=rb(7);S.fr[i]=a>5*HEART?5*HEART:a;int b=rb(1)?rb(3):S.fr[i]/HEART;S.fl[i]=b>5?5:b;}S.fseen=rb(NFEST);
  for(int i=0;i<NPAN0;i++)S.pan[i]=rcount();for(int i=0;i<ND0;i++)S.dsh[i]=rcount();S.fcung=rb(NFEST);
  S.pen=rb(3);S.na[0]=rb(3);S.na[1]=rb(3);S.na[2]=rb(2);for(int i=0;i<2;i++)S.pigd[i]=rb(5);S.egg[0]=rb(4);S.egg[1]=rb(4);for(int i=NPAN0;i<NPAN1;i++)S.pan[i]=rcount();
  S.girl=rb(1);S.pet=rb(1);S.petl=rb(7);{int v=rb(3);S.hlv=v?v-1:1;if(S.hlv>3)return 0;}S.hb=rb(2);for(int k=0;k<4;k++)S.xp[k]=rb(12);for(int w=0;w<2;w++){int n=rb(4);if(n>NAMEMAX)return 0;for(int i=0;i<n;i++){int c=rb(5);if(c>=NLET)return 0;int t=VI[c]>=0?rb(3):0;if(t>5)return 0;S.nm[w][i]=(c+1)|t<<5;}}
  for(int i=NC0;i<NC;i++)S.seed[i]=rcount();for(int i=NC0;i<NC;i++)S.item[i]=rcount();for(int i=NF0;i<NI;i++)S.item[i]=rcount();S.fcaught=rb(NFISH);
  S.bamem=rb(13);for(int k=0;k<3;k++){S.tlv[k]=rb(2);if(S.tlv[k]>2)return 0;}
  S.gear=rb(2);S.tea=rb(6);S.hseen=rb(6);S.brew[0]=rb(2);S.brew[1]=rb(2);for(int i=NPAN1;i<NPAN;i++)S.pan[i]=rcount();for(int d=ND0;d<ND;d++)S.dsh[d]=rcount();for(int i=0;i<NNODE;i++)if(!nodes[i].k)S.nd[i]=rb(2);
  for(int k=0;k<NTALE;k++){S.tale[k]=rb(2);if(S.tale[k]>2)return 0;}
  for(int i=RO;i<NI;i++)if(S.item[i])S.fcaught|=1<<(i-RO);
  if(S.quest>6)S.quest=6;morning();return 1;
}
/* lưu vào thẻ nhớ: ghi chính mã lưu thành tệp, mỗi sáng tự lưu */
static int hasSave,savedNow,askNew;
static int readSave(void){char b[520];int n=plat_load(b,510);codeN=0;
  for(int i=0;i<n&&codeN<510;i++)for(int k=0;k<32;k++)if(AL[k]==b[i]){code[codeN++]=b[i];break;}code[codeN]=0;return codeN;}
static void autosave(void){mkcode();savedNow=plat_save(code,codeN);if(savedNow)hasSave=1;}
/* ------------------------------------------------------------ việc làng */
static const char*const qtext[7]={"Gặp bác Trưởng thôn ở sân đình","Cuốc đất rồi gieo 3 hạt giống","Mang 4 đỗ cho bác Trưởng thôn","Câu 2 con cá biếu bác Trưởng thôn","Gặt lúa, góp 12 thóc vào kho làng","Góp 1000đ tu sửa đình làng","Đình đã sửa xong. Cứ thong thả vui thú điền viên!"};
static int fishc(void){int n=0;for(int i=RO;i<NI;i++)n+=S.item[i];return n;}
static void addi(u8*p,int n){int v=*p+n;*p=v>99?99:v;}
/* ------------------------------------------------------------ việc làng cả năm
   Mỗi việc có khung ngày trong năm (s..e, tính theo dayi: tháng m, ô ngày j là (m-1)*10+j; j=0..9 ứng với ngày 1,3,5,8,10,15,18,21,23,28).
   Lỡ hạn thì để năm sau, không bị phạt. Các việc không chồng ngày lên nhau. */
enum{VG_GIVE,VG_MONEY,VG_PLANT,VG_DIKE,VG_RELEASE,VG_NIGHT,VG_TALK,VG_YEAR,VG_GRAVE};
typedef struct{u8 s,e,who,type,a;u16 need,pay;u8 rs,rc;const char*title,*ask,*wait,*done;}VTask;
static const VTask VT[]={
 {2,9,0,VG_PLANT,RICE,6,50,0,0,"Lễ xuống đồng: cấy 6 ô lúa",
  "Sau Tết, làng làm lễ xuống đồng. Bác cấy những khóm mạ đầu tiên, khấn trời cho mưa thuận gió hòa.|Cháu cấy 6 ô lúa ở ruộng nhà mình nhé. Cấy xong thì báo bác.",
  "Cấy đủ 6 ô lúa rồi báo bác nhé. Tháng giêng đến tháng ba là vụ lúa chiêm.",
  "Ruộng xanh mạ rồi! Ông bà ta dặn: “Tấc đất tấc vàng.” Bác gửi cháu 50đ."},
 {10,14,0,VG_MONEY,0,100,0,CA,4,"Góp 100đ làm cỗ hội làng",
  "Mồng mười tháng hai là hội làng! Có rước kiệu, đánh đu, kéo co, đấu vật, thổi cơm thi.|Mỗi nhà góp một ít làm cỗ. Cháu góp 100đ nhé.",
  "Cháu góp 100đ làm cỗ hội làng nhé. Mồng mười là hội rồi.",
  "Cảm ơn cháu! Cỗ hội có xôi gấc đỏ, giò lụa, canh măng, gà luộc lá chanh.|Bác cho cháu 4 hạt cà. Đến hội nhớ ra đình xem kéo co nhé!"},
 {15,21,1,VG_GIVE,DO,4,60,0,0,"Mang 4 đỗ cho bà Cả làm bánh chay",
  "Mồng ba tháng ba là Tết Hàn thực. Bà sẽ nặn bánh trôi, bánh chay để cúng tổ tiên.|Bánh trôi nhân đường, bánh chay nhân đỗ xanh. Cháu mang cho bà 4 đỗ nhé!",
  "Bà còn đợi 4 đỗ để làm nhân bánh chay đấy cháu.",
  "Đỗ mẩy quá! Bánh trôi viên tròn, thả vào nồi nước sôi, chín thì nổi lên. Bà gửi cháu 60đ."},
 {22,29,3,VG_GRAVE,0,3,80,NGO,4,"Tiết Thanh minh: tảo mộ bà",
  "Tháng ba có tiết Thanh minh, trời trong gió mát. Con cháu đi tảo mộ: nhổ cỏ, đắp đất, thắp hương cho mộ ông bà.|Mộ bà cháu ở nghĩa trang làng. Ra cánh đồng, theo bờ ruộng phía đông là tới. Cháu đi tảo mộ bà nhé.",
  "Ra nghĩa trang làng, bấm A ở mộ bà ba lần: nhổ cỏ, đắp đất, thắp hương.",
  "Cháu ngoan lắm. “Uống nước nhớ nguồn”: ăn quả thì nhớ người trồng cây.|Mồng mười tháng ba là Giỗ Tổ. Lang Liêu dâng vua Hùng bánh chưng vuông như đất, bánh giầy tròn như trời.|Cụ cho cháu 80đ và 4 hạt ngô."},
 {30,39,3,VG_GIVE,RICE,8,80,0,0,"Góp 8 thóc vào quỹ khuyến học",
  "Tháng tư gặt lúa chiêm. Nhà nào gặt xong góp ít thóc vào quỹ khuyến học, để trẻ con trong làng có giấy bút đi học.|Cháu góp 8 thóc nhé. “Không thầy đố mày làm nên.”",
  "Gặt lúa xong, cháu mang 8 thóc góp quỹ khuyến học nhé.",
  "Quý hóa quá! Năm nay bé Tí sẽ có vở mới. Cụ gửi cháu 80đ."},
 {40,42,1,VG_GIVE,RICE,4,50,0,0,"Mang 4 thóc cho bà Cả ủ rượu nếp",
  "Mồng năm tháng năm là Tết Đoan Ngọ, Tết diệt sâu bọ. Sáng sớm cả nhà ăn rượu nếp, mận, vải.|Cháu mang cho bà 4 thóc để bà ủ rượu nếp nhé.",
  "Bà còn đợi 4 thóc để ủ rượu nếp cho Tết Đoan Ngọ.",
  "Rượu nếp thơm lừng! Bà còn gói bánh tro, ngâm gạo nước tro nên bánh trong vàng như hổ phách. Bà gửi cháu 50đ."},
 {43,49,4,VG_TALK,0,0,0,RAU,6,"Bé Tí muốn dạy cháu một bài đồng dao",
  "Mùa hè em đi chăn trâu, thả diều sáo kêu vi vu. Em dạy anh chị bài đồng dao nhé!|“Nu na nu nống, cái cống nằm trong, cái ong nằm ngoài, củ khoai chấm mật...”|Chơi thế này: ngồi duỗi chân thành hàng, đọc đến chữ cuối rơi vào chân ai thì người ấy co chân lại. Em cho anh chị 6 hạt rau muống!",
  "",""},
 {50,61,0,VG_DIKE,0,3,120,0,0,"Hộ đê: đắp đê 3 ngày",
  "Tháng sáu, tháng bảy mưa to, nước sông Hồng dâng cao. Đê mà vỡ thì lúa, nhà, trâu bò trôi hết.|Cả làng thay nhau đi đắp đê. Cháu cầm cuốc lên đê phía bắc làng, bấm A để đắp đất. Mỗi ngày một lần, đủ 3 ngày nhé.",
  "Cầm cuốc lên đê phía bắc làng bấm A, mỗi ngày một lần, đủ 3 ngày rồi báo bác.",
  "Đê chắc như tường thành! “Một cây làm chẳng nên non, ba cây chụm lại nên hòn núi cao.” Bác gửi cháu 120đ."},
 {62,65,1,VG_GIVE,RAU,3,50,0,0,"Mang 3 rau muống cho bà Cả nấu cỗ chay",
  "Rằm tháng bảy là lễ Vu Lan, ngày nhớ ơn cha mẹ, ông bà. Bà nấu mâm cỗ chay: đậu phụ, nấm, canh rau, xôi, chè.|Cháu cho bà 3 rau muống nhé.",
  "Bà còn đợi 3 rau muống nấu canh cho mâm cỗ chay.",
  "Rau muống non xanh mướt! Hôm nay ai còn mẹ thì cài bông hồng đỏ lên áo, để nhớ ơn mẹ. Bà gửi cháu 50đ."},
 {70,75,4,VG_NIGHT,0,0,0,SUHAO,4,"Đêm rằm tháng tám: rước đèn với bé Tí",
  "Anh chị ơi, rằm tháng tám là Tết Trung thu, Tết của trẻ con! Em đang dán đèn ông sao năm cánh bằng tre và giấy bóng kính đỏ.|Đêm rằm, lúc trời tối rồi, anh chị ra tìm em đi rước đèn nhé!",
  "Đêm rằm tháng tám, trời tối rồi thì ra tìm em đi rước đèn nhé!",
  "“Tùng dinh dinh, cắc tùng dinh dinh!” Đèn ông sao đỏ rực, đoàn múa lân đi khắp xóm.|Mâm cỗ có bánh nướng, bánh dẻo, bưởi, hồng, cốm, và con chó bông kết bằng múi bưởi.|Em định cho anh chị miếng bánh dẻo... mà em ăn mất rồi! Thôi em cho 4 hạt su hào vậy."},
 {80,89,0,VG_PLANT,SUHAO,4,60,0,0,"Gieo 4 ô su hào ở vườn",
  "Tháng chín gió heo may về, trời se lạnh. Đây là lúc gieo su hào, ăn dần đến Tết.|Cháu gieo 4 ô su hào ở vườn nhé. Vườn hết chỗ thì cầm cuốc bấm A hai lần để nhổ bớt cây cũ.|Ông bà ta nói: “Mùa nào thức nấy.”",
  "Gieo đủ 4 ô su hào ở vườn rồi báo bác. Vườn hết chỗ thì cầm cuốc bấm A hai lần để nhổ bớt cây cũ.",
  "Giỏi lắm! Su hào luộc chấm muối vừng, nấu canh xương hay xào đều ngon. Bác gửi cháu 60đ."},
 {90,94,0,VG_GIVE,RICE,10,100,0,0,"Góp 10 thóc mới cho Tết Cơm mới",
  "Tháng mười gặt lúa mùa. Mồng mười tháng mười là Tết Cơm mới: nồi cơm gạo mới đầu tiên phải dâng lên tổ tiên.|Cháu góp 10 thóc mới cho làng nhé.",
  "Cháu góp 10 thóc mới cho làng làm lễ Cơm mới nhé.",
  "Thơm mùi gạo mới! Lúa non còn được rang, giã thành cốm xanh, gói trong lá sen. Cốm ăn với chuối là ngon nhất.|Bác gửi cháu 100đ."},
 {100,111,0,VG_MONEY,0,200,0,KHOAI,4,"Góp 200đ lát gạch đường làng",
  "Tháng một trời hanh khô. Làng lát gạch đường đi, để Tết đến đi lại sạch sẽ, khỏi lấm bùn.|Mỗi nhà góp một ít. Cháu góp 200đ nhé.",
  "Cháu góp 200đ lát gạch đường làng nhé.",
  "Đường làng phẳng phiu rồi! “Lá lành đùm lá rách”, làng góp sức thì việc gì cũng xong. Bác cho cháu 4 dây khoai."},
 {112,118,0,VG_RELEASE,CHEP,1,50,0,0,"Câu cá chép, cầm gáo ra ao thả cá",
  "Hai mươi ba tháng chạp, ông Táo cưỡi cá chép bay về trời, kể chuyện cả năm của nhà mình cho Ngọc Hoàng nghe.|Cháu câu một con cá chép, rồi cầm gáo ra cầu ao, bấm A để thả cá nhé.",
  "Câu một con cá chép, cầm gáo ra cầu ao bấm A để thả.",
  "Chú cá chép quẫy đuôi bơi đi. Đi mạnh giỏi nhé, ông Táo ơi!|Bác Trưởng thôn gửi cháu 50đ."},
 {119,119,0,VG_YEAR,0,0,100,0,0,"Tất niên: ra đình gặp bác Trưởng thôn",
  "Hết một năm rồi cháu ạ. Từ Tết đến giờ, cháu đã cuốc đất, gieo hạt, gặt lúa, câu cá như người làng thật sự.",
  "",""}};
enum{NV=sizeof VT/sizeof VT[0]};
/* việc làng đang làm (hoặc -1). Việc quá hạn thì bỏ qua để năm sau */
static int vcur(void){
  if(S.quest<6)return -1;
  while(S.vq<NV&&dayi>VT[S.vq].e){S.vq++;S.vst=0;S.vprog=0;}
  return S.vq<NV&&dayi>=VT[S.vq].s?S.vq:-1;}
/* ai đang có việc mới chưa giao (để báo buổi sáng) */
static const char*vgiver(void){int k=vcur();return k>=0&&!S.vst?ppl[VT[k].who].name:0;}
static int vplanted(int c){int n=0;for(int i=0;i<NP;i++)n+=S.p[i].st==2&&S.p[i].crop==c&&(c==RICE)==(i>=NG);return n;}
static int vready(int k){const VTask*v=&VT[k];switch(v->type){
  case VG_GIVE:return S.item[v->a]>=v->need; case VG_MONEY:return S.money>=v->need; case VG_PLANT:return vplanted(v->a)>=v->need;
  case VG_DIKE:case VG_GRAVE:return S.vprog>=v->need; case VG_NIGHT:return dayi==v->e&&tmin>=1080; case VG_TALK:case VG_YEAR:return 1;}return 0;}
/* người này có việc làng để nói không (hiện dấu chấm than) */
static int vwants(int who){int k=vcur();return k>=0&&VT[k].who==who&&(!S.vst||(VT[k].type!=VG_RELEASE&&vready(k)));}
static void vfinish(int k){const VTask*v=&VT[k];S.money+=v->pay;if(v->rc)addi(&S.seed[v->rs],v->rc);S.vdone++;S.vq++;S.vst=0;S.vprog=0;sfx(SFX_WIN);botDirty=1;}
/* nói chuyện về việc làng; trả về 0 nếu người này không có việc gì */
static int vtalk(int who,int next){
  int k=vcur();if(k<0||VT[k].who!=who)return 0;const VTask*v=&VT[k];const char*N=ppl[who].name;
  if(v->type==VG_YEAR){sbeg();sadd(v->ask);sadd("|Năm nay cháu đã giúp làng ");snum(S.vdone);sadd(" việc. Bác gửi cháu 100đ ăn Tết.|Nhà nhà sắp gói bánh chưng đón Tết. Năm mới lại có việc mới, cháu nhé!");vfinish(k);dialog(N,sb,next);return 1;}
  if(v->type==VG_TALK){vfinish(k);dialog(N,v->ask,next);return 1;}
  if(!S.vst){S.vst=1;botDirty=1;if(v->type==VG_NIGHT&&vready(k)){vfinish(k);sbeg();sadd(v->ask);sadd("|");sadd(v->done);dialog(N,sb,next);return 1;}dialog(N,v->ask,next);return 1;}
  if(v->type!=VG_RELEASE&&vready(k)){if(v->type==VG_GIVE)S.item[v->a]-=v->need;else if(v->type==VG_MONEY)S.money-=v->need;vfinish(k);dialog(N,v->done,next);return 1;}
  dialog(N,v->wait,next);return 1;}
/* ------------------------------------------------------------ thân thiết */
static int hearts(int i){return S.fr[i]/HEART;}
static int pperk(int i){return S.fl[i]>=5;}   /* bà Cả bán hạt rẻ, cô Lụa mua đắt, bác Thiết tặng cuốc nhẹ */
static void addfr(int i,int d){int v=S.fr[i]+d,h=hearts(i);S.fr[i]=v<0?0:v>5*HEART?5*HEART:v;if(hearts(i)>h){sbeg();sadd("Thân với ");sadd(ppl[i].name);sadd(" hơn rồi! ♥ ");snum(hearts(i));say_(sb);}}
static int storyDue(int i){return S.fl[i]<5&&S.fl[i]<hearts(i);}
/* đủ tim mà chưa kể chuyện thì kể; chuyện nghe rồi ghi vào sổ tay */
static int story(int i,int next){if(!storyDue(i))return 0;const Story*t=&ppl[i].st[S.fl[i]++];
  if(t->rk==R_MONEY)S.money+=t->rn;else if(t->rk==R_SEED)addi(&S.seed[t->ra],t->rn);else if(t->rk==R_ITEM)addi(&S.item[t->ra],t->rn);
  sbeg();sadd("Sổ tay có chuyện mới: “");sadd(t->title);sadd("”");say_(sb);
  sbeg();sadd(t->text);for(int d=0;d<ND;d++)if(dish[d].who==i&&dish[d].heart==S.fl[i]){sadd("|Đã học được món “");sadd(dish[d].n);sadd("”! Vào bếp trong nhà để nấu. Cách làm có trong sổ tay, mục Món ăn.");}
  dialog(ppl[i].name,sb,next);sfx(SFX_WIN);botDirty=1;return 1;}
static void greet(int i){if(!talked[i]){talked[i]=1;addfr(i,S.hlv>=3?2:1);}}   /* mỗi ngày trò chuyện lần đầu thì thân thêm một chút */
static int itscost(int c){int k=crop[c].cost;return pperk(N_BACA)?k*9/10:k;}
static void addname(const char*t,int it){while(*t){if(*t=='%')sadd(itlow[it]);else{char c[2]={*t,0};sadd(c);}t++;}}
static int giftTo=-1;
static void addlow(const char*n){if((u8)n[0]<128&&n[0]>='A'&&n[0]<='Z'){char c[2]={n[0]+32,0};sadd(c);n++;}else if((u8)n[0]==0xC4&&(u8)n[1]==0x90){sadd("đ");n+=2;}sadd(n);}
static void adddish(const char*t,int d){while(*t){if(*t=='%')addlow(dish[d].n);else{char c[2]={*t,0};sadd(c);}t++;}}
static void giveDish(int i,int d){const Person*p=&ppl[i];if(!S.dsh[d]||gifted[i]){sfx(SFX_BAD);return;}
  int v,f=festToday()>=0?2:1;sbeg();
  if(dhate[i]>>d&1){sadd(dhateLine[i]);dialog(p->name,sb,PLAY);sfx(SFX_BAD);return;}
  S.dsh[d]--;gifted[i]=1;
  if(dlove[i]>>d&1){v=12;adddish(p->love,d);}else{v=5;adddish("Món % ngon quá! Cảm ơn nhé.",d);}
  if(f>1)sadd("|Ngày lễ được biếu quà, ai cũng vui gấp đôi!");
  addfr(i,v*f);dialog(p->name,sb,PLAY);sfx(SFX_PICK);}
static void give(int i,int it){const Person*p=&ppl[i];if(!S.item[it]||gifted[i]){sfx(SFX_BAD);return;}
  int d,f=festToday()>=0?2:1;sbeg();
  if(p->mhate>>it&1){addname(p->hate,it);dialog(p->name,sb,PLAY);sfx(SFX_BAD);return;}   /* quà không hợp: người ta không nhận, mình giữ lại */
  S.item[it]--;gifted[i]=1;
  if(p->mlove>>it&1){d=8;addname(p->love,it);}else if(p->mlike>>it&1){d=4;addname(p->like,it);}else{d=2;sadd("Cảm ơn nhé, quý hóa quá.");}
  if(f>1)sadd("|Ngày lễ được biếu quà, ai cũng vui gấp đôi!");
  addfr(i,d*f);dialog(p->name,sb,PLAY);sfx(SFX_PICK);}
/* ------------------------------------------------------------ nấu ăn */
static int dknown(int d){return dish[d].who<0||S.fl[dish[d].who]>=dish[d].heart;}
static int ihave(int c){return c<NI?S.item[c]:S.pan[c-NI];}
static const char*ingname(int c){return c<NI?itname(c):pan[c-NI].n;}
static int dcan(int d){for(int k=0;k<4&&dish[d].ing[k][1];k++)if(ihave(dish[d].ing[k][0])<dish[d].ing[k][1])return 0;return 1;}
static void cookOne(int d){if(!dknown(d)||!dcan(d)||S.dsh[d]>=99){sfx(SFX_BAD);return;}
  for(int k=0;k<4&&dish[d].ing[k][1];k++){int c=dish[d].ing[k][0];if(c<NI)S.item[c]-=dish[d].ing[k][1];else S.pan[c-NI]-=dish[d].ing[k][1];}
  int l=sklv(SK_COOK),two=(l>=5&&rn(2))||(l>=3&&rn(4)==0);S.dsh[d]+=1+two;if(S.dsh[d]>99)S.dsh[d]=99;tmin+=l>=2?5:10;sbeg();sadd("Nấu xong ");sadd(dish[d].n);sadd(two?", được hai phần!":"!");say_(sb);gainxp(SK_COOK,10+dish[d].heart*5);sfx(SFX_WIN);botDirty=1;}
/* bàn thờ: ngày lễ bày món hợp lễ lên cúng, cúng xong hạ lộc cả nhà cùng ăn */
/* mộ bà: thắp hương (mỗi ngày một lần hồi 10 sức), mồng một và ngày rằm thì nhớ một kỷ niệm; tiết Thanh minh tảo mộ */
static int smokeT,butterT;static int use(int c);
static void graveAct(void){int k=vcur();
  if(k>=0&&VT[k].type==VG_GRAVE&&S.vst&&S.vprog<VT[k].need){static const char*const st[3]={"Cháu nhổ sạch cỏ dại quanh mộ bà.","Cháu đắp thêm đất cho mộ bà tròn đầy.","Cháu cắm bó hoa, thắp nén hương. Khói hương bay lên, lòng thấy ấm áp."};
    if(!use(3))return;say_(st[S.vprog]);S.vprog++;tmin+=10;sfx(S.vprog<3?SFX_HOE:SFX_BELL);smokeT=S.vprog==3?600:0;actT=10;botDirty=1;
    if(S.vprog>=VT[k].need)say_("Tảo mộ xong rồi! Về báo cụ Đồ nhé.");return;}
  if(!(S.bamem>>12&1)){S.bamem|=1<<12;incDay=1;smokeT=600;S.energy+=10;if(S.energy>emax())S.energy=emax();sfx(SFX_BELL);dialog("Mộ bà",GRAVE_FIRST,PLAY);return;}
  int m=month-1;
  if((ngay==1||ngay==15)&&!(S.bamem>>m&1)){S.bamem|=1<<m;incDay=1;smokeT=600;butterT=900;sfx(SFX_BELL);sbeg();sadd(GRAVE_BUTTER);sadd("|");sadd(bamem[m].text);sadd("|(Sổ tay, mục Chuyện: “");sadd(bamem[m].title);sadd("”)");dialog("Nhớ bà",sb,PLAY);botDirty=1;return;}
  if(incDay){say_("Khói hương còn thơm. Cháu đứng lặng một lúc, nhớ bà.");return;}
  incDay=1;smokeT=600;S.energy+=10;if(S.energy>emax())S.energy=emax();sfx(SFX_BELL);
  if(rn(4)==0)butterT=600;say_(incLine[S.day%4]);botDirty=1;}
static void amAct(void){if(dayi==65){dialog("Am thờ",AM_RAM7,PLAY);sfx(SFX_BELL);return;}
  if(dayi>=117){dialog("Am thờ",AM_TET,PLAY);sfx(SFX_BELL);return;}dialog("Am thờ",AM_TEXT,PLAY);}
static void altar(void){int f=festToday();sbeg();
  if(f<0){dialog("Bàn thờ tổ tiên","Bàn thờ tổ tiên ở gian giữa nhà. Ngày lễ Tết, nhà nhà bày mâm cỗ lên cúng, thắp hương mời ông bà về.|Xem sổ tay, mục Lễ Tết, để biết ngày lễ nào cúng món gì.",PLAY);return;}
  if(S.fcung>>f&1){dialog("Bàn thờ tổ tiên","Hôm nay đã cúng rồi. Khói hương thơm cả gian nhà.",PLAY);return;}
  for(int d=0;d<ND;d++)if(festDish[f]>>d&1&&S.dsh[d]){S.dsh[d]--;S.fcung|=1<<f;S.energy=emax();
    sadd("Cháu bày ");addlow(dish[d].n);sadd(" lên bàn thờ, thắp nén hương mời ông bà về ăn ");sadd(fest[f].n);sadd(".|Cúng xong thì hạ lộc: mang món cúng xuống cùng ăn, mong cả năm no đủ. Sức hồi đầy!");
    dialog("Bàn thờ tổ tiên",sb,PLAY);sfx(SFX_WIN);botDirty=1;return;}
  sadd("Hôm nay ");sadd(fest[f].n);sadd(". Mâm cúng thường có: ");int c=0;for(int d=0;d<ND;d++)if(festDish[f]>>d&1){if(c++)sadd(", ");addlow(dish[d].n);}
  sadd(".|Nấu một món ấy ở bếp rồi mang lên đây cúng nhé.");dialog("Bàn thờ tổ tiên",sb,PLAY);}
static int qready(void){return (S.quest==1&&S.sown>=3)||(S.quest==2&&S.item[DO]>=4)||(S.quest==3&&fishc()>1)||(S.quest==4&&S.item[RICE]>=12)||(S.quest==5&&S.money>=1000);}
static void talkChief(void){
  const char*N="Bác Trưởng thôn";int f=festToday();
  if(f>=0&&S.giftDay!=S.day&&S.quest>0){S.giftDay=S.day;S.money+=40;S.energy=emax();sbeg();sadd(fest[f].t);sadd("|Bác biếu cháu 40đ lấy may nhé!");dialog(N,sb,PLAY);sfx(SFX_WIN);return;}
  switch(S.quest){
  case 0:S.quest=1;dialog(N,"Chào cháu, mừng cháu về lại ngôi nhà của ông bà! Vườn bỏ không đã lâu. Cháu ra vườn trước nhà, cuốc đất, gieo 3 hạt giống rồi tưới nước nhé.",PLAY);break;
  case 1:if(S.sown>=3){S.quest=2;S.money+=30;S.seed[DO]+=4;sfx(SFX_WIN);dialog(N,"Khéo tay lắm! Bác cho 30đ với ít hạt đỗ. Đỗ lớn sau 6 đêm ngủ, ngày nào cũng tưới. Thu được thì mang cho bác 4 đỗ nấu xôi.",PLAY);}else dialog(N,"Chọn cuốc bằng nút L, R, đứng trước ô đất rồi bấm A. Sau đó chọn túi hạt để gieo.",PLAY);break;
  case 2:if(S.item[DO]>=4){S.item[DO]-=4;S.quest=3;S.money+=80;sfx(SFX_WIN);dialog(N,"Đỗ mẩy quá! Gửi cháu 80đ. Ao làng dạo này nhiều cá, cháu ra cầu ao câu cho bác 2 con nhé.",PLAY);}else dialog(N,"Tháng chạp trồng khoai, tháng giêng trồng đậu, tháng hai trồng cà. Đỗ chín có quả vàng là hái được.",PLAY);break;
  case 3:if(fishc()>=2){int n=2;for(int i=RO;i<NI&&n;i++)while(n&&S.item[i])S.item[i]--,n--;S.quest=4;S.money+=100;S.seed[RICE]+=10;sfx(SFX_WIN);dialog(N,"Cá tươi roi rói! Biếu cháu 100đ và 10 bó mạ. Cấy xuống ruộng nước phía nam, 12 ngày là gặt. Nộp kho làng 12 thóc nhé.",PLAY);}else dialog(N,"Chọn cần câu, đứng trên cầu ao bấm A. Thấy dấu chấm than thì giật cần ngay!",PLAY);break;
  case 4:if(S.item[RICE]>=12){S.item[RICE]-=12;S.quest=5;S.money+=200;sfx(SFX_WIN);dialog(N,"Thóc vàng óng! Kho làng đầy rồi, gửi cháu 200đ. Mái đình dột quá, làng đang quyên góp 1000đ để sửa, cháu giúp một tay nhé.",PLAY);}else dialog(N,"Nhất nước, nhì phân, tam cần, tứ giống. Lúa cấy tháng giêng đến tháng ba, hoặc tháng sáu đến tháng tám.",PLAY);break;
  case 5:if(S.money>=1000){S.money-=1000;S.quest=6;sfx(SFX_WIN);dialog(N,"Cả làng đội ơn cháu! Đình sửa xong, treo cờ ngũ sắc mở hội.|Từ nay cháu là người của Làng Ven Đê rồi! Mùa nào việc nấy, làng có việc gì bác sẽ nhờ cháu.",PLAY);}else dialog(N,"Còn thiếu cháu ạ. Chợ phiên ngày 3 và 8 bán được giá hơn hẳn ngày thường đấy.",PLAY);break;
  default:if(!vtalk(N_CHIEF,PLAY)&&!story(N_CHIEF,PLAY))dialog(N,"Đình làng đẹp nhất vùng, nhờ có cháu cả. Rảnh thì ghé uống chén nước chè!",PLAY);}
}
#include "talefn.h"
#include "crowd.h"
/* làm nhà: đủ tiền và thóc nuôi thợ thì bác Thiết nhận lời; hỏi lần đầu bác nói giá, hỏi lần nữa thì bắt đầu làm 3 ngày */
static int hAsk;
static int houseCan(void){int n=S.hlv;return n<3&&!S.hb&&S.quest>=6&&S.money>=hMoney[n]&&S.item[RICE]>=hRice[n]&&S.pan[P_TRE]>=hTre[n];}
static int houseTalk(void){int n=S.hlv;const char*N=ppl[N_THIET].name;sbeg();
  if(S.hb){sadd("Phường thợ đang làm nhà cho cháu. ");snum(S.hb);sadd(" ngày nữa là xong, cháu cứ yên tâm.");dialog(N,sb,PLAY);return 1;}
  if(!houseCan())return 0;
  if(hAsk!=S.day+1){hAsk=S.day+1;sadd("Cháu muốn làm ");addlow(houseName[n+1]);sadd(" à? Bác quen phường thợ mộc, thợ nề trong làng.|Công thợ và gỗ ngói hết ");snum(hMoney[n]);sadd("đ, thêm ");snum(hRice[n]);sadd(" thóc để nấu cơm nuôi thợ, ");snum(hTre[n]);sadd(" cây tre làm kèo, làm rui. Làm 3 ngày thì xong.|Cháu đồng ý thì nói với bác lần nữa nhé.");dialog(N,sb,PLAY);return 1;}
  S.money-=hMoney[n];S.item[RICE]-=hRice[n];S.pan[P_TRE]-=hTre[n];S.hb=3;hAsk=0;
  dialog(N,"Được! Mai bác xem ngày lành rồi làm lễ động thổ, thắp hương xin thổ công cho làm nhà.|Thợ làm 3 ngày. Cháu vẫn ở nhà được, ngủ gần thợ một chút thôi.",PLAY);sfx(SFX_WIN);botDirty=1;return 1;}
static void talk(int i){
  int r=S.day;if(!awake(i)&&npc[i].kind!=2){say_(i>=N_KID0&&i<=N_KID6?"Mẹ gọi về ăn cơm rồi! Mai lại chơi nhé!":"Tối rồi, về nhà nghỉ thôi. Mai gặp lại cháu nhé!");return;}if(taleTalk(i)||crowdTalk(i))return;
  if(i<NPPL){int first=!S.fr[i]&&!S.fl[i];greet(i);if(first&&ppl[i].intro){dialog(ppl[i].name,ppl[i].intro,PLAY);return;}}
  switch(i){
  case N_CHIEF:talkChief();break;
  case N_BACA:shopMkt=0;shopTab=0;sel=0;if(!vtalk(N_BACA,SHOP)&&!story(N_BACA,SHOP))dialog("Bà Cả","Cháu mua hạt giống à? Bà cũng mua nông sản, mà giá không bằng chợ phiên đâu.",SHOP);break;
  case N_LUA:if(!market()){if(!story(N_LUA,PLAY))dialog("Cô Lụa",ppl[N_LUA].lines[r%5],PLAY);break;}
    shopMkt=1;shopTab=1;sel=0;if(!story(N_LUA,SHOP))dialog("Cô Lụa","Mua đi bán lại đây! Chợ phiên hôm nay giá tốt, có gì bán cho cô nào?",SHOP);break;
  case N_CUDO:{static const char*const s[12]={"Tháng giêng trồng đậu, cấy lúa chiêm. Một năm bắt đầu từ mùa xuân, cháu ạ.","Tháng hai trồng cà, trồng ngô. Đất ấm rồi đấy.","Tháng ba rau muống bắt đầu lên xanh. Cấy lúa chiêm thì nhanh tay kẻo muộn.","Lúa chiêm lấp ló đầu bờ, hễ nghe tiếng sấm phất cờ mà lên.","Tháng năm còn gieo được cà với rau muống. Trời nắng lắm, nhớ nghỉ tay.","Tháng sáu cấy lúa mùa. Mưa nhiều, đỡ công tưới.","Tháng bảy mưa ngâu. Lúa mùa vẫn còn cấy được.","Tháng tám trồng khoai, trồng ngô vụ thu. Trăng tháng tám đẹp nhất năm.","Tháng chín gieo su hào. Heo may về rồi.","Tháng mười gặt lúa mùa. Đêm tháng mười chưa cười đã tối.","Tháng một, tháng chạp thì trồng su hào là hơn cả.","Tháng chạp trồng khoai. Sắp Tết rồi, nhà cửa quét dọn chưa cháu?"};if(!vtalk(N_CUDO,PLAY)&&!story(N_CUDO,PLAY))dialog("Cụ Đồ",s[month-1],PLAY);break;}
  case N_TI:{static const char*const s[5]={"Anh chị ơi, trong ao có con cá trắm to bằng cái thúng ấy!","Cá trê chỉ hay ra lúc trời tối thôi. Em rình mãi mới biết!","Con trâu tên là Mực. Nó hiền lắm, cho em cưỡi suốt.","Em chạy nhanh nhất xóm! Giữ nút B là chạy được đó.","Hôm nào trăng tròn em ra sân đình chơi trốn tìm."};if(!vtalk(N_TI,PLAY)&&!story(N_TI,PLAY))dialog("Bé Tí",s[r%5],PLAY);break;}
  case N_BUFF:if(S.trau)dialog("Trâu Mực","Nghé ọ... (Cuốc một nhát được cả ba ô liền!)",PLAY);else dialog("Trâu Mực","Nghé ọ... (Bà Cả cho thuê trâu cày, giá 400đ.)",PLAY);break;
  case N_THIET:if(story(i,PLAY)||houseTalk())break;
    if((S.gear&3)!=3){shopMkt=4;shopTab=0;sel=0;dialog(ppl[i].name,"Lò rèn của bác có liềm, có rìu. Liềm để phát cỏ, gặt lúa; rìu để chặt tre. “Có công mài sắt, có ngày nên kim.”",SHOP);break;}
    dialog(ppl[i].name,ppl[i].lines[(r+i)%5],PLAY);break;
  case N_SU:case N_BAY:case N_MAN:case N_MIT:if(!story(i,PLAY))dialog(ppl[i].name,ppl[i].lines[(r+i)%5],PLAY);break;
  case N_DOG:{const char*n=nameOf(1);sbeg();if(S.pet){sadd("Meo meo! (");sadd(n);sadd(" dụi đầu vào chân cháu, kêu rừ rừ.)");}else{sadd("Gâu gâu! (");sadd(n);sadd(" vẫy đuôi rối rít.)");}
    if(!petDay){petDay=1;if(S.petl<99)S.petl++;}if(S.petl==10||S.petl==30){sadd(S.petl==10?"|":"|");sadd(n);sadd(S.pet?" quấn quýt bên cháu lắm rồi. Mèo nhà quê bắt chuột giữ thóc trong bồ.":" quý cháu lắm rồi. Chó nhà quê giữ nhà, thấy người lạ là sủa báo.");}
    dialog(n,sb,PLAY);break;}
  case N_HANG:shopMkt=2;shopTab=0;for(int i=0;i<NI;i++)if(S.item[i])shopTab=1;sel=0;dialog("Cô Hằng",S.day%2?"Chợ huyện họp cả ngày, ngày nào cũng mua bán! Cô mua nông sản, cá đúng giá, bán đủ hạt giống, đồ bếp.":"Đường lên phố huyện xa mà vui nhỉ! Cô trả đúng giá, không ép giá ai đâu.",SHOP);break;
  case N_LANG:shopMkt=5;sel=0;shopTab=0;for(int p=P_NGAICUU;p<=P_KIMNGAN;p++)if(S.pan[p])shopTab=1;
    dialog("Ông lang Phúc",S.hseen?(S.day%2?"Thuốc nam là cây cỏ quanh nhà, quanh đồi. “Nam dược trị nam nhân”: cây thuốc nước mình chữa bệnh cho người mình.":"Cháu hái được cây thuốc nào thì mang lên đây, ông mua giá tốt. Ông có bán cây chè giống."):"Ông là thầy lang, chữa bệnh bằng thuốc nam: ngải cứu, tía tô, kinh giới, gừng, nghệ, kim ngân... Trên đồi này mọc nhiều lắm.|Cháu hái được thì mang lên, ông mua. Ông cũng có cây chè giống cho cháu về trồng.",SHOP);break;
  case N_SAT:shopMkt=3;shopTab=0;sel=0;dialog("Chú Hải","Hiệu chú có đồ nghề tốt: cuốc thép, thùng tưới, cần trúc. “Muốn làm việc tốt, phải có đồ tốt.”",SHOP);break;
  default:dialog("Gà","Cục ta cục tác!",PLAY);}
}
/* ------------------------------------------------------------ di chuyển */
static int solidAt(int x,int y){int cx=x>>4,cy=y>>4;if(x<0||y<0||cx>=MAPW||cy>=MAPH)return 1;if(Z->sol[cy*MAPW+cx])return 1;
  if(Z->ch[cy*MAPW+cx]=='T'&&stallUp(stallOf(cx)))return 1;return 0;}   /* T: chỗ dựng lều chợ, chỉ chắn ngày chợ phiên */
/* giờ giấc: chợ tan, quán đóng cửa lúc 6 giờ chiều; trẻ con về nhà lúc 5 rưỡi; 8 giờ tối ai cũng vào nhà đi ngủ.
   Trừ con vật, chị em Liên đợi tàu đêm, và bé Tí đêm rước đèn Trung thu */
static int awake(int i){
  if(npc[i].kind==2||i==N_LIEN||i==N_AN)return 1;
  if(i==N_TI){int k=vcur();if(k>=0&&VT[k].type==VG_NIGHT&&dayi==VT[k].e)return tmin<1260;return tmin<1080;}
  if(i>=N_KID0&&i<=N_KID6)return tmin<1050;
  if(i>=N_KHACH0||(i==N_LUA&&market())||i==N_BACA||i==N_HANG||i==N_SAT)return tmin<1080;
  return tmin<1200;}
static void zoneGone(void){for(int i=0;i<NNPC;i++)npc[i].gone=!awake(i);stallGone=market()&&!marketOpen()?7:0;}   /* sang khu mới lúc tối: người đã về nhà, lều đã dỡ */
static int npcOn(int i){return npc[i].z==zone&&(awake(i)||!npc[i].gone);}   /* hết giờ mà còn trong tầm mắt thì vẫn đang đi bộ về */
static int wallAt(int x,int y){return solidAt(x-5,y-5)||solidAt(x+4,y-5)||solidAt(x-5,y)||solidAt(x+4,y);}
static int blocked(int x,int y){
  if(wallAt(x,y))return 1;
  for(int i=0;i<NNPC;i++)if(npcOn(i)&&npc[i].kind!=2){int dx=iabs(npc[i].x-x),dy=iabs(npc[i].y-y);if(dx<11&&dy<8&&(dx<iabs(npc[i].x-px)||dy<iabs(npc[i].y-py)))return 1;}
  return 0;}
static const s8 DX[4]={0,0,-1,1},DY[4]={1,-1,0,0};  /* 0 xuống 1 lên 2 trái 3 phải */
static int agx,agy,goalX,goalY,autoStall;
/* đi từ giữa ô (x,y) sang ô kề theo hướng k có đụng người không: dò từng điểm, cùng luật với blocked().
   avoid=0 chỉ tính người đứng yên; avoid=1 tính cả bé Tí */
static int edgeHit(int x,int y,int k,int avoid){
  for(int i=0;i<NNPC;i++){Npc*n=&npc[i];if(!npcOn(i)||n->kind==2||(n->kind==1&&!avoid))continue;
    if(iabs(n->x-x-DX[k]*8)>30||iabs(n->y-y-DY[k]*8)>30)continue;
    int pdx=iabs(n->x-x),pdy=iabs(n->y-y);
    for(int t=1;t<=16;t++){int dx=iabs(n->x-x-DX[k]*t),dy=iabs(n->y-y-DY[k]*t);if(dx<12&&dy<9&&(dx<pdx||dy<pdy))return 1;pdx=dx;pdy=dy;}}
  return 0;}
/* tìm đường theo ô. Trả về khoảng cách còn thiếu tới đích (0 là tới được) */
static int route1(int gx,int gy,int avoid){
  static u8 fr[ZMAXW*ZMAXH];static s16 q[ZMAXW*ZMAXH];int a=0,b=0,sx=px>>4,sy=(py-2)>>4;autoN=0;
#define from(y,x) fr[(y)*MAPW+(x)]
  if(gx<0||gy<0||gx>=MAPW||gy>=MAPH)return 0;
  for(int y=0;y<MAPH;y++)for(int x=0;x<MAPW;x++)from(y,x)=9;
  from(sy,sx)=8;q[b++]=sy*MAPW+sx;int best=sy*MAPW+sx,bd=999;
  while(a<b){int c=q[a++],x=c%MAPW,y=c/MAPW,d=iabs(x-gx)+iabs(y-gy);if(d<bd){bd=d;best=c;if(!d)break;}
    for(int k=0;k<4;k++){int nx=x+DX[k],ny=y+DY[k];if(nx<0||ny<0||nx>=MAPW||ny>=MAPH||from(ny,nx)!=9||solidAt(nx*16+8,ny*16+8)||edgeHit(x*16+8,y*16+10,k,avoid))continue;from(ny,nx)=k;q[b++]=ny*MAPW+nx;}}
  int c=best,n=0;static u8 t[300];while(n<300){int k=from(c/MAPW,c%MAPW);if(k>3)break;t[n++]=k;c-=DY[k]*MAPW+DX[k];}
  for(int i=0;i<n;i++)autoP[i]=t[i];autoN=n;return bd;
#undef from
}
/* tự đi từ ô đang đứng: ưu tiên đường tránh bé Tí; nếu không có thì đi đường thường và chờ bé Tí tránh ra */
static void route(int gx,int gy){agx=(px>>4)*16+8;agy=((py-2)>>4)*16+10;goalX=gx;goalY=gy;if(route1(gx,gy,1))route1(gx,gy,0);}
static void target(int*cx,int*cy){int x=px+DX[dir]*13,y=py-4+DY[dir]*12;*cx=x>>4;*cy=y>>4;}
static int use(int c){if(S.energy<c){say_("Mệt quá! Ăn gì đó (X) hoặc về nhà ngủ.");sfx(SFX_BAD);return 0;}S.energy-=c;botDirty=1;return 1;}
static int nslots(void){return 3+NC;}
/* thanh dụng cụ: 3 dụng cụ rồi 7 ô hạt giống đang có, cuộn theo ô đang chọn */
static int barList(u8*L){int n=0;for(int i=0;i<3;i++)L[n++]=i;for(int c=0;c<NC;c++)if(S.seed[c]||tool==3+c)L[n++]=3+c;return n;}
static int barOff(const u8*L,int n){static int off;int p=0;for(int i=3;i<n;i++)if(L[i]==tool)p=i-3;if(p<off)off=p;if(p>=off+7)off=p-6;if(off>n-10)off=n>10?n-10:0;return off;}
static void harvest(Plot*p,int i){
  int c=p->crop;if(S.item[c]>=99){say_("Túi đầy rồi!");return;}
  int y=crop[c].yield,l=sklv(SK_FARM);if((l>=5&&rn(3)==0)||(l>=3&&rn(5)==0))y*=2;
  addi(&S.item[c],y);sbeg();sadd("+");snum(y);sadd(" ");sadd(crop[c].prod);say_(sb);sfx(SFX_PICK);actT=8;
  if(crop[c].regrow&&inseason(c))p->age=crop[c].days-crop[c].regrow;else{p->st=i>=NG?0:1;p->crop=p->age=0;}botDirty=1;gainxp(SK_FARM,3+crop[c].days/3);
}
static void hoe1(int i){Plot*p=&S.p[i];if(S.weed>>i&1)return;if(p->st==0){p->st=1;p->age=0;p->crop=0;p->wet=(i<NG&&rain);}}
static int facing(void){int fx=px+DX[dir]*14,fy=py+DY[dir]*12;
  for(int i=0;i<NPPL;i++)if(npcOn(i)&&iabs(npc[i].x-fx)<12&&iabs(npc[i].y-fy)<12)return i;
  if(marketOpen()&&zone==SPOT_STALL1_Z){int cx,cy;target(&cx,&cy);if(tileCh(cx,cy)=='T')return N_LUA;}return -1;}
static void openBag(void){mode=BAG;sel=0;giftTo=facing();if(giftTo>=0)npc[giftTo].dir=dir^1;botDirty=1;sfx(SFX_MOVE);}
static void openBook(void){mode=BOOK;sel=0;top_=0;botDirty=1;sfx(SFX_MOVE);}
/* ------------------------------------------------------------ gà vịt lợn
   Chuồng cũ bà để lại đã hỏng, sửa xong mới nuôi được. Cho ăn ở máng mỗi ngày: gà vịt sáng ra đẻ trứng trong ổ, lợn lớn dần.
   Vuốt ve con nào thì con đó đẻ chắc trứng (lợn lớn nhanh gấp đôi). */
enum{A_GA,A_VIT,A_LON,PIGDAYS=24};
static const char*const aname[3]={"Gà con","Vịt con","Lợn con"},*const kname[3]={"gà","vịt","lợn"},*const penName[3]={"Chuồng gà","Ao vịt","Chuồng lợn"};
static const u16 aprice[3]={60,60,250},amax[3]={6,6,2},pcost[3]={300,400,600};
static const u8 penR[3][4]={{23,4,28,7},{13,21,17,24},{32,14,36,18}};   /* ô bên trong rào */
static const s16 hutXY[3][2]={{24*16,6*16-1},{14*16,23*16-1},{33*16,16*16-1}};
static const u8 trXY[3][2]={{28,7},{13,24},{36,18}};
static const char*const penOld[3]={
 "Chuồng gà cũ của bà: mái rạ thủng lỗ, vách tre gãy cả rồi.|Sửa lại hết 300đ. Bấm A ở chuồng lần nữa để sửa.",
 "Ao vịt cũ: lều vịt sụp mái, bèo phủ kín mặt ao.|Sửa lều, vớt bèo hết 400đ. Bấm A ở lều vịt lần nữa để sửa.",
 "Chuồng lợn cũ: mái ngói vỡ, tường gạch sứt mẻ.|Sửa lại hết 600đ. Bấm A ở chuồng lần nữa để sửa."};
static const char*const penDone[3]={
 "Chuồng gà mới lợp rạ thơm! Gà con mua ở chợ phiên, chỗ cô Lụa.|Mỗi ngày đổ cám hoặc thóc vào máng. Gà no thì sáng mai đẻ trứng trong ổ rơm, nhớ ra nhặt.|Vuốt ve gà thì gà đẻ đều hơn. Đồng dao có câu: “Con gà cục tác lá chanh, con lợn ủn ỉn mua hành cho tôi...”",
 "Ao vịt sạch rồi! Vịt con mua ở chợ phiên, chỗ cô Lụa.|Quê mình hay nuôi vịt thả đồng: gặt xong, đàn vịt xuống ruộng nhặt thóc rơi, bắt ốc, bắt sâu.|Cho vịt ăn cám hoặc thóc ở máng. Trứng vịt to hơn trứng gà, bán được giá hơn.",
 "Chuồng lợn xây gạch, lợp ngói mới tinh! Lợn con mua ở chợ phiên, chỗ cô Lụa.|Ngày xưa nhà nào cũng nuôi lợn. Nuôi lợn như bỏ ống tiết kiệm: cuối năm bán đi là có tiền tiêu Tết.|Lợn ăn cám, rau, khoai, ngô, bí, bầu, cải. Cho ăn đều, gãi lưng cho lợn thì lợn lớn nhanh.|Lợn lớn thì mang ra chợ phiên bán cho lái lợn. Phân lợn ủ hoai để bón ruộng: “Nhất nước, nhì phân, tam cần, tứ giống.”"};
static const char*const petLine[3][3]={{"Con gà cục tác lá chanh... ♥","Gà mái kêu cục tác, vui lắm. ♥","Gà gáy ò ó o gọi cả nhà dậy. ♥"},
 {"Vịt kêu cạp cạp, lạch bạch. ♥","Vịt thích bơi lội trong ao. ♥","Lông vịt không thấm nước. ♥"},
 {"Con lợn ủn ỉn mua hành cho tôi... ♥","Lợn ỉ đen, bụng to tròn. ♥","Lợn kêu ụt ịt, khoái gãi lưng. ♥"}};
static int fed[3],petted[3],confirmK=-1;
typedef struct{s16 x,y,tx,ty;u8 k,i,t,w;}Anim; static Anim an[14]; static int nan;
static int grownPigs(void){int n=0;for(int i=0;i<S.na[2];i++)n+=S.pigd[i]>=PIGDAYS;return n;}
static char farmCh(int x,int y){return zones[Z_FARM].ch[y*zones[Z_FARM].w+x];}
static void animPick(Anim*a){const u8*r=penR[a->k];for(int t=0;t<20;t++){int x=r[0]+rn(r[2]-r[0]+1),y=r[1]+rn(r[3]-r[1]+1);char c=farmCh(x,y);
    if(c=='X'||c=='Y'||c=='L'||c=='M'||(c=='w'&&a->k!=A_VIT))continue;a->tx=x*16+8;a->ty=y*16+10;return;}}
static void animInit(void){nan=0;for(int k=0;k<3;k++)for(int i=0;i<S.na[k];i++){Anim*a=&an[nan++];a->k=k;a->i=i;a->t=rn(60);animPick(a);a->x=a->tx;a->y=a->ty;a->w=0;}}
static void animMove(void){if(zone!=Z_FARM)return;
  for(int j=0;j<nan;j++){Anim*a=&an[j];if(a->x==a->tx&&a->y==a->ty){if(a->t)a->t--;else{a->t=40+rn(160);animPick(a);}continue;}
    if(frame&1)continue;if(a->x<a->tx)a->x++;else if(a->x>a->tx)a->x--;if(a->y<a->ty)a->y++;else if(a->y>a->ty)a->y--;a->w=a->tx>a->x?1:a->tx<a->x?0:a->w;}}
static void animDraw(void){if(zone!=Z_FARM)return;
  for(int k=0;k<3;k++){int on=S.pen>>k&1;push(SP_SHED_GA+k*2+!on,hutXY[k][0],hutXY[k][1],0,hutXY[k][1]);
    int tx=trXY[k][0]*16+8,ty=trXY[k][1]*16+12;push(fed[k]?SP_TROUGH_F:SP_TROUGH,tx,ty,0,ty);
    if(k<2&&S.egg[k])push(SP_NEST,hutXY[k][0]+12,hutXY[k][1]+4,0,hutXY[k][1]+4);}
  for(int j=0;j<nan;j++){Anim*a=&an[j];int mv=a->x!=a->tx||a->y!=a->ty,f=mv?(frame>>3&1):0,sp;
    if(a->k==A_GA)sp=SP_HEN0+f;else if(a->k==A_VIT)sp=farmCh(a->x>>4,(a->y-2)>>4)=='w'?SP_VITS:SP_VIT0+f;else sp=(S.pigd[a->i]>=PIGDAYS?SP_LON0:SP_LONC0)+f;
    push(sp,a->x,a->y,a->w,a->y);}}
static void animMorning(void){   /* qua đêm: gà vịt được ăn thì đẻ trứng, lợn được ăn thì lớn thêm */
  int l=sklv(SK_ANIM);
  for(int k=0;k<2;k++)if(fed[k])for(int i=0;i<S.na[k];i++)if((petted[k]>>i&1)||l>=1||rn(4)){int e=S.egg[k]+1+(l>=3&&rn(4)==0);S.egg[k]=e>15?15:e;}
  if(fed[2])for(int i=0;i<S.na[2];i++){int g=S.pigd[i]+1+(petted[2]>>i&1)+(l>=2);S.pigd[i]=g>31?31:g;}
  fed[0]=fed[1]=fed[2]=petted[0]=petted[1]=petted[2]=petDay=0;confirmK=-1;animInit();}
static void sellPig(void){int n=S.na[2];for(int i=0;i<n;i++)if(S.pigd[i]>=PIGDAYS){S.pigd[i]=S.pigd[n-1];S.pigd[n-1]=0;S.na[2]--;animInit();return;}}
static void buyAnimal(int k){if(!(S.pen>>k&1)||S.na[k]>=amax[k]||S.money<aprice[k]){sfx(SFX_BAD);return;}
  S.money-=aprice[k];if(k==A_LON)S.pigd[S.na[k]]=0;S.na[k]++;animInit();sfx(SFX_COIN);botDirty=1;}
static void hutAct(int k){
  if(!(S.pen>>k&1)){if(confirmK!=k){confirmK=k;dialog(penName[k],penOld[k],PLAY);return;}
    if(S.money<pcost[k]){sbeg();sadd("Chưa đủ tiền: cần ");snum(pcost[k]);sadd("đ.");say_(sb);sfx(SFX_BAD);return;}
    S.money-=pcost[k];S.pen|=1<<k;confirmK=-1;animInit();dialog(penName[k],penDone[k],PLAY);sfx(SFX_WIN);botDirty=1;return;}
  if(k<2&&S.egg[k]){int e=S.egg[k],p=k?P_TRUNGVIT:P_TRUNG;S.pan[p]=S.pan[p]+e>99?99:S.pan[p]+e;S.egg[k]=0;sbeg();sadd("Nhặt được ");snum(e);sadd(k?" quả trứng vịt!":" quả trứng gà!");say_(sb);gainxp(SK_ANIM,e);sfx(SFX_PICK);botDirty=1;return;}
  sbeg();sadd(penName[k]);sadd(" có ");snum(S.na[k]);sadd(" con ");sadd(kname[k]);sadd(", tối đa ");snum(amax[k]);sadd(" con.");
  if(!S.na[k]){sadd(" Mua ");addlow(aname[k]);sadd(" ở chợ phiên.");}
  else if(k<2)sadd(fed[k]?" Hôm nay đã cho ăn, sáng mai ra ổ nhặt trứng.":" Đổ cám hoặc thóc vào máng cho ăn nhé.");
  else for(int i=0;i<S.na[2];i++){sadd("|Con thứ ");snum(i+1);if(S.pigd[i]>=PIGDAYS)sadd(" đã lớn, mang ra chợ phiên bán được rồi.");else{sadd(": cho ăn thêm khoảng ");snum(PIGDAYS-S.pigd[i]);sadd(" ngày nữa thì lớn.");}}
  dialog(penName[k],sb,PLAY);}
static void feedAct(int k){
  if(!(S.pen>>k&1)){say_("Máng ăn cũ. Sửa chuồng rồi mới nuôi được.");return;}
  int n=S.na[k];if(!n){sbeg();sadd("Chưa có con nào. Mua ");addlow(aname[k]);sadd(" ở chợ phiên.");say_(sb);return;}
  if(fed[k]){say_("Hôm nay cho ăn rồi.");return;}
  static const u8 feedG[1]={RICE},feedL[10]={RAU,MONGTOI,KHOAI,CAI,NGO,BAU,KHOAITAY,SUHAO,BAPCAI,BIDO};const u8*f=k<2?feedG:feedL;int nf=k<2?1:10,have=S.pan[P_CAM]+(k==2?S.pan[P_CO]:0);for(int i=0;i<nf;i++)have+=S.item[f[i]];
  if(have<n){sbeg();sadd("Cần ");snum(n);sadd(k<2?" phần: cám (quán bà Cả) hoặc thóc.":" phần: cám, cỏ, hoặc rau, khoai, ngô, bí.");say_(sb);sfx(SFX_BAD);return;}
  for(int c=0;c<n;c++){if(S.pan[P_CAM]){S.pan[P_CAM]--;continue;}if(k==2&&S.pan[P_CO]){S.pan[P_CO]--;continue;}for(int i=0;i<nf;i++)if(S.item[f[i]]){S.item[f[i]]--;break;}}
  fed[k]=1;gainxp(SK_ANIM,2*n);sbeg();sadd("Cho ");snum(n);sadd(" con ");sadd(kname[k]);sadd(" ăn no rồi.");say_(sb);sfx(SFX_PICK);botDirty=1;}
static int petAt(int fx,int fy){if(zone!=Z_FARM)return 0;
  for(int j=0;j<nan;j++){Anim*a=&an[j];if(iabs(a->x-fx)<12&&iabs(a->y-fy)<12){int was=petted[a->k]>>a->i&1;petted[a->k]|=1<<a->i;if(!was)gainxp(SK_ANIM,1);a->t=90;a->tx=a->x;a->ty=a->y;
      say_(petLine[a->k][(S.day+j)%3]);if(!was)sfx(SFX_PICK);return 1;}}
  return 0;}
#include "nature.h"
/* chùa làng: thắp hương (mỗi ngày một lần), đánh chuông */
static int templeDay=-1;
static void templeAct(void){
  if(templeDay==S.day){say_("Cháu thắp hương rồi. Mai lại lên chùa nhé.");return;}
  templeDay=S.day;int big=ngay==1||ngay==15;S.energy+=big?15:5;if(S.energy>emax())S.energy=emax();sfx(SFX_BELL);botDirty=1;
  dialog("Chùa làng",big?"Cháu thắp nén hương, chắp tay vái Phật, cầu cho cả nhà bình an.|Ngày rằm, mồng một, người làng lên chùa thắp hương, ăn chay, nói lời hiền lành. Lòng thấy nhẹ nhõm, khỏe hẳn ra!"
    :"Cháu thắp nén hương, chắp tay vái Phật. Trong chùa thơm mùi hương trầm.|Ngày rằm và mồng một hằng tháng, chùa đông người lên lễ hơn ngày thường.",PLAY);}
static void bellAct(void){sfx(SFX_BELL);dialog("Gác chuông","Boong... boong... Tiếng chuông chùa ngân xa khắp cánh đồng.|Sáng sớm và chiều tối, sư cô thỉnh chuông nhắc mọi người sống hiền lành, thương nhau.",PLAY);}
static void action(void){
  int cx,cy;target(&cx,&cy);int fx=px+DX[dir]*14,fy=py+DY[dir]*12;
  for(int i=0;i<NNPC;i++)if(npcOn(i)){int w=i==N_BUFF?20:12;if(iabs(npc[i].x-fx)<w&&iabs(npc[i].y-fy)<12){if(npc[i].kind!=2)npc[i].dir=dir^1;talk(i);return;}}
  {int bi=-1,bd=99;for(int i=0;i<NNPC;i++)if(npcOn(i)&&npc[i].kind!=2){   /* người đứng lệch một chút về phía đang nhìn: vẫn nói chuyện, không vung cuốc */
     int al=dir<2?(npc[i].y-py)*DY[dir]:(npc[i].x-px)*DX[dir],pe=dir<2?iabs(npc[i].x-px):iabs(npc[i].y-py);
     if(((al>=2&&al<=26&&pe<=17)||(iabs(npc[i].x-px)<12&&iabs(npc[i].y-py)<10))&&iabs(al)+pe<bd){bd=iabs(al)+pe;bi=i;}}   /* hoặc đứng sát ngay cạnh, chồng lên nhau */
   if(bi>=0){npc[bi].dir=dir^1;talk(bi);return;}}
  if(petAt(fx,fy))return;
  {char c=tileCh(cx,cy);   /* trong nhà: giường, bếp, chạn, bàn thờ, hòm */
   if(zone==Z_FARM&&(c=='X'||c=='Y'||c=='L')){hutAct(c=='X'?0:c=='Y'?1:2);return;}
   if(zone==Z_FARM&&c=='M'){for(int k=0;k<3;k++)if(trXY[k][0]==cx&&trXY[k][1]==cy)feedAct(k);return;}
   if(c!='X'&&c!='Y'&&c!='L')confirmK=-1;
   if(c=='Z'){mode=NIGHT;nightT=0;nightKind=0;sfx(SFX_TALK);return;}
   if(c=='S'||c=='C'){mode=COOK;sel=0;top_=0;botDirty=1;sfx(SFX_MOVE);return;}
   if(c=='A'){altar();return;}
   if(c=='G'){graveAct();return;}
   if(c=='R'){say_(graveLine[(cx*3+cy+S.day)%4]);return;}
   if(c=='I'){amAct();return;}
   if(c=='H'){say_("Hòm gỗ của ông bà để lại, đựng áo Tết.");return;}
   if(c=='J'&&tool!=1){say_("Chum nước mưa. Cầm gáo để múc.");return;}}
  if(zone==Z_PAGODA&&cx>=15&&cx<=25&&cy>=4&&cy<=8){templeAct();return;}
  if(zone==Z_PAGODA&&cx==13&&cy>=8&&cy<=9){bellAct();return;}
  if(marketOpen()&&tileCh(cx,cy)=='T'){talk(N_LUA);return;}
  if(tileCh(cx,cy)=='W'&&tool!=1){say_("Giếng nước trong vắt. Cầm gáo để múc.");return;}
  {int k=nodeAt(cx,cy);if(k>=0){nodeAct(k);return;}}
  if(zone==Z_FARM&&tileCh(cx,cy)=='U'){brewAct(0);return;} if(zone==Z_FARM&&tileCh(cx,cy)=='O'){brewAct(1);return;}
  int i=plotAt(cx,cy);char t=tileCh(cx,cy);
  if(weedAct(i))return;
  if(i>=0&&S.p[i].st==2&&S.p[i].age>=crop[S.p[i].crop].days){harvest(&S.p[i],i);
    if(i>=NG&&S.gear&G_LIEM)for(int s_=-1;s_<=1;s_+=2){int j=plotAt(cx+(dir<2?s_:0),cy+(dir<2?0:s_));if(j>=0&&S.p[j].st==2&&S.p[j].age>=crop[S.p[j].crop].days)harvest(&S.p[j],j);}   /* có liềm: gặt lúa một lượt 3 ô */
    return;}
  if(tool==0&&zone==Z_DIKE&&i<0){int k=vcur();
    if(tileCh(px>>4,(py-2)>>4)!='d'){say_("Lên mặt đê rồi mới đắp đất được.");return;}
    if(k>=0&&VT[k].type==VG_DIKE&&S.vst){if(dikeToday){say_("Hôm nay đắp đủ rồi, mai lại lên đê nhé.");return;}if(!use(15))return;
      dikeToday=1;S.vprog++;sbeg();sadd("Gánh đất đắp đê: ");snum(S.vprog);sadd("/");snum(VT[k].need);sadd(" ngày");say_(sb);sfx(SFX_HOE);actT=10;botDirty=1;return;}
    say_("Đê làng cao và chắc. Mùa lũ cả làng lên đây đắp đê.");return;}
  if(tool==0){
    if(i<0){if(t=='w')say_("Cuốc xuống ao làm gì cơ chứ?");else say_("Chỉ cuốc được ở vườn và ruộng nhà mình.");return;}
    if(S.p[i].st==2){static int last=-1,lastF;  /* nhổ cây: bấm hai lần cho khỏi lỡ tay */
      if(last==i&&frame-lastF<90){S.p[i].st=1;S.p[i].crop=S.p[i].age=0;last=-1;sbeg();sadd("Đã nhổ cây, ô đất trống rồi.");say_(sb);sfx(SFX_HOE);actT=10;botDirty=1;return;}
      last=i;lastF=frame;sbeg();sadd("Bấm A lần nữa để nhổ bỏ ");sadd(crop[S.p[i].crop].prod);sadd(".");say_(sb);return;}
    if(S.p[i].st){say_("Ô này cuốc rồi.");return;} if(!use((pperk(N_THIET)?2:3)-(sklv(SK_FARM)>=2)-(S.tlv[0]>=1)))return;
    hoe1(i);if(S.tlv[0]>=2){int a=plotAt(cx+DX[dir],cy+DY[dir]);if(a>=0&&!S.p[a].st)hoe1(a);}if(S.trau){int ox=dir<2?1:0,oy=dir<2?0:1;int a=plotAt(cx+ox,cy+oy),b=plotAt(cx-ox,cy-oy);if(a>=0)hoe1(a);if(b>=0)hoe1(b);}
    sfx(SFX_HOE);actT=10;
  }else if(tool==1){
    {int k=vcur();if(k>=0&&VT[k].type==VG_RELEASE&&S.vst&&(t=='w'||t=='~')&&S.item[VT[k].a]){S.item[VT[k].a]--;vfinish(k);dialog("Thả cá chép",VT[k].done,PLAY);return;}}
    if(t=='w'||t=='~'||t=='W'||t=='J'){S.water=wcap();sfx(SFX_SPLASH);say_("Đã múc đầy gáo nước.");botDirty=1;actT=8;return;}
    if(i<0){return;} if(i>=NG){say_("Ruộng nước, không cần tưới.");return;}
    if(!S.p[i].st){say_("Cuốc đất trước đã.");return;} if(S.p[i].wet){say_("Đất ẩm rồi.");return;}
    if(!S.water){say_("Hết nước! Ra giếng hoặc ao múc thêm.");sfx(SFX_BAD);return;} if(!use(sklv(SK_FARM)>=4?0:1))return;
    S.p[i].wet=1;S.water--;gainxp(SK_FARM,1);sfx(SFX_WATER);actT=10;
    if(S.tlv[1]>=2)for(int s_=-1;s_<=1;s_+=2){int a=plotAt(cx+(dir<2?0:s_),cy+(dir<2?s_:0));if(a>=0&&a<NG&&S.p[a].st&&!S.p[a].wet&&S.water){S.p[a].wet=1;S.water--;gainxp(SK_FARM,1);}}
  }else if(tool==2){
    if(t!='w'&&t!='~'){say_("Ra cầu ao mới câu được cá.");return;}
    if(!fishSpot()){say_("Ao chùa là ao phóng sinh, cá được thả về sống tự do. Không câu ở đây.");return;}
    if(fishToday>=FISHMAX+(sklv(SK_FISH)>=3)+(sklv(SK_FISH)>=5)+(S.tlv[2]>=2)){say_("Cá trong ao no mồi rồi, mai hẵng câu tiếp.");return;} if(!use(4))return;
    mode=FISH;fishSt=0;fishT=sklv(SK_FISH)>=1?25+rn(60):40+rn(90);floX=cx*16+8;floY=cy*16+8;if(dir!=1)floY+=DY[dir]*8;floX+=DX[dir]*10;sfx(SFX_SPLASH);
  }else{
    int c=tool-3;if(i<0){say_("Gieo xuống ô đất đã cuốc nhé.");return;}
    if(!S.seed[c]){say_("Hết giống rồi, mua ở quán bà Cả.");sfx(SFX_BAD);return;}
    if(c==RICE&&i<NG){say_("Lúa phải cấy ở ruộng nước phía nam.");return;} if(c!=RICE&&i>=NG){say_("Ruộng nước chỉ cấy lúa thôi.");return;}
    if(S.p[i].st==0){say_("Cuốc đất trước đã.");return;} if(S.p[i].st==2){say_("Ô này có cây rồi.");return;}
    if(!inseason(c)){sbeg();sadd("Trái vụ! ");sadd(crop[c].name);sadd(": ");sadd(crop[c].months);sadd(".");say_(sb);sfx(SFX_BAD);return;}
    if(!use(1))return; S.p[i].st=2;S.p[i].crop=c;S.p[i].age=0;S.seed[c]--;S.sown++;sfx(SFX_PLANT);actT=8;
  }
}
static void cycle(int d){int n=nslots();do tool=(tool+d+n)%n;while(tool>2&&!S.seed[tool-3]);sfx(SFX_MOVE);botDirty=1;}
/* hết giờ: người đi bộ về phía lối ra gần nhất của khu; khuất khỏi màn hình hoặc tới lối ra mới biến mất */
static u16 exitD[ZMAXW*ZMAXH];static int exitZ=-1,exitT=-1;
static void exitMap(void){static s16 q[ZMAXW*ZMAXH];int a=0,b=0;exitZ=zone;exitT=tmin;
  for(int c=0;c<MAPW*MAPH;c++)exitD[c]=0xFFFF;
  for(int i=0;i<Z->nwarp;i++){const Warp*w=&Z->warp[i];for(int y=w->y0;y<=w->y1;y++)for(int x=w->x0;x<=w->x1;x++)if(x>=0&&y>=0&&x<MAPW&&y<MAPH&&exitD[y*MAPW+x]){exitD[y*MAPW+x]=0;q[b++]=y*MAPW+x;}}
  while(a<b){int c=q[a++],x=c%MAPW,y=c/MAPW;for(int k=0;k<4;k++){int nx=x+DX[k],ny=y+DY[k];if(nx<0||ny<0||nx>=MAPW||ny>=MAPH||exitD[ny*MAPW+nx]!=0xFFFF||solidAt(nx*16+8,ny*16+8))continue;exitD[ny*MAPW+nx]=exitD[c]+1;q[b++]=ny*MAPW+nx;}}}
static int onCam(int x,int y){return x>camx-20&&x<camx+276&&y>camy-4&&y<camy+236;}
static void homeward(void){
  if(market()&&!marketOpen()&&zone==SPOT_STALL1_Z){static const s16 sx[3]={SPOT_STALL1_X,SPOT_STALL2_X,SPOT_STALL3_X};for(int k=0;k<3;k++)if(!onCam(sx[k],SPOT_STALL1_Y)&&!onCam(sx[k],SPOT_STALL1_Y-44))stallGone|=1<<k;}
  for(int i=0;i<NNPC;i++){Npc*n=&npc[i];if(n->z!=zone)continue;if(awake(i)){n->gone=0;if(n->kind!=1)n->t=0;continue;}if(n->gone)continue;
    if(!onCam(n->x,n->y)){n->gone=1;continue;}
    if(exitZ!=zone||exitT!=tmin)exitMap();
    int cx=n->x>>4,cy=(n->y-2)>>4,d=exitD[cy*MAPW+cx];n->mv=0;
    if(!d){n->gone=1;continue;}
    int bk=-1,bd=d;for(int k=0;k<4;k++){int nx=cx+DX[k],ny=cy+DY[k];if(nx<0||ny<0||nx>=MAPW||ny>=MAPH)continue;if(exitD[ny*MAPW+nx]<bd){bd=exitD[ny*MAPW+nx];bk=k;}}
    if(bk<0)continue;   /* không có đường ra (đứng trong quầy...): đợi khuất màn hình */
    int tx=cx*16+8,ty=cy*16+10,mx=0,my=0;   /* đi giữa ô cho khỏi quệt vào tường */
    if(bk<2){if(n->x!=tx)mx=n->x<tx?1:-1;else my=DY[bk];}else{if(n->y!=ty)my=n->y<ty?1:-1;else mx=DX[bk];}
    int nx=n->x+mx,ny=n->y+my;
    if(iabs(nx-px)<11&&iabs(ny-py)<8&&(iabs(nx-px)<iabs(n->x-px)||iabs(ny-py)<iabs(n->y-py))&&++n->t<60)continue;   /* người chơi đứng chắn: đợi một lúc rồi lách qua */
    n->x=nx;n->y=ny;n->mv=1;n->dir=mx?(mx<0?2:3):(my<0?1:0);}}
static void moveNpcs(void){
  for(int i=0;i<NNPC;i++){Npc*n=&npc[i];if(!n->kind||n->z!=zone||!awake(i))continue;
    if(--n->t<=0){n->mv=rn(3)?0:1;n->dir=rn(4);if(i==N_BUFF)n->dir=2+rn(2);n->t=20+rn(60);}
    if(n->mv&&(frame&1)){int nx=n->x+DX[n->dir],ny=n->y+DY[n->dir];int R=i==N_TI?60:i==N_BUFF?40:26;
      if(iabs(nx-n->hx)>R||iabs(ny-n->hy)>(i==N_BUFF?4:R/2)||solidAt(nx-6,ny)||solidAt(nx+6,ny)||plotAt(nx>>4,ny>>4)>=0||(n->kind==1&&iabs(nx-px)<12&&iabs(ny-py)<9&&(iabs(nx-px)<iabs(n->x-px)||iabs(ny-py)<iabs(n->y-py))) /* bé Tí không đi vào người chơi, nhưng được đi ra xa */){n->mv=0;}else{n->x=nx;n->y=ny;}}
  }}
/* bé Tí đứng chắn lối thì bước tránh: sang ngang nếu còn chỗ, không thì đi tiếp ra xa người chơi */
static int tiFree(Npc*n,int d){for(int t=1;t<=14;t++){int nx=n->x+DX[d]*t,ny=n->y+DY[d]*t;
  if(iabs(nx-n->hx)>60||iabs(ny-n->hy)>30||solidAt(nx-6,ny)||solidAt(nx+6,ny)||plotAt(nx>>4,ny>>4)>=0)return 0;}return 1;}
static void tiYield(void){Npc*n=&npc[N_TI];if(n->z!=zone||iabs(n->x-px)>=24||iabs(n->y-py)>=20)return;
  int side=dir<2?(n->x<px?2:3):(n->y<py?1:0),ahead=dir<2?(n->y<py?1:0):(n->x<px?2:3);
  n->dir=tiFree(n,side)?side:tiFree(n,ahead)?ahead:side;n->mv=1;n->t=50;}
static int transT;static const Warp*transW;
/* chuyển khu: tối dần, đổi bản đồ, sáng dần */
static void trans(void){if(++transT==10){const Warp*w=transW;setzone(w->to);px=w->tx*16+8;py=w->ty*16+10;dir=w->d;autoN=0;botDirty=1;}if(transT>=20)mode=PLAY;}
static void play(void){
  /* thời gian: 10 phút game mỗi 4 giây */
  if(++ttick>=120){ttick=0;tmin+=10;botDirty=1;if(tmin==1260)say_("Khuya rồi, về nhà ngủ thôi!");if(tmin==1140&&!rain&&moonLv()>=3&&zone!=Z_INSIDE)say_(ngay==15?"Trăng rằm lên rồi, sáng vằng vặc!":"Trăng lên rồi, sáng quá!");if(tmin>=1320){mode=NIGHT;nightT=0;nightKind=1;return;}}
  if(hDoneMsg&&!autoN){hDoneMsg=0;dialog(houseName[S.hlv],hDone[S.hlv-1],PLAY);sfx(SFX_WIN);return;}
  moveNpcs(); homeward(); animMove(); if(toastT&&!--toastT){}
  if(actT){actT--;return;}
  int sp=held&K_B?3:2; moving=0; int d=-1;
  if(held&K_LEFT)d=2;else if(held&K_RIGHT)d=3; 
  int v=held&K_UP?1:held&K_DOWN?0:-1;
  if(d>=0||v>=0)autoN=0;
  if(autoN){int k=autoP[autoN-1];d=-1;v=-1;int gx=agx+DX[k]*16,gy=agy+DY[k]*16;
    int ex=gx-px,ey=gy-py;sp=3;
    if(iabs(ex)>=2||iabs(ey)>=2){int ok=0,hx=iabs(ex)>=2;
      /* thử đi theo trục chính; bị chắn thì thử nhích theo trục kia (khỏi đâm vào người đứng cạnh) */
      for(int tr=0;tr<2&&!ok;tr++){int h=tr?!hx:hx,e=h?ex:ey;if(!e)continue;int s=iabs(e)<sp?iabs(e):sp,dd=h?(e<0?2:3):(e<0?1:0);if(!tr)dir=dd;
        int nx=px+DX[dd]*s,ny=py+DY[dd]*s;if(!blocked(nx,ny)){px=nx;py=ny;dir=dd;ok=1;}}
      if(ok)autoStall=0; /* bị chắn (thường là bé Tí): tìm đường vòng, chờ một lúc rồi mới thôi */
      else{++autoStall;if(autoStall==8||autoStall==45||autoStall==82||autoStall==120)route(goalX,goalY);else if(autoStall>150)autoN=0;
        if(autoStall==16)tiYield();}
      moving=1;walk++;}
    else{agx=gx;agy=gy;autoN--;}
  }else if(d>=0||v>=0){
    if(d>=0)dir=d;else dir=v; if(d>=0&&v>=0)sp=sp==3?2:(frame&1)+1;
    int ox=px,oy=py;
    for(int k=0;k<sp;k++){if(d>=0&&!blocked(px+DX[d],py))px+=DX[d];if(v>=0&&!blocked(px,py+DY[v]))py+=DY[v];}
    /* trượt góc: chỉ khi vướng tường, rào. Vướng người thì đứng yên, để bấm A nói chuyện được ngay */
    if(d>=0&&v<0&&px==ox&&wallAt(px+DX[d],py)){if(!blocked(px+DX[d],py-5))py--;else if(!blocked(px+DX[d],py+5))py++;}
    if(v>=0&&d<0&&py==oy&&wallAt(px,py+DY[v])){if(!blocked(px-5,py+DY[v]))px--;else if(!blocked(px+5,py+DY[v]))px++;}
    moving=1;walk++;
  }
  {int cx=px>>4,cy=(py-2)>>4;for(int i=0;i<Z->nwarp;i++){const Warp*w=&Z->warp[i];   /* bước vào lối sang khu khác */
    if(cx>=w->x0&&cx<=w->x1&&cy>=w->y0&&cy<=w->y1){mode=TRANS;transT=0;transW=w;autoN=0;return;}}}
  if(down&K_A)action(); else if(down&K_R)cycle(1);else if(down&K_L)cycle(-1);
  else if(down&K_X)openBag();else if(down&K_Y)openBook();else if(down&K_START){mode=PAUSE;sel=0;botDirty=1;sfx(SFX_MOVE);}else if(down&K_SELECT){mode=HELP;botDirty=1;}
  if(down&K_TOUCH){
    if(ty>=146&&tx>=8&&tx<248){u8 L_[3+NC];int n=barList(L_),o=barOff(L_,n),i=(tx-8)/24;i=i<3?i:i+o;if(i<n){tool=L_[i];sfx(SFX_MOVE);botDirty=1;}}
    else if(tx>=mmox()&&tx<mmox()+MAPW*Z->ms&&ty>=mmoy()&&ty<mmoy()+MAPH*Z->ms){int gx=(tx-mmox())/Z->ms,gy=(ty-mmoy())/Z->ms;
      for(int i=0;i<Z->nwarp;i++){const Warp*w=&Z->warp[i];if(gx>=w->x0-1&&gx<=w->x1+1&&gy>=w->y0-1&&gy<=w->y1+1){gx=gx<w->x0?w->x0:gx>w->x1?w->x1:gx;gy=gy<w->y0?w->y0:gy>w->y1?w->y1:gy;break;}}   /* chạm lệch một ô cạnh lối ra: đi thẳng vào lối ra */
      autoStall=0;route(gx,gy);sfx(SFX_MOVE);}
    else if(tx>=132&&tx<190&&ty>=122&&ty<142)openBag();else if(tx>=190&&ty>=122&&ty<142)openBook();
  }
}
/* ------------------------------------------------------------ cửa hàng, túi */
/* hàng bán: 0..NC-1 hạt giống, NC thuê trâu (quán bà Cả), 100+p đồ bếp (quán bà Cả bán đồ khô, chợ phiên bán đồ tươi) */
/* hàng mua: 0..NC-1 hạt giống, NC thuê trâu, 100+p đồ bếp, 200+k gà con, vịt con, lợn con (chợ phiên)
   hàng bán: 0..NI-1 nông sản và cá, 300 trứng gà, 301 trứng vịt, 302 lợn lớn (chỉ lái lợn ở chợ phiên mua) */
/* 410 liềm, 411 rìu (lò rèn bác Thiết, chú Hải); shopMkt 4 lò rèn, 5 ông lang */
static int buyList(u16*o){int n=0;if(shopMkt==3||shopMkt==4){if(shopMkt==3)for(int k=0;k<3;k++)o[n++]=400+k;for(int k=0;k<2;k++)if(shopMkt==4||!(S.gear>>k&1))o[n++]=410+k;return n;}
  if(shopMkt==5){o[n++]=100+P_CHEGIONG;return n;}
  for(int i=0;i<NC;i++)if(inseason(i))o[n++]=i;if(!shopMkt)o[n++]=NC;for(int p=0;p<NPAN;p++)if(pan[p].at==shopMkt||(shopMkt==2&&(pan[p].at<2||pan[p].at==5)))o[n++]=100+p;if(shopMkt==1)for(int k=0;k<3;k++)o[n++]=200+k;return n;}
static int sellList(u16*o){int n=0;if(shopMkt==3||shopMkt==4)return 0;if(shopMkt==5){for(int p=P_NGAICUU;p<=P_KIMNGAN;p++)o[n++]=100+p;return n;}
  for(int i=0;i<NI;i++)if(S.item[i])o[n++]=i;for(int p=NPAN1;p<NPAN;p++)if(S.pan[p]&&gsell[p-NPAN1])o[n++]=100+p;o[n++]=300;o[n++]=301;if(shopMkt==1)o[n++]=302;return n;}
static int buyN(void){u16 o[80];return buyList(o);} static int buyAt(int r){u16 o[80];int n=buyList(o);return r<n?o[r]:0;}
static int sellAt(int r){u16 o[80];int n=sellList(o);return r<n?o[r]:0;}
static int shopRows(void){u16 o[80];return shopTab?sellList(o):buyList(o);}
static int grownPigs(void);
static const u16 xsell[3]={6,8,900};
static const u16 gearCost[2]={60,150};
static int price(int i){if(i>=100&&i<200){int p=gsell[i-100-NPAN1];if(shopMkt==5)return p*13/10;if(!shopMkt)return p*7/10;return p;}int p=i>=300?xsell[i-300]+(i<302&&sklv(SK_ANIM)>=5?2:0):itsell(i);if(i==302)return p+(sklv(SK_ANIM)>=4?200:0);if(i==RICE&&S.hlv>=2)p=p*6/5;if(!shopMkt)return p*7/10;if(shopMkt==2)return p;u32 h=(S.day*31+i*17)*2654435761u;p=p*(95+(h>>24)%31)/100;return pperk(N_LUA)?p*11/10:p;}
static void buysell(int n){
  if(shopTab&&!shopRows())return;
  if(!shopTab){
    int b=buyAt(sel);
    if(b==NC){if(S.trau)return;if(S.money<400){sfx(SFX_BAD);return;}S.money-=400;S.trau=1;sfx(SFX_WIN);return;}
    if(b>=410){int k=b-410;if(S.gear>>k&1){say_("Cháu có rồi mà.");return;}if(S.money<gearCost[k]){sfx(SFX_BAD);return;}S.money-=gearCost[k];S.gear|=1<<k;sfx(SFX_WIN);
      say_(k?"Đã mua rìu! Bấm A vào bụi tre già để chặt. Gốc tre lại mọc măng thành tre.":"Đã mua liềm! Bấm A vào cỏ dại để phát cỏ. Gặt lúa một lượt 3 ô.");botDirty=1;return;}
    if(b>=400){int k=b-400,l=S.tlv[k];if(l>=2){say_("Đồ này tốt nhất rồi.");return;}if(S.money<tlCost[l]){sfx(SFX_BAD);return;}S.money-=tlCost[l];S.tlv[k]++;sfx(SFX_WIN);sbeg();sadd("Đã mua ");addlow(tlName[k][l+1]);sadd("! ");sadd(tlPerk[k][l]);sadd(".");say_(sb);botDirty=1;return;}
    if(b>=200){buyAnimal(b-200);return;}
    if(b>=100){int p=b-100,k=0;while(n--&&S.money>=pan[p].cost&&S.pan[p]<99){S.money-=pan[p].cost;S.pan[p]++;k++;}sfx(k?SFX_COIN:SFX_BAD);botDirty=1;return;}
    int k=0;while(n--&&S.money>=itscost(b)&&S.seed[b]<99){S.money-=itscost(b);S.seed[b]++;k++;}sfx(k?SFX_COIN:SFX_BAD);
  }else{int c=sellAt(sel),k=0;
    if(c==302){if(n>1)n=1;while(n--&&grownPigs()){sellPig();S.money+=price(302);k++;gainxp(SK_ANIM,25);}}
    else if(c>=300){u8*h=&S.pan[c==300?P_TRUNG:P_TRUNGVIT];while(n--&&*h){(*h)--;S.money+=price(c);k++;}}
    else if(c>=100){u8*h=&S.pan[c-100];while(n--&&*h){(*h)--;S.money+=price(c);k++;}}
    else while(n--&&S.item[c]){S.item[c]--;S.money+=price(c);k++;}sfx(k?SFX_COIN:SFX_BAD);}
  botDirty=1;}
static void shop(void){
  int n=shopRows();
  if(rep&K_DOWN)sel=(sel+1)%n,sfx(SFX_MOVE);if(rep&K_UP)sel=(sel+n-1)%n,sfx(SFX_MOVE);
  if(shopMkt==3||shopMkt==4)shopTab=0;else if(down&(K_L|K_LEFT)&&shopTab){shopTab=0;sel=0;sfx(SFX_MOVE);}if(down&(K_R|K_RIGHT)&&!shopTab){shopTab=1;sel=0;sfx(SFX_MOVE);}
  if(rep&K_A)buysell(1);if(down&K_X)buysell(5);if(down&K_B){mode=PLAY;}
  if(down&K_TOUCH){if(ty<28){if(tx<90)shopTab=0,sel=0;else if(tx<172)shopTab=1,sel=0;else mode=PLAY;}
    else if(ty>=32){int r=top_+(ty-32)/16;if((ty-32)/16<9&&r<n){if(sel==r)buysell(1);else sel=r,sfx(SFX_MOVE);}}}
  {int m=shopRows();if(sel>=m)sel=m?m-1:0;}
  if(down|rep)botDirty=1;
}
static void eat(void){int e=iteat(sel);if(!S.item[sel]||S.energy>=emax()){sfx(SFX_BAD);return;}S.item[sel]--;S.energy+=e;if(S.energy>emax())S.energy=emax();sfx(SFX_PICK);}
/* túi có ba ngăn: nông sản, cá (ô vuông); món ăn đã nấu; đồ quê: tre, sen, chè, thuốc... (danh sách) */
static int bagTab;
static int glist(u8*o){int n=0;for(int p=NPAN1;p<NPAN;p++)if(S.pan[p])o[n++]=p;return n;}
static void eatGood(int p){int e=geat[p-NPAN1];if(!e){sbeg();sadd(pan[p].n);sadd(": ");sadd(gUse[p-NPAN1]);say_(sb);return;}if(!S.pan[p]||S.energy>=emax()){sfx(SFX_BAD);return;}S.pan[p]--;S.energy+=e;if(S.energy>emax())S.energy=emax();sfx(SFX_PICK);}
static int dlist(u8*o){int n=0;for(int d=0;d<ND;d++)if(S.dsh[d])o[n++]=d;return n;}
static int dishEat(int d){int l=sklv(SK_COOK);return dish[d].eat*(10+(l>=1)*2+(l>=4)*2)/10;}
static void eatDish(int d){if(!S.dsh[d]||S.energy>=emax()){sfx(SFX_BAD);return;}S.dsh[d]--;S.energy+=dishEat(d);if(S.energy>emax())S.energy=emax();sfx(SFX_PICK);}
/* túi nông sản: chỉ hiện món đang có; sel là mã món */
static int ilist(u8*L){int n=0;for(int i=0;i<NI;i++)if(S.item[i])L[n++]=i;return n;}
static int ipos(const u8*L,int n){for(int p=0;p<n;p++)if(L[p]>=sel)return p;return n?n-1:0;}
static void bag(void){
  int g=giftTo>=0&&!gifted[giftTo];
  if(down&K_R){bagTab=(bagTab+1)%3;sel=0;top_=0;sfx(SFX_MOVE);}if(down&K_L){bagTab=(bagTab+2)%3;sel=0;top_=0;sfx(SFX_MOVE);}
  if(down&K_TOUCH&&ty<30&&tx<200){bagTab=tx<72?0:tx<134?1:2;sel=0;top_=0;}
  if(bagTab==2){u8 L_[NGOOD];int n=glist(L_);if(sel>=n)sel=n?n-1:0;
    if(n){if(rep&K_DOWN)sel=(sel+1)%n;if(rep&K_UP)sel=(sel+n-1)%n;int p=L_[sel];
      if(down&K_A){if(g)giveGood(giftTo,p);else eatGood(p);}if(down&K_Y&&g)eatGood(p);
      if(down&K_TOUCH&&ty>=32&&ty<144){int r=top_+(ty-32)/16;if(r<n){if(r==sel){if(g)giveGood(giftTo,p);else eatGood(p);}else sel=r;}}}}
  else if(bagTab){u8 L_[ND];int n=dlist(L_);if(sel>=n)sel=n?n-1:0;
    if(n){if(rep&K_DOWN)sel=(sel+1)%n;if(rep&K_UP)sel=(sel+n-1)%n;int d=L_[sel];
      if(down&K_A){if(g)giveDish(giftTo,d);else eatDish(d);}if(down&K_Y&&g)eatDish(d);
      if(down&K_TOUCH&&ty>=32&&ty<144){int r=top_+(ty-32)/16;if(r<n){if(r==sel){if(g)giveDish(giftTo,d);else eatDish(d);}else sel=r;}}}}
  else{
  u8 L_[NI];int n=ilist(L_),p=ipos(L_,n);
  if(n){if(rep&K_RIGHT)p=(p+1)%n;if(rep&K_LEFT)p=(p+n-1)%n;if(rep&K_DOWN&&p+4<n)p+=4;if(rep&K_UP&&p>=4)p-=4;sel=L_[p];
  if(down&K_A){if(g)give(giftTo,sel);else eat();}if(down&K_Y&&g)eat();
  if(down&K_TOUCH&&ty>=30&&ty<132){int r=top_*4+(ty-30)/34*4+(tx-12)/58;if(r<n&&tx>=12&&tx<244){if(L_[r]==sel){if(g)give(giftTo,sel);else eat();}else sel=L_[r];}}}}
  if(down&(K_B|K_X))mode=PLAY;if(down&K_TOUCH&&tx>=200&&ty<30)mode=PLAY;
  if(down|rep)botDirty=1;
}
/* bếp: chọn món, đủ đồ thì bấm A để nấu */
static void cook(void){int n=ND;
  if(rep&K_DOWN)sel=(sel+1)%n,sfx(SFX_MOVE);if(rep&K_UP)sel=(sel+n-1)%n,sfx(SFX_MOVE);
  if(rep&K_A)cookOne(sel);if(down&K_B)mode=PLAY;
  if(down&K_TOUCH){if(ty<28&&tx>=190)mode=PLAY;else if(ty>=32&&ty<144){int r=top_+(ty-32)/16;if(r<n){if(r==sel)cookOne(r);else sel=r,sfx(SFX_MOVE);}}}
  if(down|rep)botDirty=1;}
/* ------------------------------------------------------------ câu cá */
/* chỗ câu theo khu; mỗi loại cá có chỗ, tháng, giờ riêng */
static int fishSpot(void){return zone==Z_FARM?W_AO:zone==Z_VILLAGE?W_LANG:zone==Z_DIKE?W_SONG:zone==Z_FIELD?W_DAM:0;}
static int fishOk(int k,int w){int night=tmin>=1080||tmin<300||rain;return fishd[k].where&w&&fishd[k].months>>month&1&&(!fishd[k].night||night);}
static int pickFish(void){int w=fishSpot(),tot=0,c[NFISH];
  for(int k=0;k<NFISH;k++){c[k]=0;if(!fishOk(k,w))continue;int x=fishd[k].w;if(k==TRE-RO&&tmin>=1080)x*=3;if(sklv(SK_FISH)>=4&&x<15)x+=x/2;c[k]=x;tot+=x;}
  if(!tot)return 0;int r=rn(tot);for(int k=0;k<NFISH;k++)if((r-=c[k])<0)return k;return 0;}
static void fishing(void){
  if(++ttick>=120){ttick=0;tmin+=10;botDirty=1;}
  if(down&K_B){mode=PLAY;return;}
  if(fishSt==0){if(down&K_A){mode=PLAY;say_("Thu cần sớm quá.");return;}if(--fishT<=0){fishSt=1;fishT=sklv(SK_FISH)>=5?56:40;sfx(SFX_BITE);}}
  else if(fishSt==1){
    if(down&(K_A|K_TOUCH)){fishKind=pickFish();
      fishSt=2;fishGot=120;fishPos=60<<4;fishV=0;barPos=50<<4;barV=0;sfx(SFX_SPLASH);}
    else if(--fishT<=0){mode=PLAY;say_("Cá chạy mất rồi!");sfx(SFX_BAD);}
  }else{
    int s=fishd[fishKind].spd*3/4;   /* cá bơi chậm, ít đổi hướng: dễ câu cho bạn nhỏ */
    if(rn(30)==0)fishV=(rn(2)?1:-1)*(s/2+rn(s)); fishPos+=fishV;if(fishPos<0)fishPos=0,fishV=s;if(fishPos>(102<<4))fishPos=102<<4,fishV=-s;
    barV+=(held&(K_A|K_TOUCH))?-4:4;if(barV>32)barV=32;if(barV<-32)barV=-32;barPos+=barV;if(barPos<0)barPos=0,barV=0;int bh=fishBar();if(barPos>((116-bh)<<4))barPos=(116-bh)<<4,barV=-barV/3;
    int f=(fishPos>>4)+5,b=barPos>>4;if(f>=b-3&&f<=b+bh-1)fishGot+=3;else fishGot-=2;
    if(fishGot>=240){mode=PLAY;fishToday++;addi(&S.item[NC+fishKind],1);sbeg();int nw=!(S.fcaught>>fishKind&1);S.fcaught|=1<<fishKind;sadd(nw?"Lần đầu câu được ":"Câu được ");addlow(fishd[fishKind].n);sadd(nw?"! Đã ghi vào sổ tay.":"!");say_(sb);sfx(SFX_WIN);botDirty=1;gainxp(SK_FISH,6+fishd[fishKind].sell/2);}
    else if(fishGot<=0){mode=PLAY;say_("Đứt cước, cá thoát mất!");sfx(SFX_BAD);}
  }
}
/* ------------------------------------------------------------ vẽ màn trên */
typedef struct{s16 sp,x,y;u8 fl;s16 sy;}Dr;
static Dr L[190];static int nL;
/* bóng đổ: hình bầu dục làm tối nền theo bảng shadeLUT (rx bán kính ngang, cao bằng 1/3) */
static void shadow(int x,int y,int rx){int ry=rx/3;if(ry<2)ry=2;if(ry>6)ry=6;
  for(int dy=-ry;dy<=ry;dy++){int Y=y+dy;if(Y<0||Y>=192)continue;int R=ry+1,q=(R*R-dy*dy)*64,s=0;while((s+1)*(s+1)<=q)s++;int w=rx*s/(R*8),x0=x-w,x1=x+w;if(x0<0)x0=0;if(x1>255)x1=255;
    u8*p=fbTop+Y*256;for(int i=x0;i<=x1;i++)p[i]=shadeLUT[p[i]];}}
static void push(int sp,int x,int y,int fl,int sy){
  int X=x-camx,Y=y-camy;const Spr*s=&sprs[sp];if(X-s->ox>255||Y-s->oy>191||X-s->ox+s->w+8<0||Y-s->oy+s->h<0||nL>=190)return;
  int i=nL++;while(i&&L[i-1].sy>sy){L[i]=L[i-1];i--;}L[i]=(Dr){sp,X,Y,fl,sy};}
static int psp(int base,int d,int f){return base+(d==0?0:d==1?3:6)+f;}
/* ------------------------------------------------------------ thời tiết, mùa, đêm trăng */
static void dot(int x,int y,int c){if(x>=0&&x<256&&y>=0&&y<192)fbTop[y*256+x]=c;}
static int sway(int t){t&=31;return t<16?t-8:24-t;}   /* lắc qua lắc lại -8..8 */
static void moonWater(void){   /* bóng trăng trên mặt nước gần giữa màn hình */
  int best=1<<30,bx=0,by=0;
  for(int ty=camy>>4;ty<=(camy+191)>>4&&ty<MAPH;ty++)for(int tx=(camx>>4)+1;tx<=(camx+255)>>4&&tx<MAPW-1;tx++){
    char c=tileCh(tx,ty);if(c!='~'&&c!='w')continue;if(tileCh(tx-1,ty)!=c||tileCh(tx+1,ty)!=c)continue;
    int dx=tx*16+8-camx-128,dy=ty*16+8-camy-80,d=dx*dx+dy*dy;if(d<best){best=d;bx=tx*16+8;by=ty*16+8;}}
  if(best==1<<30)return;
  int x=bx-camx+((frame>>4)&1),y=by-camy;spr(SP_MOONREF,x,y,0);
  for(int i=0;i<10;i++){int a=sway(frame/3+i*7),xx=x+a*3+((i*13)%9)-4,yy=y-10+(i*7)%20;if((frame>>2)+i&1)dot(xx,yy,C_Q3);}
}
static void weather(void){
  int night=isNight();
  if(wx==2)for(int i=0;i<90;i++){int x=(i*73-frame)&255,y=(i*41+frame*2+i*i)%191;dot(x,y,C_L2);dot(x,y+1,C_W3);}            /* mưa phùn */
  else if(rain){int n=wx==3?80:46,v=wx==3?13:9,sl=wx==3?1:2;
    for(int i=0;i<n;i++){int x=(i*73-frame*(wx==3?5:3))&255,y=(i*41+frame*v+i*i)%192;for(int k=0;k<7&&y+k<192;k++)fbTop[(y+k)*256+((x-k/sl)&255)]=C_W3;}
    if(wx==3&&!flashT&&(frame*37u+S.day*11u)%331u==0)flashT=7;}                                                         /* chớp */
  else{
    if(wx==4&&tmin<540){int a=(540-tmin)/30;if(a>6)a=6;          /* sương: những đám mờ trôi chậm; quanh nhân vật và phao câu sương mỏng hơn */
      int hx=px-camx,hy=py-camy-14,fx=mode==FISH?floX-camx:-999,fy=floY-camy;
      for(int b=0;b<7;b++){int cx=(b*83+frame/4-camx/3)%340-40,cy=(b*61-camy/3)%220,rx=36+b%3*10,ry=12+b%2*5;if(cy<0)cy+=220;cy-=14;
        for(int y=-ry;y<=ry;y++){int yy=cy+y;if(yy<0||yy>=192)continue;int w=rx*(ry*ry-y*y)/(ry*ry);w=(w+rx)/2;   /* nửa bề ngang hàng này (gần đúng hình elip) */
          int w1=w*5/8,x0=cx-w<0?-cx:-w,x1=cx+w>255?255-cx:w;u8*row=fbTop+yy*256+cx;
          for(int x=x0;x<=x1;x++){int k=(x+y*3+yy*2)&7;if(k<(a>3?(x<w1&&x>-w1?4:2):(x<w1&&x>-w1?2:1))){int X=cx+x,ex=X-hx,ey=yy-hy,gx=X-fx,gy=yy-fy;
            if((ex*ex+ey*ey*2<500||gx*gx+gy*gy*2<240)&&k)continue;row[x]=C_L3;}}}}}
    if(!night&&month<=2)for(int i=0;i<16;i++){int x=(i*61+frame/3+sway(frame/4+i*5))&255,y=(i*37+frame/2+i*i*3)%192;dot(x,y,C_P1);dot(x+1,y,C_P2);dot(x-1,y,C_P2);dot(x,y+1,C_P2);dot(x,y-1,C_P2);dot(x+1,y+1,C_P3);dot(x-1,y-1,C_P3);}  /* cánh hoa đào */
    if(!night&&month>=7&&month<=9)for(int i=0;i<18;i++){int x=(i*61+frame/4+sway(frame/5+i*3))&255,y=(i*53+frame/2+i*i)%192,c=i%3==0?C_E2:i%3==1?C_S2:C_D3;for(int k=0;k<4;k++)dot(x+k,y,c);dot(x+1,y-1,c);dot(x+2,y-1,c);dot(x+1,y+1,C_K1);dot(x+4,y,C_K1);}  /* lá thu rơi */
    if(night&&(month>=4&&month<=7)&&zone!=Z_TOWN)for(int i=0;i<16;i++){if((frame/6+i*5)%9<3)continue;int x=(i*67+sway(frame/7+i*4)*3-camx)&255,y=(i*47+sway(frame/9+i*2)*2-camy/2)%192;
      if(y<0)y+=192;dot(x,y,C_Q0);dot(x+1,y,C_Q2);dot(x-1,y,C_Q2);dot(x,y+1,C_Q2);dot(x,y-1,C_Q2);}                                                       /* đom đóm */
    if(night&&moonLv()>=2)moonWater();
  }
  if(night&&zone==Z_TOWN)for(int i=0;i<Z->nobj;i++)if(Z->obj[i].s==SP_LAMP){int cx=Z->obj[i].x-camx,cy=Z->obj[i].y-camy-38;
    for(int y=-9;y<=9;y++)for(int x=-11;x<=11;x++)if(x*x*9+y*y*14<1100&&((x+y)&1))dot(cx+x,cy+y,x*x+y*y<20?C_Q0:C_Q1);}   /* đèn phố sáng */
}
static void world(void){
  fb=fbTop;camx=px-128;camy=py-104;if(camx<0)camx=0;if(camy<0)camy=0;if(camx>MAPW*16-256)camx=MAPW*16-256;if(camy>MAPH*16-192)camy=MAPH*16-192;
  if(MAPW*16<256)camx=(MAPW*16-256)/2;
  for(int ty=camy>>4;ty<=(camy+191)>>4&&ty<MAPH;ty++)for(int tx=camx>>4;tx<=(camx+255)>>4&&tx<MAPW;tx++){   /* chép từng ô 16x16 */
    const u8*t=gfx_bin+TILE_OFF+Z->map[ty*MAPW+tx]*256;int X=tx*16-camx,Y=ty*16-camy,x0=X<0?-X:0,x1=X+16>256?256-X:16,y0=Y<0?-Y:0,y1=Y+16>192?192-Y:16;
    for(int j=y0;j<y1;j++){const u8*q=t+j*16;u8*d=fbTop+(Y+j)*256+X;if(!x0&&x1==16&&!((X)&3))cpy(d,q,16);else for(int i=x0;i<x1;i++)d[i]=q[i];}}
  nL=0;
  if(zone==Z_FARM&&S.hlv==0)spr(SP_YARD0,2*16-camx,8*16-camy,0);
  if(zone==Z_INSIDE){if(S.hlv==0){spr(SP_WALL0,0,0,0);spr(SP_FLOOR0,16,48,0);}else if(S.hlv==3)spr(SP_WALL3,0,0,0);
    if(S.hlv>=2){spr(SP_TRANH0,48,40,0);spr(SP_TRANH1,208,40,0);spr(SP_CAUDOI,94,46,0);spr(SP_CAUDOI,162,46,0);}if(S.hlv>=3)spr(SP_HOANHPHI,128,24,0);}
  if(zone==Z_FARM){static const s16 hs[4]={SP_HOUSE0,SP_HOUSE,SP_HOUSE2,SP_HOUSE3};push(hs[S.hlv],92,142,0,142);}
  for(int i=0;i<NP&&zone==Z_FARM;i++){Plot*q=&S.p[i];int g=i<NG,x=(g?G0X+i%GW:P0X+(i-NG)%PW)*16,y=(g?G0Y+i/GW:P0Y+(i-NG)/PW)*16;
    if(x-camx<-20||x-camx>256||y-camy<-20||y-camy>215)continue;
    if(q->st)spr(g?SP_SOIL0+(q->wet?1:0):SP_PADDY,x-camx,y-camy,0);else if(S.weed>>i&1)push(SP_WEED,x+8,y+15,0,y+13);
    if(q->st==2){int a=q->age,n=crop[q->crop].days;int s=a>=n?3:a==0?0:a*2<n?1:2;if(n<=4&&a==1)s=1;push(crop[q->crop].sp+s,x,y,0,y+14);}}
  for(int i=0;i<Z->nobj;i++)push(Z->obj[i].s,Z->obj[i].x,Z->obj[i].y,0,Z->obj[i].y);
  animDraw();natureDraw();
  if(stallUp(0))push(SP_STALL1,SPOT_STALL1_X,SPOT_STALL1_Y,0,SPOT_STALL1_Y);if(stallUp(1))push(SP_STALL2,SPOT_STALL2_X,SPOT_STALL2_Y,0,SPOT_STALL2_Y);if(stallUp(2))push(SP_STALL3,SPOT_STALL3_X,SPOT_STALL3_Y,0,SPOT_STALL3_Y);
  for(int i=0;i<NNPC;i++)if(npcOn(i)){Npc*n=&npc[i];int an=n->mv?(frame>>3&1):0,x=n->x;
    if(n->kind==2)push(n->sp+(i==N_DOG?(frame>>2&1):an),x,n->y,n->dir==3,n->y);
    else if(i>=N_KID0&&i<=N_KID6&&awake(i)){static const u8 kd[4]={0,2,0,3};int d=kd[((frame>>6)+i)&3];push(psp(n->sp,d,(frame>>3)+i&1?1:0),x,n->y-((frame>>2)+i&1),d==3,n->y);
      if(i==N_KID0&&!rain)push(SP_KITE,x+22+sway(frame/6)/2,n->y-52+sway(frame/9)/3,0,999);}   /* trẻ con chạy nhảy tại chỗ, cu Tũn thả diều */
    else push(psp(n->sp,n->dir,n->mv?1+(frame>>3&1):0),x,n->y,n->dir==3,n->y);
    if((i==N_CHIEF&&(S.quest==0||qready()||(festToday()>=0&&S.giftDay!=S.day)))||(i<5&&vwants(i))||taleWants(i))push(SP_BANG,x,n->y-27-(frame>>4&1),0,999);}
  if(zone==Z_NGHIA){if(smokeT>0){smokeT--;push(SP_SMOKE0+(frame>>3)%3,SPOT_GRAVEBA_X,SPOT_GRAVEBA_Y-30,0,999);}
    if(butterT>0){butterT--;int t=butterT;push(SP_BUTTER0+(frame>>3&1),SPOT_GRAVEBA_X+sway(t/3)*2,SPOT_GRAVEBA_Y-44+sway(t/5+9),0,999);}}
  int hf=moving&&mode==PLAY?((walk>>2)&3):0;hf=hf==1?1:hf==3?2:0; 
  push(psp(S.girl?SP_HEROF_D0:SP_HERO_D0,dir,hf),px,py,dir==3,py);
  if(actT>0&&mode==PLAY){int ic=tool==0?SP_I_HOE:tool==1?SP_I_CAN:tool==2?SP_I_ROD:crop[tool-3].seed;push(ic,px-8+DX[dir]*9,py-22+DY[dir]*6-(actT>5?4:0)+(dir==1?-6:0),dir==2,dir==1?py-1:py+1);}
  if(mode==FISH)push(SP_I_ROD,px-8+DX[dir]*10+(dir<2?7:0),py-24,dir==2,dir==1?py-1:py+1);
  for(int i=0;i<nL;i++){int w=sprs[L[i].sp].sh;if(w&&L[i].sy!=999)shadow(L[i].x,L[i].y,w);}   /* bóng đổ vẽ trước mọi hình */
  for(int i=0;i<nL;i++)spr(L[i].sp,L[i].x,L[i].y,L[i].fl);
  if(npcOn(N_KID0)&&awake(N_KID0)){int x0=npc[N_KID0].x-camx+5,y0=npc[N_KID0].y-camy-14,x1=x0+17+sway(frame/6)/2,y1=npc[N_KID0].y-camy-52+sway(frame/9)/3+15;   /* dây diều */
    for(int t=0;t<=16;t++){int x=x0+(x1-x0)*t/16,y=y0+(y1-y0)*t/16+(t*(16-t))/24;if(t&1)dot(x,y,C_A4);}}
  for(int i=0;i<NPPL;i++)if(npcOn(i)&&storyDue(i)&&!(i<5&&vwants(i))){int x=npc[i].x-camx-4,y=npc[i].y-camy-39-(frame>>4&1);if(x>-8&&x<256&&y>-14&&y<180)texto(x,y,"♥",C_E2,C_O0);}
  if(S.quest==6&&zone==SPOT_FLAG_Z){static const u8 fc[5]={C_E2,C_Z1,C_U2,C_V1,C_L3};for(int k=0;k<2;k++){int x=SPOT_FLAG_X+k*152-camx,y=SPOT_FLAG_Y-camy;fill(x,y,2,62,C_K2);for(int j=0;j<5;j++)fill(x+2,y+j*2,18-j*0,2,fc[j]),fill(x+4+j,y+2+j,14-j*2,10-j*2,fc[j]);}}
  if(mode==PLAY&&!moving){int cx,cy;target(&cx,&cy);if(plotAt(cx,cy)>=0)spr(SP_CURSOR,cx*16-camx,cy*16-camy,0);}
  if(zone!=Z_INSIDE)weather();
}
static void hudTop(void){
  fb=fbTop;
  if(toastT&&mode==PLAY){int w=textw(toast);if(w<236){fill(128-w/2-6,172,w+12,17,C_O0);fill(128-w/2-5,173,w+10,15,C_L2);textc(128,174,toast,C_K0);}
    else{panel(8,152,240,38);wrap(16,157,226,toast,C_K0,14,999);}}
}
static void drawFish(void){
  int x=floX-camx,y=floY-camy;fb=fbTop;
  if(fishSt<2){int bob=fishSt==1?3:(frame>>4&1);spr(SP_FLOAT,x,y+bob,0);if(fishSt==1)spr(SP_BANG,px-camx,py-camy-24,0);
    static const char t[]="Đợi cá cắn câu...";const char*u=fishSt?"Bấm A ngay!":t;texto(128-textw(u)/2,174,u,C_Z0,C_O0);}
  else{spr(SP_FLOAT,x,y+(frame&2),0);
    panel(196,18,44,130);fill(203,25,14,116,C_W1);{int bh=fishBar();fill(203,25+(barPos>>4),14,bh,C_V2);fill(204,26+(barPos>>4),12,bh-2,C_V1);}
    spr(iticon(NC+fishKind),202,25+(fishPos>>4),0);fill(223,25,9,116,C_L0);int h=fishGot*116/240;fill(224,141-h,7,h,fishGot>80?C_V1:C_E2);
    texto(60,172,"Giữ A để kéo lên, thả để hạ",C_Z0,C_O0);}
}
static void drawDlg(void){
  fb=fbTop;panel(6,118,244,72);int w=textw(dlgName),who=-1;for(int i=0;i<NPPL;i++)if(dlgName==ppl[i].name||!strcmp0(dlgName,ppl[i].name))who=i;
  int hw=who>=0?54:0;fill(14,110,w+12+hw,16,C_K1);fill(15,111,w+10+hw,14,C_E1);text(20,111,dlgName,C_Z1);
  if(who>=0)for(int k=0;k<5;k++)text(24+w+k*10,111,k<hearts(who)?"♥":"♡",k<hearts(who)?C_E3:C_S2);
  wrap(16,128,224,dlgText,C_K0,14,dlgPos); if(dlgPos>=dlgLen&&(frame&16))text(234,174,"▼",C_E1);
}
/* ------------------------------------------------------------ vẽ màn dưới */
static void paper(void){fb=fbBot;cpy(fbBot,gfx_bin+sprs[SP_PAPER].off,256*192);}
static void dateline(void){sbeg();if(ngay<=10)sadd("Mồng ");else if(ngay==15)sadd("Rằm ");if(ngay!=15){snum(ngay);sadd(" ");}sadd("tháng ");sadd(mon[month]);}
static void hint(const char*s){textc(128,171,s,C_K2);}
/* dòng "Việc làng" ở màn dưới */
static const char*vline(void){
  if(S.quest>0&&S.quest<6&&qready())return "Đủ rồi! Về gặp bác Trưởng thôn ở sân đình.";
  if(S.quest<6)return qtext[S.quest];int k=vcur();if(k<0)return "Chưa có việc làng. Cứ thong thả vui thú điền viên!";
  sbeg();if(!S.vst){sadd(ppl[VT[k].who].name);sadd(" có việc nhờ cháu.");return sb;}
  if(VT[k].type!=VG_TALK&&VT[k].type!=VG_YEAR&&VT[k].type!=VG_NIGHT&&vready(k)){sadd("Đủ rồi! Về gặp ");addlow(ppl[VT[k].who].name);sadd(".");return sb;}
  sadd(VT[k].title);if(VT[k].type==VG_DIKE||VT[k].type==VG_GRAVE){sadd(" (");snum(S.vprog);sadd("/");snum(VT[k].need);sadd(")");}return sb;}
static void botPlay(void){
  paper(); spr(SP_MOON0+((ngay+1)*8/30&7),9,8,0); dateline();text(42,8,sb,C_E0);text(43,8,sb,C_E0);
  sbeg();int f=festToday();if(f>=0)sadd(fest[f].n);else{sadd(seaname[seas]);if(market())sadd(" · Chợ phiên");else if(wx)sadd(" · "),sadd(wxName[wx]);else{sadd(", năm ");snum(year);}}text(42,21,sb,f>=0||market()?C_E1:C_K2);
  sbeg();snum(tmin/60);sadd(":");if(tmin%60<10)sadd("0");snum(tmin%60);textr(246,8,sb,C_K0); sbeg();snum(S.money);sadd("đ");textr(246,21,sb,C_D0);
  text(9,35,"Sức",C_K2);fill(34,37,94,9,C_K1);fill(35,38,92,7,C_L0);int w=S.energy*92/emax();fill(35,38,w,7,S.energy>50?C_V1:S.energy>20?C_Z2:C_E2);fill(35,38,w,2,S.energy>50?C_V2:S.energy>20?C_Z1:C_E3);
  text(134,35,"Nước",C_K2);{int n=wcap(),w=n>12?4:6;for(int i=0;i<n;i++)fill(166+i*w,38,w-1,7,i<S.water?C_W2:C_L0);}
  int ms=Z->ms,ox=mmox(),oy=mmoy();fill(7,49,122,92,C_K1);fill(8,50,120,90,C_F0);spr(Z->mini,ox,oy,0);
  if(marketOpen()&&zone==SPOT_STALL1_Z){int xs[3]={SPOT_STALL1_X,SPOT_STALL2_X,SPOT_STALL3_X};for(int i=0;i<3;i++)fill(ox+(xs[i]-26)*ms/16,oy+(SPOT_STALL1_Y-14)*ms/16,ms*3,ms*2,i==0?C_E2:i==1?C_U2:C_V1);}
  for(int i=0;i<NP&&zone==Z_FARM;i++)if(S.p[i].st==2){int g=i<NG,x=g?G0X+i%GW:P0X+(i-NG)%PW,y=g?G0Y+i/GW:P0Y+(i-NG)/PW,r=S.p[i].age>=crop[S.p[i].crop].days;fill(ox+x*ms,oy+y*ms,ms>2?2:ms,ms>2?2:ms,r?C_Z1:C_V2);}
  static const u8 nc[NPPL]={C_U1,C_P1,C_V0,C_O0,C_E2,C_C1,C_U2,C_K2,C_A1,C_Z2};for(int i=0;i<NPPL;i++)if(npcOn(i))fill(ox-1+npc[i].x*ms/16,oy-1+npc[i].y*ms/16-2,3,3,nc[i]);
  if(frame&8){fill(ox-2+px*ms/16,oy-2+py*ms/16-2,5,5,C_O1);fill(ox-1+px*ms/16,oy-1+py*ms/16-2,3,3,C_Z0);}
  {int w=textw(Z->name);fill(8,128,w+6,12,C_K1);text(11,126,Z->name,C_Z0);}
  text(134,50,"Việc làng",C_E0);text(135,50,"Việc làng",C_E0);wrap(134,64,114,vline(),C_K1,13,999);
  fill(134,122,55,18,C_K1);fill(135,123,53,16,C_S3);textc(161,124,"Túi (X)",C_K0);fill(191,122,55,18,C_K1);fill(192,123,53,16,C_S3);textc(218,124,"Sổ (Y)",C_K0);
  {u8 L_[3+NC];int n=barList(L_),o=barOff(L_,n);
  for(int k=0;k<10;k++){int x=8+k*24,j=k<3?k:k+o;if(j>=n){fill(x,146,23,22,C_K2);fill(x+1,147,21,20,C_L0);continue;}int i=L_[j],on=i==tool,have=i<3||S.seed[i-3];fill(x,146,23,22,on?C_E1:C_K2);fill(x+(on?2:1),146+(on?2:1),on?19:21,on?18:20,have?(on?C_S4:C_L1):C_L0);
    spr(i==0?SP_I_HOE:i==1?SP_I_CAN:i==2?SP_I_ROD:crop[i-3].seed,x+3,149,0);if(i>2){sbeg();snum(S.seed[i-3]);int q=textw(sb);texto(x+21-q,157,sb,C_Z0,C_O0);}}
  if(o>0)fill(80,146,2,22,C_E1);if(o+10<n)fill(246,146,2,22,C_E1);}
  sbeg();if(tool==0)sadd(S.trau?"Cuốc (trâu kéo: 3 ô một lượt)":"Cuốc: xới đất vườn, ruộng");else if(tool==1)sadd("Gáo: tưới vườn, múc ở giếng, ao");else if(tool==2)sadd("Cần câu: đứng trên cầu ao");
  else{sadd(crop[tool-3].name);sadd(": ");sadd(crop[tool-3].months);}
  textc(128,171,sb,tool>2&&!inseason(tool-3)?C_E1:C_K1);
}
static void tab(int x,int w,const char*s,int on){fill(x,8,w,18,C_K1);fill(x+1,9,w-2,16,on?C_E1:C_S2);textc(x+w/2,10,s,on?C_Z1:C_K0);}
static void botShop(void){
  paper();tab(9,78,"Mua (L)",!shopTab);if(shopMkt!=3&&shopMkt!=4)tab(90,78,"Bán (R)",shopTab);tab(171,76,"Xong (B)",0);int n=shopRows();
  if(sel<top_)top_=sel;if(sel>=top_+8)top_=sel-7;if(n<=8)top_=0;if(top_>n-8)top_=n>8?n-8:0;
  for(int k=0;k<8&&top_+k<n;k++){int r=top_+k,y=32+k*16;if(r==sel)fill(8,y,240,16,C_S3);
    if(shopTab&&sellAt(r)>=300){int c=sellAt(r),h=c==302?grownPigs():S.pan[c==300?P_TRUNG:P_TRUNGVIT];spr(c==300?SP_Q_TRUNG:c==301?SP_Q_TRUNGVIT:SP_LON0,c==302?20:9,c==302?y+14:y,0);text(c==302?40:30,y+1,c==300?"Trứng gà":c==301?"Trứng vịt":"Lợn lớn",h?C_K0:C_A3);sbeg();sadd("có ");snum(h);text(c==302?160:128,y+1,sb,h?C_K2:C_A3);sbeg();snum(price(c));sadd("đ");textr(244,y+1,sb,h?C_V0:C_A3);}
    else if(shopTab&&sellAt(r)>=100){int c=sellAt(r),p=c-100,h=S.pan[p];spr(panIcon(p),9,y,0);text(30,y+1,pan[p].n,h?C_K0:C_A3);sbeg();sadd("có ");snum(h);text(128,y+1,sb,h?C_K2:C_A3);sbeg();snum(price(c));sadd("đ");textr(244,y+1,sb,h?C_V0:C_A3);}
    else if(shopTab){int c=sellAt(r),h=S.item[c];spr(iticon(c),9,y,0);text(30,y+1,itname(c),h?C_K0:C_A3);sbeg();sadd("có ");snum(h);text(128,y+1,sb,h?C_K2:C_A3);sbeg();snum(price(c));sadd("đ");textr(244,y+1,sb,h?C_V0:C_A3);}
    else if(buyAt(r)>=100&&buyAt(r)<200){int p=buyAt(r)-100;spr(panIcon(p),9,y,0);text(30,y+1,pan[p].n,C_K0);if(p<NPAN1)text(123,y+1,"đồ bếp",C_K2);sbeg();sadd("có ");snum(S.pan[p]);text(176,y+1,sb,C_K2);sbeg();snum(pan[p].cost);sadd("đ");textr(244,y+1,sb,S.money>=pan[p].cost?C_D0:C_E2);}
    else if(buyAt(r)>=410){int k=buyAt(r)-410,h=S.gear>>k&1;spr(k?SP_I_RIU:SP_I_LIEM,9,y,0);text(30,y+1,k?"Rìu":"Liềm",h?C_A3:C_K0);text(90,y+1,k?"chặt tre":"phát cỏ, gặt",C_K2);if(!h){sbeg();snum(gearCost[k]);sadd("đ");textr(244,y+1,sb,S.money>=gearCost[k]?C_D0:C_E2);}else textr(244,y+1,"đã có",C_A3);}
    else if(buyAt(r)>=400){int k=buyAt(r)-400,l=S.tlv[k];static const s16 ti[3]={SP_I_HOE,SP_I_CAN,SP_I_ROD};spr(ti[k],9,y,0);text(30,y+1,tlName[k][l<2?l+1:2],l<2?C_K0:C_A3);if(l<2){sbeg();snum(tlCost[l]);sadd("đ");textr(244,y+1,sb,S.money>=tlCost[l]?C_D0:C_E2);}else textr(244,y+1,"đã có",C_A3);}
    else if(buyAt(r)>=200){int k=buyAt(r)-200,c=aprice[k];spr(k==0?SP_HEN0:k==1?SP_VIT0:SP_LONC0,k==2?16:14,y+13,0);text(30,y+1,aname[k],S.pen>>k&1?C_K0:C_A3);sbeg();sadd("có ");snum(S.na[k]);sadd("/");snum(amax[k]);text(160,y+1,sb,C_K2);sbeg();snum(c);sadd("đ");textr(244,y+1,sb,S.money>=c?C_D0:C_E2);}
    else if(buyAt(r)==NC){spr(SP_I_TRAU,9,y,0);text(30,y+1,"Thuê trâu cày 3 ô",S.trau?C_A3:C_K0);textr(244,y+1,S.trau?"đã thuê":"400đ",S.trau?C_A3:S.money>=400?C_D0:C_E2);}
    else{int c=buyAt(r);spr(crop[c].seed,9,y,0);text(30,y+1,crop[c].name,C_K0);sbeg();sadd("có ");snum(S.seed[c]);text(176,y+1,sb,C_K2);sbeg();snum(itscost(c));sadd("đ");textr(244,y+1,sb,S.money>=itscost(c)?C_D0:C_E2);}}
  if(top_+8<n)text(120,158,"▼",C_E1);
  sbeg();if(shopMkt==4||(shopMkt==3&&buyAt(sel)>=410)){sadd("Tiền: ");snum(S.money);sadd("đ   A: mua");}
  else if(shopMkt==3){int k=buyAt(sel)-400,l=S.tlv[k];if(l<2){sadd("Lợi: ");sadd(tlPerk[k][l]);}else sadd("Đang dùng đồ tốt nhất");textc(128,158,sb,C_V0);sbeg();sadd("Tiền: ");snum(S.money);sadd("đ   A: mua");}else{sadd("Tiền: ");snum(S.money);sadd("đ   A: 1 cái   X: 5 cái");}hint(sb);
}
static void ingline(int d,int y){int x=12;for(int k=0;k<4&&dish[d].ing[k][1];k++){int c=dish[d].ing[k][0],h=ihave(c),nd=dish[d].ing[k][1];
    spr(c<NI?iticon(c):panIcon(c-NI),x,y-1,0);sbeg();snum(h<99?h:99);sadd("/");snum(nd);x=text(x+17,y,sb,h>=nd?C_V0:C_E2)+6;}}
static void botCook(void){
  paper();text(12,10,"Bếp",C_E0);text(13,10,"Bếp",C_E0);sbeg();sadd("Sức: ");snum(S.energy);sadd("/100");text(60,10,sb,C_K1);tab(190,58,"Xong (B)",0);
  if(sel<top_)top_=sel;if(sel>=top_+7)top_=sel-6;if(top_>ND-7)top_=ND-7;
  for(int k=0;k<7;k++){int r=top_+k,y=32+k*16,kn=dknown(r),ok=kn&&dcan(r);if(r==sel)fill(8,y,240,16,C_S3);
    if(kn){spr(SP_F_COM+r,9,y,0);text(30,y+1,dish[r].n,C_K0);textr(200,y+1,ok?"nấu được":"thiếu đồ",ok?C_V0:C_E2);sbeg();sadd("có ");snum(S.dsh[r]);textr(244,y+1,sb,C_K2);}
    else{text(30,y+1,"· · ·",C_A3);sbeg();sadd(ppl[dish[r].who].name);sadd(" dạy");textr(244,y+1,sb,C_A3);}}
  if(top_+7<ND)text(120,143,"▼",C_E1);
  if(dknown(sel)){ingline(sel,152);hint(dcan(sel)?"A: nấu món này   B: thôi":"Mua đồ bếp ở quán bà Cả, chợ phiên");}
  else{sbeg();sadd("Thân ");snum(dish[sel].heart);sadd(" tim với ");sadd(ppl[dish[sel].who].name);sadd(" để học món này");hint(sb);}
}
static void botBag(void){
  paper();tab(4,66,"Nông sản",!bagTab);tab(73,60,"Món ăn",bagTab==1);tab(136,60,"Đồ quê",bagTab==2);tab(200,48,"Xong",0);
  if(bagTab==2){u8 L_[NGOOD];int n=glist(L_);if(sel>=n)sel=n?n-1:0;if(sel<top_)top_=sel;if(sel>=top_+6)top_=sel-5;if(top_>n-6)top_=n>6?n-6:0;
    if(!n)wrap(20,60,216,"Chưa có gì. Chặt tre, hái sen, hái chè, hái thuốc trên đồi núi... rồi cất vào đây.",C_K1,14,999);
    for(int k=0;k<6&&top_+k<n;k++){int p=L_[top_+k],y=32+k*16,e=geat[p-NPAN1];if(top_+k==sel)fill(8,y,240,16,C_S3);spr(panIcon(p),9,y,0);text(30,y+1,pan[p].n,C_K0);sbeg();sadd("x");snum(S.pan[p]);text(140,y+1,sb,C_K2);
      if(e){sbeg();sadd("+");snum(e);sadd(" sức");textr(244,y+1,sb,C_V0);}}
    if(top_+6<n)text(236,114,"▼",C_E1);
    if(n)wrap(12,130,232,gUse[L_[sel]-NPAN1],C_K1,13,999);
    if(giftTo>=0){sbeg();if(gifted[giftTo]){sadd("Hôm nay đã biếu quà ");sadd(ppl[giftTo].name);sadd(" rồi.");}else{sadd("Đang đứng trước ");sadd(ppl[giftTo].name);}textc(128,157,sb,C_E0);}
    hint(giftTo>=0&&!gifted[giftTo]?"A: biếu  Y: ăn  L R: đổi ngăn":"A: ăn, xem công dụng  L R: đổi ngăn");return;}
  if(bagTab){u8 L_[ND];int n=dlist(L_);if(sel>=n)sel=n?n-1:0;if(sel<top_)top_=sel;if(sel>=top_+7)top_=sel-6;if(top_>n-7)top_=n>7?n-7:0;
    if(!n)wrap(20,60,216,"Chưa có món nào. Vào bếp trong nhà để nấu: cơm, rau luộc, khoai luộc...",C_K1,14,999);
    for(int k=0;k<7&&top_+k<n;k++){int d=L_[top_+k],y=32+k*16;if(top_+k==sel)fill(8,y,240,16,C_S3);spr(SP_F_COM+d,9,y,0);text(30,y+1,dish[d].n,C_K0);sbeg();sadd("x");snum(S.dsh[d]);text(160,y+1,sb,C_K2);sbeg();sadd("+");snum(dishEat(d));sadd(" sức");textr(244,y+1,sb,C_V0);}
    if(top_+7<n)text(120,143,"▼",C_E1);
    if(giftTo>=0){sbeg();if(gifted[giftTo]){sadd("Hôm nay đã biếu quà ");sadd(ppl[giftTo].name);sadd(" rồi.");}else{sadd("Đang đứng trước ");sadd(ppl[giftTo].name);}textc(128,157,sb,C_E0);}
    sbeg();if(giftTo>=0&&!gifted[giftTo])sadd("A: biếu  Y: ăn");else sadd("A: ăn");sadd("   Sức ");snum(S.energy);sadd("/");snum(emax());hint(sb);return;}
  sbeg();sadd("Sức: ");snum(S.energy);sadd("/");snum(emax());textc(128,133,sb,C_K1);
  {u8 L_[NI];int n=ilist(L_),p=ipos(L_,n);if(n)sel=L_[p];int row=p/4;if(row<top_)top_=row;if(row>=top_+3)top_=row-2;if(top_>(n+3)/4-3)top_=(n+3)/4>3?(n+3)/4-3:0;
  if(!n)wrap(20,60,216,"Túi trống. Thu hoạch rau quả, câu cá rồi mở túi để ăn, biếu quà.",C_K1,14,999);
  for(int q=0;q<12&&top_*4+q<n;q++){int i=L_[top_*4+q],x=12+q%4*58,y=30+q/4*34;fill(x,y,54,32,i==sel?C_E1:C_K2);fill(x+1+(i==sel),y+1+(i==sel),52-2*(i==sel),30-2*(i==sel),C_S4);
    spr(iticon(i),x+6,y+8,0);sbeg();sadd("x");snum(S.item[i]);text(x+26,y+9,sb,C_K0);}
  if(top_*4+12<n)text(236,122,"▼",C_E1);
  if(n){sbeg();sadd(itname(sel));sadd(": ăn hồi ");snum(iteat(sel));sadd(" sức");textc(128,145,sb,C_K0);}}
  if(giftTo>=0){sbeg();if(gifted[giftTo]){sadd("Hôm nay đã biếu quà ");sadd(ppl[giftTo].name);sadd(" rồi.");}else{sadd("Đang đứng trước ");sadd(ppl[giftTo].name);}textc(128,157,sb,C_E0);}
  hint(giftTo>=0&&!gifted[giftTo]?"A: biếu quà   Y: ăn   B: đóng túi":"A: ăn   B: đóng túi");
}
static void botCode(int entry){
  paper();textc(128,9,entry?"Nhập mã lưu":"Mã lưu: chụp ảnh lại để chơi tiếp",C_E0);
  int per=30;for(int i=0;i<codeN+(entry?1:0);i++){int x=8+i%per*7+(i%per)/5*3,y=20+i/per*10;if(i<codeN){char t[2]={code[i],0};textc(x+4,y,t,C_K0);}else if(frame&8||1)fill(x+1,y+11,6,2,C_E1);}
  if(entry){for(int i=0;i<32;i++){int x=10+i%8*30,y=112+i/8*14,on=i==sel;fill(x,y,27,13,C_K2);fill(x+1,y+1,25,11,on?C_S3:C_L3);char t[2]={AL[i],0};textc(x+13,y,t,on?C_E0:C_K0);}
    hint(codeMsg?codeMsg:"A: chọn  Y: xóa  START: xong  B: thoát");}
  else if(codeN<=CODEMAX){wrap(16,118,224,savedNow?CODEMSG1:CODEMSG0,C_K1,14,999);hint("Bấm A hoặc B để quay lại");}
  else hint(savedNow?"Đã lưu vào thẻ nhớ · A, B: quay lại":"Bấm A hoặc B để quay lại");
}
/* ------------------------------------------------------------ sổ tay: dân làng, chuyện kể, lễ Tết */
static int bookTab;
enum{NBT=6};static const u8 btx[NBT+1]={8,47,97,140,170,224,248};   /* 6 mục sổ tay: chỗ bắt đầu mỗi tab */
static int bookRows(void){return bookTab==0?NPPL:bookTab==1?NPPL*5+12+NHERB+NTALE:bookTab==2?NFEST:bookTab==3?ND:bookTab==5?NFISH:NSK+1;}
static void bookOpen(int r){
  if(bookTab==1&&r>=NPPL*5+12+NHERB){int k=r-NPPL*5-12-NHERB;if(S.tale[k]>=2)dialog(tale[k].book,tale[k].intro,BOOK);else sfx(SFX_BAD);}
  else if(bookTab==1&&r>=NPPL*5+12){int h=r-NPPL*5-12;if(S.hseen>>h&1)dialog(pan[P_NGAICUU+h].n,herbd[h].t,BOOK);else sfx(SFX_BAD);}
  else if(bookTab==1&&r>=NPPL*5){int k=r-NPPL*5;if(S.bamem>>k&1)dialog("Nhớ bà",bamem[k].text,BOOK);else sfx(SFX_BAD);}
  else if(bookTab==1){int i=r/5,k=r%5;if(k<S.fl[i])dialog(ppl[i].name,ppl[i].st[k].text,BOOK);else sfx(SFX_BAD);}
  else if(bookTab==2){if(S.fseen>>r&1)dialog(fest[r].n,fest[r].t,BOOK);else sfx(SFX_BAD);}
  else if(bookTab==3){if(dknown(r))dialog(dish[r].n,dish[r].desc,BOOK);else sfx(SFX_BAD);}
  else if(bookTab==5){if(S.fcaught>>r&1)dialog(fishd[r].n,fishd[r].t,BOOK);else sfx(SFX_BAD);}
  else if(r<NSK){int l=sklv(r);sbeg();for(int k=0;k<5;k++){if(k)sadd(k==3?"|":"\n");sadd(k<l?"✓ ":"· ");sadd("Cấp ");snum(k+1);sadd(": ");sadd(skPerk[r][k]);if(k==2&&0)sadd("");}dialog(skName[r],sb,BOOK);}
  else{sbeg();sadd("Đang ở: ");sadd(houseName[S.hlv]);sadd(".");for(int k=1;k<=S.hlv;k++){sadd(k==1?"|":"\n");sadd("✓ ");sadd(hPerk[k]);}
    if(S.hlv<3){sadd("|Lên ");addlow(houseName[S.hlv+1]);sadd(": ");snum(hMoney[S.hlv]);sadd("đ và ");snum(hRice[S.hlv]);sadd(" thóc nuôi thợ, ");snum(hTre[S.hlv]);sadd(" cây tre. Nhờ bác Thiết ở xóm làng.|Được thêm: ");sadd(hPerk[S.hlv+1]);sadd(", sức tối đa thêm 10.");}
    dialog("Nhà của cháu",sb,BOOK);}}
static void book(void){int n=bookRows();
  if(rep&K_DOWN)sel=(sel+1)%n,sfx(SFX_MOVE);if(rep&K_UP)sel=(sel+n-1)%n,sfx(SFX_MOVE);
  if(down&(K_L|K_R|K_LEFT|K_RIGHT)){bookTab=(bookTab+(down&(K_L|K_LEFT)?NBT-1:1))%NBT;sel=0;top_=0;sfx(SFX_MOVE);}
  if(down&K_A)bookOpen(sel);if(down&(K_B|K_Y))mode=PLAY;
  if(down&K_TOUCH&&bookTab==4&&ty>=32&&ty<152){int r=(ty-32)/24;if(r<=NSK){if(r==sel)bookOpen(r);else sel=r;}botDirty=1;return;}
  if(down&K_TOUCH){if(ty<28){int t=0;while(t<NBT-1&&tx>=btx[t+1])t++;if(t!=bookTab)bookTab=t,sel=0,top_=0;}
    else if(ty>=32&&ty<144){int r=top_+(ty-32)/16;if(r<n){if(r==sel)bookOpen(r);else sel=r,sfx(SFX_MOVE);}}
    else if(ty>=160&&tx>=200)mode=PLAY;}
  if(down|rep)botDirty=1;}
static void hearts5(int x,int y,int h){for(int k=0;k<5;k++)text(x+k*10,y,k<h?"♥":"♡",k<h?C_E2:C_A3);}
static void botBook(void){
  paper();{static const char*const tn[NBT]={"Người","Chuyện","Lễ Tết","Món","Kỹ năng","Cá"};for(int t=0;t<NBT;t++)tab(btx[t],btx[t+1]-btx[t]-1,tn[t],bookTab==t);}int n=bookRows();
  if(bookTab==4){static const s16 ic[NSK]={SP_I_HOE,SP_I_ROD,SP_Q_TRUNG,SP_F_COM};
    for(int r=0;r<=NSK;r++){int y=32+r*24;if(r==sel)fill(8,y,240,24,C_S3);
      if(r==NSK){spr(SP_I_HOUSE,9,y+3,0);text(30,y+1,houseName[S.hlv],C_K0);sbeg();if(S.hb){sadd("Thợ đang làm, còn ");snum(S.hb);sadd(" ngày");}else if(S.hlv<3){sadd("Lên cấp: ");snum(hMoney[S.hlv]);sadd("đ, ");snum(hRice[S.hlv]);sadd(" thóc");}else sadd("Nhà to đẹp nhất làng rồi!");text(30,y+12,sb,C_K2);continue;}
      int l=sklv(r);spr(ic[r],9,y+3,0);text(30,y+1,skName[r],C_K0);for(int k=0;k<5;k++)fill(110+k*9,y+4,7,7,k<l?C_Z1:C_L0);
      if(l<5){int a=S.xp[r]-skNeed[l],b=skNeed[l+1]-skNeed[l];fill(160,y+5,82,5,C_L0);fill(160,y+5,82*a/b,5,C_V1);}else text(160,y+1,"cấp cao nhất",C_V0);
      text(30,y+12,l<5?skPerk[r][l]:skPerk[r][4],l<5?C_K2:C_V0);}
    hint(sel<NSK?"A: xem lợi từng cấp · B: đóng":"A: xem nhà các cấp · B: đóng");return;}
  if(sel<top_)top_=sel;if(sel>=top_+7)top_=sel-6;if(top_>n-7)top_=n>7?n-7:0;
  for(int k=0;k<7&&top_+k<n;k++){int r=top_+k,y=32+k*16;if(r==sel)fill(8,y,240,16,C_S3);
    if(bookTab==0){int met=S.fr[r]||S.fl[r];text(12,y+1,met?ppl[r].name:"(chưa gặp)",met?C_K0:C_A3);hearts5(150,y+1,hearts(r));}
    else if(bookTab==1&&r>=NPPL*5+12+NHERB){int k=r-NPPL*5-12-NHERB,ok=S.tale[k]>=2;text(12,y+1,"Sách",C_E1);text(46,y+1,ok?tale[k].book:"· · ·",ok?C_K0:C_A3);}
    else if(bookTab==1&&r>=NPPL*5+12){int h=r-NPPL*5-12,ok=S.hseen>>h&1;text(12,y+1,"Thuốc",C_V0);text(50,y+1,ok?pan[P_NGAICUU+h].n:"· · ·",ok?C_K0:C_A3);}
    else if(bookTab==1&&r>=NPPL*5){int k=r-NPPL*5,ok=S.bamem>>k&1;text(12,y+1,"Bà",C_U1);text(32,y+1,ok?bamem[k].title:"· · ·",ok?C_K0:C_A3);}
    else if(bookTab==1){int i=r/5,j=r%5,ok=j<S.fl[i];sbeg();snum(j+1);sadd("♥ ");text(12,y+1,sb,C_E2);text(32,y+1,ok?ppl[i].st[j].title:"· · ·",ok?C_K0:C_A3);}
    else if(bookTab==5){int ok=S.fcaught>>r&1;if(ok)spr(fishd[r].icon,9,y,0);text(30,y+1,ok?fishd[r].n:"· · ·",ok?C_K0:C_A3);sbeg();if(S.item[RO+r]){sadd("có ");snum(S.item[RO+r]);}textr(244,y+1,sb,C_K2);}
    else if(bookTab==3){int ok=dknown(r);if(ok)spr(SP_F_COM+r,9,y,0);text(30,y+1,ok?dish[r].n:"· · ·",ok?C_K0:C_A3);if(ok){sbeg();sadd("có ");snum(S.dsh[r]);textr(244,y+1,sb,C_K2);}}
    else{int ok=S.fseen>>r&1;text(12,y+1,fest[r].n,S.fcung>>r&1?C_V0:ok?C_K0:C_A3);sbeg();if(fest[r].d==15)sadd("rằm");else{sadd("ngày ");snum(fest[r].d);}sadd(" tháng ");sadd(mon[fest[r].m]);textr(244,y+1,sb,ok?C_K2:C_A3);}}
  if(top_+7<n)text(120,143,"▼",C_E1);
  sbeg();
  if(bookTab==0){int i=sel;if(S.fr[i]||S.fl[i]){sadd("Ở: ");sadd(ppl[i].where);textc(128,159,sb,C_K1);sbeg();
      if(hearts(i)>=2){sadd("Thích: ");int c=0;for(int t=0;t<NI;t++)if(ppl[i].mlove>>t&1){if(c++)sadd(", ");sadd(itlow[t]);}}else sadd("Thân hơn sẽ biết người này thích gì");hint(sb);}
    else hint("Đi khắp các khu để gặp dân làng");}
  else if(bookTab==1&&sel>=NPPL*5+12+NHERB){int k=sel-NPPL*5-12-NHERB;if(S.tale[k]>=2)hint("Truyện xưa · A: đọc giới thiệu sách");else{sbeg();sadd("Nhân vật truyện ra mặt vào tháng ");addlow(mon[tale[k].s/10+1]);textc(128,159,sb,C_K1);hint("Giúp nhân vật trong truyện để mở trang này");}}
  else if(bookTab==1&&sel>=NPPL*5+12){hint(S.hseen>>(sel-NPPL*5-12)&1?"Thuốc nam · A: đọc lại":"Hái cây thuốc trên đồi núi để biết");}
  else if(bookTab==1&&sel>=NPPL*5){hint(S.bamem>>(sel-NPPL*5)&1?"Nhớ bà · A: đọc lại":"Thắp hương cho bà ngày mồng một, ngày rằm");}
  else if(bookTab==1){int i=sel/5;sadd(ppl[i].name);sadd(sel%5<S.fl[i]?" kể · A: đọc lại":" · thân thêm để nghe");hint(sb);}
  else if(bookTab==2){int c=0;sadd(S.fcung>>sel&1?"✓ Đã cúng: ":"Cúng: ");for(int d=0;d<ND;d++)if(festDish[sel]>>d&1){int n=sl;if(c)sadd(", ");addlow(dish[d].n);if(textw(sb)>222){sb[n]=0;sl=n;sadd("...");break;}c++;}textc(128,159,sb,S.fcung>>sel&1?C_V0:C_K1);hint(S.fseen>>sel&1?"A: đọc lại · B: đóng":"Ngày lễ này chưa đến");}
  else if(bookTab==5){int c=0;for(int k=0;k<NFISH;k++)c+=S.fcaught>>k&1;sadd("Đã câu được ");snum(c);sadd("/");snum(NFISH);sadd(" loại. Câu ở: ");sadd(fishd[sel].where_);if(textw(sb)>236){sbeg();sadd("Câu ở: ");sadd(fishd[sel].where_);}textc(128,159,sb,C_K1);hint(S.fcaught>>sel&1?"A: đọc chuyện con cá · B: đóng":"Chưa câu được loại cá này");}
  else{if(dknown(sel)){ingline(sel,152);hint("A: đọc chuyện món ăn · B: đóng");}else{sadd(ppl[dish[sel].who].name);sadd(" dạy khi thân ");snum(dish[sel].heart);sadd(" tim");hint(sb);}}
}
static void menu(const char*const*it,int n,const char*head){paper();textc(128,16,head,C_E0);
  for(int i=0;i<n;i++){int y=(n>4?38:44)+i*(n>4?25:28);fill(48,y,160,22,C_K1);fill(49,y+1,158,20,i==sel?C_S3:C_L3);textc(128,y+4,it[i],i==sel?C_E0:C_K1);}hint("Chọn bằng phím hoặc chạm màn hình");}
static int menuIn(int n){int r=-1;if(rep&K_DOWN)sel=(sel+1)%n,sfx(SFX_MOVE);if(rep&K_UP)sel=(sel+n-1)%n,sfx(SFX_MOVE);if(down&K_A)r=sel;
  {int y0=n>4?38:44,st=n>4?25:28;if(down&K_TOUCH&&tx>=48&&tx<208&&ty>=y0&&(ty-y0)%st<22&&(ty-y0)/st<n)r=sel=(ty-y0)/st;}if(down|rep)botDirty=1;return r;}
static void botHelp(void){paper();textc(128,9,"Cách chơi",C_E0);
  static const char*const h[10]={"Phím mũi tên: đi · Giữ B: chạy","A: dùng đồ, nói chuyện, thu hoạch","L, R hoặc chạm: đổi dụng cụ, hạt giống","X: túi đồ, ăn để hồi sức","Đứng trước ai, mở túi để biếu quà","Y: sổ tay: dân làng, chuyện, lễ, món ăn","Chạm bản đồ: tự đi. Ra mép: khu khác","Cuốc, gieo, rồi tưới mỗi ngày (trừ lúa)","Chợ phiên: ngày 3, 8, 18, 23, 28","Trong nhà: giường để ngủ, bếp nấu ăn"};
  for(int i=0;i<10;i++)text(14,25+i*14,h[i],i&1?C_K1:C_K0);hint("Bấm A để đóng");}

/* ------------------------------------------------------------ màn tạo nhân vật: bạn gái hay bạn trai, tên, thú cưng */
static int ncRow,nameW,ncY;
static void openNew(void){S.girl=1;S.pet=0;for(int i=0;i<16;i++)S.nm[i/8][i%8]=0;mode=NEWC;ncRow=0;botDirty=1;}
static void startNew(void);
static void newc(void){
  if(rep&K_DOWN)ncRow=(ncRow+1)%5,sfx(SFX_MOVE);if(rep&K_UP)ncRow=(ncRow+4)%5,sfx(SFX_MOVE);
  if(down&(K_LEFT|K_RIGHT)){if(ncRow==0)S.girl^=1;if(ncRow==2)S.pet^=1;sfx(SFX_MOVE);}
  int act=down&K_A?ncRow:-1,opt=-1;
  if(down&K_TOUCH&&ty>=28&&ty<160){int r=(ty-28)/26;if(r<5){ncRow=r;act=r;opt=tx>=169;}}
  if(act==0)S.girl=opt<0?!S.girl:!opt;else if(act==2)S.pet=opt<0?!S.pet:opt;else if(act==1||act==3){nameW=act/2;mode=NAMEK;sel=0;}else if(act==4){startNew();return;}
  if(act>=0)sfx(SFX_MOVE);
  if(down&K_START){startNew();return;}if(down&K_B){mode=TITLE;sel=0;}
  if(down|rep)botDirty=1;}
static void opt(int x,const char*t,int on){fill(x,0+ncY,70,20,C_K1);fill(x+1,ncY+1,68,18,on?C_E1:C_L3);textc(x+35,ncY+3,t,on?C_Z1:C_K1);}
static void botNew(void){paper();textc(128,8,"Nhân vật của cháu",C_E0);
  static const char*const lb[4]={"Bạn là","Tên","Thú cưng","Tên thú cưng"};
  for(int r=0;r<5;r++){ncY=28+r*26;if(r==ncRow)fill(6,ncY-2,244,24,C_S3);
    if(r<4)text(12,ncY+3,lb[r],C_K0);
    if(r==0){opt(96,"Bạn gái",S.girl);opt(172,"Bạn trai",!S.girl);}
    if(r==2){opt(96,"Chó",!S.pet);opt(172,"Mèo",S.pet);}
    if(r==1||r==3){fill(96,ncY,146,20,C_K1);fill(97,ncY+1,144,18,C_L3);text(103,ncY+3,nameOf(r/2),nmLen(r/2)?C_K0:C_A3);}
    if(r==4){fill(68,ncY,120,22,C_K1);fill(69,ncY+1,118,20,r==ncRow?C_E1:C_S2);textc(128,ncY+4,"Bắt đầu chơi",r==ncRow?C_Z1:C_K0);}}
  hint("A: chọn · START: bắt đầu · B: quay lại");}
/* bàn phím tên: 29 chữ cái và dấu cách, 5 dấu thanh, xóa, xong */
enum{NK_TONE=NLET,NK_DEL=NLET+5,NK_OK=NLET+6,NKEY=NLET+7};
static void typeKey(int k){u8*n=S.nm[nameW];int l=nmLen(nameW);
  if(k<NLET){if(l>=NAMEMAX||(k==NLET-1&&(!l||(n[l-1]&31)==NLET))){sfx(SFX_BAD);return;}n[l]=k+1;}
  else if(k<NK_DEL){int t=k-NK_TONE+1;for(int i=l-1;i>=0&&(n[i]&31)!=NLET;i--)if(VI[(n[i]&31)-1]>=0){n[i]=(n[i]&31)|((n[i]>>5)==t?0:t<<5);sfx(SFX_MOVE);return;}sfx(SFX_BAD);return;}
  else if(k==NK_DEL){if(l)n[l-1]=0;}
  else{while(l&&(n[l-1]&31)==NLET)n[--l]=0;mode=NEWC;}
  sfx(SFX_MOVE);}
static void namek(void){
  if(rep&K_RIGHT)sel=(sel+1)%NKEY;if(rep&K_LEFT)sel=(sel+NKEY-1)%NKEY;if(rep&K_DOWN)sel=sel+8<NKEY?sel+8:sel%8;if(rep&K_UP)sel=sel>=8?sel-8:(sel+32<NKEY?sel+32:sel+24);
  if(rep&K_A)typeKey(sel);if(down&K_Y)typeKey(NK_DEL);if(down&(K_START|K_B))typeKey(NK_OK);
  if(down&K_TOUCH&&ty>=48&&ty<148&&tx>=10&&tx<250){int c=(tx-10)/30,k=(ty-48)/20*8+c;if(k>=NK_DEL)k=k>=NK_DEL+4?-1:k>=NK_DEL+2?NK_OK:NK_DEL;if(k>=0&&k<NKEY){sel=k;typeKey(k);}}
  if(down|rep)botDirty=1;}
static void botNameK(void){paper();textc(128,8,nameW?"Tên thú cưng":"Tên của cháu",C_E0);
  fill(48,24,160,20,C_K1);fill(49,25,158,18,C_L3);int x=nmLen(nameW)?text(56,27,nameOf(nameW),C_K0):56;if(frame&16)fill(x+1,39,7,2,C_E1);
  static const char*const tn[5]={"à","á","ả","ã","ạ"};
  for(int k=0;k<NKEY;k++){int x=10+k%8*30,y=48+k/8*20,on=k==sel,w=k>=NK_DEL?57:27;if(k==NK_OK)x=10+(NK_DEL%8)*30+60;
    fill(x,y,w,18,C_K2);fill(x+1,y+1,w-2,16,on?C_S3:k>=NK_TONE?C_S1:C_L3);
    if(k==NLET-1){int c=on?C_E0:C_K0;fill(x+7,y+11,w-14,2,c);fill(x+7,y+7,2,4,c);fill(x+w-9,y+7,2,4,c);}else textc(x+w/2,y+2,k<NLET-1?VBU[k]:k<NK_DEL?tn[k-NK_TONE]:k==NK_DEL?"Xóa":"Xong",on?C_E0:C_K0);}
  textc(128,150,"Gõ dấu: bấm M, Ư, C rồi bấm ạ ra Mực",C_K2);hint("A: gõ · Y: xóa · START: xong");}
static void sprBig(int id,int x,int y,int k,int fl){const Spr*sp=&sprs[id];
  for(int j=0;j<sp->h*k;j++)for(int i=0;i<sp->w*k;i++){u8 c=gfx_bin[sp->off+(j/k)*sp->w+(fl?sp->w-1-i/k:i/k)];int X=x+i,Y=y+j;if(c&&X>=0&&X<256&&Y>=0&&Y<192)fbTop[Y*256+X]=c;}}
static void topNew(void){fb=fbTop;fill(36,104,184,84,C_K1);fill(37,105,182,82,C_L2);
  sprBig(S.girl?SP_HEROF_D0:SP_HERO_D0,60,112,2,0);sprBig(S.pet?SP_CAT0+(frame>>4&1):SP_DOG0+(frame>>3&1),132,128,2,1);
  textc(76,170,nameOf(0),C_E0);textc(170,170,nameOf(1),C_E0);fb=fbBot;}

/* ------------------------------------------------------------ vòng chính */
static int hint0; static int entryBack;
void game_init(u32 seed){rs=seed|1;mode=TITLE;S.day=0;setday();sel=0;botDirty=1;askNew=0;hasSave=readSave()>=12;codeN=0;}
static void startNew(void){savedNow=0;u8 g=S.girl,pt=S.pet,nm[2][8];for(int i=0;i<16;i++)nm[i/8][i%8]=S.nm[i/8][i%8];newgame();S.girl=g;S.pet=pt;for(int i=0;i<16;i++)S.nm[i/8][i%8]=nm[i/8][i%8];morning();mode=PLAY;toastT=0;
  sbeg();sadd(nameOf(0));sadd(" yêu quý của bà, căn nhà tranh nhỏ ven đê bà để lại cho cháu, có mảnh vườn, thửa ruộng và cái ao.|Đầu xuân về làng nhé. Nhớ ra đình chào bác Trưởng thôn!");dialog("Lá thư của bà",sb,PLAY);}
void game_frame(u32 h,int x,int y){
  static int rt; frame++;down=h&~held;rep=down;if(h&&h==held){if(++rt>12&&!(rt&3))rep=h&(K_UP|K_DOWN|K_LEFT|K_RIGHT|K_A);}else rt=0;held=h;tx=x;ty=y;rnd();
  if(aGuard){aGuard--;down&=~K_A;rep&=~K_A;}  /* vừa đóng lời thoại: bấm A dư thì không mua nhầm, không nói lại từ đầu */
  tintAmt=0;tintRGB=-1;tintDim=0;fadeAmt=0;int m0=mode;
  switch(mode){
  case TITLE:{int r=menuIn(hasSave?4:3);if(rep&(K_UP|K_DOWN)&&askNew){askNew=0;botDirty=1;}
    if(hasSave&&r==0){if(readSave()&&loadcode()){mode=PLAY;savedNow=1;sfx(SFX_WIN);say_("Chào mừng về làng! Game tự lưu mỗi sáng.");}else{hasSave=0;sel=0;sfx(SFX_BAD);}r=-1;}else if(hasSave&&r>0)r--;
    if(r==0&&hasSave&&!askNew){askNew=1;sfx(SFX_BAD);botDirty=1;}else if(r==0){askNew=0;openNew();}else if(r==1){mode=ENTRY;codeN=0;sel=0;codeMsg=0;}else if(r==2){mode=HELP;hint0=1;}break;}
  case PLAY:play();break;
  case DLG:moving=0;if(dlgPos<dlgLen){dlgPos+=1+(held&K_A?1:0);if((down&(K_A|K_B|K_TOUCH))&&dlgPos>4)dlgPos=dlgLen;}else if(down&(K_A|K_B|K_TOUCH)){if(*dlgRest){dlgPage();sfx(SFX_MOVE);}else if(dlgThen){const char*t=dlgThen;dlgThen=0;dialog(dlgThenName,t,dlgNext);}else{mode=dlgNext;top_=0;aGuard=AGUARD;}}break;
  case SHOP:shop();break; case BAG:bag();break; case FISH:fishing();break;
  case NIGHT:nightT++;if(nightT==40){S.energy=nightKind&&S.hlv<1?60:emax();nextday();if(nightKind)say_("Thức khuya quá nên còn uể oải.");}if(nightT>=64)mode=PLAY;break;
  case PAUSE:{int r=menuIn(5);if(rep&(K_UP|K_DOWN)&&askQuit){askQuit=0;botDirty=1;}if(r>=0&&r<4)askQuit=0;if(r==0||down&(K_B|K_START))mode=PLAY,askQuit=0;else if(r==1)openBook();else if(r==2){mkcode();savedNow=plat_save(code,codeN);if(savedNow)hasSave=1;mode=CODE;}else if(r==3)musicOn^=1;else if(r==4&&!askQuit){askQuit=1;sfx(SFX_BAD);botDirty=1;}else if(r==4){askQuit=0;mode=TITLE;sel=0;S.day=0;setday();}break;}
  case BOOK:book();break;
  case COOK:cook();break;
  case NEWC:newc();break;
  case NAMEK:namek();break;
  case CODE:if(down&(K_A|K_B|K_TOUCH))mode=PLAY;break;
  case HELP:if(down&(K_A|K_B|K_SELECT|K_TOUCH)){mode=hint0?TITLE:PLAY;hint0=0;sel=0;}break;
  case TRANS:trans();break;
  case ENTRY:{int add=0;if(rep&K_RIGHT)sel=(sel+1)&31;if(rep&K_LEFT)sel=(sel+31)&31;if(rep&K_DOWN)sel=(sel+8)&31;if(rep&K_UP)sel=(sel+24)&31;if(down&K_A)add=1;
    if(down&K_TOUCH&&ty>=112&&ty<168&&tx>=10&&tx<250){sel=(ty-112)/14*8+(tx-10)/30;add=1;}
    if(add&&codeN<CODEMAX){code[codeN++]=AL[sel];code[codeN]=0;codeMsg=0;sfx(SFX_MOVE);}if(down&K_Y&&codeN){codeN--;codeMsg=0;}
    if(down&K_START){if(loadcode()){mode=PLAY;sfx(SFX_WIN);}else{codeMsg="Mã chưa đúng, kiểm tra lại nhé";sfx(SFX_BAD);}}if(down&K_B){mode=TITLE;sel=0;}if(down|rep)botDirty=1;break;}
  }
  if(mode!=m0)botDirty=1;
  /* màu nước lấp lánh */
  if((frame&7)==0){int k=frame>>3&3;for(int i=0;i<4;i++)palNow[C_Y0+i]=pals[seas][C_Y0+((i+k)&3)];}
  int title=mode==TITLE||mode==ENTRY||(mode==HELP&&hint0)||mode==NEWC||mode==NAMEK;
  musicSong=title?0:tmin>=1110||tmin<300?1:market()||festToday()>=0?2:0;
  if(title){static int last=-1;(void)last;cpy(fbTop,gfx_bin+sprs[SP_TITLE].off,256*192);if(mode==NEWC||mode==NAMEK)topNew();}
  else{
    world();hudTop();if(mode==FISH)drawFish();if(mode==DLG)drawDlg();
    /* nhuộm theo giờ, tính từng khung hình (không theo bước 10 phút) nên trời tối dần đều.
       tintAmt 0..64. Chiều tà 17:00-19:00: cam nhạt rồi chuyển dần sang xanh đêm, tối dần */
    {int tm=tmin*12+ttick*10*12/120,ml=rain?0:moonLv(),nc=ml>=3?C_U1:C_U0,na=32-(ml>=3?4:ml/2*4);
     int rc=wx==2?C_A3:C_U1,ra=rain&&zone!=Z_INSIDE?(wx==3?20:wx==2?8:12):0;
     if(tm<420*12){tintColor=C_T6;tintAmt=(420*12-tm)*4/(15*12);}
     else if(tm>=1140*12){tintColor=nc;tintAmt=na+(tm-1140*12)*8/1200;if(tintAmt>na+8)tintAmt=na+8;}
     else if(tm>=1020*12){int t=tm-1020*12,w=t*t/1440,c0=ra?rc:C_T5;   /* t 0..1440 */
       tintColor=w<720?c0:nc;tintAmt=ra+(na-ra)*t/1440;
       u16 a=palNow[c0],b=palNow[nc];int r=((a&31)*(1440-w)+(b&31)*w)/1440,g=((a>>5&31)*(1440-w)+(b>>5&31)*w)/1440,bl=((a>>10&31)*(1440-w)+(b>>10&31)*w)/1440;
       tintRGB=r|g<<5|bl<<10;tintDim=t<720?t*6/720:(1440-t)*6/720;}
     else if(ra){tintColor=rc;tintAmt=ra;}}
    if(wx==4&&tmin<540&&zone!=Z_INSIDE){tintColor=C_L2;tintRGB=-1;tintDim=0;tintAmt=(540-tmin)*4/30+4;if(tintAmt>(mode==DLG?12:24))tintAmt=mode==DLG?12:24;}   /* sương chỉ ngoài trời; đang đọc chữ thì sương nhạt đi cho rõ chữ */
    if(flashT){flashT--;tintColor=C_Z0;tintRGB=-1;tintDim=0;tintAmt=flashT>3?36:16;}
    if(mode==TRANS)fadeAmt=transT<10?transT*16/10:(20-transT)*16/10;
    if(mode==NIGHT){fadeAmt=nightT<30?nightT*16/30:nightT<46?16:(64-nightT)*16/18;if(fadeAmt>16)fadeAmt=16;}
  }
  {u16 k=tintRGB>=0?tintRGB:palNow[tintColor];int a=tintAmt,m=64-a-tintDim,kc[3]={(k&31)*a,(k>>5&31)*a,(k>>10&31)*a};   /* nhuộm màn trên: chiều tà, đêm, mưa; ánh đèn, ánh trăng giữ sáng */
   for(int i=0;i<256;i++){u16 p=palNow[i];if(!a||(i>=C_Q0&&i<=C_Q3&&tintColor!=C_Z0)){palTop[i]=p;continue;}
     int r=((p&31)*m+kc[0])>>6,g=((p>>5&31)*m+kc[1])>>6,b=((p>>10&31)*m+kc[2])>>6;palTop[i]=r|g<<5|b<<10;}}
  if((frame&7)==0&&(mode==PLAY||mode==FISH))botDirty=1;
  if(botDirty){
    static const char*const t[4]={"Chơi tiếp","Chơi mới","Nhập mã lưu","Cách chơi"};
    const char*const p[5]={"Chơi tiếp","Sổ tay","Lấy mã lưu",musicOn?"Nhạc: bật":"Nhạc: tắt","Về màn tiêu đề"};
    if(mode==TITLE)menu(t+!hasSave,3+hasSave,askNew?"Bấm lần nữa: chơi mới, xóa bài cũ":"Trò chơi nông trại làng quê Bắc Bộ");else if(mode==PAUSE)menu(p,5,askQuit?QUITMSG:savedNow?"Tạm dừng · đã lưu vào thẻ nhớ":"Tạm dừng");else if(mode==BOOK)botBook();else if(mode==COOK)botCook();else if(mode==NEWC)botNew();else if(mode==NAMEK)botNameK();else if(mode==SHOP)botShop();else if(mode==BAG)botBag();else if(mode==CODE)botCode(0);else if(mode==ENTRY)botCode(1);else if(mode==HELP)botHelp();else botPlay();
  }
}
#ifdef HOST
#include "test.h"
#endif
