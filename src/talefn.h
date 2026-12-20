/* Truyện xưa: nhân vật ra mặt theo mùa, nhờ việc, kể đoạn truyện, giới thiệu sách (dữ liệu ở tales.h) */
static int taleOf(int npc){for(int k=0;k<NTALE;k++)if(tale[k].npc==npc)return k;return -1;}
static int taleOn(int k){return S.quest>=6&&dayi>=tale[k].s&&dayi<=tale[k].e;}
static int ntalked(void){int n=0;for(int i=0;i<NPPL;i++)n+=talked[i];return n;}
static int taleReady(int k){const Tale*t=&tale[k];switch(t->type){
  case TK_ITEM:return S.item[t->a]>=t->need; case TK_PAN:return S.pan[t->a]>=t->need; case TK_TIME:return tmin>=t->need*10; case TK_TALK:return ntalked()>=t->need;}return 0;}
/* hiện dấu chấm than: chưa gặp, hoặc đã đủ đồ */
static int taleWants(int npc){int k=taleOf(npc);return k>=0&&taleOn(k)&&(S.tale[k]==0||(S.tale[k]==1&&taleReady(k)));}
/* sáng ra: nhân vật truyện nào đang vào mùa thì đứng ở chỗ của mình, hết mùa thì đi vắng */
static void taleMorning(void){
#define TS(i,n) do{int k_=taleOf(i);if(taleOn(k_))nset(i,SP_##n##_D0,SPOT_##n##_X,SPOT_##n##_Y,0,SPOT_##n##_Z);else npc[i].z=255;}while(0)
  TS(N_MO,MO);TS(N_THANH,THANH);TS(N_THINO,THINO);TS(N_LIEN,LIEN);TS(N_LAOHAC,LAOHAC);TS(N_DAU,DAU);TS(N_VAN,VAN);TS(N_COM,COM);TS(N_SON,SON);TS(N_TAM,TAM);
  if(taleOn(taleOf(N_LIEN)))nset(N_AN,SP_AN_D0,SPOT_AN_X,SPOT_AN_Y,0,SPOT_AN_Z);else npc[N_AN].z=255;
  if(taleOn(taleOf(N_LAOHAC)))nset(N_VANG,SP_DOG0,SPOT_VANG_X,SPOT_VANG_Y,2,SPOT_VANG_Z);else npc[N_VANG].z=255;}
/* ba ngày đầu mùa của truyện, nếu chưa gặp nhân vật thì buổi sáng báo tin (khi không có tin gì quan trọng hơn) */
static int taleNews(void){for(int k=0;k<NTALE;k++)if(dayi>=tale[k].s&&dayi<=tale[k].s+2&&S.quest>=6&&!S.tale[k]){sbeg();sadd("Có người lạ ghé làng: ");sadd(tale[k].name);sadd(". Ở ");addlow(tale[k].where);sadd(".");return 1;}return 0;}
static int taleTalk(int npc){
  if(npc==N_AN){dialog("Bé An","Em là An. Chị Liên bảo phải thức đợi tàu... mà em buồn ngủ quá!",PLAY);return 1;}
  if(npc==N_VANG){dialog("Cậu Vàng","Gâu gâu! (Cậu Vàng vẫy đuôi rối rít, rồi chạy lại nằm dưới chân lão Hạc.)",PLAY);return 1;}
  int k=taleOf(npc);if(k<0)return 0;const Tale*t=&tale[k];
  if(S.tale[k]>=2){dialog(t->name,t->after,PLAY);return 1;}
  if(!S.tale[k]){S.tale[k]=1;botDirty=1;dialog(t->name,t->ask,PLAY);return 1;}
  if(!taleReady(k)){dialog(t->name,t->wait,PLAY);return 1;}
  if(t->type==TK_ITEM)S.item[t->a]-=t->need;else if(t->type==TK_PAN)S.pan[t->a]-=t->need;
  S.money+=t->pay;if(t->rk==TR_DISH)S.dsh[t->ri]=S.dsh[t->ri]+t->rc>99?99:S.dsh[t->ri]+t->rc;else if(t->rk==TR_PAN)addi(&S.pan[t->ri],t->rc);
  S.tale[k]=2;sfx(SFX_WIN);botDirty=1;dialog(t->name,t->done,PLAY);dlgThen=t->intro;dlgThenName="Truyện gốc";return 1;}
