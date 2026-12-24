/* Trường Mây - giai đoạn 7: lễ hội theo lịch ở bệ đá sân trường, và Làng Ven Đê ngày Tết (ông Bảy chở về từ Bến mây).
   Mở khi S.quest==Q_DONE. S.fest: bit 0..6 lễ hội đã dự, bit 7 đã ăn Tết trọn vẹn ở làng. S.tet: việc đã làm trong Tết này (xóa vào tháng Sáu) */
enum{DF_FEST=32,DF_TET=64};
enum{FK_QUIZ,FK_STIR,FK_RUNE,FK_OFFER};
typedef struct{u8 m,d,kind,rune;const char*name,*when,*intro,*done;Quiz q;u8 rk,rn;}Fest;
static const Fest fest[]={
 {1,15,FK_RUNE,12,"Tết Nguyên tiêu","Rằm tháng Giêng","Rằm tháng Giêng là Tết Nguyên tiêu, đêm trăng tròn đầu tiên của năm. Các cụ nói: “Lễ quanh năm không bằng Rằm tháng Giêng.”|Tối nay cả trường treo đèn lồng đón trăng. Con vẽ một chiếc đèn lồng góp vui nhé!",
  "Chiếc đèn lồng của con được treo ngay giữa sân! Đêm rằm, người ta ngắm trăng, đọc thơ, cầu một năm yên lành.",{0},255,20},
 {3,3,FK_STIR,0,"Tết Hàn thực","Mồng 3 tháng Ba","Mồng ba tháng Ba là Tết Hàn thực. Nhà nào cũng làm bánh trôi, bánh chay dâng ông bà.|Bánh trôi nặn tròn, nhân là viên đường đỏ. Thả vào nồi nước sôi, bánh nổi lên là chín. Con canh nồi giúp bà Mơ nhé!",
  "Bánh nổi rồi, trắng tròn như viên ngọc!|Bà Hồ Xuân Hương có bài thơ “Bánh trôi nước”, mượn chiếc bánh để nói về tấm lòng son của người phụ nữ.",{0},I_TRA,1},
 {3,10,FK_QUIZ,0,"Giỗ Tổ Hùng Vương","Mồng 10 tháng Ba","“Dù ai đi ngược về xuôi, nhớ ngày Giỗ Tổ mồng mười tháng Ba.”|Các vua Hùng là những vị vua đầu tiên dựng nên nước Văn Lang. Hôm nay cả nước cùng nhớ ơn các vua.",
  "",{"Theo truyện xưa, các vua Hùng là con cháu của ai?",{"Sơn Tinh và Mị Nương","Lạc Long Quân và Âu Cơ","Thánh Gióng"},1,"Mẹ Âu Cơ sinh bọc trăm trứng, người con cả làm vua Hùng. Vì thế ta gọi nhau là “đồng bào”, nghĩa là cùng một bọc."},255,20},
 {5,5,FK_QUIZ,0,"Tết Đoan Ngọ","Mồng 5 tháng Năm","Mồng năm tháng Năm là Tết Đoan Ngọ, còn gọi là Tết giết sâu bọ.|Sáng sớm cả nhà ăn rượu nếp, hoa quả chua. Đến giờ Ngọ thì đi hái lá thuốc, vì lúc ấy nắng mạnh nhất, lá thuốc tốt nhất.",
  "",{"Giờ Ngọ là lúc nào trong ngày?",{"Sáng sớm","Nửa đêm","Giữa trưa"},2,"Giờ Ngọ là từ 11 giờ tới 1 giờ trưa. Người xưa chia một ngày đêm thành 12 giờ, gọi theo tên 12 con giáp."},I_LASAO,3},
 {7,15,FK_OFFER,0,"Lễ Vu Lan","Rằm tháng Bảy","Rằm tháng Bảy là lễ Vu Lan, ngày nhớ ơn cha mẹ, ông bà.|Hôm nay ai cũng nghĩ tới người thân. Con thả một ngọn đèn hoa đăng, gửi lời thương tới bà nhé.",
  "Ngọn đèn trôi đi, sáng như một vì sao nhỏ. Bà ở nơi xa chắc đang mỉm cười.|“Công cha như núi Thái Sơn, nghĩa mẹ như nước trong nguồn chảy ra.”",{0},I_NGOC,1},
 {8,15,FK_RUNE,13,"Tết Trung thu","Rằm tháng Tám","Rằm tháng Tám là Tết Trung thu, Tết của trẻ con. Trăng đêm nay tròn và sáng nhất năm.|Trẻ con rước đèn, phá cỗ, xem múa lân. Con vẽ một chiếc đèn ông sao năm cánh nhé!",
  "Đèn ông sao đẹp quá! Rước đèn xong thì phá cỗ: bánh nướng, bánh dẻo, bưởi, hồng. Nhìn lên trăng xem, có thấy chú Cuội ngồi gốc đa không?",{0},I_COM,2},
 {12,23,FK_QUIZ,0,"Tiễn ông Táo","23 tháng Chạp","Hăm ba tháng Chạp, ông Công ông Táo về trời, kể với Ngọc Hoàng chuyện trong nhà suốt một năm.|Nhà nào cũng lau bếp thật sạch, làm mâm cỗ tiễn ông. Từ hôm nay ông Bảy cũng nhận chở học trò về quê ăn Tết.",
  "",{"Ông Táo cưỡi con gì về trời?",{"Cá chép","Con hạc","Con rồng"},0,"Cúng xong, người ta thả cá chép ra sông, hồ. Cá chép vượt Vũ Môn hóa rồng, đưa ông Táo lên trời."},255,20}};
enum{NFEST=sizeof fest/sizeof fest[0]};
static int dayMonth(int day){return (day+2)/10%12+1;} static int dayNgay(int day){return dates[(day+2)%10];}
static int festOf(int day){for(int f=0;f<NFEST;f++)if(fest[f].m==dayMonth(day)&&fest[f].d==dayNgay(day))return f;return -1;}
static int festToday(void){return S.quest==Q_DONE?festOf(S.day):-1;}
static int festOpen(void){return festToday()>=0&&!(S.dayf&DF_FEST);}
static int nfest(void){int n=0;for(int f=0;f<8;f++)n+=S.fest>>f&1;return n;}
static int festGoK;   /* việc sẽ làm khi đọc xong lời dẫn: 1 câu hỏi, 2 nồi, 3 vẽ, 4 thả đèn, 5 về làng, 6 về trường, 7 câu hỏi Tết, 8 nồi bánh chưng, 9 xin chữ */
static const Quiz*tetQ;static int tetBit;
static void festDone(int ok,const char*why){int f=festToday();const Fest*e=&fest[f];S.dayf|=DF_FEST;S.fest|=1<<f;pts(ok?10:5);reward(e->rk,e->rn);sfx(SFX_WIN);
  sbeg();if(why){sadd(ok?"Đúng rồi! ":"Chưa đúng rồi. ");sadd(why);}else sadd(e->done);sadd("|Dự hội xong! ");sayReward(e->rk,e->rn);sadd(ok?" Nhà thêm 10 điểm.":" Nhà thêm 5 điểm.");dialog(e->name,sb,A_NONE);save();}
static void tableAct(void){int f=festToday();
  if(S.quest!=Q_DONE){dialog("Bệ đá","Một cái bệ đá lớn giữa sân. Ngày hội, cả trường bày cỗ ở đây.",A_NONE);return;}
  if(f>=0&&!(S.dayf&DF_FEST)){festGoK=fest[f].kind==FK_QUIZ?1:fest[f].kind==FK_STIR?2:fest[f].kind==FK_RUNE?3:4;sfx(SFX_BELL);dialog(fest[f].name,fest[f].intro,A_FEST);return;}
  if(f>=0){dialog(fest[f].name,"Mâm cỗ còn đầy bánh trái. Hội hôm nay vui quá!",A_NONE);return;}
  for(int d=1;d<=120;d++){int g=festOf(S.day+d);if(g>=0){sbeg();sadd("Bệ đá bày cỗ ngày hội. Hội sắp tới: ");sadd(fest[g].name);sadd(", ");sadd(fest[g].when);sadd(" (còn ");snum(d);sadd(" ngày).");dialog("Bệ đá",sb,A_NONE);return;}}}
/* ------------------------------------------------------------ Làng Ven Đê ngày Tết */
enum{TB_ALTAR=1,TB_NEU=2,TB_BANH=4,TB_CHU=8,TB_LIXI=16,TB_TI=32,TB_LOC=64,TB_ALL=127};
static int inTet;static Warp tetW;
static int tetTime(void){return S.quest==Q_DONE&&((month()==12&&ngay()>=23)||(month()==1&&ngay()<=5));}
static int ntet(void){int n=0;for(int b=0;b<7;b++)n+=S.tet>>b&1;return n;}
static const Quiz tetNeuQ={"Ngày Tết người ta dựng cây nêu trước sân để làm gì?",{"Để phơi quần áo","Để xua điều xấu, đón điều lành","Để buộc trâu"},1,
  "Truyện kể: bóng nêu che tới đâu là đất của người tới đó, quỷ dữ không dám vào. Khánh đất kêu leng keng để nhắc chúng."};
static const Quiz tetTiQ={"Tí đố bạn nhé: “Mồng một Tết cha, mồng hai Tết mẹ, mồng ba Tết...” ai?",{"Tết bạn","Tết ông bà","Tết thầy"},2,
  "Mồng ba Tết thầy: ngày đi chúc Tết thầy cô giáo, để nhớ ơn người dạy mình nên người."};
static void tetDone(int bit,const char*name,const char*text,int ptsN){S.tet|=bit;pts(ptsN);sfx(SFX_WIN);sbeg();sadd(text);
  if((S.tet&TB_ALL)==TB_ALL&&!(S.fest&128)){S.fest|=128;pts(20);sadd("|Thế là bạn đã ăn một cái Tết trọn vẹn ở làng! Nhà thêm 20 điểm.");}
  dialog(name,sb,A_NONE);botDirty=1;save();}
static void tetTalk(int i){const char*nm=npcName[i];
  switch(i){
  case N_CHIEF:if(S.tet&TB_NEU)dialog(nm,"Cây nêu đứng vững rồi. Năm mới chúc cháu mạnh khỏe, học hành tấn tới!",A_NONE);
    else{tetQ=&tetNeuQ;tetBit=TB_NEU;festGoK=7;dialog(nm,"Cháu về ăn Tết đấy à! Lại đây giữ giúp bác cây nêu.|Cây nêu là cây tre cao, để nguyên ngọn lá, treo dải vải đỏ và cái khánh đất. Bác đố cháu một câu nhé.",A_FEST);}break;
  case N_BACA:if(S.tet&TB_BANH)dialog(nm,"Bánh chưng xanh, dưa hành, thịt mỡ: thiếu một thứ là chưa thành Tết. Cháu ăn thêm đi!",A_NONE);
    else{festGoK=8;dialog(nm,"Bánh chưng gói bằng lá dong, gạo nếp, đỗ xanh, thịt lợn.|Hoàng tử Lang Liêu làm bánh chưng vuông như đất, bánh giầy tròn như trời để dâng vua cha.|Nồi bánh phải luộc suốt đêm, cả nhà ngồi canh. Cháu trông lửa, khuấy nước giúp bà nhé!",A_FEST);}break;
  case N_CUDO:if(S.tet&TB_CHU)dialog(nm,"Chữ Nhân của cháu, ông treo ngay cạnh câu đối đấy. Năm mới, chúc cháu chăm đọc sách!",A_NONE);
    else{festGoK=9;dialog(nm,"Đầu năm người ta xin chữ để cầu may: chữ Phúc, chữ Lộc, chữ Thọ...|Ông cho cháu chữ Nhân, nghĩa là “người”. Học gì thì học, trước hết phải học làm người tử tế. Cháu tô theo nét của ông nhé.",A_FEST);}break;
  case N_LUA:if(S.tet&TB_LIXI)dialog(nm,"Tết này vui quá! Cháu ra xem bà Cả luộc bánh chưng chưa?",A_NONE);
    else{S.money=S.money+20>9999?9999:S.money+20;tetDone(TB_LIXI,nm,"Năm mới, cô chúc cháu hay ăn chóng lớn, học giỏi, ngoan ngoãn!|Cô mừng tuổi cháu 20đ. Tiền mừng tuổi bỏ trong phong bao đỏ để lấy may cả năm. Nhận rồi, cháu nhớ chúc lại nhé.",3);}break;
  default:if(S.tet&TB_TI)dialog(nm,"Tí được mặc áo mới! Tối nay cả xóm ra đê xem pháo hoa đấy.",A_NONE);
    else{tetQ=&tetTiQ;tetBit=TB_TI;festGoK=7;dialog(nm,"A, bạn về rồi! Trên núi có vui không? Tí cũng muốn học phép!|Mà khoan, để Tí đố bạn một câu đã.",A_FEST);}}}
static int tetAct(int cx,int cy){
  if(zone!=Z_LANG)return 0;
  if(cy==SPOT_NHABA_Y&&(cx==SPOT_NHABA_X||cx==SPOT_NHABA_X+1)){
    if(S.tet&TB_ALTAR)dialog("Nhà bà","Hương trên bàn thờ vẫn thơm. Cây sáo trúc nằm yên bên ảnh bà.",A_NONE);
    else tetDone(TB_ALTAR,"Nhà bà","Bàn thờ sáng đèn, có mâm ngũ quả: chuối, bưởi, cam, quất, hồng. Bạn thắp một nén hương, đặt cây sáo trúc bên ảnh bà.|“Bà ơi, con học được phép rồi. Con vẫn nghe được tiếng đất như bà.” Khói hương bay lên, thơm và ấm.",5);
    return 1;}
  if(cx==SPOT_NEU_X&&cy==SPOT_NEU_Y){dialog("Cây nêu","Cây tre cao vút, ngọn còn nguyên lá. Dải vải đỏ bay phần phật, khánh đất kêu leng keng trong gió.",A_NONE);return 1;}
  if(cx==SPOT_DAO_X&&cy==SPOT_DAO_Y){dialog("Cây đào","Đào nở hồng cả góc sân. Miền Bắc chơi hoa đào, miền Nam chơi hoa mai. Hoa nở đúng Tết là cả năm may mắn.",A_NONE);return 1;}
  if(cy==SPOT_DALANG_Y&&(cx==SPOT_DALANG_X||cx==SPOT_DALANG_X+1)){
    if(S.tet&TB_LOC)dialog("Cây đa đầu làng","Cây đa đầu làng xanh um. Cành lộc bạn hái đã cắm ở nhà bà rồi.",A_NONE);
    else{give(I_HATSAM,1);tetDone(TB_LOC,"Cây đa đầu làng","Đầu năm người ta hái lộc: xin một cành non mang về nhà, mong cả năm tươi tốt. Bạn chỉ xin một chồi nhỏ thôi.|Dưới gốc đa có một hạt sâm mây ai đánh rơi. Lộc đầu năm đây rồi!",3);}
    return 1;}
  return 0;}
/* ông Bảy: ở Bến mây mấy ngày Tết thì chở về làng; ở làng thì chở về trường. Trả 1 nếu đã lo xong câu chuyện */
static int tetBay(void){
  if(zone==Z_LANG){festGoK=6;dialog(npcName[N_BAY],ntet()>=7?"Ăn Tết trọn vẹn rồi nhỉ! Lên đò, ông chở cháu về trường.":"Cháu muốn về trường rồi à? Chưa chúc Tết hết mọi người thì mai ông lại chở về. Lên đò nào!",A_FEST);return 1;}
  if(zone==Z_BEN&&tetTime()&&!(S.dayf&DF_TET)){festGoK=5;dialog(npcName[N_BAY],"Tết đến nơi rồi! Trường cho học trò về quê ăn Tết đấy.|Lên đò, ông chở cháu về Làng Ven Đê. Chiều ông lại đón cháu lên núi.",A_FEST);return 1;}
  return 0;}
static void festRuneDone(void){
  if(runeMode==5){tetDone(TB_CHU,npcName[N_CUDO],"Nét chắc lắm! Chữ viết bằng mực tàu trên giấy đỏ. Ngày Tết, ông đồ ngồi bên hè phố viết chữ, viết câu đối cho mọi nhà.|Cháu mang chữ Nhân này về treo ở góc học tập nhé.",5);return;}
  festDone(1,0);}
static void festStirDone(void){
  if(stirHome==3){S.energy=EMAX;tetDone(TB_BANH,npcName[N_BACA],"Bánh rền rồi! Bà bóc một cái cho cháu ăn nóng nhé. Thơm mùi lá dong, mùi nếp mới chưa?|Ăn miếng bánh chưng nóng, bạn thấy khỏe hẳn ra!",5);return;}
  festDone(1,0);}
static void festQuizDone(int ok){
  if(festOn==2){const char*nm=npcName[tetBit==TB_NEU?N_CHIEF:N_TI];static char b[420];int n=0;for(const char*c=ok?"Đúng rồi! ":"Chưa đúng rồi. ";*c;)b[n++]=*c++;for(const char*c=tetQ->why;*c;)b[n++]=*c++;
    for(const char*c=tetBit==TB_NEU?"|Bác mừng tuổi cháu 10đ. Cảm ơn cháu đã giúp một tay!":"|Tí chia cho bạn nắm hạt cỏ sao Tí nhặt được ngoài đê này!";*c;)b[n++]=*c++;b[n]=0;
    if(tetBit==TB_NEU)S.money=S.money+10>9999?9999:S.money+10;else give(I_HATSAO,2);festOn=0;tetDone(tetBit,nm,b,ok?5:3);return;}
  festOn=0;festDone(ok,fest[festToday()].q.why);}
static void festGo(void){int f=festToday();
  switch(festGoK){
  case 1:quizCur=&fest[f].q;quizName=fest[f].name;festOn=1;mode=QUIZ;sel=0;break;
  case 2:stirStart(2,0);break;
  case 3:runeStart(fest[f].rune);runeMode=4;break;
  case 4:festDone(1,0);break;
  case 5:S.dayf|=DF_TET;inTet=1;placeNpcs();tetW=(Warp){0,0,0,0,Z_LANG,SPOT_LANGIN_X>>4,SPOT_LANGIN_Y>>4,1};mode=TRANS;transT=0;transW=&tetW;sfx(SFX_MOVE);break;
  case 6:inTet=0;placeNpcs();tetW=(Warp){0,0,0,0,Z_BEN,SPOT_START_X>>4,SPOT_START_Y>>4,1};mode=TRANS;transT=0;transW=&tetW;sfx(SFX_MOVE);break;
  case 7:quizCur=tetQ;quizName=npcName[tetBit==TB_NEU?N_CHIEF:N_TI];festOn=2;mode=QUIZ;sel=0;break;
  case 8:stirStart(3,0);break;
  case 9:runeStart(14);runeMode=5;break;}}
static const char*festTodo(void){static char tb[160];
  if(zone==Z_LANG)return ntet()>=7?"Chúc Tết đủ cả rồi! Ra bến gặp ông Bảy để về trường.":"Đi chúc Tết mọi người, thăm nhà bà. Xong thì ra bến gặp ông Bảy.";
  if(festOpen()){int n=0;const char*a[3]={"Hôm nay là ",fest[festToday()].name,"! Ra bệ đá ở sân trường dự hội."};for(int k=0;k<3;k++)for(const char*c=a[k];*c;)tb[n++]=*c++;tb[n]=0;return tb;}
  return 0;}
