/* Tre, sen, chè, cây thuốc nam, cỏ dại, nấu rượu gạo, ướp trà sen (0.2).
   Chỗ khai thác (bảng nodes trong gfx.h, do tools/zones.py sinh ra): bụi tre, khóm sen, chè dại, chỗ trồng chè, cây thuốc.
   Bụi tre lớn dần qua 4 bậc như cây gỗ trong game nông trại: gốc tre -> măng -> tre non -> bụi tre già.
   Mỗi đêm có một cơ hội lớn thêm một bậc (mùa đông chậm, đêm mưa nhanh). Bụi già phải bổ rìu vài nhát mới đổ.
   Đang là măng thì chọn: đào măng ăn, hay để măng lớn thành tre. Bậc của bụi tre được ghi vào mã lưu. */
enum{K_TRE,K_SEN,K_CHE,K_CHENHA,K_H0};
enum{NHERB=6,NGOOD=NPAN-NPAN1,G_LIEM=1,G_RIU=2};
static const struct{const char*t;u16 months;u8 dig;}herbd[NHERB]={   /* tháng có (bit theo tháng âm), đào bằng cuốc hay hái tay */
 {"Ngải cứu lá có lông trắng như phủ bụi, mùi hăng. Bà hay sao nóng ngải cứu với muối để chườm khi đau lưng, đau bụng.|Trứng rán ngải cứu cũng là món ăn quen của người quê.",0x1FFE,0},
 {"Tía tô lá tím, thơm. Khi bị cảm, ăn bát cháo hành tía tô nóng rồi đắp chăn cho ra mồ hôi là đỡ.|Lá tía tô còn để ăn kèm bún, cá.",0x03F8,0},
 {"Kinh giới có mùi thơm mát. Rau kinh giới ăn kèm bún, nem. Nồi lá xông ngày cảm cúm cũng có kinh giới.|Nồi xông thường có lá bưởi, sả, tía tô, kinh giới, hương nhu.",0x03F8,0},
 {"Gừng là củ, phải lấy cuốc đào. Gừng cay, ấm bụng. Trời lạnh uống bát nước gừng nóng với đường là ấm người.|Có câu: “Gừng càng già càng cay.”",0x1F02,1},
 {"Nghệ là củ vàng ươm, cũng phải đào. Nghệ làm thuốc bôi cho mau lành vết thương, còn để nấu cá, làm xôi nghệ.|Nghệ nhuộm vàng cả tay, rửa mãi mới hết.",0x1E02,1},
 {"Kim ngân là dây leo, hoa mới nở màu trắng, hôm sau ngả vàng, nên gọi là kim ngân: vàng và bạc.|Hoa kim ngân phơi khô pha nước uống cho mát người, đỡ rôm sảy mùa hè.",0x0078,0}};
/* giá bán, sức khi ăn, ai thích, ai không nhận */
static const u8 gsell[NGOOD]={6,2,9,10,12,6,70,45,1,20,8,6,6,12,12,15};
static const u8 geat[NGOOD]={0,0,0,0,14,0,22,0,0,0,0,0,0,0,0,0};
#define PB(a) (1u<<(a))
static const u16 glove[NGOOD]={0,0,PB(N_BACA)|PB(N_MAN),PB(N_SU)|PB(N_LUA),PB(N_SU)|PB(N_BACA),PB(N_CHIEF),PB(N_CUDO)|PB(N_CHIEF),PB(N_THIET)|PB(N_BAY),0,PB(N_MAN),
  PB(N_BACA),0,PB(N_LUA),PB(N_BAY),0,PB(N_CUDO)};
static const u16 ghate[NGOOD]={0,0,0,0,0,0,0,PB(N_TI)|PB(N_MIT)|PB(N_SU),0,0,0,0,0,0,0,0};
static const char*const gUse[NGOOD]={"Làm nhà, làm chuồng cần nhiều tre.","Củi để nấu rượu gạo.","Nấu canh măng, hoặc đem bán.","Ướp trà sen trong chum ngoài sân.",
  "Nấu chè hạt sen, hoặc ăn luôn.","Ướp trà sen trong chum ngoài sân.","Trà quý, bán được giá, biếu cụ Đồ.","Rượu để bán và biếu người lớn.","Cho lợn ăn, hoặc bán.",
  "Trồng ở vườn chè sau nhà.","Ông lang trên đồi mua thuốc nam.","Ông lang trên đồi mua thuốc nam.","Ông lang trên đồi mua thuốc nam.","Ông lang trên đồi mua thuốc nam.",
  "Ông lang trên đồi mua thuốc nam.","Ông lang trên đồi mua thuốc nam."};
static int panIcon(int p){return p<NPAN1?SP_Q_NEP+p:SP_G_TRE+(p-NPAN1);}
static int isHerb(int p){return p>=P_NGAICUU&&p<=P_KIMNGAN;}
static u8 hitN[NNODE];
static int nodeAt(int cx,int cy){for(int i=0;i<NNODE;i++)if(nodes[i].z==zone&&nodes[i].x==cx&&nodes[i].y==cy)return i;return -1;}
static int teaIdx(int n){int j=0;for(int i=0;i<n;i++)j+=nodes[i].k==K_CHENHA;return j;}
static int treStage(int i){return 3-S.nd[i];}   /* 3 bụi tre già, 2 tre non, 1 măng, 0 gốc tre (lưu 0 là bụi già: mã cũ đọc ra 0 thì tre đã lớn) */
static int senKind(void){return month>=4&&month<=6?1:month>=7&&month<=8?2:month>=9&&month<=10?0:-1;}  /* 1 hoa, 2 gương sen, 0 chỉ có lá, -1 sen ngủ đông */
static int teaSeason(void){return month>=2&&month<=10;}
static int herbIn(int h){return herbd[h].months>>month&1;}
static void natureMorning(void){
  for(int i=0;i<NNODE;i++){hitN[i]=0;int k=nodes[i].k;
    if(k==K_TRE){if(treStage(i)<3){int p=month>=10?10:month<=6?40:28;if(rain)p+=15;if(rn(100)<p)S.nd[i]--;}}
    else if(S.nd[i])S.nd[i]--;}
  for(int b=0;b<2;b++)if(S.brew[b]>=2)S.brew[b]--;
  if(S.quest>=6){int n=0;for(int i=0;i<NP;i++)n+=S.weed>>i&1;
    for(int i=0;i<NP&&n<10;i++)if(!S.p[i].st&&!(S.weed>>i&1)&&rn(i<NG?14:22)==0){S.weed|=1ull<<i;n++;}}
}
static void gotGood(int p,int n){addi(&S.pan[p],n);sbeg();sadd("Được ");snum(n);sadd(" ");addlow(pan[p].n);sadd("!");}
/* bấm A ở chỗ khai thác */
static void nodeAct(int i){int k=nodes[i].k;
  if(k==K_TRE){int st=treStage(i);
    if(st==0){say_("Gốc tre vừa chặt. Vài hôm nữa sẽ nhú măng.");return;}
    if(st==1){if(!use(2))return;int n=month>=3&&month<=7?2:1;S.nd[i]=3;gotGood(P_MANG,n);sadd(" Măng không đào thì lớn thành tre.");say_(sb);sfx(SFX_HOE);actT=10;gainxp(SK_FARM,1);botDirty=1;return;}
    if(!(S.gear&G_RIU)){say_("Cần có rìu mới chặt được tre. Bác Thiết ở lò rèn có bán.");sfx(SFX_BAD);return;}
    if(st==2){if(!use(2))return;S.nd[i]=3;addi(&S.pan[P_TRE],1);addi(&S.pan[P_CUI],1);say_("Tre còn non, chặt được 1 cây tre, 1 bó củi.");sfx(SFX_HOE);actT=10;gainxp(SK_FARM,1);botDirty=1;return;}
    int need=sklv(SK_FARM)>=3?2:3;if(!use(2))return;hitN[i]++;sfx(SFX_HOE);actT=10;
    if(hitN[i]<need){sbeg();sadd("Cốc! Bổ thêm ");snum(need-hitN[i]);sadd(" nhát nữa.");say_(sb);return;}
    hitN[i]=0;S.nd[i]=3;addi(&S.pan[P_TRE],3);addi(&S.pan[P_CUI],2);gainxp(SK_FARM,4);say_("Bụi tre đổ! Được 3 cây tre, 2 bó củi. Gốc tre sẽ mọc lại.");botDirty=1;return;}
  if(k==K_SEN){int s=senKind();
    if(s<0){say_("Mùa đông sen ngủ dưới bùn. Tháng Tư sen mới lên.");return;}
    if(s==0){say_("Sen tàn rồi, chỉ còn lá. Hè sang năm sen lại nở.");return;}
    if(S.nd[i]){say_("Khóm sen này vừa hái. Mai kia lại có.");return;}
    if(!use(1))return;S.nd[i]=2;if(s==1)gotGood(P_SEN,rn(3)?1:2);else gotGood(P_HATSEN,3);
    sadd(s==1?" Sen mọc trong bùn mà hoa vẫn thơm.":" Gương sen có hạt sen.");say_(sb);sfx(SFX_PICK);actT=10;botDirty=1;return;}
  if(k==K_CHE||k==K_CHENHA){
    if(k==K_CHENHA&&!(S.tea>>teaIdx(i)&1)){
      if(!S.pan[P_CHEGIONG]){say_("Chỗ trồng chè. Mua cây chè giống ở nhà ông lang trên đồi núi, hoặc cô Hằng ở phố huyện.");return;}
      if(!use(2))return;S.pan[P_CHEGIONG]--;S.tea|=1<<teaIdx(i);S.nd[i]=7;say_("Đã trồng cây chè. Chè lâu năm, lớn rồi thì hái búp mãi.");sfx(SFX_HOE);actT=10;gainxp(SK_FARM,2);botDirty=1;return;}
    if(k==K_CHENHA&&S.nd[i]>3){say_("Cây chè còn nhỏ, chưa hái được.");return;}
    if(!teaSeason()){say_("Mùa đông chè nghỉ. Xuân sang chè mới ra búp.");return;}
    if(S.nd[i]){say_("Búp chè chưa ra. Vài hôm nữa nhé.");return;}
    if(!use(1))return;S.nd[i]=3;gotGood(P_CHE,2);sadd(" Hái một tôm hai lá: búp non với hai lá.");say_(sb);sfx(SFX_PICK);actT=10;gainxp(SK_FARM,1);botDirty=1;return;}
  {int h=k-K_H0,p=P_NGAICUU+h;
    if(!herbIn(h)||S.nd[i]){say_(S.hseen>>h&1?"Cây thuốc này chưa hái được. Mỗi thứ có mùa riêng.":"Một cây nhỏ. Chưa đến mùa hái.");return;}
    if(!use(1))return;S.nd[i]=4;addi(&S.pan[p],1);sfx(herbd[h].dig?SFX_HOE:SFX_PICK);actT=10;botDirty=1;
    if(!(S.hseen>>h&1)){S.hseen|=1<<h;dialog(pan[p].n,herbd[h].t,PLAY);return;}
    sbeg();sadd(herbd[h].dig?"Đào được 1 củ ":"Hái được 1 nắm ");addlow(pan[p].n);sadd(".");say_(sb);}
}
/* cỏ dại trên ô đất trống: phải có liềm */
static int weedAct(int i){if(i<0||!(S.weed>>i&1)||S.p[i].st)return 0;
  if(!(S.gear&G_LIEM)){say_("Cỏ dại mọc kín ô đất. Cần có liềm để phát cỏ. Bác Thiết ở lò rèn có bán.");sfx(SFX_BAD);return 1;}
  if(!use(1))return 1;S.weed&=~(1ull<<i);addi(&S.pan[P_CO],1);gainxp(SK_FARM,1);say_("Phát sạch cỏ, được 1 bó cỏ. Cỏ cho lợn ăn được.");sfx(SFX_HOE);actT=10;botDirty=1;return 1;}
/* vò rượu (0) và chum ướp trà (1) ngoài sân: 0 để không, 1 xong chờ lấy, 2-3 đang ủ */
static void brewAct(int b){u8*v=&S.brew[b];
  if(*v==1){*v=0;if(b==0){addi(&S.pan[P_RUOU],2);say_("Rượu gạo xong! Được 2 chai rượu. Đem bán ở chợ được giá.");}else{addi(&S.pan[P_TRASEN],1);say_("Trà sen thơm ngát! Được 1 gói trà sen.");}sfx(SFX_WIN);gainxp(SK_COOK,4);botDirty=1;return;}
  if(*v){sbeg();sadd(b?"Trà đang ướp trong chum, mai lấy.":"Rượu đang ủ trong vò, còn ");if(!b){snum(*v-1);sadd(" ngày nữa.");}say_(sb);return;}
  if(b==0){if(S.item[RICE]<3||S.pan[P_CUI]<2){dialog("Vò rượu","Nấu rượu gạo cần 3 thóc và 2 bó củi (chặt tre có củi).|Gạo nấu chín, rắc men, ủ vài hôm rồi đun cất thành rượu. Rượu là để bán, để cúng lễ và biếu người lớn. Trẻ con không uống rượu nhé.",PLAY);return;}
    if(!use(3))return;S.item[RICE]-=3;S.pan[P_CUI]-=2;*v=3;say_("Đã nấu gạo, rắc men vào vò. Hai hôm nữa có rượu.");}
  else{if(S.pan[P_SEN]<2||S.pan[P_CHE]<2){dialog("Chum ướp trà","Ướp trà sen cần 2 bông sen và 2 búp chè.|Người xưa đặt chè vào trong bông sen một đêm cho chè ngấm hương sen. Trà sen là thứ trà quý nhất.",PLAY);return;}
    if(!use(2))return;S.pan[P_SEN]-=2;S.pan[P_CHE]-=2;*v=2;say_("Đã ướp chè vào bông sen trong chum. Sáng mai có trà sen.");}
  sfx(SFX_PICK);actT=10;botDirty=1;}
/* biếu đồ quê */
static void giveGood(int i,int p){const Person*q=&ppl[i];int g=p-NPAN1;if(!S.pan[p]||gifted[i]){sfx(SFX_BAD);return;}
  int f=festToday()>=0?2:1,d;sbeg();
  if(ghate[g]>>i&1){sadd(i==N_SU?"Nhà chùa không dùng rượu. Con mang về nhé.":"Cháu còn bé, không uống rượu đâu!");dialog(q->name,sb,PLAY);sfx(SFX_BAD);return;}
  S.pan[p]--;gifted[i]=1;
  if(glove[g]>>i&1){d=8;sadd("Ôi, ");addlow(pan[p].n);sadd(" đây rồi! Đúng thứ ta thích. Cảm ơn cháu nhiều lắm.");}else{d=2;sadd("Cảm ơn nhé, quý hóa quá.");}
  if(f>1)sadd("|Ngày lễ được biếu quà, ai cũng vui gấp đôi!");
  addfr(i,d*f);dialog(q->name,sb,PLAY);sfx(SFX_PICK);}
/* vẽ chỗ khai thác, cỏ dại, vò rượu, chum trà */
static void natureDraw(void){
  for(int i=0;i<NNODE;i++){if(nodes[i].z!=zone)continue;int k=nodes[i].k,x=nodes[i].x*16+8,y=nodes[i].y*16+14,sp=-1;
    if(x-camx<-40||x-camx>300||y-camy<-10||y-camy>270)continue;
    if(k==K_TRE){int st=treStage(i);if(st==3)sp=SP_BAMBOO0+(i&1);else if(st==2)sp=SP_TRENON;else{push(SP_STUMP,x,y,0,y);if(st==1)push(SP_MANG,x+6,y+1,0,y+1);continue;}}
    else if(k==K_SEN){int s=senKind();if(s<0)continue;sp=s==0||S.nd[i]?SP_SENLA:s==1?SP_SENHOA:SP_SENGUONG;y+=4;}
    else if(k==K_CHE||k==K_CHENHA){if(k==K_CHENHA&&!(S.tea>>teaIdx(i)&1))continue;sp=k==K_CHENHA&&S.nd[i]>3?SP_CHE0:!S.nd[i]&&teaSeason()?SP_CHE2:SP_CHE1;}
    else{int h=k-K_H0;sp=herbIn(h)&&!S.nd[i]?SP_H_NGAICUU+h:SP_H_MAM;}
    push(sp,x,y,0,y);}
  if(zone==Z_FARM){push(S.brew[0]>=2?SP_VORUOU1:SP_VORUOU,SPOT_RUOU_X,SPOT_RUOU_Y,0,SPOT_RUOU_Y);push(S.brew[1]?SP_CHUMTRA1:SP_CHUMTRA,SPOT_TRA_X,SPOT_TRA_Y,0,SPOT_TRA_Y);}
}
