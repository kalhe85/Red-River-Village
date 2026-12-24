/* Trường Mây - vẽ màn hình cho đời sống ở trường: câu hỏi, khuấy nồi, cửa hàng, sổ tay */
static int housePts(int h){if(h==S.house&&S.quest>=Q_CLASS1)return S.pts;int d=S.played,e=d>40?d-40:0;return 12+(d-e)*(12+(h&1))+e*(3+(h&1))+hash(h*977+S.played)%9;}   /* ba nhà kia mỗi ngày thêm 12-13 điểm; sau ngày chơi thứ 40 (truyện đã xong, bài học chỉ còn ôn) thì chậm lại còn 3-4 điểm để nhà mình không bị bỏ xa */
static void topQuiz(void){fb=fbTop;panel(6,110,244,78);const char*n=festOn&&quizName?quizName:npcName[sjNpc[sjToday()]];int w=textw(n);fill(14,102,w+12,16,C_K1);fill(15,103,w+10,14,C_H0);text(20,103,n,C_Q0);
  wrap(16,120,224,quizCur->q,C_K0,14,999);}
static void topStir(void){fb=fbTop;panel(8,140,240,46);wrap(16,146,224,stirHit>=3?"Xong rồi! Thơm quá.":"Khuấy đều tay! Que khuấy vào vạch xanh thì bấm A hoặc chạm màn hình.",C_K0,14,999);}
static void botStir(void){paper();textc(128,12,stirHome==3?"Canh nồi bánh chưng":stirHome==2?"Luộc bánh trôi":stirHome?"Nấu ở nhà":"Lớp Bào chế",C_H0);fb=fbBot;big(SP_NOI,98,30,3);
  fill(27,110,202,14,C_K1);fill(28,111,200,12,C_L0);if(stirHit<3)fill(28+stirZone,111,stirW(),12,C_V1);
  {int x=28+stirX();fill(x-2,105,5,24,C_K0);fill(x-1,106,3,22,stirMiss?C_E2:C_Z1);}
  for(int k=0;k<3;k++){fill(104+k*20,138,12,12,C_K1);fill(105+k*20,139,10,10,k<stirHit?C_V2:C_L0);}
  hint(stirHit>=3?"Xong rồi!":"Que vào vạch xanh thì bấm A hoặc chạm");}
static void botShop(void){paper();shopBuild();
  static const char*const tab[4]={"Mua","Bán","Đồ nhà","Xong"};
  for(int k=0;k<4;k++){int x=6+k*49,on=k==shopTab;fill(x,8,46,18,C_K1);fill(x+1,9,44,16,on?C_S3:C_L3);textc(x+23,10,tab[k],on?C_E0:C_K1);}
  sbeg();snum(S.money);sadd("đ");textr(246,10,sb,C_H0);
  int top=shopSel>4?shopSel-4:0;
  if(!shopN)textc(128,80,shopTab==2?"Đã mua hết đồ trang trí rồi!":"Chưa có gì để bán.",C_K2);
  if(shopTab==2){for(int r=0;r<5&&top+r<shopN;r++){const Deco*d=&deco[shopL[top+r]];int y=34+r*24,on=top+r==shopSel;fill(10,y,236,22,C_K1);fill(11,y+1,234,20,on?C_S3:C_L3);
      text(16,y+4,d->name,on?C_E0:C_K0);sbeg();snum(d->price);sadd("đ");textr(240,y+4,sb,S.money>=d->price?C_H0:C_K2);}
    hint("A: mua về bày ở gian nhà sàn · B: xong");return;}
  for(int r=0;r<5&&top+r<shopN;r++){int k=shopL[top+r],y=34+r*24,on=top+r==shopSel;fill(10,y,236,22,C_K1);fill(11,y+1,234,20,on?C_S3:C_L3);
    spr(item[k].icon,14,y+3,0);text(36,y+4,item[k].name,on?C_E0:C_K0);
    sbeg();snum(shopTab?item[k].sell:item[k].buy);sadd("đ");textr(190,y+4,sb,C_H0);sbeg();sadd("có ");snum(*itp(k));textr(240,y+4,sb,C_K2);}
  hint(shopTab?"A: bán một cái · B: xong":"A: mua một cái · B: xong");}
static void botBook(void){paper();bookBuild();
  static const char*const tab[NBOOK]={"Túi đồ","Bạn bè","Môn học","Phép","Bốn nhà"};static const u8 hc[4]={C_U2,C_E2,C_H2,C_Z1};
  for(int k=0;k<NBOOK;k++){int x=1+k*51,on=k==bookPage;fill(x,6,50,18,C_K1);fill(x+1,7,48,16,on?C_S3:C_L3);textc(x+25,8,tab[k],on?C_E0:C_K1);}
  if(bookPage==0){
    if(!bookN)textc(128,80,"Túi còn trống.",C_K2);
    for(int i=0;i<bookN;i++){int k=bookL[i],x=6+(i/6)*123,y=30+(i%6)*20,on=i==bookSel;if(on){fill(x,y,121,19,C_K1);fill(x+1,y+1,119,17,C_S3);}
      spr(item[k].icon,x+2,y+2,0);text(x+21,y+3,item[k].name,on?C_E0:C_K0);sbeg();snum(*itp(k));textr(x+118,y+3,sb,C_H0);}
    if(bookN)text(10,153,item[bookL[bookSel]].desc,C_K1);
    sbeg();snum(S.money);sadd("đ");textr(246,170,sb,C_H0);text(10,170,"L/R: lật trang · B: đóng",C_K2);}
  else if(bookPage==1){
    for(int p=0;p<NPP;p++){int y=28+p*13,on=p==bookP;if(on){fill(8,y+1,240,13,C_K1);fill(9,y+2,238,11,C_S3);}text(14,y,npcName[pnpc[p]],on?C_E0:C_K0);if(erCur(p))text(84,y,"!",C_E2);   /* dấu ! : đang nhận việc của người này */for(int h=0;h<5;h++)spr(h<hearts(p)?SP_I_TIM:SP_I_TIM0,110+h*12,y+4,0);
      sbeg();sadd("truyện ");snum(S.told[p]);sadd("/");snum(NTALE);textr(244,y,sb,C_K2);}
    if(S.pet){int y=28+NPP*13;text(14,y,npcName[N_NGHE],C_H0);for(int h=0;h<5;h++)spr(h<S.bond/HP?SP_I_TIM:SP_I_TIM0,110+h*12,y+4,0);}
    hint(erCur(bookP)?erCur(bookP)->brief:S.told[bookP]?"A: nghe lại truyện · B: đóng":"Thân thêm tim để nghe truyện");}
  else if(bookPage==2){
    for(int j=0;j<NSJ;j++){int y=32+j*20,td=j==sjToday()&&S.quest==Q_DONE;text(14,y,sjName[j],td?C_E0:C_K0);
      sbeg();if(S.quest<Q_DONE)sadd("chưa mở");else{sadd("bài ");snum(S.les[j]);sadd("/");snum(sjN[j]);}text(104,y,sb,C_K1);
      if(td)text(170,y,lessonOpen()?"hôm nay":"học rồi",lessonOpen()?C_E0:C_H0);}
    sbeg();sadd("Truyện đã nghe: ");snum(ntold());sadd("/");snum(NPP*NTALE);text(14,141,sb,C_K1);
    if(S.quest==Q_DONE){sbeg();sadd("Bí mật: ");snum(nsec());sadd("/");snum(NSEC);textr(244,141,sb,C_H0);sbeg();sadd("Việc nhờ: ");snum(nerr());sadd("/");snum(NPP*3);textr(244,154,sb,C_H0);sbeg();sadd("Hội: ");snum(nfest());sadd("/8");textr(244,127,sb,C_H0);}
    sbeg();sadd("Ngày thứ ");snum(S.played+1);sadd(" ở trường");text(14,154,sb,C_K1);
    if(S.quest==Q_DONE){sbeg();sadd("Dấu ấn: ");if(!nseal())sadd("chưa có");for(int c=0,n=0;c<4;c++)if(S.cv[c]>>15){if(n++)sadd(", ");sadd(sealName[c]);}text(14,127,sb,C_E0);}hint("L/R: lật trang · B: đóng");}
  else if(bookPage==3){
    if(!nspell())textc(128,80,"Chưa học phép nào.",C_K2);
    if(!S.sp2)bookSp=0;
    for(int j=0;j<6;j++){int k=bookSp*6+j,y=27+j*23;if(!hasSp(k)){if(nspell())text(32,y+5,"Chưa học",C_K2);continue;}
      spr(spIcon[k],10,y+3,0);text(32,y,spName[k],C_E0);text(32,y+11,spNote[k],C_K1);}
    hint(S.sp2?(bookSp?"A: xem 6 phép đầu · B: đóng":"A: xem 6 phép sau · B: đóng"):"L/R: lật trang · B: đóng");}
  else{int mx=1;for(int h=0;h<4;h++)if(housePts(h)>mx)mx=housePts(h);
    for(int h=0;h<4;h++){int y=34+h*32,v=housePts(h),me=h==S.house&&S.quest>=Q_CLASS1;fill(12,y,14,14,C_K1);fill(13,y+1,12,12,hc[h]);
      sbeg();sadd("Nhà ");sadd(houseName[h]);if(me)sadd(" (nhà mình)");text(32,y-2,sb,me?C_E0:C_K0);
      fill(32,y+13,152,8,C_K1);fill(33,y+14,150,6,C_L0);fill(33,y+14,v*150/mx,6,hc[h]);sbeg();snum(v);sadd(" điểm");textr(246,y+9,sb,C_H0);}
    if(S.quest==Q_DONE){sbeg();sadd("Đồ nhà: ");snum(ndeco());sadd("/");snum(NDECO);sadd("  ·  Đã góp đắp đê: ");snum(S.gdn*50);sadd("đ");textc(128,154,sb,C_K1);}
    hint("L/R: lật trang · B: đóng");}}
