/* Trường Mây: tự chơi thử trên PC từ đầu tới hết truyện (chương 1, đời sống ở trường, chương 2-5). Ảnh chụp ở build/tan/shots */
#pragma once
/* thẻ nhớ giả */
static char hostSav[400];static int hostSavN,hostSaves;
int plat_save(const char*s,int n){assert(n<400);memcpy(hostSav,s,n);hostSavN=n;hostSaves++;return 1;}
int plat_load(char*s,int max){int n=hostSavN<max?hostSavN:max;memcpy(s,hostSav,n);s[n]=0;return n;}
static void shot(const char*n){char f[99];sprintf(f,"build/tan/shots/%s.ppm",n);FILE*o=fopen(f,"wb");fprintf(o,"P6 256 384 255\n");
  for(int i=0;i<256*384;i++){int t=i<256*192;int c=t?fbTop[i]:fbBot[i-256*192];int p=t?palTop[c]:palNow[c];int q[3]={p&31,p>>5&31,p>>10&31};
    for(int j=0;j<3;j++){int v=q[j];if(t)v=v*(16-fadeAmt)/16;fputc(v<<3|v>>2,o);}}fclose(o);}
/* đo độ dài: số khung đã chạy (đi lại, làm việc) và số tiếng đã hiện ra để đọc (lời thoại, câu hỏi, tấm bìa).
   Bé 9 tuổi đọc khoảng 100 tiếng mỗi phút, mỗi trang thêm 1 giây bấm nút: đây là giả định, không phải số đo */
static long rdWords,rdPages;static const char*rdLast;static const void*rdQuiz;static int rdEnd;
static int nword(const char*t){int n=0,in=0;for(;*t;t++){if(*t==' '||*t=='|'||*t=='\n')in=0;else if(!in)in=1,n++;}return n;}
static void rdTick(void){
  if(mode==DLG){if(dlgRest!=rdLast){rdLast=dlgRest;rdWords+=nword(dlgBuf);rdPages++;
      {u8*f0=fb;fb=fbTop;int l=wrap(0,0,224,dlgBuf,0,14,0);fb=f0;if(l>4){printf("trang loi qua dai (%d dong): %s\n",l,dlgBuf);assert(0);}}}}else rdLast=0;   /* trang nào hiện ra cũng phải vừa khung 4 dòng */
  if(mode==QUIZ){if(quizCur!=rdQuiz){rdQuiz=quizCur;rdWords+=nword(quizCur->q)+nword(quizCur->a[0])+nword(quizCur->a[1])+nword(quizCur->a[2]);rdPages++;}}else rdQuiz=0;
  if(mode==END){if(!rdEnd){rdEnd=1;rdWords+=nword(cardA)+nword(cardB)+nword(cardC);rdPages++;}}else rdEnd=0;}
static double paceMin(void){return frame/30./60+rdWords/100.+rdPages/60.;}
static void pace(const char*what){printf("  do dai toi %-14s: di lai %3.0f phut + doc %3.0f phut (%ld tieng, %ld trang) = %4.0f phut\n",what,frame/30./60,rdWords/100.+rdPages/60.,rdWords,rdPages,paceMin());}
static void F(u32 k,int n){while(n--){game_frame(k,0,0);rdTick();}}
static void P(u32 k){F(k,1);F(0,1);}
static void touch(int x,int y){game_frame(K_TOUCH,x,y);rdTick();F(0,1);}
/* mọi trang lời thoại phải vừa khung 4 dòng */
static int pages;
static void fits(const char*t,int w,int n){static char a[1700],b[400];int k=0;for(;*t;t++){if(*t=='@'){strcpy(a+k,"Phượng");k+=strlen("Phượng");}else a[k++]=*t;}a[k]=0;
  for(const char*s=a;*s;){int i=0;while(*s&&*s!='|')b[i++]=*s++;b[i]=0;if(*s)s++;fb=fbTop;int l=wrap(0,0,w,b,0,14,0);if(l>n){printf("qua dai (%d dong): %s\n",l,b);assert(0);}pages++;}}
static void skip(void){assert(mode==DLG);for(int i=0;i<900&&mode==DLG;i++)P(K_A);assert(mode!=DLG);F(0,8);}
static void face(int d){dir=d;F(0,1);}
static void go(int cx,int cy){int x,y;mmxy(cx,cy,&x,&y);touch(x,y);int n=0;while(autoN&&n++<900)F(0,1);while(mode==TRANS)F(0,1);}
/* đi sang khu z rồi tới ô (cx,cy): tìm lối qua các khu như người chơi đi bộ */
static void travel(int z,int cx,int cy){
  for(int hop=0;hop<8&&zone!=z;hop++){int prev[NZONE],wi[NZONE],qq[NZONE],a=0,b=0;for(int i=0;i<NZONE;i++)prev[i]=-1;prev[zone]=zone;qq[b++]=zone;
    while(a<b){int u=qq[a++];for(int i=0;i<zones[u].nwarp;i++){int v=zones[u].warp[i].to;if(prev[v]<0){prev[v]=u;wi[v]=i;qq[b++]=v;}}}
    assert(prev[z]>=0);int v=z;while(prev[v]!=zone)v=prev[v];const Warp*w=&Z->warp[wi[v]];
    int z0=zone;for(int t=0;t<3&&zone==z0&&mode==PLAY;t++){go(w->x0,w->y0);for(int n=0;n<40&&zone==z0&&mode==PLAY;n++)F(0,1);}
    if(zone==z0){printf("khong sang duoc khu %d tu khu %d, dung o %d,%d mode %d\n",v,zone,px>>4,(py-2)>>4,mode);assert(0);}}
  go(cx,cy);}
static void at(int z,int cx,int cy,int d){travel(z,cx,cy);if((px>>4)!=cx||((py-2)>>4)!=cy){printf("khong toi duoc o %d,%d khu %d; dang o %d,%d khu %d\n",cx,cy,z,px>>4,(py-2)>>4,zone);assert(0);}face(d);}
/* học bài hôm nay với đúng thầy cô: trả lời câu hỏi (ok=0 thì cố ý chọn sai), vẽ bùa, hoặc khuấy nồi */
static int near(int i);static void drawRune(void);
static void doLesson(int ok){int sj=sjToday(),l0=S.les[sj],p0=S.pts;assert(lessonOpen());assert(near(sjNpc[sj]));P(K_A);assert(mode==DLG&&dlgName==npcName[sjNpc[sj]]);
  for(int i=0;i<900&&mode==DLG;i++)P(K_A);
  if(mode==QUIZ){assert(sj==SJ_THAO||sj==SJ_THU||sj==SJ_SU);int a=ok?quizCur->ok:(quizCur->ok+1)%3;F(0,8);for(int k=0;k<a;k++)P(K_DOWN);assert(sel==a);P(K_A);}
  else if(mode==RUNE){assert(sj==SJ_BUA);int n=runeMode==2?1:2;for(int k=0;k<n;k++){assert(mode==RUNE);drawRune();}}
  else if(mode==STIR){assert(sj==SJ_BAO);int n=0;while(mode==STIR&&n++<4000){int x=stirX();if(stirHit<3&&x>=stirZone+4&&x<stirZone+stirW()-4)P(K_A);else F(0,1);}}
  else assert(0);
  assert(mode==DLG);for(int i=0;i<900&&mode==DLG;i++)P(K_A);F(0,8);assert(mode==PLAY&&!lessonOpen()&&S.pts>p0&&(S.les[sj]==l0+1||l0==sjN[sj]||lesRev));}
static int near(int i){static const s8 ox[4]={0,-1,1,0},oy[4]={1,0,0,-1},fd[4]={1,3,2,0};
  for(int t=0;t<4;t++){int x=(npc[i].x>>4)+ox[t],y=((npc[i].y-2)>>4)+oy[t];travel(npc[i].z,x,y);if((px>>4)!=x||((py-2)>>4)!=y)continue;face(fd[t]);if(facing()==i)return 1;}
  printf("khong toi duoc nguoi %d\n",i);return 0;}
static void talkTo(int i){assert(near(i));P(K_A);assert(mode==DLG&&dlgName==npcName[i]);}
/* tới đứng cạnh chỗ lạ k rồi bấm A */
static void see(int k){const Find*f=&finds[k];static const s8 ox[4]={0,-1,1,0},oy[4]={1,0,0,-1},fd[4]={1,3,2,0};
  for(int yy=f->y0;yy<=f->y1;yy++)for(int xx=f->x0;xx<=f->x1;xx++)for(int t=0;t<4;t++){int x=xx+ox[t],y=yy+oy[t];if(x<0||y<0||x>=zones[f->z].w||y>=zones[f->z].h||zones[f->z].sol[y*zones[f->z].w+x])continue;
    travel(f->z,x,y);if((px>>4)!=x||((py-2)>>4)!=y)continue;face(fd[t]);if(facing()>=0)continue;P(K_A);if(mode==DLG&&dlgName==f->name){assert(S.seen>>k&1);return;}if(mode==DLG)skip();}
  printf("khong xem duoc cho la %d (%s)\n",k,f->name);assert(0);}
static void sleep_(void){at(Z_PHONG,13,5,1);P(K_A);assert(mode==ASK);P(K_A);assert(mode==NIGHT);F(0,70);if(mode==DLG)skip();assert(mode==PLAY&&zone==Z_PHONG);}
static void spell(int k){for(int t=0;t<NSP&&cur!=k;t++)P(K_R);assert(cur==k);P(K_X);F(0,30);}
/* ---- phần thêm */
static const Node*mark_(int k){for(int i=0;i<NMARK;i++)if(marks[i].k==k)return &marks[i];printf("khong co dau phep %d\n",k);assert(0);return 0;}
static void chatEnd(void){for(int i=0;i<900&&mode!=PLAY;i++){if(mode==DLG)P(K_A);else P(K_B);}F(0,8);if(mode!=PLAY){printf("chatEnd: mode %d khu %d ngay %d tmin %d nang luong %d\n",mode,zone,S.played,tmin,S.energy);assert(0);}}
static void chat(int i){assert(near(i));P(K_A);assert(mode==DLG);chatEnd();}
static void grow(int crop,int k,int n);
static void buy(int k){travel(Z_CHO,12,11);for(int t=0;t<5&&mode!=SHOP;t++){near(N_MAN);P(K_A);for(int i=0;i<900&&mode==DLG;i++)P(K_A);if(mode==GIFT){P(K_B);F(0,8);}}assert(mode==SHOP);int j=0;while(j<shopN&&shopL[j]!=k)j++;assert(j<shopN);for(int t=0;t<j;t++)P(K_DOWN);int n=*itp(k);P(K_A);
  if(*itp(k)<=n){printf("khong mua duoc mon %d, con %d dong\n",k,S.money);assert(0);}P(K_B);F(0,8);if(mode!=PLAY)chatEnd();}
static void brew_(int k){at(Z_PHONG,3,8,2);P(K_A);assert(mode==BREW);for(int t=0;t<k;t++)P(K_DOWN);P(K_A);assert(mode==STIR);int n=0;while(mode==STIR&&n++<4000){int x=stirX();if(stirHit<3&&x>=stirZone+4&&x<stirZone+stirW()-4)P(K_A);else F(0,1);}assert(mode==PLAY);}
/* kiếm cho đủ n món k như người chơi: mua ở chợ, trồng rồi hái, hoặc nấu ở nồi đất */
static void getIt(int k,int n){
  if(*itp(k)>=n)return;
  if(k==I_COM){buy(k);return;}
  if(k==I_LASAO||k==I_HOADEN){int crop=k==I_HOADEN,sd=cropSeed[crop];if(!nplanted()&&!*itp(sd))buy(sd);if(nplanted()&&S.p[0].st!=crop+1&&!nripe()){/* luống đang trồng cây khác: chờ hái xong */}
    grow(crop,k,n);return;}
  if(k==I_TRA){getIt(I_LASAO,2);brew_(0);return;}
  if(k==I_CAO){getIt(I_HOADEN,2);getIt(I_LASAO,1);brew_(1);return;}
  assert(0);}
/* học bài hôm nay; thứ Bùa chú thì học phép mới (bài 2..7 dạy phép 6..11) */
static void lessonToday(void){
  if(lessonOpen()){int sj=sjToday(),k=S.les[SJ_BUA];if(sj==SJ_BUA&&k<7){assert(near(N_VAN));P(K_A);F(0,30);if(k==1)shot("116_lop_dom_dom");skip();assert(mode==RUNE&&runeK==5+k&&runeMode==1);F(0,3);
         {static char nm[40];sprintf(nm,"12%d_bua_%d",k-1,5+k);shot(nm);}drawRune();drawRune();assert(mode==DLG&&hasSp(5+k)&&cur==5+k);skip();F(0,3);if(k==1)shot("117_thanh_phep_moi");}
       else doLesson(1);}
}
/* ---- chương 2-5 */
static const u32 dkey[4]={K_DOWN,K_UP,K_LEFT,K_RIGHT};
static void card_(const char*name){assert(mode==END);F(0,50);if(name)shot(name);P(K_A);F(0,8);assert(mode==PLAY&&toastT);}
/* đẩy tảng đá ở ô (x,y) đi n ô theo hướng d */
static void shove(int x,int y,int d,int n){int i=cstone(x,y);if(i<0){printf("khong co da o %d,%d\n",x,y);assert(0);}at(zone,x-DX[d],y-DY[d],d);int gx=x+DX[d]*n,gy=y+DY[d]*n,t=0;
  while(cs[i].on&&(cs[i].x!=gx||cs[i].y!=gy)&&t++<2500)F(dkey[d],1);if(t>=2500){printf("khong day duoc da %d,%d huong %d\n",x,y,d);assert(0);}F(0,3);}
static CObj*nodeAt(int x,int y){CObj*o=cnode(x,y);if(!o){printf("khong co do vat o %d,%d khu %d\n",x,y,zone);assert(0);}return o;}
/* đứng ở (sx,sy) quay hướng d, dùng phép k lên đồ vật ở (x,y): phải có tác dụng */
static void zap(int sx,int sy,int d,int k,int x,int y){CObj*o=nodeAt(x,y);assert(!cbit(o));at(zone,sx,sy,d);spell(k);if(!cbit(o)){printf("phep %d khong co tac dung o %d,%d\n",k,x,y);assert(0);}if(mode==DLG)skip();}
/* phép sai thì chỉ được nhắc, không có tác dụng */
static void zapWrong(int sx,int sy,int d,int k,int x,int y){CObj*o=nodeAt(x,y);at(zone,sx,sy,d);spell(k);assert(!cbit(o)&&mode==PLAY&&toastT);}
/* ra khỏi hang qua ô (wx,wy): anh Khải đợi sẵn ở cửa */
static void leaveCave(int wx,int wy,int toZ){int z0=zone,x,y,n=0;mmxy(wx,wy,&x,&y);touch(x,y);while(zone==z0&&n++<1500)F(0,1);while(mode==TRANS)F(0,1);assert(zone==toZ);}
static void learn(int k){talkTo(N_VAN);skip();assert(mode==RUNE&&runeK==k&&runeMode==3);F(0,3);drawRune();assert(mode==RUNE&&runeRound==1);drawRune();assert(mode==DLG&&(S.spells>>k&1)&&S.cq==CQ_CAVE&&cur==k);skip();}
static void callChapter(int c,const char*name){assert(chReady());talkTo(N_TUNG);assert(mode==DLG&&S.ch==c);skip();
  assert(mode==END&&S.cq==(c==5?CQ_CAVE:CQ_RUNE)&&S.day%120==chDay[c-2]&&zone==Z_PHONG&&tmin==360&&S.energy==EMAX);card_(name);}
/* trồng cho tới khi có n món k: gọi mầm gieo cả luống, mỗi ngày tưới, sưởi nắng, đắp gốc; chín thì gọi gió hái */
static void grow(int crop,int k,int n){int d=0;
  while(*itp(k)<n){assert(d++<12);at(Z_NHA,G0X+1,G0Y+GH,1);
    if(nripe()){spell(2);continue;}
    if(!nplanted()){while(pickSeed()!=crop){int s0=seedSel;P(K_Y);assert(seedSel!=s0);}spell(3);assert(nplanted()>=1&&S.p[0].st==crop+1);}
    if(nwet()<nplanted())spell(0);assert(nwet()==nplanted());spell(1);
    if(S.spells&32){spell(5);assert(S.fl2&F2_MULCH);sleep_();assert(!(S.fl2&F2_MULCH));if(!nripe())assert(nwet()==nplanted());}else sleep_();}}
/* vẽ một lượt bùa bằng bút: đi dọc nét mẫu */
static void drawRune(void){int len=runeLen(runeK);for(int d=0;d<=len;d+=3){int x,y;runePt(runeK,d,&x,&y);game_frame(K_TOUCH,x+(d%7)-3,y+(d%5)-2);}F(0,45);}
int main(void){
  setvbuf(stdout,0,_IONBF,0);
  /* mọi lời thoại vừa khung 4 dòng (224 điểm), mô tả nhà vừa khung chọn nhà */
  {static const char*const all[]={T_BAY0,T_BAY1,T_BAY2,T_TUNG0,T_TUNG_FOUND,T_TUNG_REST,T_TUNG_ENROLL,T_TUNG_HOUSE,T_TUNG_STUDY,T_TUNG_END,T_TUNG_DONE,T_SIM0,T_SIM_REST,T_SIM_ENROLL,T_SIM_SAME,T_SIM_OTHER,T_SIM_CAVE,T_SIM_RAM,T_SIM_END,
     T_VAN_INTRO,T_VAN_MUA,T_VAN_WAIT,T_VAN_BUSY,T_VAN_INTRO2,T_VAN_NANG,T_VAN_DONE,T_SAM_HI,T_SAM_SEED,T_SAM_PLANT,T_SAM_GOOD,T_SAM_GROW,T_SAM_DONE,T_DOOR_HALL,T_CAVE_DARK,T_BIEN,T_CUADA,T_DOM_SEE,T_DOM_CALM,T_DOM_FRIEND,
     T_BIA_HANG,T_RUA_SLEEP,T_RUA_WAKE,T_RUA_AGAIN,T_BICHHOA,T_KHAI_MEET,T_KHAI_WAIT,T_KHAI_DONE,T_FAINT,T_LATE,T_DESK,T_CHEST,T_WINDOW,T_HOANH,T_SHELF};
   for(unsigned i=0;i<sizeof all/sizeof all[0];i++)fits(all[i],224,4);for(int k=0;k<NFIND-1;k++)fits(finds[k].text,224,4);
   for(int p=0;p<NPP;p++){for(int k=0;k<2;k++)fits(person[p].day[k],224,4);for(int k=0;k<NTALE;k++)fits(taleOf(p,k),224,4);}
   {static const char*const more[]={T_MO_HI,T_THU_HI,T_LOC_HI,T_BAY_CHO,T_FAINT_MO,T_GIO_INTRO,T_GIO_DONE,T_BUA_REV,T_BUA_REVDONE,T_THAO_INTRO,T_THAO_REV,T_BAO_REV,T_BAO_REVDONE,T_THU_REV,T_NGHE_GIFT};
    for(unsigned i=0;i<sizeof more/sizeof more[0];i++)fits(more[i],224,4);}
   for(int k=0;k<3;k++){fits(baoIntro[k],224,4);fits(baoDone[k],224,4);}for(int k=0;k<6;k++)fits(thuIntro[k],224,4);
   for(int k=0;k<10;k++)fits(suTale[k],224,4);
   for(int k=0;k<24;k++){const Quiz*q=k<8?&thaoQ[k]:k<14?&thuQ[k-8]:&suQ[k-14];fits(q->q,224,4);static char b[500];sprintf(b,"Chưa đúng rồi. %s",q->why);fits(b,224,4);
     for(int a=0;a<3;a++)if(textw(q->a[a])>208){printf("cau tra loi qua dai: %s\n",q->a[a]);assert(0);}}
   for(int k=0;k<8;k++)fits(thaoGift[k],224,4);for(int k=0;k<4;k++){assert(textw(brewIt[k])<=208);}
   for(int k=0;k<NIT;k++){assert(textw(item[k].name)<=84&&textw(item[k].desc)<=238);}
   for(int c=0;c<4;c++){fits(T_CALL[c],224,4);fits(T_CARD3[c],196,5);fits(T_TUNG_CHWAIT[c],224,4);fits(altAgain[c],224,4);for(int k=0;k<2;k++)if(*T_SIGN[c][k])fits(T_SIGN[c][k],224,4);
     assert(textw(T_CARD2[c])<=200);for(int k=0;k<4;k++){fb=fbBot;if(wrap(0,0,114,T_TODO[c][k],0,13,0)>4){printf("viec can lam qua dai: %s\n",T_TODO[c][k]);assert(0);}}}
   for(int c=0;c<3;c++){fits(T_VAN_CH[c],224,4);fits(T_VAN_CHDONE[c],224,4);fits(altWant[c],224,4);fits(altTalk[c],224,4);fits(T_KHAI_CH[c],224,4);fits(T_KHAI_CHWAIT[c],224,4);fits(T_TUNG_CHEND[c],224,4);fits(T_ENDTXT[c],196,4);}
   for(int e=0;e<5;e++){fits(elSee[e],224,4);fits(elCalm[e],224,4);fits(elFriend[e],224,4);fb=fbTop;assert(wrap(0,0,226,elWrong[e],0,14,0)<=2&&wrap(0,0,226,elBump[e],0,14,0)<=2);}
   {static const char*const m4[]={T_VAN_GIO,T_VAN_CHWAIT,T_SHUT_PHUONG,T_SHUT_LAN,T_SHUT_QUY,T_FOG_LAN,T_BIADINH,T_WELL_GO,T_WELL_WAIT,T_C_LAMP,T_C_DOORL,T_C_DOORP,T_C_PLATE,T_C_SEED,T_C_CRYSTAL,T_C_SLOT,T_C_SHOAL,T_C_STONE,T_C_RESET,
      T_TUNG_REST2,T_FIN_KHAI,T_FIN_SAO,T_FIN_LONG,T_FIN_KHAI2,T_FIN_LONG2,T_KHAI_FIN,T_KHAI_AFTER,T_TUNG_FIN,T_TUNG_AFTER};
    for(unsigned i=0;i<sizeof m4/sizeof m4[0];i++)fits(m4[i],224,4);fits(T_CARD_NOJUMP,196,5);fits(T_FINAL3,196,4);}
   for(int k=0;k<NSP;k++){assert(textw(spName[k])<=112);fb=fbTop;assert(wrap(0,0,226,spHint[k],0,14,0)<=1);}
   for(int k=0;k<4;k++)fits(houseDesc[k],116,8);fits(T_END3,196,4);printf("loi thoai: %d trang, deu vua khung\n",pages);}
  erHold=1;   /* phần chơi cũ: chưa nhận việc nhờ, để các con số kiểm tra giữ nguyên */
  game_init(1234);F(0,2);shot("01_tieu_de");assert(mode==TITLE&&!hasSave);
  P(K_DOWN);P(K_A);assert(mode==HELP);F(0,2);shot("02_cach_choi");P(K_A);F(0,8);assert(mode==TITLE);
  touch(128,50);assert(mode==NEWC&&S.girl);F(0,2);shot("03_ban_gai");P(K_DOWN);assert(!S.girl);P(K_UP);assert(S.girl);
  P(K_A);assert(mode==DLG&&zone==Z_BEN&&S.quest==Q_ARRIVE);F(0,60);shot("05_ong_bay");skip();assert(mode==PLAY);
  /* ---- ngày đầu: đi bằng phím lên sân trường, gặp thầy, tìm 10 chỗ lạ */
  {int n=0;while(zone==Z_BEN&&n++<400)F(K_UP,1);assert(zone==Z_SAN);while(mode==TRANS)F(0,1);F(0,5);}
  {int y0=py;F(K_UP,10);int a=y0-py;y0=py;F(K_UP|K_B,10);assert(y0-py>a);}   /* giữ B chạy nhanh hơn */
  at(Z_SAN,19,11,1);F(K_UP,30);assert(mode==DLG&&!strcmp(dlgName,"Giảng đường")&&zone==Z_SAN);F(0,30);shot("08_giang_duong_dong");skip();   /* chưa nhập học: cửa lớp đóng */
  talkTo(N_SIM);skip();talkTo(N_TUNG);assert(S.quest==Q_FIND);skip();F(0,3);shot("11_dau_phep");
  P(K_A);assert(mode==DLG);skip();
  for(int k=2;k<NFIND-1;k++){see(k);skip();}
  talkTo(N_HAC2);skip();see(0);skip();see(1);skip();talkTo(N_HAC);assert(S.seen>>F_HAC&1);skip();assert(nseen()==NFIND);talkTo(N_BAY);skip();
  /* chưa xong chương 1 thì ông Bảy chưa chở xuống chợ */
  at(Z_BEN,11,14,0);F(K_DOWN,24);assert(mode==DLG&&dlgName==npcName[N_BAY]&&zone==Z_BEN);skip();assert(mode==PLAY&&zone==Z_BEN);
  talkTo(N_TUNG);assert(S.quest==Q_REST&&S.pts==10);skip();
  /* hang chưa vào được khi chưa biết thắp đèn */
  at(Z_RUNG,20,5,1);F(0,3);shot("18_rung_truc");F(K_UP,40);assert(mode==DLG&&zone==Z_RUNG&&!strcmp(dlgName,"Hang Đom Đóm"));skip();
  at(Z_RUNG,20,9,3);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Biển gỗ"));skip();
  talkTo(N_SAM);skip();F(0,3);shot("19_xom_nha_san");
  /* về nhà sàn: bàn, hòm, cửa sổ, giường */
  at(Z_PHONG,4,5,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bàn học"));F(0,30);shot("20_gian_nha_san");skip();
  at(Z_PHONG,8,4,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Hòm gỗ"));skip();
  {int h=hostSaves;assert(h==2);sleep_();assert(S.day==1&&S.quest==Q_ENROLL&&hostSaves>h&&tmin==360);}F(0,3);shot("21_sang_hom_sau");
  /* ---- ngày 2: nhập học, chọn nhà, lớp Gọi mưa, gieo hạt, tưới */
  talkTo(N_TUNG);skip();assert(mode==HOUSE);F(0,2);shot("22_chon_nha_long");P(K_DOWN);P(K_DOWN);P(K_DOWN);F(0,2);shot("23_chon_nha_phuong");P(K_A);
  assert(mode==DLG&&S.house==3&&S.quest==Q_CLASS1&&heroSp()==SP_HS00_D0+7*9);F(0,40);shot("24_ao_hoc_tro");skip();
  talkTo(N_VAN);F(0,30);shot("25_lop_bua_chu");skip();assert(mode==RUNE&&runeK==0);F(0,3);shot("26_ve_bua_mua");
  /* vẽ lệch xa thì phải vẽ lại; giữ A thì cô cầm tay vẽ giúp */
  {int x,y;runePt(0,0,&x,&y);for(int i=0;i<5;i++)game_frame(K_TOUCH,x+i*3,y-i*3);assert(runeP>0);for(int i=0;i<12;i++)game_frame(K_TOUCH,20,170);assert(runeP==0&&runeFail==1);F(0,2);}
  {int len=runeLen(0),n=0;while(!runeDone&&n++<400)F(K_A,1);assert(runeDone&&n<len);F(0,45);assert(runeRound==1&&mode==RUNE);}
  {int len=runeLen(0);for(int d=0;d<=len/2;d+=3){int x,y;runePt(0,d,&x,&y);game_frame(K_TOUCH,x,y);}shot("27_ve_bua_lan_2");}runeP=0;trailN=0;
  drawRune();assert(mode==DLG&&(S.spells&1)&&S.quest==Q_SEED&&S.pts==20);F(0,40);shot("28_hoc_duoc_goi_mua");skip();
  at(Z_LOP,8,4+1,1);F(0,2);at(Z_LOP,8,3,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Hoành phi"));skip();
  at(Z_LOP,2,4,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Giá sách"));skip();
  at(Z_SAN,20,20,0);{int e=S.energy;P(K_X);F(0,6);shot("29_goi_mua");assert(S.energy==e&&toastT&&!strcmp(toast,T_MISS));F(0,30);}   /* gọi mưa ở chỗ trống: có câu báo, không mất sức */
  talkTo(N_VAN);skip();assert(mode==PLAY);
  talkTo(N_SAM);assert(S.quest==Q_PLANT&&S.seeds==8);skip();
  for(int x=G0X;x<G0X+GW;x++){at(Z_NHA,x,G0Y+GH,1);P(K_A);F(0,12);}assert(nplanted()==4&&S.seeds==4);
  talkTo(N_SAM);skip();assert(S.quest==Q_PLANT);
  /* chơi thử 29/12, lỗi 2: chạm bản đồ đúng chỗ thầy Sâm thì tới ô cạnh thầy (không đứng sau lưng), quay mặt vào thầy, bấm A là nói chuyện */
  {int sx=npc[N_SAM].x>>4,sy=(npc[N_SAM].y-2)>>4,e;static const s8 fx[3]={0,-6,6},fy[3]={5,0,0};
   for(int t=0;t<3;t++){travel(Z_NHA,sx+fx[t],sy+fy[t]);face(1);go(sx,sy);
     int cx=px>>4,cy=(py-2)>>4;if(iabs(cx-sx)+iabs(cy-sy)!=1||cy<sy||facing()!=N_SAM){printf("cham vao thay Sam: dung o %d,%d (thay o %d,%d), huong %d\n",cx,cy,sx,sy,dir);assert(0);}
     e=S.energy;P(K_A);assert(mode==DLG&&dlgName==npcName[N_SAM]&&S.energy==e);skip();}
   /* đứng sát mà quay lưng lại: A vẫn nói chuyện được, nhân vật tự quay mặt vào, không mất sức */
   {int d0=dir^1;face(d0);assert(facing()<0);e=S.energy;P(K_A);assert(mode==DLG&&dlgName==npcName[N_SAM]&&S.energy==e&&dir==(d0^1));skip();}
   /* chạm ngay ô đang đứng cạnh thầy, đang quay lưng: quay mặt vào thầy */
   {int d0=dir^1,x,y;face(d0);mmxy(sx,sy,&x,&y);touch(x,y);F(0,3);assert(!autoN&&facing()==N_SAM);}
   /* lỗi 1: bấm A ở chỗ trống thì không gọi phép, không mất sức */
   at(Z_SAN,20,20,0);e=S.energy;for(int k=0;k<5;k++){P(K_A);F(0,20);}assert(mode==PLAY&&S.energy==e&&!castT);}
  at(Z_NHA,G0X+1,G0Y+GH,1);P(K_A);F(0,8);shot("30_tuoi_vuon");F(0,30);assert(nwet()==4);   /* bấm A vào ô đã gieo: dùng phép đang chọn */
  talkTo(N_SAM);assert(S.quest==Q_CLASS2&&S.pts==25);skip();
  talkTo(N_VAN);skip();assert(mode==PLAY&&S.spells==1);   /* cùng ngày: chưa học phép mới */
  talkTo(N_SIM);skip();
  sleep_();assert(S.day==2&&S.p[4].age==1&&!S.p[4].wet);
  /* ---- ngày 3: lớp Gọi nắng, sưởi cây, vào hang */
  talkTo(N_VAN);skip();assert(mode==RUNE&&runeK==1);F(0,3);shot("31_ve_bua_nang");drawRune();assert(mode==RUNE&&runeRound==1);drawRune();
  assert(mode==DLG&&S.spells==3&&S.quest==Q_GROW);skip();
  at(Z_NHA,G0X+1,G0Y+GH,1);spell(1);assert(S.p[4].age==1);   /* đất khô: sưởi chưa có tác dụng */
  spell(0);assert(nwet()==4);spell(1);assert(S.p[4].age==2&&S.p[4].sun);F(0,3);shot("32_suoi_nang");spell(1);assert(S.p[4].age==2);
  travel(Z_HANG,12,17);assert(zone==Z_HANG&&(S.flags&FL_CAVEIN));F(0,3);shot("33_hang_toi");
  {int a0;tint();a0=tintAmt;at(Z_HANG,12,12,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Cửa đá"));skip();
   at(Z_HANG,7,14,1);spell(0);assert(!S.lamps);spell(1);assert(S.lamps==1);at(Z_HANG,18,14,1);spell(1);at(Z_HANG,15,16,1);spell(1);assert(S.lamps==7);tint();assert(tintAmt<=a0-10);}
  F(0,3);shot("34_ba_den_sang");
  at(Z_HANG,12,12,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Đốm lửa"));F(0,30);shot("35_dom_lua");skip();
  spell(1);assert(!(S.flags&FL_DOM));
  {int e=S.energy;F(K_UP,60);assert(S.energy<e&&(py>>4)>=11);}   /* chạm vào Đốm thì nóng, mất sức */
  /* hết sức thì ngủ gục, sáng hôm sau tỉnh dậy ở nhà sàn */
  S.energy=10;{int n=0;while(mode==PLAY&&n++<200)F(K_UP,1);}assert(mode==NIGHT&&nightKind==2);F(0,70);assert(mode==DLG&&zone==Z_THUOC&&dlgName==npcName[N_MO]&&S.day==3&&S.energy==60);F(0,30);shot("36_ngu_guc");skip();
  /* ---- ngày 4 (Rằm tháng Giêng): hái cỏ sao, dỗ Đốm, đẩy đá, rùa đá */
  assert(ngay()==15&&S.p[4].age==3);
  for(int x=G0X;x<G0X+GW;x++){at(Z_NHA,x,G0Y+GH,1);if(x==G0X){F(0,3);shot("37_co_sao_chin");}P(K_A);F(0,12);}assert(S.leaf==4&&S.seeds==8&&S.quest==Q_CAVE);
  talkTo(N_SIM);skip();
  at(Z_HANG,12,12,1);assert(S.lamps==7);spell(0);assert(mode==DLG&&(S.flags&FL_DOM)&&!strcmp(dlgName,"Đốm"));F(0,30);shot("38_dom_diu");skip();
  at(Z_HANG,12,9,1);assert(da[0].on&&da[1].on);F(0,3);shot("39_phong_suoi");
  at(Z_HANG,12,3+4,1);   /* chưa kê đá: không qua suối được */
  {int x,y;mmxy(12,3,&x,&y);touch(x,y);int n=0;while(autoN&&n++<300)F(0,1);assert(((py-2)>>4)>=6);}
  /* kê lệch hàng: chưa qua được; chạm bia thì đá về chỗ cũ */
  at(Z_HANG,9,8,1);{int n=0;while(da[0].on&&n++<200)F(K_UP,1);}assert(!da[0].on&&(S.br&1<<8)&&!bridged());
  at(Z_HANG,16,9,1);{int n=0;while(da[1].on&&n++<300)F(K_UP,1);}assert(!da[1].on&&!bridged());
  at(Z_HANG,8,9,2);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bia đá"));skip();assert(da[0].on&&da[1].on&&!S.br);
  /* kê thẳng hàng: đẩy tảng thứ nhất xuống suối, đẩy tảng thứ hai sang cùng cột rồi đẩy lên */
  at(Z_HANG,9,8,1);{int n=0;while(da[0].on&&n++<200)F(K_UP,1);}assert(S.br==1<<8);
  at(Z_HANG,17,8,2);{int n=0;while(da[1].x>9&&n++<700)F(K_LEFT,1);}assert(da[1].x==9&&da[1].y==8);
  at(Z_HANG,9,9,1);{int n=0;while(!bridged()&&n++<400)F(K_UP,1);}assert(bridged());F(0,3);shot("40_ke_da");
  at(Z_HANG,12,3,1);F(0,3);shot("41_rua_da");P(K_A);assert(mode==DLG&&S.quest==Q_REPORT&&S.leaf==1&&!strcmp(dlgName,"Rùa Con"));F(0,30);shot("42_rua_con");skip();
  at(Z_HANG,11,2,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bích họa"));skip();
  /* ra khỏi hang: anh Khải đợi ở cửa */
  {int x,y;mmxy(12,19,&x,&y);touch(x,y);int n=0;while(zone==Z_HANG&&n++<900)F(0,1);while(mode==TRANS)F(0,1);}
  assert(zone==Z_RUNG&&mode==DLG&&dlgName==npcName[N_KHAI]&&(S.flags&FL_KHAI));F(0,30);shot("43_anh_khai");skip();
  talkTo(N_KHAI);skip();
  talkTo(N_TUNG);assert(S.quest==Q_DONE);skip();assert(mode==END);F(0,50);shot("44_het_chuong_1");P(K_A);F(0,8);assert(mode==PLAY);
  /* dòng "Việc cần làm" nào cũng vừa 4 dòng ở màn dưới */
  {int q=S.quest,d1=S.d1;for(int k=Q_ARRIVE;k<=Q_DONE;k++)for(int v=0;v<2;v++){S.quest=k;S.d1=v?S.day:0;fb=fbBot;if(wrap(0,0,114,todo(),0,13,0)>4){printf("viec can lam qua dai: %s\n",todo());assert(0);}}S.quest=q;S.d1=d1;}
  printf("chuong 1 xong: ngay %d, nha %s %d diem, luu %d lan\n",S.day+1,houseName[S.house],S.pts,hostSaves);pace("het chuong 1");
  /* ---- đời sống ở trường: hôm nay (ngày thứ 4) là lớp Linh thú */
  assert(S.money==30&&toastT&&sjToday()==SJ_THU&&lessonOpen());
  {const char*t=todo();fb=fbBot;assert(wrap(0,0,114,t,0,13,0)<=4);}
  doLesson(1);assert(S.pet&&npc[N_NGHE].z==Z_NHA&&S.les[SJ_THU]==1);
  assert(near(N_NGHE));F(0,3);shot("50_nghe_con");P(K_A);assert(mode==DLG&&dlgName==npcName[N_NGHE]&&S.bond==1);skip();
  P(K_A);assert(mode==DLG&&S.bond==3&&S.leaf==0);skip();P(K_A);skip();assert(S.bond==3);
  talkTo(N_LOC);skip();assert(mode==PLAY);   /* học rồi: chỉ chào */
  {const char*t=todo();fb=fbBot;assert(wrap(0,0,114,t,0,13,0)<=4);for(int k=0;k<NSP;k++){if(k<3&&textw(spHint[k])>160)printf("hint %d: %d\n",k,textw(spHint[k]));assert(k>=3||textw(spHint[k])<=160);}}
  P(K_START);assert(mode==BOOK);F(0,2);shot("51_tui_do");
  /* chơi thử 29/12, lỗi 4: năm nhãn trang nằm gọn trong khung giấy, chữ không chạm mép nhãn; chạm nhãn nào mở trang ấy */
  {assert(tabX(0)>=6&&tabX(NBOOK)-2<=250);   /* điểm ảnh cuối của nhãn k là tabX(k+1)-2 */
   for(int k=0;k<NBOOK;k++){int w=tabX(k+1)-1-tabX(k);if(w<textw(bookTab[k])+8){printf("nhan so tay %d chat: rong %d, chu %d\n",k,w,textw(bookTab[k]));assert(0);}}
   for(int k=NBOOK-1;k>=0;k--){touch(tabX(k)+2,12);assert(bookPage==k);touch(tabX(k+1)-3,12);assert(bookPage==k);}F(0,2);}
P(K_R);F(0,2);shot("52_ban_be");P(K_R);F(0,2);shot("53_mon_hoc");P(K_R);assert(bookPage==3);F(0,2);shot("53b_phep");P(K_R);F(0,2);shot("54_bon_nha");P(K_R);assert(bookPage==0);P(K_B);F(0,8);assert(mode==PLAY);
  /* chợ chân núi: mua bánh cốm, bán lá */
  S.leaf=5;travel(Z_CHO,12,11);assert(zone==Z_CHO);F(0,3);shot("55_cho_chan_nui");
  talkTo(N_MAN);skip();assert(mode==SHOP&&shopN==2);F(0,2);P(K_DOWN);P(K_A);assert(S.money==10&&S.it[I_COM-2]==1);P(K_A);assert(S.money==10);F(0,2);shot("56_mua");
  P(K_RIGHT);assert(shopTab==1&&shopN==1);P(K_A);assert(S.money==22&&S.leaf==4);F(0,2);shot("57_ban");touch(160,16);F(0,8);assert(mode==PLAY);
  /* tặng quà: bánh cốm là món bạn Sim thích nhất; đủ một tim thì bạn kể chuyện chú Cuội */
  {int h=S.heart[2];talkTo(N_SIM);for(int i=0;i<900&&mode==DLG;i++)P(K_A);assert(mode==GIFT&&giftN==1);F(0,8);shot("58_tang_qua");P(K_A);assert(mode==DLG&&S.heart[2]>=h+6&&!S.it[I_COM-2]);skip();
   assert(hearts(2)>=1&&!S.told[2]);talkTo(N_SIM);F(0,30);shot("59_chuyen_chu_cuoi");skip();assert(S.told[2]==1);talkTo(N_SIM);skip();assert(mode==PLAY&&S.told[2]==1);}
  /* 14 ngày đi học: đủ 5 môn, phép Gọi gió, trồng hoa đèn, nấu cao, nghê con tha ngọc về */
  {int ngoc=0;
   for(int d=0;d<14;d++){sleep_();assert(!S.talked&&!S.gifted);
     int sj=sjToday(),first=S.les[sj]<(sj==SJ_BUA?1:sjN[sj]);
     if(sj==SJ_BUA&&first){assert(near(N_VAN));P(K_A);F(0,30);shot("60_lop_goi_gio");skip();assert(mode==RUNE&&runeK==2&&runeMode==1);F(0,3);shot("61_bua_goi_gio");drawRune();drawRune();assert(mode==DLG&&S.spells==7);skip();assert(!lessonOpen());}
     else if(sj==SJ_SU&&S.les[sj]==0){assert(near(N_THU));P(K_A);F(0,30);shot("62_su_tich");for(int i=0;i<900&&mode==DLG;i++)P(K_A);assert(mode==QUIZ);F(0,8);shot("63_cau_hoi");
       P(K_DOWN);P(K_A);assert(mode==DLG&&S.les[SJ_SU]==1);F(0,30);shot("64_tra_loi_sai");skip();}   /* trả lời sai vẫn xong bài, ít điểm hơn */
     else if(sj==SJ_BAO&&S.les[sj]==0){assert(near(N_MO));P(K_A);skip();assert(mode==STIR);F(0,20);shot("65_khuay_noi");
       {int n=0;while(mode==STIR&&n++<4000){int x=stirX();if(stirHit<3&&x>=stirZone+4&&x<stirZone+stirW()-4)P(K_A);else F(0,1);}}assert(mode==DLG&&S.recipes==1&&S.it[I_TRA-2]==1);skip();}
     else doLesson(1);
     /* vườn: gieo hoa đèn khi có hạt, tưới mỗi sáng, có gió thì hái cả luống */
     if(S.it[I_HATDEN-2]&&!nplanted()){at(Z_NHA,G0X,G0Y+GH,1);P(K_Y);assert(seedSel==1);for(int x=G0X;x<G0X+3;x++){at(Z_NHA,x,G0Y+GH,1);P(K_A);F(0,12);}assert(nplanted()==3&&S.p[4].st==2);}
     if(nplanted()){at(Z_NHA,G0X+1,G0Y+GH,1);if(nripe()){assert(S.spells&4);F(0,3);shot("66_hoa_den_chin");spell(2);assert(!nripe()&&S.it[I_HOADEN-2]>=3);}else spell(0);}
     if(S.pet){assert(near(N_NGHE));if(S.petf&PF_GIFT){P(K_A);skip();ngoc++;}P(K_A);skip();}
     if((S.recipes&2)&&S.it[I_HOADEN-2]>=2&&S.leaf){at(Z_PHONG,3,8,2);P(K_A);assert(mode==BREW);F(0,2);shot("67_noi_dat");P(K_DOWN);P(K_A);assert(mode==STIR&&stirHome);
       {int n=0;while(mode==STIR&&n++<4000){int x=stirX();if(stirHit<3&&x>=stirZone+4&&x<stirZone+stirW()-4)P(K_A);else F(0,1);}}assert(mode==PLAY&&S.it[I_CAO-2]>=1);
       S.energy=20;P(K_START);assert(mode==BOOK);{int k=0;while(bookL[bookSel]!=I_CAO&&k++<12)P(K_DOWN);}P(K_A);assert(S.energy==90);P(K_B);F(0,8);}}
   assert(S.spells==7&&S.recipes==7&&S.les[SJ_THAO]==3&&S.les[SJ_SU]==3&&S.les[SJ_THU]==3&&ngoc>=1&&S.it[I_NGOC-2]>=1);
   printf("doi song: ngay %d, %d diem, %d dong, tim Sim %d, ngoc %d\n",S.day+1,S.pts,S.money,hearts(2),ngoc);pace("14 ngay di hoc");}
  at(Z_RUNG,12,12,0);{tint();int a=tintAmt;spell(2);assert(fogOff);tint();assert(tintAmt<a||!a);}
  travel(Z_TVIEN,8,6);F(0,3);shot("68_thu_vien");travel(Z_THUOC,8,7);F(0,3);shot("69_phong_thuoc");
  at(Z_HANG,12,3,1);P(K_A);skip();
  /* thức khuya quá thì được đưa về nhà */
  travel(Z_SAN,20,20);tmin=1250;ttick=TICK-2;F(0,5);assert(toastT);shot("45_dem_ram");tmin=1370;ttick=TICK-2;F(0,5);assert(mode==NIGHT&&nightKind==1);F(0,70);assert(mode==DLG&&zone==Z_PHONG);skip();
  /* ---- tắt máy, mở lại: Chơi tiếp */
  {int d=S.day,p=S.pts,l=S.leaf,m=S.money,h=S.heart[2];game_init(99);assert(hasSave&&mode==TITLE);F(0,2);shot("46_choi_tiep");P(K_A);assert(mode==PLAY&&zone==Z_PHONG&&S.day==d&&S.pts==p&&S.leaf==l&&S.quest==Q_DONE&&S.house==3&&bridged()&&S.money==m&&S.heart[2]==h&&S.pet&&npc[N_NGHE].z==Z_NHA);
   hostSav[10]^=1;game_init(99);assert(!hasSave);hostSav[10]^=1;game_init(99);assert(hasSave);P(K_A);assert(mode==PLAY);}
  /* mã lưu TM1 của bản chương 1 vẫn nạp được: phần mới để trống */
  {static const char H[]="0123456789ABCDEF";char keep[400];int kn=hostSavN;memcpy(keep,hostSav,400);u8 ck=0x5a;const u8*q=(const u8*)&S;int n=0;hostSav[n++]='T';hostSav[n++]='M';hostSav[n++]='1';
   for(int i=0;i<OLDSZ;i++){hostSav[n++]=H[q[i]>>4];hostSav[n++]=H[q[i]&15];ck=ck*31+q[i];}hostSav[n++]=H[ck>>4];hostSav[n++]=H[ck&15];hostSavN=n;
   int p=S.pts;game_init(5);assert(hasSave);P(K_A);assert(mode==PLAY&&S.pts==p&&S.quest==Q_DONE&&!S.money&&!S.pet&&!S.les[0]&&npc[N_NGHE].z==255);
   memcpy(hostSav,keep,400);hostSavN=kn;game_init(99);P(K_A);assert(mode==PLAY&&S.pet);}
  /* ================= chương 2: mùa hạ, hang Phượng trên đỉnh núi ================= */
  {int pl=S.played;
  /* chưa xong chương trước thì các hang còn đóng; đỉnh núi thì lên được */
  at(Z_DINH,12,5,1);F(0,3);shot("70_dinh_nui");F(K_UP,40);assert(mode==DLG&&zone==Z_DINH&&!strcmp(dlgName,"Hang Phượng"));skip();
  at(Z_DINH,10,10,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bia đá đỉnh núi"));skip();
  at(Z_SAN,32,13,1);P(K_A);assert(mode==DLG&&zone==Z_SAN);skip();assert(mode==PLAY&&zone==Z_SAN);   /* giếng mây: chưa xuống được */
  {const char*t=todo();assert(t==T_TODO[0][0]);}
  callChapter(2,"71_chuong_2");assert(month()==4&&ngay()==1&&season()==1&&S.played==pl&&palNow[C_G2]==pals[1][C_G2]&&!strcmp(seasonName[season()],"Mùa hạ"));
  at(Z_DINH,12,5,1);F(K_UP,40);assert(mode==DLG&&zone==Z_DINH);skip();   /* chưa học phép của chương: hang vẫn đóng */
  talkTo(N_VAN);F(0,30);shot("72_co_van_ngu_hanh");skip();assert(mode==RUNE&&runeK==3&&runeMode==3);F(0,3);shot("73_bua_goi_mam");drawRune();drawRune();assert(mode==DLG&&(S.spells&8)&&S.cq==CQ_CAVE&&S.it[I_HATDEN-2]>=3);skip();
  F(0,3);shot("74_sau_o_phep");
  S.it[I_HOADEN-2]=0;grow(1,I_HOADEN,2);
  travel(Z_HPHUONG,11,17);assert(zone==Z_HPHUONG&&cvi==0&&nco==12);F(0,3);shot("75_hang_phuong");
  at(zone,12,16,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Biển gỗ"));skip();
  at(zone,7,15,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Cửa đá"));skip();
  zapWrong(7,16,2,0,6,16);zap(7,16,2,1,6,16);zap(16,16,3,1,17,16);assert(cbit(nodeAt(7,14)));   /* hai đèn sáng: cửa mở */
  at(zone,7,14,1);P(K_A);assert(mode==DLG&&dlgName==elName[1]);F(0,30);shot("76_tinh_linh_lua");skip();
  zapWrong(7,14,1,1,7,13);{int e=S.energy;F(K_UP,30);assert(S.energy==e-15&&toastT);}   /* chạm tinh linh đang nghịch thì mất sức */
  zap(7,14,1,0,7,13);
  at(zone,10,11,3);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Hạt mầm"));skip();
  /* chơi thử 29/12, lỗi 3: đứng lệch một ô so với hạt mầm mà gọi mầm: có câu báo, không mất sức, hạt mầm chưa mọc; A ở đó cũng không gọi phép */
  {int ok=0;for(int t=0;t<2&&!ok;t++){int y=t?12:10;travel(zone,10,y);if((px>>4)==10&&((py-2)>>4)==y)ok=1;}assert(ok);face(3);
   int e=S.energy;toastT=0;spell(3);assert(mode==PLAY&&S.energy==e&&toastT&&!strcmp(toast,T_MISS)&&!cbit(nodeAt(11,11)));
   toastT=0;P(K_A);F(0,20);assert(mode==PLAY&&S.energy==e&&!castT);}
  {int x,y;mmxy(15,11,&x,&y);touch(x,y);int n=0;while(autoN&&n++<400)F(0,1);assert(!((px>>4)>=13&&((py-2)>>4)>=10&&((py-2)>>4)<=12));}   /* chưa có cầu: không qua khe được */
  zapWrong(10,11,3,2,11,11);zap(10,11,3,3,11,11);at(zone,12,11,3);F(0,3);shot("77_cau_day_leo");
  zap(16,10,1,1,16,9);
  /* đẩy đá: đẩy lệch thì chạm bia cho đá về chỗ cũ; đè lên bệ đá thì cửa mở */
  shove(14,7,1,1);assert(cstone(14,6)>=0);at(zone,17,7,3);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bia đá"));skip();assert(cstone(14,7)>=0&&cstone(14,6)<0);
  at(zone,11,6,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Cửa đá"));skip();
  shove(14,7,2,8);shove(6,7,1,1);assert(cbit(nodeAt(11,5))&&cstone(6,6)>=0);F(0,3);shot("78_be_da");
  /* chưa có lễ vật thì tượng chỉ nhắc; có 2 hoa đèn thì nhận dấu ấn Lửa */
  {int h=S.it[I_HOADEN-2];S.it[I_HOADEN-2]=1;at(zone,11,3,1);P(K_A);assert(mode==DLG&&dlgName==altName[0]&&S.cq==CQ_CAVE);skip();S.it[I_HOADEN-2]=h;
   {int sv=hostSaves;P(K_A);assert(mode==DLG&&S.cq==CQ_REPORT&&S.it[I_HOADEN-2]==h-2&&nseal()==1);F(0,30);shot("79_tuong_phuong");skip();F(0,2);assert(hostSaves==sv+1);}   /* nhận dấu ấn xong là lưu ngay */P(K_A);assert(mode==DLG);skip();assert(S.it[I_HOADEN-2]==h-2);}
  leaveCave(11,19,Z_DINH);assert(mode==DLG&&dlgName==npcName[N_KHAI]&&(S.fl2&1));F(0,30);shot("80_anh_khai_dinh_nui");skip();
  talkTo(N_KHAI);skip();assert(mode==PLAY);
  {int m=S.money,p=S.pts;talkTo(N_TUNG);skip();assert(mode==END&&S.ch==3&&S.cq==CQ_CALL&&S.money==m+30&&S.pts==p+20);card_("81_het_chuong_2");pace("het chuong 2");}
  assert(!chReady()&&npc[N_KHAI].z==Z_SAN);
  /* tắt máy giữa chừng: hang đã qua vẫn nhớ */
  {int cv=S.cv[0];game_init(7);assert(hasSave);P(K_A);assert(mode==PLAY&&S.cv[0]==cv&&S.ch==3&&(S.spells&8)&&season()==1&&palNow[C_G2]==pals[1][C_G2]);}
  travel(Z_HPHUONG,11,17);assert(cbit(nodeAt(11,5))&&cbit(nodeAt(7,13))&&cstone(14,7)>=0);at(zone,11,3,1);P(K_A);assert(mode==DLG);skip();
  /* gọi mầm ở vườn hết hạt thì nhắc; rung chuông chưa học */
  sleep_();assert(!chReady());sleep_();assert(chReady());}
  /* ================= chương 3: mùa thu, hang Lân trong rừng trúc ================= */
  {callChapter(3,"82_chuong_3");assert(month()==7&&season()==2);
  learn(4);
  /* rung chuông ở xóm nhà sàn: nghê con chạy lại */
  {int b=S.bond;travel(Z_NHA,20,12);spell(4);assert(S.bond==b+1&&(S.petf&PF_PET));spell(4);assert(S.bond==b+1);}
  S.it[I_COM-2]=0;if(S.money<40)S.money=40;travel(Z_CHO,12,11);talkTo(N_MAN);skip();assert(mode==SHOP&&shopN==4);P(K_DOWN);P(K_DOWN);P(K_DOWN);P(K_A);P(K_A);assert(S.it[I_COM-2]==2);P(K_B);F(0,8);
  /* sương che lối: phải gọi gió */
  at(Z_RUNG,12,5,1);F(K_UP,40);assert(mode==DLG&&zone==Z_RUNG&&!strcmp(dlgName,"Hang Lân"));F(0,30);shot("83_suong_che_hang_lan");skip();
  at(Z_RUNG,12,6,1);spell(2);assert(fogOff);travel(Z_HLAN,11,16);assert(zone==Z_HLAN&&cvi==1);F(0,3);shot("84_hang_lan");
  at(zone,5,14,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Đá pha lê"));skip();zapWrong(5,14,1,1,5,13);zap(5,14,1,4,5,13);
  /* đẩy lệch lên trên rồi chạm bia; sau đó đẩy xuống chỗ nước nông làm đá kê */
  at(zone,8,11,3);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Chỗ nước nông"));skip();
  shove(6,11,1,1);at(zone,5,12,2);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bia đá"));skip();assert(cstone(6,11)>=0);
  {int x,y;mmxy(12,11,&x,&y);touch(x,y);int n=0;while(autoN&&n++<400)F(0,1);assert(!((px>>4)>=10&&((py-2)>>4)>=10&&((py-2)>>4)<=12));}
  shove(6,11,3,3);assert(cbit(nodeAt(9,11))&&cstone(9,11)<0);at(zone,10,11,3);F(0,3);shot("85_da_ke");
  zapWrong(18,10,1,0,18,9);zap(18,10,1,3,18,9);
  shove(9,6,2,4);shove(5,6,1,1);assert(!cbit(nodeAt(11,4))&&toastT);shove(14,6,3,4);shove(18,6,1,1);assert(cbit(nodeAt(11,4)));F(0,3);shot("86_hai_be_da");
  at(zone,11,3,1);P(K_A);assert(mode==DLG&&S.cq==CQ_REPORT&&!S.it[I_COM-2]&&nseal()==2);F(0,30);shot("87_tuong_lan");skip();
  /* vào lại hang: tảng đá dành cho chỗ nước nông không hiện lại, đá kê vẫn còn */
  leaveCave(11,19,Z_RUNG);assert(mode==DLG&&dlgName==npcName[N_KHAI]);skip();
  spell(2);travel(Z_HLAN,11,16);assert(cstone(6,11)<0&&cstone(9,6)>=0&&cov[11*MAPW+9]==2);leaveCave(11,19,Z_RUNG);assert(mode==PLAY);
  talkTo(N_TUNG);skip();card_("88_het_chuong_3");pace("het chuong 3");sleep_();sleep_();}
  /* ================= chương 4: mùa đông, hang Quy sau thác Bạc ================= */
  {callChapter(4,"89_chuong_4");assert(month()==10&&season()==3);
  learn(5);assert(S.it[I_HATSAM-2]>=2);
  S.it[I_SAM-2]=0;grow(2,I_SAM,1);
  travel(Z_THAC,12,11);F(0,3);shot("90_thac_bac");
  travel(Z_HQUY,6,17);assert(zone==Z_HQUY&&cvi==2);F(0,3);shot("91_hang_quy");
  at(zone,9,16,3);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bãi cạn"));skip();
  zapWrong(9,16,3,0,10,16);zap(9,16,3,5,10,16);assert(cbit(nodeAt(11,16)));at(zone,12,16,3);F(0,3);shot("92_dap_dat");
  zapWrong(16,14,1,0,16,13);zap(16,14,1,5,16,13);
  zap(6,10,2,1,5,10);zap(17,10,3,1,18,10);assert(!cbit(nodeAt(11,8)));zap(9,12,3,1,11,12);assert(cbit(nodeAt(11,8)));F(0,3);shot("93_den_giua_nuoc");   /* đèn giữa nước: phép bay xa hai ô */
  zap(11,10,1,4,11,9);
  shove(9,6,3,3);shove(12,6,1,2);assert(cbit(nodeAt(12,4)));
  {int n=S.it[I_SAM-2];at(zone,11,3,1);P(K_A);assert(mode==DLG&&S.cq==CQ_REPORT&&S.it[I_SAM-2]==n-1&&nseal()==3);}F(0,30);shot("94_tuong_quy");skip();
  leaveCave(6,19,Z_THAC);assert(mode==DLG&&dlgName==npcName[N_KHAI]);skip();
  talkTo(N_TUNG);skip();card_("95_het_chuong_4");
  at(Z_SAN,32,13,1);P(K_A);assert(mode==DLG&&zone==Z_SAN&&!strcmp(dlgName,"Giếng mây"));skip();assert(mode==PLAY&&zone==Z_SAN);   /* đủ ba dấu ấn nhưng thầy chưa gọi */
  sleep_();sleep_();}
  /* ================= chương 5: tháng Chạp, hang Long dưới giếng mây ================= */
  {callChapter(5,"96_chuong_5");assert(month()==12&&ngay()==1&&npc[N_KHAI].z==Z_HLONG);
  at(Z_SAN,32,13,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Giếng mây"));F(0,30);shot("97_gieng_may");skip();while(mode==TRANS)F(0,1);assert(zone==Z_HLONG&&cvi==3);F(0,3);shot("98_hang_long");
  {int e=S.energy;
  zap(5,22,1,0,5,21);zap(18,18,1,1,18,17);zap(13,15,2,3,12,15);zap(5,14,1,4,5,13);zap(8,11,3,4,9,11);zap(13,11,3,5,14,11);zap(18,10,1,3,18,9);
  zap(6,7,2,1,5,7);zap(17,7,3,1,18,7);assert(cbit(nodeAt(11,5)));zap(11,7,1,5,11,6);assert(e-S.energy==10*CASTCOST);}   /* cả hang cần 10 lần dùng phép: đủ sức */
  at(zone,11,4,1);F(0,3);shot("99_ngoc_nuoc");
  at(zone,11,3,1);P(K_A);assert(mode==DLG&&dlgName==npcName[N_KHAI]);F(0,30);shot("100_anh_khai_va_ngoc");
  {int n=0,sao=0,rong=0;while(mode==DLG&&n++<900){if(!strcmp(dlgName,"Cây sáo trúc")&&!sao){sao=1;F(0,30);shot("101_tieng_sao");}if(!strcmp(dlgName,"Rồng")&&!rong){rong=1;F(0,30);shot("102_rong_thuc");}P(K_A);}assert(sao&&rong&&mode==PLAY);}
  assert(S.cq==CQ_REPORT&&nseal()==4);
  talkTo(N_KHAI);skip();at(zone,11,3,1);P(K_A);assert(mode==DLG&&dlgName==altName[3]);skip();
  leaveCave(11,25,Z_SAN);assert(mode==PLAY);
  {int p=S.pts;talkTo(N_TUNG);skip();assert(mode==END&&S.ch==6&&S.pts==p+50&&S.day%120==0&&month()==1&&zone==Z_PHONG&&cardFest);F(0,2);assert(musicSong==2);card_("103_het_truyen");F(0,3);shot("104_nam_moi");pace("het truyen");}
  /* hết truyện vẫn chơi tiếp: học bài, thăm hang cũ, lịch sang năm mới */
  assert(season()==0&&npc[N_KHAI].z==Z_SAN&&!chReady());{const char*t=todo();assert(t!=T_TODO[3][0]);}
  talkTo(N_TUNG);skip();talkTo(N_KHAI);skip();assert(mode==PLAY);
  at(Z_SAN,32,13,1);P(K_A);skip();while(mode==TRANS)F(0,1);assert(zone==Z_HLONG&&npc[N_KHAI].z!=Z_HLONG);leaveCave(11,25,Z_SAN);
  sleep_();assert(S.day%120==1&&lessonOpen());P(K_START);P(K_R);P(K_R);F(0,2);shot("105_so_tay_dau_an");P(K_R);F(0,2);shot("106_so_tay_phep");P(K_B);F(0,8);
  /* sổ tay, trang Bạn bè: nghe lại truyện đã kể; người chưa kể truyện nào thì được nhắc */
  {int p=0;while(p<NPP&&!S.told[p])p++;assert(p<NPP);P(K_START);P(K_R);for(int k=0;k<p;k++)P(K_DOWN);assert(bookPage==1&&bookP==p);F(0,2);shot("107_so_tay_ban_be");P(K_A);assert(mode==DLG&&dlgName==npcName[pnpc[p]]);skip();assert(mode==PLAY);
   int q=0;while(q<NPP&&S.told[q])q++;if(q<NPP){P(K_START);P(K_R);while(bookP!=q)P(K_DOWN);P(K_A);assert(mode==PLAY&&toastT);F(0,60);}}
  for(int k=0;k<NSP;k++){if(textw(spNote[k])>216)printf("ghi chu phep %d rong %d\n",k,textw(spNote[k]));assert(textw(spNote[k])<=216);}
  printf("het truyen: ngay choi thu %d, %d diem (ba nha kia %d, %d, %d), %d dong\n",S.played+1,S.pts,housePts(0),housePts(1),housePts(2),S.money);}
  /* ================= phần thêm: sáu phép học ở lớp Bùa chú, 30 bí mật, 30 việc nhờ ================= */
  {/* lời nào cũng vừa khung; bảng dấu phép khớp bảng bí mật và việc nhờ */
   int pg0=pages;static char b[900];
   for(int k=0;k<NSEC;k++){const Secret*s=&secret[k];sprintf(b,"%s|Có dấu phép lấp lánh ở đây. Hình như cần một phép con chưa học.",s->see);fits(b,224,4);
     sprintf(b,"%s|Được 30 hạt sâm mây. Bí mật núi Tản: 30/30.",s->open);fits(b,224,4);assert(s->sp<NSP&&textw(s->name)<=150);int n=0;for(int i=0;i<NMARK;i++)n+=marks[i].k==k;assert(n==1);}
   {int per[NSP]={0};for(int k=0;k<NSEC;k++)per[secret[k].sp]++;for(int k=0;k<NSP;k++)assert(per[k]==(k<6?2:3));}
   for(int p=0;p<NPP;p++)for(int e=0;e<3;e++){const Errand*r=&errand[p][e];fits(r->ask,224,4);if(*r->mid)fits(r->mid,224,4);sprintf(b,"%s|Xong việc giúp cô Vân. Được 15đ, nhà thêm 5 điểm.",r->done);fits(b,224,4);
     sprintf(b,"%s.",r->brief);fb=fbBot;if(wrap(0,0,114,b,0,13,0)>4||textw(r->brief)>236){printf("ten viec qua dai: %s\n",r->brief);assert(0);}
     int n=0;for(int i=0;i<NMARK;i++)n+=marks[i].k==100+p*3+e;assert(n==(r->type==E_SPOT||r->type==E_CAST));
     if(r->type==E_TELL)assert(pid[r->a]>=0&&r->a!=pnpc[p]);if(r->type==E_GIVE)assert(r->a<NIT&&r->b);if(r->type==E_CAST)assert(r->a<NSP);}
   for(int k=0;k<6;k++){fits(buaIntro[k],224,4);fits(buaDone[k],224,4);}
   for(int i=0;i<NMARK;i++){const Node*m=&marks[i];assert(!zones[m->z].sol[m->y*zones[m->z].w+m->x]&&(m->z<Z_HPHUONG));}
   printf("phan them: %d trang loi moi deu vua khung, %d dau phep\n",pages-pg0,NMARK);}
  {int d0=S.played,m0=S.money,p0=S.pts;double t0=paceMin();
   /* chưa mở khóa thì chưa ai nhờ gì; mở rồi thì ai cũng có dấu "!" */
   assert(!nerr()&&!nsec()&&!S.sp2&&!erOffer(0));erHold=0;assert(erOffer(0));
   /* bấm A ở dấu phép: được tả và được gợi ý; phép sai thì dấu vẫn còn; đúng phép thì mở */
   {const Node*m=mark_(0);at(m->z,m->x,m->y,0);F(0,3);shot("110_dau_phep");P(K_A);assert(mode==DLG&&!strcmp(dlgName,secret[0].name));F(0,30);shot("111_bi_mat_ta");skip();
    spell(1);assert(mode==PLAY&&toastT&&!secGot(0));int pt=S.pts;spell(0);assert(mode==DLG&&secGot(0)&&S.pts==pt+3&&nsec()==1);F(0,30);shot("112_bi_mat_mo");skip();
    P(K_A);assert(mode==PLAY);}   /* mở rồi thì chỗ ấy thôi lấp lánh, bấm A không còn gì */
   /* việc nhờ đầu tiên: ông Bảy nhờ tìm gầu tre */
   chat(N_BAY);assert(erCur(0)&&erCur(0)->type==E_SPOT&&!erReady(0));{const char*t=todo();fb=fbBot;assert(wrap(0,0,114,t,0,13,0)<=4);}
   {const Node*m=mark_(100);travel(m->z,m->x,m->y);F(0,3);shot("113_cho_viec_nho");P(K_A);assert(mode==DLG&&erReady(0));skip();}
   {int h=S.heart[0];near(N_BAY);P(K_A);assert(mode==DLG&&erDone(0)==1&&!erCur(0)&&S.heart[0]>=h+HP);F(0,30);shot("114_xong_viec");skip();assert(!erOffer(0));}   /* hôm nay xong rồi: mai mới có việc kế */
   P(K_START);P(K_R);assert(bookPage==1);F(0,2);shot("115_so_tay_viec_nho");P(K_B);F(0,8);
   /* mỗi ngày: học bài (thứ Bùa chú học phép mới), nhận và làm việc nhờ, mở bí mật bằng phép đã biết */
   int days=0;
   while(nerr()<NPP*3||nsec()<NSEC||S.sp2!=63){if(days++>=70){printf("ket: ngay %d phep %x bi mat %d viec %d les %d;",S.played,S.sp2,nsec(),nerr(),S.les[SJ_BUA]);for(int p=0;p<NPP;p++)printf(" %d:%x",p,S.er[p]);for(int k=0;k<NSEC;k++)if(!secGot(k))printf(" s%d",k);printf("\n");assert(0);}sleep_();
     lessonToday();
     for(int p=0;p<NPP;p++){if(tmin>1150||S.energy<30)break;
       lessonToday();
       for(int t=0;t<4&&erOffer(p);t++)chat(pnpc[p]);   /* có khi phải nghe câu chào đầu ngày hoặc một truyện xưa rồi mới được nhờ */
       const Errand*e=erCur(p);if(!e)continue;
       if(!erReady(p)){
         if(e->type==E_GIVE)getIt(e->a,e->b);
         else if(e->type==E_TELL){near(e->a);P(K_A);assert(mode==DLG&&(S.er[p]&ER_MID));skip();if(mode!=PLAY)chatEnd();}
         else{const Node*m=mark_(100+p*3+erDone(p));at(m->z,m->x,m->y,0);
           if(e->type==E_SPOT)P(K_A);else{if(e->a!=0){spell(0);assert(mode==PLAY&&!(S.er[p]&ER_MID));}spell(e->a);}
           assert(mode==DLG&&erReady(p));skip();}}
       lessonToday();
       if(erReady(p)&&tmin<1150){int n=erDone(p);near(pnpc[p]);P(K_A);assert(mode==DLG&&erDone(p)==n+1);skip();if(mode!=PLAY)chatEnd();}}
     for(int k=0;k<NSEC;k++){if(tmin>1150||S.energy<30)break;if(secGot(k)||!hasSp(secret[k].sp))continue;const Node*m=mark_(k);at(m->z,m->x,m->y,0);spell(secret[k].sp);assert(mode==DLG&&secGot(k));skip();}
     if(hasSp(11)&&!(S.dayf&DF_RU)&&S.energy<70){int e=S.energy;spell(11);assert(S.energy==e-CASTCOST+20);}}
   assert(nsec()==NSEC&&nerr()==NPP*3&&S.sp2==63&&nspell()==12);
   /* sáu phép mới bên vườn và ngoài trời */
   sleep_();{int n=*itp(I_HATSAO)+*itp(I_HATDEN)+*itp(I_HATSAM);at(Z_NHA,G0X+1,G0Y+GH,1);spell(7);assert((S.dayf&DF_HAC)&&*itp(I_HATSAO)+*itp(I_HATDEN)+*itp(I_HATSAM)==n+1);spell(7);assert(*itp(I_HATSAO)+*itp(I_HATDEN)+*itp(I_HATSAM)==n+1);}
   spell(8);assert(toastT);spell(9);assert(S.dayf&DF_ONG);
   if(!nplanted()){while(pickSeed()<0||!*itp(cropSeed[pickSeed()]))assert(0);spell(3);}assert(nplanted());
   {int a=0,b=0;for(int i=0;i<NP;i++)if(S.p[i].st&&!S.p[i].age)a++;spell(10);for(int i=0;i<NP;i++)if(S.p[i].st&&!S.p[i].age)b++;assert(!a||(!b&&(S.dayf&DF_SAM)));}
   spell(6);assert(!(S.dayf&DF_DOM));tmin=17*60+10;{int a=0,b=0;for(int i=0;i<NP;i++)a+=S.p[i].age;spell(6);for(int i=0;i<NP;i++)b+=S.p[i].age;assert(b>a&&(S.dayf&DF_DOM));}F(0,3);shot("130_dom_dom_ben_vuon");
   travel(Z_CHO,12,11);spell(7);while(mode==TRANS)F(0,1);F(0,8);assert(zone==Z_NHA&&mode==PLAY&&!wallAt(px,py));   /* hạc chở từ chợ về xóm nhà sàn */
   travel(Z_PHONG,8,6);spell(7);F(0,20);assert(zone==Z_PHONG);
   travel(Z_RUNG,12,12);spell(8);assert(secShow==S.played+1);
   P(K_START);P(K_R);P(K_R);P(K_R);assert(bookPage==3&&!bookSp);F(0,2);shot("131_so_tay_6_phep_dau");P(K_A);assert(bookSp==1);F(0,2);shot("132_so_tay_6_phep_sau");P(K_L);assert(bookPage==2);F(0,2);shot("133_so_tay_bi_mat");P(K_B);F(0,8);
   {int n=0;for(int p=0;p<NPP;p++)n+=S.told[p];printf("phan them: %d ngay, 12 phep, %d/30 bi mat, %d/30 viec nho, %d/40 truyen, +%d diem, %d dong\n",S.played-d0,nsec(),nerr(),n,S.pts-p0,S.money);}
   printf("  rieng phan them: %.0f phut\n",paceMin()-t0);pace("het phan them");(void)m0;}
  /* ================= lễ hội theo lịch ở sân trường và Làng Ven Đê ngày Tết ================= */
  {int pg0=pages;static char b[900];
   for(int f=0;f<NFEST;f++){const Fest*e=&fest[f];fits(e->intro,224,4);assert(festOf(0)<0&&textw(e->name)<=150);
     if(e->kind==FK_QUIZ){fits(e->q.q,224,4);sprintf(b,"Chưa đúng rồi. %s|Dự hội xong! Được 20 hạt sâm mây. Nhà thêm 10 điểm.",e->q.why);fits(b,224,4);for(int a=0;a<3;a++)assert(textw(e->q.a[a])<=208);}
     else{sprintf(b,"%s|Dự hội xong! Được 20 hạt sâm mây. Nhà thêm 10 điểm.",e->done);fits(b,224,4);}
     sprintf(b,"Bệ đá bày cỗ ngày hội. Hội sắp tới: %s, %s (còn 120 ngày).",e->name,e->when);fits(b,224,4);
     sprintf(b,"Hôm nay là %s! Ra bệ đá ở sân trường dự hội.",e->name);fb=fbBot;assert(wrap(0,0,114,b,0,13,0)<=4);
     int n=0;for(int d=0;d<120;d++)n+=festOf(d)==f;assert(n==1);}   /* mỗi năm mỗi hội đúng một ngày */
   {const Quiz*q[2]={&tetNeuQ,&tetTiQ};for(int k=0;k<2;k++){fits(q[k]->q,224,4);for(int a=0;a<3;a++)assert(textw(q[k]->a[a])<=208);}}
   printf("le hoi: %d trang loi dan deu vua khung\n",pages-pg0);}
  {int nf=0,tetDays=0,days=0,p0=S.pts;double act=0;
   /* ngày thường: bệ đá báo hội sắp tới */
   sleep_();if(!festOpen()){at(Z_SAN,24,16,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bệ đá"));F(0,30);shot("140_be_da");skip();}
   while(nfest()<8){if(days++>=130){printf("le hoi ket: fest %x tet %x ngay %d\n",S.fest,S.tet,S.day);assert(0);}
     if(days>1)sleep_();
     if(festOpen()){int f=festToday();double t0=paceMin();{const char*t=todo();fb=fbBot;assert(wrap(0,0,114,t,0,13,0)<=4);}
       at(Z_SAN,24,16,1);F(0,3);{static char nm[40];sprintf(nm,"14%d_hoi_%d",1+f,f);shot(nm);}P(K_A);assert(mode==DLG&&dlgName==fest[f].name);skip();
       if(fest[f].kind==FK_QUIZ){assert(mode==QUIZ);F(0,8);if(f==2)shot("149_cau_hoi_gio_to");int a=f==3?(quizCur->ok+1)%3:quizCur->ok;for(int k=0;k<a;k++)P(K_DOWN);P(K_A);}
       else if(fest[f].kind==FK_RUNE){assert(mode==RUNE&&runeK==fest[f].rune&&runeMode==4);F(0,3);if(f==5)shot("150_den_ong_sao");drawRune();}
       else if(fest[f].kind==FK_STIR){assert(mode==STIR&&stirHome==2);F(0,20);shot("151_banh_troi");int n=0;while(mode==STIR&&n++<4000){int x=stirX();if(stirHit<3&&x>=stirZone+4&&x<stirZone+stirW()-4)P(K_A);else F(0,1);}}
       assert((S.dayf&DF_FEST)&&(S.fest>>f&1));if(fest[f].kind!=FK_OFFER){assert(mode==DLG);skip();}assert(mode==PLAY);P(K_A);assert(mode==DLG);skip();assert(!festOpen());nf++;act+=paceMin()-t0;}
     if(tetTime()&&!(S.dayf&DF_TET)&&ntet()<7){double t0=paceMin();{const char*t=todo();fb=fbBot;assert(wrap(0,0,114,t,0,13,0)<=4);}
       if(lessonOpen())lessonToday();
       talkTo(N_BAY);skip();while(mode==TRANS)F(0,1);F(0,8);assert(zone==Z_LANG&&inTet&&npc[N_BAY].z==Z_LANG&&musicSong==2);F(0,3);if(!tetDays)shot("152_lang_ngay_tet");
       {const char*t=todo();fb=fbBot;assert(wrap(0,0,114,t,0,13,0)<=4);}
       if(!tetDays){   /* hôm đầu: thăm nhà bà, giúp dựng nêu, canh bánh chưng; hôm sau làm nốt */
         at(Z_LANG,6,8,1);P(K_A);assert(mode==DLG&&(S.tet&TB_ALTAR));F(0,30);shot("153_nha_ba");skip();P(K_A);skip();
         talkTo(N_CHIEF);skip();assert(mode==QUIZ);for(int k=0;k<quizCur->ok;k++)P(K_DOWN);{int m=S.money;P(K_A);assert(mode==DLG&&(S.tet&TB_NEU)&&S.money==m+10);}skip();talkTo(N_CHIEF);skip();assert(mode==PLAY);
         talkTo(N_BACA);skip();assert(mode==STIR&&stirHome==3);F(0,20);shot("154_banh_chung");{int n=0;while(mode==STIR&&n++<4000){int x=stirX();if(stirHit<3&&x>=stirZone+4&&x<stirZone+stirW()-4)P(K_A);else F(0,1);}}assert(mode==DLG&&(S.tet&TB_BANH)&&S.energy==EMAX);skip();
         at(Z_LANG,15,7,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Cây nêu"));skip();at(Z_LANG,11,7,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Cây đào"));skip();
         talkTo(N_BAY);skip();while(mode==TRANS)F(0,1);F(0,8);assert(zone==Z_BEN&&!inTet&&npc[N_BAY].z==Z_BEN&&!(S.fest&128));
         talkTo(N_BAY);skip();if(mode!=PLAY)chatEnd();assert(zone==Z_BEN);}   /* hôm nay về rồi: ông Bảy không chở nữa */
       else{
         talkTo(N_CUDO);skip();assert(mode==RUNE&&runeK==14&&runeMode==5);F(0,3);shot("155_xin_chu");drawRune();assert(mode==DLG&&(S.tet&TB_CHU));skip();
         {int m=S.money;talkTo(N_LUA);assert((S.tet&TB_LIXI)&&S.money==m+20);F(0,30);shot("156_mung_tuoi");skip();}
         talkTo(N_TI);skip();assert(mode==QUIZ);P(K_A);assert(mode==DLG&&(S.tet&TB_TI));skip();   /* trả lời sai vẫn vui */
         at(Z_LANG,19,7,1);P(K_A);assert(mode==DLG&&(S.tet&TB_LOC)&&(S.fest&128));skip();
         spell(7);while(mode==TRANS)F(0,1);F(0,8);assert(zone==Z_NHA&&!inTet&&npc[N_BAY].z==Z_BEN);}   /* gọi hạc từ làng cũng về được trường */
       tetDays++;act+=paceMin()-t0;}}
   assert(nf==7&&nfest()==8&&tetDays==2);
   P(K_START);P(K_R);P(K_R);assert(bookPage==2);F(0,2);shot("157_so_tay_le_hoi");P(K_B);F(0,8);
   /* sang tháng Sáu thì sổ việc Tết xóa, Tết sau làm lại được */
   {int n=0;while(month()!=6&&n++<70)sleep_();assert(!S.tet&&(S.fest&128));}
   printf("le hoi va Tet: du 7 hoi, an Tet o lang 2 buoi, +%d diem; rieng phan nay %.0f phut (khong tinh nhung ngay cho)\n",S.pts-p0,act);}
  /* ================= đồ trang trí gian nhà sàn và hòm góp đắp đê ================= */
  {int total=0;for(int k=0;k<NDECO;k++){const Deco*d=&deco[k];fits(d->desc,224,4);assert(textw(d->name)<=150&&d->price>=40);total+=d->price;
     static char b[200];sprintf(b,"Đã mang %s về gian nhà sàn (12/12).",d->name);fb=fbTop;assert(wrap(0,0,226,b,0,14,0)<=2);
     for(int j=0;j<k;j++)assert(deco[j].wall!=1||d->wall!=1||deco[j].x!=d->x);
     if(d->wall!=1)for(int x=d->x-d->w+1;x<=d->x;x++)assert(!zones[Z_PHONG].sol[d->y*16+x]);}
   for(int m=0;m<4;m++)fits(donMail[m],224,4);
   /* chưa mua gì: phòng như cũ, tab "Đồ nhà" có đủ 12 món */
   int m0=S.money,p0=S.pts;double t0=paceMin();assert(!S.deco&&!S.gdn);
   travel(Z_CHO,12,11);for(int t=0;t<5&&mode!=SHOP;t++){near(N_MAN);P(K_A);for(int i=0;i<900&&mode==DLG;i++)P(K_A);if(mode==GIFT){P(K_B);F(0,8);}}assert(mode==SHOP);
   P(K_RIGHT);P(K_RIGHT);assert(shopTab==2&&shopN==NDECO);F(0,2);shot("160_do_nha");
   {int n=0;while(shopN&&S.money>=deco[shopL[shopSel]].price&&n<NDECO){int m=S.money,k=shopL[shopSel];P(K_A);assert(S.money==m-deco[k].price&&decoHas(k)&&toastT);n++;}
    assert(n>=4&&ndeco()==n);{int m=S.money;while(shopSel<shopN-1)P(K_DOWN);P(K_A);assert(S.money==m);}   /* không đủ tiền thì không mua được */
    printf("do nha: co %d dong, mua duoc %d/%d mon (ca bo %d dong)\n",m0,n,NDECO,total);}
   P(K_RIGHT);assert(shopTab==0);P(K_B);F(0,8);assert(mode==PLAY);
   /* về phòng: đồ đã bày, bấm A để xem, đồ đặt dưới sàn thì chắn lối */
   travel(Z_PHONG,7,6);F(0,3);shot("161_phong_co_do");
   for(int k=0;k<NDECO;k++)if(decoHas(k)){const Deco*d=&deco[k];
     if(d->wall==1){at(Z_PHONG,d->x,3,1);P(K_A);}else if(d->wall==2){at(Z_PHONG,d->x,d->y,0);P(K_A);}
     else{int ok=0;static const s8 ox[4]={0,-1,1,0},oy[4]={1,0,0,-1},fd[4]={1,3,2,0};assert(solidAt(d->x*16+8,d->y*16+8));
       for(int t=0;t<4&&!ok;t++){int x=d->x+ox[t],y=d->y+oy[t];if(solidAt(x*16+8,y*16+8))continue;travel(Z_PHONG,x,y);if((px>>4)!=x||((py-2)>>4)!=y)continue;face(fd[t]);P(K_A);ok=1;}assert(ok);}
     if(!(mode==DLG&&dlgName==d->name)){printf("khong xem duoc mon do %d (%s), mode %d\n",k,d->name,mode);assert(0);}skip();}
   sleep_();   /* giường, cửa vẫn tới được khi có đồ */
   double tdeco=paceMin()-t0;
   /* hòm góp đắp đê: góp 50đ, góp 200đ, tới mốc thì có thư từ làng; hết tiền thì được nhắc */
   t0=paceMin();at(Z_SAN,16,20,1);F(0,3);shot("162_hom_gop_de");P(K_A);assert(mode==DONATE);F(0,2);shot("163_gop_tien");P(K_B);F(0,8);assert(mode==PLAY&&!S.gdn);
   {int n=0;while(S.money>=50&&n++<60){int m=S.money,p=S.pts,g=S.gdn;P(K_A);assert(mode==DONATE);P(K_A);assert(S.money==m-50&&S.gdn==g+1&&S.pts>=p+3);if(mode==DLG){assert(!strcmp(dlgName,"Thư từ làng"));if(S.gdn==4){F(0,30);shot("164_thu_tu_lang");}skip();}F(0,8);}
    P(K_A);P(K_A);assert(mode==PLAY&&toastT&&S.money<50);}
   double tdon=paceMin()-t0;
   printf("gop de: %d lan (%d dong), +%d diem; do nha %.0f phut, gop de %.0f phut\n",S.gdn,S.gdn*50,S.pts-p0,tdeco,tdon);
   /* đủ cả 12 món (bộ thử tự cấp tiền cho phần còn lại) và góp tới mốc cuối: mọi món đều xem được, phòng vẫn đi lại được */
   {int g=S.gdn;S.money=3000;travel(Z_CHO,12,11);for(int t=0;t<5&&mode!=SHOP;t++){near(N_MAN);P(K_A);for(int i=0;i<900&&mode==DLG;i++)P(K_A);if(mode==GIFT){P(K_B);F(0,8);}}P(K_LEFT);assert(shopTab==2);
    {int p=S.pts;while(shopN)P(K_A);assert(ndeco()==NDECO&&S.pts==p+20);}F(0,2);shot("165_mua_het");P(K_B);F(0,8);
    travel(Z_PHONG,7,6);F(0,3);shot("166_phong_du_do");
    for(int k=0;k<NDECO;k++){const Deco*d=&deco[k];if(d->wall==1){at(Z_PHONG,d->x,3,1);P(K_A);}else if(d->wall==2){at(Z_PHONG,d->x,d->y,0);P(K_A);}
      else{int ok=0;static const s8 ox[4]={0,-1,1,0},oy[4]={1,0,0,-1},fd[4]={1,3,2,0};for(int t=0;t<4&&!ok;t++){int x=d->x+ox[t],y=d->y+oy[t];if(solidAt(x*16+8,y*16+8))continue;travel(Z_PHONG,x,y);if((px>>4)!=x||((py-2)>>4)!=y)continue;face(fd[t]);P(K_A);ok=1;}assert(ok);}
      if(!(mode==DLG&&dlgName==d->name)){printf("khong xem duoc mon do %d (%s)\n",k,d->name);assert(0);}skip();}
    at(Z_PHONG,4,5,1);P(K_A);assert(mode==DLG&&!strcmp(dlgName,"Bàn học"));skip();at(Z_PHONG,3,8,2);P(K_A);assert(mode==BREW);P(K_B);F(0,8);sleep_();
    at(Z_SAN,16,20,1);while(S.gdn<40){P(K_A);assert(mode==DONATE);P(K_DOWN);P(K_A);if(mode==DLG){if(g>=0){F(0,30);shot("164_thu_tu_lang");g=-1;}skip();}F(0,8);}assert(S.gdn>=40);
    P(K_START);P(K_L);assert(bookPage==4);F(0,2);shot("167_so_tay_do_nha");P(K_B);F(0,8);}}
  /* mã lưu TM4 của bản lễ hội vẫn nạp được: đồ nhà, tiền góp để trống */
  {static const char H[]="0123456789ABCDEF";char keep[400];int kn=hostSavN;memcpy(keep,hostSav,400);u8 ck=0x5a;const u8*q=(const u8*)&S;int n=0;hostSav[n++]='T';hostSav[n++]='M';hostSav[n++]='4';
   for(int i=0;i<OLDSZ4;i++){hostSav[n++]=H[q[i]>>4];hostSav[n++]=H[q[i]&15];ck=ck*31+q[i];}hostSav[n++]=H[ck>>4];hostSav[n++]=H[ck&15];hostSavN=n;
   game_init(5);assert(hasSave);P(K_A);assert(mode==PLAY&&S.sp2==63&&nsec()==NSEC&&nfest()==8&&!S.deco&&!S.gdn);
   memcpy(hostSav,keep,400);hostSavN=kn;game_init(99);P(K_A);assert(mode==PLAY&&ndeco()==NDECO&&S.gdn>=40);}
  /* mã lưu TM3 của bản hết truyện vẫn nạp được: phần thêm để trống */
  {static const char H[]="0123456789ABCDEF";char keep[400];int kn=hostSavN;memcpy(keep,hostSav,400);u8 ck=0x5a;const u8*q=(const u8*)&S;int n=0;hostSav[n++]='T';hostSav[n++]='M';hostSav[n++]='3';
   for(int i=0;i<OLDSZ3;i++){hostSav[n++]=H[q[i]>>4];hostSav[n++]=H[q[i]&15];ck=ck*31+q[i];}hostSav[n++]=H[ck>>4];hostSav[n++]=H[ck&15];hostSavN=n;
   int d=S.played;game_init(5);assert(hasSave);P(K_A);assert(mode==PLAY&&S.ch==6&&nseal()==4&&S.spells==63&&!S.sp2&&!nsec()&&!nerr()&&S.played==d);
   memcpy(hostSav,keep,400);hostSavN=kn;game_init(99);P(K_A);assert(mode==PLAY&&S.sp2==63&&nsec()==NSEC&&nerr()==NPP*3&&nfest()==8);}
  /* mã lưu TM2 của bản đời sống ở trường vẫn nạp được: chưa có chương nào, phép mới chưa học */
  {static const char H[]="0123456789ABCDEF";char keep[400];int kn=hostSavN;memcpy(keep,hostSav,400);u8 ck=0x5a;const u8*q=(const u8*)&S;int n=0;hostSav[n++]='T';hostSav[n++]='M';hostSav[n++]='2';
   for(int i=0;i<OLDSZ2;i++){hostSav[n++]=H[q[i]>>4];hostSav[n++]=H[q[i]&15];ck=ck*31+q[i];}hostSav[n++]=H[ck>>4];hostSav[n++]=H[ck&15];hostSavN=n;
   int d=S.day;game_init(5);assert(hasSave);P(K_A);assert(mode==PLAY&&S.quest==Q_DONE&&!S.ch&&!S.cq&&!nseal()&&S.spells==7&&S.played==d&&S.pet&&chReady());
   memcpy(hostSav,keep,400);hostSavN=kn;game_init(99);P(K_A);assert(mode==PLAY&&S.ch==6&&nseal()==4);}
  /* đi lung tung 30.000 khung: không kẹt trong tường, không văng khỏi bản đồ, qua lại được các khu */
  {int seen[NZONE]={0},k=0;u32 r=7;for(int i=0;i<30000;i++){if(i%37==0){r=r*1103515245u+12345u;static const u32 ks[10]={K_UP,K_DOWN,K_LEFT,K_RIGHT,K_UP|K_B,K_LEFT|K_UP,K_A,K_X,K_START,K_Y};k=ks[(r>>16)%10];}
      if(i%900==0&&mode==PLAY){int x,y;r=r*1103515245u+12345u;if(i%1800==0&&Z->nwarp){const Warp*w=&Z->warp[(r>>9)%Z->nwarp];mmxy(w->x0,w->y0,&x,&y);}else mmxy((r>>8)%MAPW,(r>>20)%MAPH,&x,&y);touch(x,y);while(autoN&&mode==PLAY)F(0,1);}
      F(mode==PLAY?k:i%7==6?K_B:(i&1?K_A:0),1);seen[zone]=1;if(mode==PLAY)assert(!wallAt(px,py)&&px>=0&&py>=0&&px<MAPW*16&&py<MAPH*16);}
    int n=0;for(int z=0;z<NZONE;z++)n+=seen[z];printf("di lung tung: qua %d/%d khu, ngay %d\n",n,NZONE,S.day+1);assert(n>=6);}
  /* đi lung tung trong bốn hang, mỗi hang ba kiểu: chưa giải gì, giải một nửa, đã mở hết. Dùng đủ 6 phép, đẩy đá, chạm bia */
  {u32 r=99;int casts=0,moved=0;static const u32 ks[12]={K_UP,K_DOWN,K_LEFT,K_RIGHT,K_UP,K_LEFT,K_A,K_X,K_R,K_L,K_RIGHT|K_B,K_UP|K_B};
   for(int c=0;c<4;c++)for(int v=0;v<3;v++){S.quest=Q_DONE;S.ch=c+2;S.cq=CQ_CAVE;S.spells=63;S.cv[c]=v==0?0:v==1?0x2aaa&(hash(c)|0x1111):0x7fff;const Warp*w=0;
     for(int z=0;z<NZONE;z++)for(int i=0;i<zones[z].nwarp;i++)if(zones[z].warp[i].to==Z_HPHUONG+c)w=&zones[z].warp[i];if(c==3)w=&wellW;
     int k=0;for(int i=0;i<7000;i++){if(i%2300==0){mode=PLAY;toastT=0;S.energy=EMAX;setzone(w->to);px=w->tx*16+8;py=w->ty*16+10;autoN=0;}
       if(i%29==0){r=r*1103515245u+12345u;k=ks[(r>>16)%12];}
       if(i%700==350&&mode==PLAY&&cvi>=0){int x,y;r=r*1103515245u+12345u;mmxy((r>>8)%MAPW,(r>>20)%MAPH,&x,&y);touch(x,y);while(autoN&&mode==PLAY)F(0,1);}
       int e=S.energy,sx=cs[0].x+cs[0].y*64+cs[1].x*7;F(mode==PLAY?k:i%7==6?K_B:(i&1?K_A:0),1);if(S.energy==e-CASTCOST)casts++;if(cvi>=0&&sx!=cs[0].x+cs[0].y*64+cs[1].x*7)moved++;
       if(mode==PLAY)assert(!wallAt(px,py)&&px>=0&&py>=0&&px<MAPW*16&&py<MAPH*16);
       if(cvi>=0)for(int j=0;j<NCS;j++)if(cs[j].on)assert(tileCh(cs[j].x,cs[j].y)=='e'&&!Z->sol[cs[j].y*MAPW+cs[j].x]);}}
   printf("lung tung trong hang: %d lan dung phep, da lan %d lan\n",casts,moved);assert(casts>100);}
  printf("truong may ok\n");return 0;}
