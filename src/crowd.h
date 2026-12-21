/* Làng đông vui: trẻ con chơi trên bãi sông, ở chợ huyện; ngày chợ phiên có người bán, người mua, trẻ con theo mẹ đi chợ.
   Mỗi người kể một trò chơi dân gian hay một điều về chợ quê. Lời đổi theo ngày. */
enum{CW_BAI,CW_PHIEN,CW_HUYEN};
typedef struct{u8 npc,where;s16 sp;const char*name;const char*line[3];}Crowd;
static const Crowd crowd[]={
 {N_KID0,CW_BAI,SP_KID0_D0,"Cu Tũn",{"Em thả diều trên bãi sông! Diều có sáo tre, gió thổi kêu vi vu, nghe hay lắm.","Diều em tự làm: nan tre vót mỏng, dán giấy bản, buộc đuôi thật dài cho diều khỏi chao.","Chơi trên bãi thì vui, nhưng không được xuống sông tắm đâu nhé. Nước sông Hồng chảy xiết lắm!"}},
 {N_KID1,CW_BAI,SP_KID1_D0,"Bé Na",{"“Rồng rắn lên mây, có cây lúc lắc, có nhà điểm binh...” Anh chị chơi rồng rắn với bọn em không?","Bọn em bắt dế trong bãi cỏ. Dế mèn kêu “ri ri”, con nào cánh to là con khỏe.","Mẹ dặn: chơi gần bờ phải có người lớn, không lại gần chỗ nước sâu."}},
 {N_KID2,CW_BAI,SP_KID2_D0,"Thằng Cò",{"Em chơi đánh khăng: một que dài, một que ngắn. Lấy que dài đánh que ngắn bay thật xa!","Chiều chiều bọn em chăn trâu trên đê, nằm trên lưng trâu thổi sáo lá.","Bãi sông trồng ngô, trồng đỗ. Lũ về thì nước ngập, rút đi để lại phù sa màu mỡ."}},
 {N_KID3,CW_PHIEN,SP_KID3_D0,"Bé Hoa",{"Em theo mẹ đi chợ phiên, được mẹ mua cho cái kẹo kéo!","Em chơi ô ăn quan: kẻ ô trên đất, lấy sỏi làm quân, ai ăn được nhiều quân thì thắng.","Chợ phiên vui như hội! Có cả ông bán tò he nặn con giống bằng bột màu."}},
 {N_KID4,CW_PHIEN,SP_KID4_D0,"Cu Bin",{"Bịt mắt bắt dê vui lắm! Người bịt mắt đi tìm, ai bị bắt thì làm dê.","Mẹ em bán nón ở chợ. Em ngồi xem mẹ khâu nón, lá cọ trắng tinh.","Đi chợ về, mẹ hay mua cho em bánh đa, bánh gai. Ngon ơi là ngon!"}},
 {N_KID5,CW_HUYEN,SP_KID1_D0,"Bé Mai",{"Nhảy dây nè! Một, hai, ba, bốn... Em nhảy được hai mươi cái không vấp!","Chơi chuyền: tung quả bóng lên, nhặt que tre thật nhanh rồi bắt bóng. “Một mốt, một mốt...”","Phố huyện có hiệu sách. Em để dành tiền mua truyện tranh!"}},
 {N_KID6,CW_HUYEN,SP_KID2_D0,"Cu Tèo",{"Em chơi bi ở sân chợ. Viên bi ve xanh của em đẹp nhất!","Tối phố lên đèn, bọn em ngồi đợi tàu đi qua, sáng trưng cả một góc trời.","Em đá cầu giỏi lắm: cầu lông gà, đá bằng má trong bàn chân."}},
 {N_KHACH0,CW_PHIEN,SP_KHACH0_D0,"Chị bán rau",{"Rau tươi đây! Rau muống, rau cải, rau ngót, mới hái sáng nay còn đẫm sương.","Mua rau nhớ chọn rau non, lá xanh, cọng giòn. Rau héo là rau hái từ hôm qua đấy.","Nhà chị trồng rau ven sông, đất phù sa nên rau xanh tốt."}},
 {N_KHACH1,CW_PHIEN,SP_KHACH1_D0,"Bác bán nồi đất",{"Ai mua nồi đất, chum vại không? Nồi đất kho cá là ngon nhất!","Nồi niêu này nặn bằng đất sét, phơi khô rồi nung trong lò thật nóng mới cứng.","Ông bà ta nói: “Mua bán phải mặc cả”, nhưng đừng ép giá người ta quá."}},
 {N_KHACH2,CW_PHIEN,SP_KHACH2_D0,"Cụ bà đi chợ",{"Chợ quê họp theo phiên: ngày 3, ngày 8. Người các làng gánh hàng đến từ sáng tinh mơ.","Bà đi chợ mua miếng trầu, gói chè, rồi ngồi hàng nước nói chuyện với người quen.","Đi chợ phải dậy sớm. Chợ quê họp buổi sáng, trưa là tan rồi cháu ạ."}},
 {N_KHACH3,CW_PHIEN,SP_KHACH3_D0,"Cô bán nón",{"Ai mua nón lá không? Nón lá nhẹ, che nắng che mưa đều được.","Làm một chiếc nón phải phơi lá, là lá, xếp lá, khâu từng mũi chỉ. Khéo tay lắm mới làm được.","Nón đội đi làm đồng, đi chợ, cả quạt mát nữa đấy!"}},
 {N_KHACH4,CW_PHIEN,SP_KHACH4_D0,"Anh đi chợ",{"Anh gánh lợn con ra chợ bán. Chợ phiên đông vui, bán được giá!","Đi chợ phiên, ăn bát bún riêu nóng, uống bát nước chè xanh là vui cả ngày.","Ở chợ có trâu, bò, gà, vịt, lợn con, cả cây giống nữa. Cái gì cũng có."}},
 {N_KHACH5,CW_PHIEN,SP_KHACH5_D0,"Cụ ông bán gà",{"Gà trống thiến đây, mào đỏ, lông óng! Để dành cúng Tết là đẹp nhất.","Gà ta thả vườn, ăn thóc, bắt sâu, thịt chắc mà thơm.","Sáng nào gà trống cũng gáy “ò ó o” gọi cả làng dậy đi làm."}},
 {N_KHACH6,CW_PHIEN,SP_KHACH6_D0,"Cô bán hàng xáo",{"Cô làm hàng xáo: mua thóc về xay, giã thành gạo rồi mang ra chợ bán.","Gạo tám thơm, gạo nếp cái hoa vàng, gạo nào cô cũng có!","Hạt gạo là hạt ngọc. Ăn cơm đừng để rơi vãi cháu nhé."}}};
enum{NCROWD=sizeof crowd/sizeof crowd[0]};
static int crowdOf(int npc){for(int k=0;k<NCROWD;k++)if(crowd[k].npc==npc)return k;return -1;}
static void crowdMorning(void){
#define CS(i,n) do{const Crowd*c_=&crowd[crowdOf(i)];int on_=c_->where==CW_PHIEN?market():!rain;if(on_)nset(i,c_->sp,SPOT_##n##_X,SPOT_##n##_Y,0,SPOT_##n##_Z);else npc[i].z=255;}while(0)
  CS(N_KID0,KID0);CS(N_KID1,KID1);CS(N_KID2,KID2);CS(N_KID3,KID3);CS(N_KID4,KID4);CS(N_KID5,KID5);CS(N_KID6,KID6);
  CS(N_KHACH0,KHACH0);CS(N_KHACH1,KHACH1);CS(N_KHACH2,KHACH2);CS(N_KHACH3,KHACH3);CS(N_KHACH4,KHACH4);CS(N_KHACH5,KHACH5);CS(N_KHACH6,KHACH6);}
static int crowdTalk(int npc){int k=crowdOf(npc);if(k<0)return 0;if(crowd[k].where!=CW_BAI&&tmin>=1020&&npc>=N_KHACH0){dialog(crowd[k].name,"Chiều rồi, dọn hàng về thôi. Phiên sau lại ra chợ nhé!",PLAY);return 1;}dialog(crowd[k].name,crowd[k].line[(S.day+k)%3],PLAY);return 1;}
