/* Trường Mây - đời sống ở trường (giai đoạn 3): đồ trong túi, bạn bè và thầy cô (tim, truyện kể), 5 môn học,
   bào chế, nghê con, chợ chân núi. Mở ra sau khi xong chương 1 (S.quest==Q_DONE). Phần vẽ ở lifeui.h */
static void runeStart(int k);static void save(void);static int caveOpen(int c);static int festOn;static const char*quizName;   /* câu hỏi ngày hội: tên hiện trên khung thay cho tên thầy cô */
static void festQuizDone(int ok);static void festStirDone(void);
static int erHold;   /* bộ tự chơi thử bật lên để tạm chưa có việc nhờ và bài Bùa chú mới */
static int errandTalk(int i);static int errandTell(int i);static const char*const buaIntro[6];static const char*const buaDone[6];static int runeMode;   /* 0 chương 1, 1 học phép mới, 2 ôn nét cũ (một lượt, không có nét mờ), 3 phép của chương 2-4 */
/* ------------------------------------------------------------ đồ trong túi */
enum{I_HATSAO,I_LASAO,I_HATDEN,I_HATSAM,I_HOADEN,I_SAM,I_TRA,I_CAO,I_NUOC,I_COM,I_NGOC,NIT};
typedef struct{const char*name;s16 icon;u8 buy,sell;const char*desc;}Item;
static const Item item[NIT]={
 {"Hạt cỏ sao",SP_I_HAT,5,0,"Gieo ở vườn. 3 ngày thì hái được lá."},
 {"Lá cỏ sao",SP_I_LA,0,12,"Nấu trà, cho nghê con ăn, hoặc bán."},
 {"Hạt hoa đèn",SP_I_HATDEN,12,0,"Gieo ở vườn. 4 ngày thì nở hoa."},
 {"Hạt sâm mây",SP_I_HATSAM,25,0,"Gieo ở vườn. 6 ngày mới được củ."},
 {"Hoa đèn",SP_I_HOADEN,0,28,"Sáng như lồng đèn. Nấu cao, làm quà."},
 {"Củ sâm mây",SP_I_SAM,0,60,"Củ quý, để nấu nước sâm mây."},
 {"Trà cỏ sao",SP_I_TRA,0,35,"Bấm A để uống: thêm 40 sức."},
 {"Cao hoa đèn",SP_I_CAO,0,75,"Bấm A để uống: thêm 70 sức."},
 {"Nước sâm",SP_I_NUOC,0,150,"Bấm A để uống: đầy sức."},
 {"Bánh cốm",SP_I_COM,20,0,"Quà quê thơm dẻo. Nghê con thích lắm."},
 {"Ngọc sương",SP_I_NGOC,0,100,"Nghê con tha về. Quý, bán được giá."}};
static u8*itp(int k){return k==I_HATSAO?&S.seeds:k==I_LASAO?&S.leaf:&S.it[k-2];}
static void give(int k,int n){u8*p=itp(k);*p=*p+n>99?99:*p+n;botDirty=1;}
/* cây trong vườn: cỏ sao, hoa đèn, sâm mây. Plot.st = loại cây + 1 */
enum{NCROP=3};
static const u8 cropNeed[NCROP]={3,4,6},cropSeed[NCROP]={I_HATSAO,I_HATDEN,I_HATSAM},cropOut[NCROP]={I_LASAO,I_HOADEN,I_SAM};
static const s16 cropSp[NCROP]={SP_COSAO0,SP_HOADEN0,SP_SAMMAY0};
static int seedSel;
static int ripe(const Plot*q){return q->st&&q->age>=cropNeed[q->st-1];}
/* ------------------------------------------------------------ bạn bè, thầy cô: 10 người, mỗi tim HP điểm. Chào mỗi ngày +1, quà +3, quà thích nhất +6.
   Tim thứ nhất, thứ hai: mỗi tim kể một truyện xưa */
enum{NPP=10,HP=6,NTALE=4};   /* truyện 3, 4 (tim thứ ba, thứ tư) nằm ở bảng tale2 */
static const s8 pid[NNPC]={0,1,2,-1,-1,3,4,5,6,7,8,9,-1,-1,-1,-1,-1,-1};
static const u8 pnpc[NPP]={N_BAY,N_TUNG,N_SIM,N_VAN,N_SAM,N_KHAI,N_MO,N_THU,N_LOC,N_MAN};
typedef struct{const char*Me,*you;u8 fav;const char*day[2];const char*tale[2];}Person;
static const Person person[NPP]={
 {"Ông","cháu",I_TRA,{"Hôm nay sông lặng, đò đi êm. Cháu muốn xuống chợ chân núi thì bước xuống cầu gỗ kia.","Ông chở đò ba chục năm rồi. Sông có khúc, người có lúc, cháu ạ."},
  {"Ngày xưa trời mở hội thi vượt Vũ Môn. Con vật nào nhảy qua ba đợt sóng thì được hóa rồng, làm mưa giúp dân.|Cá rô, tôm, cua đều trượt. Chỉ cá chép kiên trì, quẫy mạnh, vượt cả ba đợt sóng.|Nên các cụ dặn: học hành chăm chỉ như cá chép vượt Vũ Môn, rồi có ngày hóa rồng.",
   "Chử Đồng Tử nhà nghèo lắm, hai cha con chỉ có chung một cái khố. Vậy mà chàng rất hiếu thảo.|Chàng gặp công chúa Tiên Dung bên bãi sông. Công chúa quý chàng hiền lành, hai người nên vợ nên chồng.|Họ học được phép lạ, cắm cây gậy, úp cái nón thành lâu đài, rồi đi khắp nơi chữa bệnh giúp dân."}},
 {"Thầy","con",I_NUOC,{"Học đều mỗi ngày một môn, con nhé. Mưa dầm thấm lâu.","Cờ nhà nào bay cao là do học trò nhà ấy chăm. Thầy đang đếm điểm đây."},
  {"Núi mình đang đứng là núi Tản, nhà của thánh Tản Viên, tức Sơn Tinh.|Truyện kể ngài có cây gậy thần. Đầu gậy chỉ vào đâu thì cây cỏ, muông thú ở đó khỏe lại.|Ngài không giữ phép cho riêng mình, mà đi dạy dân trồng lúa, đắp bờ, giữ nước. Trường Mây học theo ngài.",
   "Người Việt mình thờ bốn vị thánh sống mãi, gọi là Tứ bất tử.|Thánh Tản Viên giữ núi. Thánh Gióng đánh giặc. Chử Đồng Tử dạy dân buôn bán, chữa bệnh. Mẹ Liễu Hạnh che chở người hiền.|Mỗi vị một việc, nhưng đều thương dân. Nhớ tên bốn vị nhé con."}},
 {"Mình","bạn",I_COM,{"Mình vừa đọc xong một cuốn ở thư viện. Cụ Thư kể chuyện hay lắm!","Hôm nào rảnh, bạn cho mình xem vườn cỏ sao với nhé."},
  {"Bạn nhìn trăng có thấy bóng cây đa không? Đó là cây đa của chú Cuội đấy.|Cuội có cây thuốc quý, phải tưới bằng nước sạch. Một hôm cây bị tưới nhầm nước bẩn, liền bay lên trời.|Cuội bám rễ kéo lại, thế là bay theo lên tận cung trăng. Rằm nào chú cũng ngồi gốc đa nhìn về quê.",
   "Hổ thấy trâu to khỏe mà nghe lời bác nông dân, bèn hỏi. Trâu bảo: vì người có trí khôn.|Hổ đòi xem. Bác nói: trí khôn để ở nhà, cho tôi buộc anh lại kẻo anh ăn mất trâu.|Hổ chịu trói. Bác châm lửa, dây cháy xém thành vằn. Từ đó hổ có lông vằn đen!"}},
 {"Cô","con",I_HOADEN,{"Nét bút phải mềm như mây mà chắc như núi. Con tập đều tay nhé.","Phép là để giúp người, giúp cây cỏ. Đừng dùng phép để trêu bạn."},
  {"Năm ấy hạn lâu lắm, ruộng nứt nẻ. Cóc rủ cua, gấu, cọp, ong lên kiện ông Trời.|Cóc gan lắm, đánh trống ầm ầm. Trời hỏi ra mới biết mình quên làm mưa, liền cho mưa ngay.|Trời dặn: lần sau cần mưa, cóc cứ nghiến răng. Nên có câu: con cóc là cậu ông Trời.",
   "Chuyện xưa kể Mặt Trời và Mặt Trăng là hai chị em, con gái ông Trời.|Cô em Mặt Trăng lúc đầu nóng nảy, chiếu sáng gắt lắm. Mẹ thương người dưới đất, lấy tro xoa lên mặt cô.|Từ đó trăng dịu mát, lại hay cúi nhìn xuống trần. Nên đêm rằm mới đẹp thế, con ạ."}},
 {"Thầy","con",I_CAO,{"Cây cũng như người, phải có nước, có nắng, có người thương.","Sáng nào thầy cũng đi một vòng vườn. Nhìn lá là biết cây khỏe hay yếu."},
  {"Người anh tham, lấy hết nhà cửa, chỉ chia cho em một cây khế. Người em vẫn vui vẻ chăm cây.|Chim lạ đến ăn khế, hứa: ăn khế trả vàng, may túi ba gang mang đi mà đựng. Em may đúng ba gang, được đủ vàng.|Anh tham, may túi to gấp mấy lần. Vàng nặng quá, chim chở không nổi, anh rơi tõm xuống biển, mất hết. Tham thì thâm đó con.",
   "Mai An Tiêm bị đày ra đảo hoang, chỉ có hai bàn tay. Chàng không nản.|Thấy chim nhả hạt lạ, chàng đem trồng. Cây bò lan, ra quả vỏ xanh, ruột đỏ, ngọt mát: quả dưa hấu.|Chàng khắc tên lên dưa, thả trôi về đất liền. Vua biết chàng giỏi, cho đón về. Có tay chăm thì đất nào cũng nuôi người."}},
 {"Anh","em",I_NGOC,{"Anh đang đọc sách về các con sông. Nước sông năm nay lên sớm hơn mọi năm.","Bốn nhà đang đua điểm sát nút. Em cố lên nhé!"},
  {"Vua An Dương Vương xây thành Cổ Loa, xây mãi cứ đổ. Vua buồn lắm.|Thần Kim Quy, tức Rùa Vàng, nổi lên giúp vua. Thành xây xong, xoắn như vỏ ốc.|Rùa còn tặng vua một chiếc móng để làm nỏ thần giữ nước. Rùa giỏi giữ đất, giữ nước lắm, em ạ.",
   "Xưa có bà cụ ăn xin đói rét, cả làng xua đuổi. Chỉ hai mẹ con bà góa nghèo mời cụ vào nhà, cho ăn, cho ngủ.|Cụ là thần. Cụ báo sắp có lụt to, cho hai mẹ con một nắm trấu. Nước dâng, vỏ trấu hóa thành thuyền.|Hai mẹ con chèo đi cứu người. Chỗ đất sụt thành hồ Ba Bể. Anh hay nghĩ về trận lụt ấy lắm."}},
 {"Bà","cháu",I_HOADEN,{"Mệt thì uống chén trà cỏ sao, ngủ một giấc là khỏe. Đừng cố quá, cháu.","Bà phơi thuốc ngoài hiên. Nắng xuân thế này là quý lắm."},
  {"Ngày xưa có thầy thuốc Tuệ Tĩnh. Thầy dạy: thuốc Nam chữa cho người Nam.|Nghĩa là cây cỏ quanh nhà mình đã là thuốc quý: gừng, sả, tía tô, ngải cứu.|Thầy đi khắp nơi trồng vườn thuốc, dạy dân tự chữa bệnh. Vườn thuốc trường mình học theo thầy đấy.",
   "Hải Thượng Lãn Ông là thầy thuốc giỏi nhất nước mình thuở trước.|Có lần hai nhà cùng mời: một nhà quan giàu, một nhà thuyền chài nghèo có đứa bé ốm nặng. Ông đến nhà nghèo trước.|Ông nói: bệnh nào gấp thì chữa trước, không kể giàu nghèo. Làm thuốc là phải thương người, cháu ạ."}},
 {"Cụ","cháu",I_TRA,{"Sách cũng như người già, phải hỏi thì sách mới kể.","Cụ giữ thư viện này từ hồi tóc còn xanh. Cuốn nào nằm đâu cụ thuộc hết."},
  {"Nguyễn Hiền mê học lắm. Nhà nghèo, cậu đứng ngoài cửa lớp nghe giảng, lấy lá chuối chép bài.|Mười hai tuổi cậu đỗ Trạng nguyên, là ông trạng trẻ nhất nước ta.|Sứ nước ngoài đố xâu chỉ qua vỏ ốc xoắn. Cậu buộc chỉ vào con kiến, bôi mỡ đầu kia. Kiến bò qua, thế là xong!",
   "Sứ nhà Minh đố Trạng Lương Thế Vinh: cân xem con voi nặng bao nhiêu.|Trạng dắt voi xuống thuyền, đánh dấu chỗ nước ngập mạn thuyền. Rồi dắt voi lên, xếp đá xuống tới đúng vạch ấy.|Đem cân từng hòn đá, cộng lại là ra con voi. Sứ phục lắm. Toán học hay thế đấy cháu!"}},
 {"Chú","cháu",I_COM,{"Linh thú không biết nói, nhưng tai và đuôi của nó nói hết. Cháu để ý mà xem.","Thương con vật thì nó thương lại. Chú chưa thấy sai bao giờ."},
  {"Thạch Sanh mồ côi, ở gốc đa, hiền lành mà khỏe. Chàng cứu được nhiều người, được vua gả công chúa.|Mười tám nước kéo quân sang. Thạch Sanh không đánh, chỉ ngồi gảy đàn. Tiếng đàn làm lính nhớ nhà, buông giáo.|Chàng còn đãi họ niêu cơm nhỏ xíu, ăn mãi không hết. Ai nấy cảm phục, kéo nhau về.",
   "Cháu biết con nghê không? Nó là linh vật riêng của người Việt mình đấy.|Nghê giống chó nhà mà oai như sư tử, đuôi xoắn, bờm lửa. Người xưa tạc nghê ngồi canh cổng đình, cổng chùa.|Nghê trung thành, phân biệt được người ngay kẻ gian. Nuôi nghê là phải thật lòng với nó."}},
 {"Cô","cháu",I_NGOC,{"Hạt giống tốt, bánh cốm thơm đây! Cháu có lá thuốc, trà, cao thì cô mua cho.","Chợ chân núi họp cả ngày. Cháu cứ xem thong thả."},
  {"Bánh cốm cô bán làm từ cốm làng Vòng. Cháu biết cốm ở đâu ra không?|Năm ấy lụt, lúa nếp non sắp ngập. Dân làng tiếc, gặt vội về, rang lên ăn cho đỡ đói.|Ai ngờ hạt lúa non rang lên thơm dẻo lạ lùng. Từ đó có cốm, gói trong lá sen, thơm cả mùa thu.",
   "Anh Khoai đi cày thuê. Ông chủ hứa: tìm được cây tre trăm đốt thì gả con gái cho.|Rừng nào có tre trăm đốt! Bụt hiện lên dạy: chặt đủ trăm đốt, đọc “khắc nhập, khắc nhập”. Trăm đốt dính liền một cây.|Ông chủ định nuốt lời, sờ vào tre thì dính luôn! Ông phải giữ đúng lời hứa, anh Khoai mới đọc “khắc xuất” thả ra."}}};
/* truyện thứ ba, thứ tư của mỗi người (giai đoạn 9) */
static const char*const tale2[NPP][2]={
 {"Yết Kiêu là người làng chài, bơi lặn giỏi nhất nước mình thuở trước.|Giặc kéo thuyền lớn sang. Đêm đêm ông lặn xuống, đục thủng đáy thuyền giặc. Thuyền chìm mà giặc chẳng hiểu vì sao.|Vua khen, hỏi muốn thưởng gì. Ông chỉ xin về làng đánh cá. Giỏi mà không kiêu, cháu ạ.",
  "Thuở chưa có gì, trời đất dính vào nhau, tối om. Có ông thần to lớn đứng dậy, đội trời lên cao.|Ông đào đất, đắp một cái cột chống trời. Trời cao dần, khô cứng lại. Ông phá cột, ném đất đá đi khắp nơi.|Đất đá văng thành núi, thành đồi. Chỗ ông đào thành sông, thành biển. Đó là chuyện Thần Trụ Trời."},
 {"Thầy Chu Văn An dạy học rất nghiêm mà thương trò. Học trò của thầy nhiều người làm quan to.|Làm quan rồi, về thăm thầy vẫn phải khoanh tay chào, ai sai thầy vẫn bảo. Ai cũng kính thầy.|Vua mời thầy dạy cho thái tử. Người đời gọi thầy là người thầy của muôn đời.",
  "Vua Trần Nhân Tông hai lần cùng dân đuổi được giặc lớn. Đất nước yên rồi, vua nhường ngôi cho con.|Vua lên núi Yên Tử, mặc áo vải, đi chân đất, sống giản dị giữa rừng trúc.|Vua đi khắp nơi khuyên dân sống hiền, thương nhau. Dân gọi ngài là Phật hoàng."},
 {"Có cậu bé sinh ra tròn lông lốc như quả dừa, gọi là Sọ Dừa. Cậu xin đi chăn bò cho nhà phú ông.|Bò của cậu con nào cũng béo. Cô Út nhà phú ông mang cơm cho cậu, thấy cậu hiền lành nên rất quý.|Hóa ra Sọ Dừa là một chàng trai giỏi giang. Chàng đỗ Trạng nguyên, cưới cô Út. Đừng xem người qua vẻ ngoài, bạn ạ.",
  "Cô Tấm hiền, mồ côi mẹ, phải làm lụng suốt ngày. Cô nuôi một con cá bống, ngày nào cũng gọi: bống bống bang bang.|Ngày hội, Tấm phải ngồi nhặt thóc. Bụt gọi đàn chim sẻ xuống nhặt giúp, lại cho áo đẹp, hài thêu.|Tấm đánh rơi một chiếc hài. Vua nhặt được, tìm người đi vừa. Chỉ Tấm đi vừa như in. Ở hiền thì gặp lành."},
 {"Chức Nữ dệt vải trên trời, Ngưu Lang chăn trâu. Hai người thương nhau, mải chơi quên cả việc.|Trời phạt, bắt mỗi người ở một bờ sông Ngân, mỗi năm gặp nhau một lần vào tháng Bảy.|Hôm ấy đàn quạ bắc cầu cho họ qua sông. Họ mừng rơi nước mắt, thành mưa. Nên tháng Bảy có mưa ngâu.",
  "Bà lão nghèo bắt được con ốc xanh rất đẹp, thương không nỡ bán, thả vào chum nước.|Từ đó bà đi làm về, nhà đã quét sạch, cơm đã nấu. Bà rình xem: một nàng tiên bước ra từ chum.|Bà ôm lấy nàng, nhận làm con. Hai mẹ con sống vui bên nhau. Thương loài vật thì gặp điều lành."},
 {"Ngày xưa hạt lúa to như cái bát. Lúa chín, tự lăn về từng nhà. Người chỉ việc quét nhà mà đón.|Có bà nọ lười, lúa về tới cửa mà nhà chưa quét. Bà cáu, lấy chổi đập lúa.|Lúa giận: từ nay người phải ra đồng gặt mới có ăn! Hạt lúa cũng nhỏ đi từ đấy. Phải chăm mới có cơm, con ạ.",
  "Chuyện xưa kể có trận lụt lớn. Hai anh em chui vào khúc gỗ rỗng mà thoát.|Sau này người vợ sinh ra một quả bầu. Trong quả bầu có tiếng nói cười lao xao.|Họ khoét lỗ, người từ trong bầu chui ra đông vui. Đó là các dân tộc anh em trên đất nước mình."},
 {"Đinh Bộ Lĩnh hồi bé đi chăn trâu. Cậu rủ bạn chia phe tập trận, lấy bông lau làm cờ.|Bạn bè phục, khoanh tay làm kiệu rước cậu. Lớn lên, cậu gom người tài, dẹp yên mười hai vùng đang đánh nhau.|Cậu bé cờ lau năm ấy thành vua Đinh Tiên Hoàng.",
  "Giặc sắp sang, vua họp bàn việc nước. Trần Quốc Toản mới mười sáu tuổi, chưa được dự. Vua cho cậu một quả cam.|Cậu giận mình còn nhỏ, tay bóp nát quả cam lúc nào không hay.|Về nhà, cậu gom người, may lá cờ thêu sáu chữ vàng, ra trận đánh rất giỏi. Tuổi nhỏ chí lớn, em ạ."},
 {"Cô Ỷ Lan là cô gái hái dâu. Vua đi qua, ai cũng chạy ra xem. Riêng cô vẫn chăm chỉ làm.|Vua thấy lạ, hỏi chuyện. Cô đáp thông minh, lễ phép. Vua mời cô về cung.|Khi vua đi xa, bà thay vua lo việc nước, dân no ấm. Bà còn mở kho giúp người nghèo.",
  "Có cậu bé ham chơi, bị mẹ mắng, bỏ nhà đi. Mẹ ngồi cửa chờ con, ngày này qua ngày khác.|Cậu đói, nhớ mẹ, tìm về thì không thấy mẹ, chỉ thấy cây lạ trong vườn. Quả chín, dòng sữa trắng ngọt như sữa mẹ.|Cậu ôm cây mà khóc. Đó là cây vú sữa. Mẹ lúc nào cũng thương con, cháu nhớ nhé."},
 {"Mạc Đĩnh Chi nhà nghèo, đêm không có đèn. Cậu bắt đom đóm bỏ vào vỏ trứng, lấy ánh sáng mà đọc sách.|Cậu đỗ Trạng nguyên. Đi sứ nước ngoài, cậu đối đáp giỏi quá, vua nước ấy cũng phong cậu làm Trạng.|Nên người ta gọi ông là Trạng nguyên của hai nước.",
  "Cao Bá Quát hồi nhỏ viết chữ xấu lắm. Có bà cụ nhờ viết đơn, quan không đọc nổi, đuổi bà về.|Ông ân hận. Từ đó tối nào ông cũng viết xong mười trang mới đi ngủ.|Mấy năm sau, chữ ông đẹp nổi tiếng cả nước. Có công mài sắt, có ngày nên kim."},
 {"Ngày xưa quạ và công đều xám xịt. Hai bạn rủ nhau vẽ lông cho đẹp.|Quạ vẽ cho công trước, vẽ rất khéo. Đến lượt công vẽ thì quạ nghe có cỗ, giục vẽ nhanh lên.|Quạ sốt ruột, đổ cả lọ mực lên mình. Thế là quạ đen thui. Làm gì cũng đừng vội quá, cháu ạ.",
  "Chuyện kể giặc theo đường biển kéo vào. Trời sai Rồng Mẹ dẫn đàn rồng con xuống giúp.|Rồng phun ra ngọc. Ngọc rơi xuống biển hóa thành nghìn đảo đá, chắn thuyền giặc.|Thấy cảnh đẹp, đàn rồng ở lại. Nơi Rồng Mẹ xuống gọi là vịnh Hạ Long."},
 {"Anh tiều phu nghèo đánh rơi rìu xuống sông. Ông Tiên hiện lên, vớt một lưỡi rìu vàng: của con à?|Anh lắc đầu. Rìu bạc, anh cũng lắc đầu. Đến lưỡi rìu sắt, anh mừng: đúng của con ạ!|Ông Tiên khen anh thật thà, cho anh cả ba lưỡi rìu. Buôn bán cũng thế, phải thật thà.",
  "Quan muốn thử một em bé, hỏi cha em: trâu của ông một ngày cày được mấy đường?|Em hỏi lại ngay: thế ngựa của ông một ngày đi được mấy bước ạ? Quan chịu, không đáp được.|Vua thử mấy lần nữa, em đều giải được. Em bé nhà nghèo được vua mời về giúp nước."}};
#define T_MO_HI "Bà là Mơ, coi phòng thuốc của trường. Ai mệt, ai ốm thì về đây nằm nghỉ.|Khi nào thầy Tùng cho học đủ môn, bà dạy cháu Bào chế: nấu trà, nấu cao."
#define T_THU_HI "Cụ là Thư, giữ thư viện. Sách ở đây chép chuyện từ thời vua Hùng.|Bao giờ thầy Tùng cho học đủ môn, cụ kể Sử tích cho mà nghe."
#define T_LOC_HI "Chú là Lộc, trông chuồng linh thú. Bầy nghê đang ngủ, cháu nói khẽ thôi.|Bao giờ học đủ môn, chú giao cho cháu nuôi một bé nghê con."
#define T_BAY_CHO "Cầu gỗ này xuống đò đi chợ chân núi. Chợ vui lắm!|Nhưng cháu mới lên trường, học xong chương đầu đã. Rồi ông chở đi."
#define T_FAINT_MO "Cháu ngủ gục trong hang. Cô Vân cõng cháu về phòng thuốc đấy.|Bà cho uống bát nước lá rồi. Lần sau thấy mệt thì nghỉ, đừng cố, cháu nhé."
static const char*taleOf(int p,int k){return k<2?person[p].tale[k]:tale2[p][k-2];}
static int hearts(int p){return S.heart[p]/HP;}
static void addHeart(int p,int n){if(p<0)return;int h=hearts(p);S.heart[p]=S.heart[p]+n>5*HP?5*HP:S.heart[p]+n;
  if(hearts(p)>h){sbeg();sadd("Thân với ");sadd(npcName[pnpc[p]]);sadd(" hơn rồi: ");snum(hearts(p));sadd(" tim!");say_(sb);sfx(SFX_PICK);}botDirty=1;}
static void greet(int p){if(p>=0&&!(S.talked>>p&1)){S.talked|=1<<p;addHeart(p,1);}}
static int ntold(void){int n=0;for(int p=0;p<NPP;p++)n+=S.told[p];return n;}
/* ------------------------------------------------------------ 5 môn học: mỗi ngày một môn, xoay vòng. Hết bài mới thì ôn bài cũ */
enum{SJ_BUA,SJ_THAO,SJ_BAO,SJ_THU,SJ_SU,NSJ};
static const char*const sjName[NSJ]={"Bùa chú","Thảo dược","Bào chế","Linh thú","Sử tích"};
static const char*const sjWhere[NSJ]={"cô Vân ở giảng đường","thầy Sâm ở vườn thuốc","bà Mơ ở phòng thuốc","chú Lộc ở xóm nhà sàn","cụ Thư ở thư viện"};
static const u8 sjNpc[NSJ]={N_VAN,N_SAM,N_MO,N_LOC,N_THU},sjN[NSJ]={7,8,3,6,10};   /* Bùa chú: bài 1 Gọi gió, bài 2..7 sáu phép học thêm (more.h) */
static int sjToday(void){return S.day%NSJ;}
static int lessonOpen(void){return S.quest==Q_DONE&&S.lesDay!=(u8)(S.day+1);}
typedef struct{const char*q,*a[3];u8 ok;const char*why;}Quiz;
#define T_GIO_INTRO "Hôm nay cô dạy phép Gọi gió. Gió thuộc hành Mộc, nhẹ mà đi xa.|Nét bùa đi vòng như cơn gió xoáy. Con vẽ theo cô nhé."
#define T_GIO_DONE "Giỏi lắm! Con đã học được phép Gọi gió.|Đứng cạnh vườn mà gọi gió, cây nào chín sẽ rụng vào tay cả luống. Ở rừng trúc, gió thổi tan sương."
#define T_BUA_REV "Hôm nay ôn nét bùa cũ. Lần này không có nét mờ đâu, con nhớ lại nhé."
#define T_BUA_REVDONE "Nét bút vững hơn rồi đấy. Văn ôn võ luyện, con ạ."
#define T_THAO_INTRO "Hôm nay học nhận mặt cây thuốc quanh nhà. Thầy hỏi, con đoán nhé."
#define T_THAO_REV "Hôm nay ôn bài cũ. Con còn nhớ cây này không?"
static const Quiz thaoQ[8]={
 {"Bị cảm lạnh, bà hay nấu cháo nóng với lá gì cho toát mồ hôi?",{"Lá tía tô","Lá chuối","Lá tre"},0,"Tía tô lá tím, thơm. Ăn bát cháo nóng với tía tô là mau khỏi cảm."},
 {"Trời rét, bụng lạnh. Củ gì cay cay, ấm, pha nước nóng uống cho đỡ?",{"Củ khoai","Củ gừng","Củ sen"},1,"Gừng cay, ấm. Một lát gừng pha nước nóng là ấm cả người."},
 {"Lá gì hơi đắng, hay rán với trứng, ăn cho đỡ mệt, đỡ đau đầu?",{"Lá ngải cứu","Lá bàng","Lá mít"},0,"Ngải cứu đắng mà bổ. Thuốc đắng dã tật, các cụ bảo thế."},
 {"Cây gì lá dài, thơm mùi chanh, đuổi được muỗi, nấu nước gội đầu rất thơm?",{"Cây lúa","Cây mía","Cây sả"},2,"Sả thơm, muỗi sợ lắm. Tết đến nhà nào cũng nấu nồi nước lá thơm để tắm."},
 {"Củ gì ruột vàng tươi, bà hay bôi lên vết thương cho mau lành, không để sẹo?",{"Củ nghệ","Củ cải","Củ khoai lang"},0,"Nghệ vàng, lành da. Kho cá với nghệ còn thơm và đỡ tanh."},
 {"Trời nóng, rau gì lá tròn như đồng xu, xay nước uống cho mát?",{"Rau muống","Rau má","Rau ngót"},1,"Rau má mọc sát đất, mát lắm. Các cụ nói vui: đói ăn rau má cũng xong."},
 {"Bị ho, bà hay hấp quả gì với mật ong cho dịu cổ?",{"Quả quất","Quả ổi","Quả na"},0,"Quất hấp mật ong, ngậm vào là dịu cổ. Lá hẹ, hoa hồng trắng hấp cũng tốt."},
 {"Lá gì nhỏ, thơm cay the mát, dùng làm dầu xoa khi bị muỗi đốt, ngạt mũi?",{"Lá dong","Lá sen","Lá bạc hà"},2,"Bạc hà the mát. Dầu gió bà hay xoa có tinh dầu bạc hà đấy."}};
static const char*const thaoGift[8]={"Thầy cho con 3 hạt hoa đèn. Hoa chín thì sáng như lồng đèn. Từ nay chợ chân núi cũng bán hạt này.","Thầy cho con thêm 5 hạt cỏ sao.",
 "Thầy cho con 2 hạt sâm mây, cây quý nhất vườn. Trồng lâu mới được củ. Từ nay chợ chân núi cũng bán.","Thầy cho con 3 hạt hoa đèn nữa.",
 "Thầy cho con 5 hạt cỏ sao.","Thầy cho con 3 hạt hoa đèn.","Thầy cho con 2 hạt sâm mây.","Con thuộc hết cây thuốc quanh nhà rồi! Thầy thưởng 3 hạt sâm mây."};
static const u8 thaoGiftK[8]={I_HATDEN,I_HATSAO,I_HATSAM,I_HATDEN,I_HATSAO,I_HATDEN,I_HATSAM,I_HATSAM},thaoGiftN[8]={3,5,2,3,5,3,2,3};
static const char*const baoIntro[3]={"Hôm nay bà dạy nấu trà cỏ sao: hai lá cỏ sao, nước suối, lửa nhỏ.|Khó nhất là khuấy đều tay. Thấy que khuấy vào vạch xanh thì bấm A.",
 "Hôm nay nấu cao hoa đèn: hai bông hoa đèn, một lá cỏ sao. Cao này bổ hơn trà.","Hôm nay nấu nước sâm mây, quý nhất. Cần một củ sâm mây, một bông hoa đèn, một lá cỏ sao."};
static const char*const baoDone[3]={"Thơm chưa! Trà cỏ sao uống vào là hết mệt. Cháu cầm lấy chén này.|Về nhà sàn, cháu nấu ở cái nồi đất trong góc nhà. Cần 2 lá cỏ sao.",
 "Được rồi! Cao hoa đèn sánh, vàng như mật. Cháu giữ lấy hộp này.|Nấu ở nhà thì cần 2 hoa đèn, 1 lá cỏ sao.","Giỏi! Nước sâm mây uống một ngụm là khỏe cả ngày. Biếu thầy cô thì ai cũng quý."};
#define T_BAO_REV "Hôm nay ôn tay khuấy. Khuấy đều, đừng vội."
#define T_BAO_REVDONE "Tay khuấy đều rồi đấy. Trăm hay không bằng tay quen."
static const char*const thuIntro[6]={"Hôm nay chú giao cho cháu một bé nghê con. Nhưng trước hết, chú hỏi đã.","Hôm nay học đọc ý linh thú qua tai và đuôi.","Hôm nay chú hỏi tiếp về nghê con nhé.",
 "Hôm nay nói chuyện bốn linh vật giữ núi: Long, Lân, Quy, Phượng.","Hôm nay học cách giúp chim thú trong rừng.","Trời nóng thì chăm linh thú thế nào? Chú hỏi nhé."};
#define T_THU_REV "Ôn bài nào. Cháu còn nhớ không?"
static const Quiz thuQ[6]={
 {"Lần đầu gặp một linh thú lạ, cháu làm gì?",{"Chạy lại ôm ngay","Đứng yên, chìa tay cho nó ngửi","Vỗ tay thật to"},1,"Phải để nó ngửi tay, quen hơi mình đã. Con vật nào cũng cần thời gian làm quen."},
 {"Nghê con cụp tai, lùi vào góc chuồng. Nó đang thế nào?",{"Nó sợ, cần yên tĩnh","Nó đói bụng","Nó muốn chơi"},0,"Cụp tai, lùi lại là sợ. Lúc ấy mình ngồi xuống, nói khẽ, đừng đuổi theo."},
 {"Nghê con ngoáy tít đuôi, dụi đầu vào chân cháu. Nó muốn gì?",{"Nó giận","Nó buồn ngủ","Nó vui, muốn chơi"},2,"Ngoáy đuôi, dụi đầu là mừng. Nghê thân rồi thì hay tha về cho chủ những viên ngọc sương."},
 {"Trong bốn linh vật Long, Lân, Quy, Phượng, con nào có thật ngoài đời?",{"Rồng","Kỳ lân","Rùa"},2,"Quy là rùa. Rùa sống rất lâu, nên người xưa tạc rùa đá đội bia, mong chữ nghĩa còn mãi."},
 {"Thấy chim non rơi khỏi tổ, cháu nên làm gì?",{"Mang về nuôi","Nhẹ tay đặt lại gần tổ","Mặc kệ nó"},1,"Chim mẹ vẫn ở quanh đó. Đặt chim non lên cành gần tổ rồi lùi ra xa, chim mẹ sẽ đón con."},
 {"Trưa hè, nghê con há miệng thở gấp, nằm bẹp. Cháu làm gì?",{"Cho uống nước, nằm chỗ mát","Bắt nó chạy cho khỏe","Đắp chăn cho nó"},0,"Nó bị nóng đấy. Nước mát và bóng râm là thuốc tốt nhất. Người cũng vậy, cháu ạ."}};
#define T_NGHE_GIFT "Bé nghê này từ nay ở chuồng cạnh nhà sàn của cháu. Mỗi ngày nhớ vuốt ve, cho nó ăn lá cỏ sao hoặc bánh cốm."
static const char*const suTale[10]={
 "Vua Hùng kén rể cho công chúa Mị Nương. Hai chàng đến: Sơn Tinh, thần núi Tản, và Thủy Tinh, thần nước.|Vua hẹn: ai mang lễ vật đến trước thì được. Sơn Tinh đến sớm, rước Mị Nương về núi.|Thủy Tinh đến sau, giận, dâng nước đuổi theo. Nước lên bao nhiêu, núi cao bấy nhiêu. Từ đó năm nào cũng có mùa nước lên.",
 "Làng Gióng có cậu bé lên ba chưa biết nói. Nghe tin giặc đến, cậu bỗng cất tiếng: mẹ mời sứ giả vào đây!|Cậu xin ngựa sắt, roi sắt, áo giáp sắt. Cả làng góp gạo nuôi, cậu lớn nhanh như thổi, vươn vai thành tráng sĩ.|Gióng đuổi giặc đi, roi gãy thì nhổ tre làm roi. Xong việc, Gióng cưỡi ngựa bay về trời, không nhận thưởng.",
 "Lạc Long Quân là con Rồng ở biển. Âu Cơ là Tiên ở núi. Hai người thương nhau, nên vợ nên chồng.|Âu Cơ sinh một bọc trăm trứng, nở ra trăm người con khỏe mạnh.|Năm mươi con theo cha xuống biển, năm mươi con theo mẹ lên núi. Người con cả làm vua Hùng. Vì thế mình gọi nhau là đồng bào.",
 "Vua Hùng muốn chọn người nối ngôi, bảo các con dâng món ngon nhất.|Các anh tìm của lạ trên rừng dưới biển. Chàng Lang Liêu nghèo, chỉ có gạo nếp. Chàng gói bánh chưng vuông, giã bánh giầy tròn.|Vua khen: bánh vuông như đất, bánh tròn như trời, trong có gạo, đỗ, thịt của ruộng đồng. Vua truyền ngôi cho Lang Liêu.",
 "Giặc sang, Lê Lợi dựng cờ khởi nghĩa. Long Vương cho mượn gươm thần.|Có gươm, nghĩa quân mạnh hẳn lên, đuổi được giặc. Đất nước yên, Lê Lợi lên làm vua.|Một hôm vua đi thuyền trên hồ. Rùa Vàng nổi lên xin lại gươm. Vua trả gươm. Hồ ấy tên là Hồ Gươm, ở giữa Hà Nội.",
 "Hai nghìn năm trước, giặc phương Bắc cai trị nước mình rất ác. Hai chị em bà Trưng Trắc, Trưng Nhị đứng lên.|Hai Bà cưỡi voi ra trận. Người khắp nơi theo về. Giặc thua, phải chạy về nước.|Bà Trưng Trắc lên làm vua. Hai Bà là những nữ anh hùng đầu tiên của nước mình.",
 "Giặc đem thuyền lớn vào sông Bạch Đằng. Ông Ngô Quyền cho đóng cọc gỗ nhọn xuống lòng sông.|Nước lên che hết cọc. Ông cho thuyền nhỏ ra nhử giặc vào sâu.|Nước rút, cọc nhô lên, thuyền giặc mắc lại. Từ trận ấy, nước mình thôi bị đô hộ sau một nghìn năm.",
 "Vua Lý Công Uẩn thấy kinh đô cũ ở giữa núi, chật hẹp. Vua muốn tìm nơi rộng rãi cho dân làm ăn.|Thuyền vua tới thành Đại La bên sông Hồng. Vua thấy một con rồng vàng bay lên trời.|Vua đặt tên kinh đô mới là Thăng Long, nghĩa là rồng bay lên. Đó là Hà Nội bây giờ.",
 "Giặc rất mạnh sắp kéo sang. Vua Trần không tự quyết một mình.|Vua mời các cụ già khắp nước về điện Diên Hồng, hỏi: nên hòa hay nên đánh?|Các cụ cùng hô: đánh! Trên dưới một lòng, nước mình ba lần đuổi được giặc lớn.",
 "Gần Tết năm ấy, giặc chiếm thành Thăng Long. Vua Quang Trung cho quân ăn Tết sớm, hẹn mồng 7 vào thành mở hội.|Cứ ba người một tốp, hai người cáng một người, thay nhau ngủ. Quân đi cả ngày lẫn đêm.|Mồng 5 Tết, quân ta đã vào Thăng Long, sớm hơn hẹn hai ngày. Hoa đào nở đỏ đón quân về."};
static const Quiz suQ[10]={
 {"Theo truyện Sơn Tinh, Thủy Tinh, vì sao năm nào cũng có mùa nước lên?",{"Thủy Tinh dâng nước","Rồng phun mưa","Cá chép quẫy đuôi"},0,"Thủy Tinh dâng nước đánh Sơn Tinh. Người xưa kể chuyện này để nhắc nhau đắp đê, giữ làng. Núi Tản chính là núi của Sơn Tinh."},
 {"Roi sắt gãy, Thánh Gióng lấy gì thay?",{"Cây mía","Bụi tre","Cây gậy thần"},1,"Gióng nhổ tre bên đường làm roi. Cả làng góp gạo nuôi Gióng: sức một người là nhờ nhiều người."},
 {"Mẹ Âu Cơ sinh ra bọc bao nhiêu trứng?",{"Mười trứng","Năm mươi trứng","Một trăm trứng"},2,"Trăm trứng, trăm con. “Đồng bào” nghĩa là cùng một bọc. Người miền núi, miền biển đều là anh em."},
 {"Bánh chưng hình vuông tượng trưng cho gì?",{"Mặt đất","Mặt trăng","Cái ao"},0,"Vuông là đất, tròn là trời. Tết nào nhà mình cũng gói bánh chưng để nhớ ơn trời đất, ông bà."},
 {"Trong truyện Hồ Gươm, vua Lê trả gươm cho ai?",{"Cho Rồng","Cho Rùa Vàng","Cho Sơn Tinh"},1,"Rùa Vàng nhận gươm rồi lặn mất. Hết giặc thì trả gươm: của mượn phải trả, sức mạnh chỉ dùng khi cần."},
 {"Hai Bà Trưng cưỡi con gì ra trận?",{"Cưỡi ngựa","Cưỡi voi","Cưỡi trâu"},1,"Hai Bà cưỡi voi. Hằng năm nhiều nơi mở hội nhớ ơn Hai Bà, có rước voi rất vui."},
 {"Ông Ngô Quyền đã giấu gì dưới sông Bạch Đằng?",{"Cọc gỗ nhọn","Lưới đánh cá","Thuyền nhỏ"},0,"Cọc gỗ đầu nhọn, nước lên thì che mất. Biết con nước lên xuống là thắng nhờ hiểu sông quê mình."},
 {"Tên Thăng Long nghĩa là gì?",{"Sông lớn","Thành rộng","Rồng bay lên"},2,"Thăng là bay lên, Long là rồng. Hà Nội đã hơn một nghìn tuổi rồi đấy."},
 {"Ở điện Diên Hồng, vua Trần hỏi ý kiến ai?",{"Các cụ già","Các thầy bói","Các nhà buôn"},0,"Vua hỏi các cụ già cả nước. Việc lớn thì cùng bàn, cùng làm: một cây làm chẳng nên non."},
 {"Vua Quang Trung cho quân ăn Tết khi nào?",{"Ăn Tết muộn","Ăn Tết sớm","Không ăn Tết"},1,"Ăn Tết sớm rồi lên đường. Mồng 5 Tết hằng năm có hội gò Đống Đa để nhớ trận này."}};
static const Quiz*quizCur;static int lesK,lesRev;
static void lessonDone(int sj,int p){if(!lesRev&&S.les[sj]<sjN[sj])S.les[sj]++;S.lesDay=S.day+1;pts(p);S.energy=S.energy>10?S.energy-10:0;addHeart(pid[sjNpc[sj]],1);botDirty=1;save();}
static void startLesson(int sj){lesRev=S.les[sj]>=sjN[sj]||(erHold&&sj==SJ_BUA&&S.les[sj]);lesK=lesRev?(S.day/NSJ)%sjN[sj]:S.les[sj];const char*nm=npcName[sjNpc[sj]];
  switch(sj){
  case SJ_BUA:dialog(nm,lesRev?T_BUA_REV:lesK?buaIntro[lesK-1]:T_GIO_INTRO,A_LRUNE);break;
  case SJ_THAO:quizCur=&thaoQ[lesK];dialog(nm,lesRev?T_THAO_REV:T_THAO_INTRO,A_QUIZ);break;
  case SJ_BAO:dialog(nm,lesRev?T_BAO_REV:baoIntro[lesK],A_STIR);break;
  case SJ_THU:quizCur=&thuQ[lesK];dialog(nm,lesRev?T_THU_REV:thuIntro[lesK],A_QUIZ);break;
  default:quizCur=&suQ[lesK];dialog(nm,suTale[lesK],A_QUIZ);}}
static void lessonRune(void){runeStart(lesRev?(S.day/NSJ)%3:lesK?5+lesK:2);runeMode=lesRev?2:1;}
static void lessonRuneDone(void){const char*nm=npcName[N_VAN];
  if(!lesRev){int k=lesK?5+lesK:2;learnSp(k);cur=k;lessonDone(SJ_BUA,10);dialog(nm,lesK?buaDone[lesK-1]:T_GIO_DONE,A_NONE);}else{lessonDone(SJ_BUA,3);dialog(nm,T_BUA_REVDONE,A_NONE);}}
static void quizAnswer(int a){int ok=a==quizCur->ok,sj=sjToday();const char*gift=0;sfx(ok?SFX_WIN:SFX_BAD);
  if(festOn){festQuizDone(ok);return;}   /* câu hỏi ngày hội, ngày Tết */
  if(!lesRev){if(sj==SJ_THAO){gift=thaoGift[lesK];give(thaoGiftK[lesK],thaoGiftN[lesK]);}
    if(sj==SJ_THU&&lesK==0){S.pet=1;gift=T_NGHE_GIFT;placeNpcs();}}
  lessonDone(sj,lesRev?(ok?3:1):(ok?10:5));
  sbeg();sadd(ok?"Đúng rồi! ":"Chưa đúng rồi. ");sadd(quizCur->why);if(gift){sadd("|");sadd(gift);}
  dialog(npcName[sjNpc[sj]],sb,A_NONE);}
/* ------------------------------------------------------------ bào chế: khuấy nồi. Que khuấy chạy qua lại, vào vạch xanh thì bấm A hoặc chạm; trúng 3 lần là xong */
static const u8 recipe[3][3]={{2,0,0},{1,2,0},{1,1,1}};   /* số lá cỏ sao, hoa đèn, củ sâm mây cho trà, cao, nước sâm */
static int stirT,stirHit,stirZone,stirHome,stirK,stirMiss,stirEnd;
static int stirX(void){int t=stirT*(3+stirHit)%400;return t<200?t:399-t;}
static int stirW(void){return 46-stirHit*7;}
static void stirStart(int home,int k){mode=STIR;stirT=0;stirHit=0;stirZone=110;stirHome=home;stirK=k;stirMiss=0;stirEnd=0;botDirty=1;}
static void stirStep(void){stirT++;botDirty=1;if(stirMiss)stirMiss--;
  if(stirHit>=3){if(++stirEnd<28)return;mode=PLAY;aGuard=6;const char*nm=npcName[N_MO];
    if(stirHome>=2){festStirDone();return;}   /* nồi bánh trôi ngày hội, nồi bánh chưng ngày Tết */
    if(stirHome){give(I_TRA+stirK,1);S.energy=S.energy>5?S.energy-5:0;sfx(SFX_WIN);sbeg();sadd("Nấu được một phần ");sadd(item[I_TRA+stirK].name);sadd("!");say_(sb);}
    else if(!lesRev){S.recipes|=1<<lesK;give(I_TRA+lesK,1);lessonDone(SJ_BAO,10);sfx(SFX_WIN);dialog(nm,baoDone[lesK],A_NONE);}
    else{lessonDone(SJ_BAO,3);dialog(nm,T_BAO_REVDONE,A_NONE);}
    return;}
  if(down&(K_A|K_TOUCH)){int x=stirX();if(x>=stirZone&&x<stirZone+stirW()){stirHit++;sfx(SFX_PICK);stirZone=10+rnd()%140;}else{sfx(SFX_BAD);stirMiss=10;}}}
static const char*const brewIt[4]={"Trà cỏ sao: 2 lá cỏ sao","Cao hoa đèn: 2 hoa đèn, 1 lá","Nước sâm: 1 sâm, 1 hoa, 1 lá","Thôi"};
static void brewPick(int k){
  if(k>2){mode=PLAY;aGuard=6;return;}
  if(!(S.recipes>>k&1)){sfx(SFX_BAD);mode=PLAY;aGuard=6;say_("Món này chưa học. Bà Mơ dạy ở lớp Bào chế.");return;}
  if(S.leaf<recipe[k][0]||S.it[I_HOADEN-2]<recipe[k][1]||S.it[I_SAM-2]<recipe[k][2]){sfx(SFX_BAD);mode=PLAY;aGuard=6;say_("Chưa đủ đồ nấu. Xem lại trong túi nhé.");return;}
  S.leaf-=recipe[k][0];S.it[I_HOADEN-2]-=recipe[k][1];S.it[I_SAM-2]-=recipe[k][2];stirStart(1,k);}
/* ------------------------------------------------------------ tặng quà */
static const u8 giftKinds[6]={I_COM,I_TRA,I_HOADEN,I_CAO,I_NUOC,I_NGOC};
static int giftN,giftP;static u8 giftK[4];static const char*giftIt[5];static char giftHead[60];
static int giftBuild(void){giftN=0;for(int i=0;i<6&&giftN<4;i++)if(*itp(giftKinds[i])){giftK[giftN]=giftKinds[i];giftIt[giftN++]=item[giftKinds[i]].name;}giftIt[giftN]="Chỉ chào thôi";return giftN;}
static void giftOpen(void){if(!giftBuild()){mode=PLAY;return;}mode=GIFT;sel=0;sbeg();sadd("Tặng quà cho ");sadd(npcName[pnpc[giftP]]);sadd("?");int i=0;for(;sb[i]&&i<59;i++)giftHead[i]=sb[i];giftHead[i]=0;botDirty=1;}
static void giftPick(int r){mode=PLAY;aGuard=6;if(r>=giftN)return;int k=giftK[r],p=giftP,fav=person[p].fav==k;(*itp(k))--;S.gifted|=1<<p;sfx(SFX_COIN);
  sbeg();if(fav){sadd("Ôi, ");sadd(item[k].name);sadd("! ");sadd(person[p].Me);sadd(" thích món này nhất. Cảm ơn ");sadd(person[p].you);sadd(" nhé!");}
  else{sadd(person[p].Me);sadd(" cảm ơn ");sadd(person[p].you);sadd(". Quý hóa quá!");}
  addHeart(p,fav?6:3);dialog(npcName[pnpc[p]],sb,A_NONE);}
/* ------------------------------------------------------------ nói chuyện khi đã xong chương 1: lớp hôm nay, truyện theo tim, câu chào, quà, cửa hàng */
static void lifeTalk(int i){int p=pid[i];const char*nm=npcName[i];
  if(errandTell(i)){greet(p);return;}
  if(lessonOpen()&&sjNpc[sjToday()]==i){greet(p);startLesson(sjToday());return;}
  greet(p);
  if(errandTalk(i))return;
  if(S.told[p]<NTALE&&hearts(p)>S.told[p]){dialog(nm,taleOf(p,S.told[p]),A_NONE);S.told[p]++;pts(2);return;}
  const char*t=person[p].day[(S.day+p)&1];
  if(i==N_MAN){dialog(nm,t,A_SHOP);return;}
  giftP=p;dialog(nm,t,!(S.gifted>>p&1)&&giftBuild()?A_GIFT:A_NONE);}
/* ------------------------------------------------------------ nghê con: mỗi ngày vuốt ve +1, cho ăn +2; thân rồi thì cách ngày tha về một viên ngọc sương */
enum{PF_PET=1,PF_FED=2,PF_GIFT=4};
static void petTalk(void){const char*nm=npcName[N_NGHE];
  if(S.petf&PF_GIFT){S.petf&=~PF_GIFT;give(I_NGOC,1);sfx(SFX_WIN);dialog(nm,"Nghê con chạy ra, nhả vào tay cháu một viên ngọc sương mát lạnh. Nó nhặt ở đâu trên núi về đấy!",A_NONE);return;}
  if(!(S.petf&PF_PET)){S.petf|=PF_PET;if(S.bond<5*HP)S.bond++;sfx(SFX_PICK);dialog(nm,"Cháu gãi tai nghê con. Nó lim dim mắt, đuôi ngoáy tít.",A_NONE);return;}
  if(!(S.petf&PF_FED)){int k=S.it[I_COM-2]?I_COM:S.leaf?I_LASAO:-1;
    if(k<0){dialog(nm,"Nghê con ngửi tay cháu tìm đồ ăn. Nó thích lá cỏ sao và bánh cốm.",A_NONE);return;}
    (*itp(k))--;S.petf|=PF_FED;S.bond=S.bond+2>5*HP?5*HP:S.bond+2;sfx(SFX_PICK);botDirty=1;
    dialog(nm,k==I_COM?"Nghê con ăn bánh cốm, liếm mép mãi. Nó dụi đầu vào tay cháu.":"Nghê con nhai lá cỏ sao ngon lành. Nó dụi đầu vào tay cháu.",A_NONE);return;}
  dialog(nm,"Nghê con no rồi, nằm sưởi nắng trước chuồng.",A_NONE);}
static void lifeMorning(void){S.talked=0;S.gifted=0;S.dayf=0;S.erToday=0;if((S.day+2)/10%12+1==6)S.tet=0;   /* giữa năm: xóa sổ việc Tết để Tết sau làm lại */
  S.petf=S.pet&&S.bond>=8&&S.day%2==0?PF_GIFT:0;}
/* ------------------------------------------------------------ chợ chân núi: cô Mận bán hạt giống, bánh cốm; mua lá, hoa, củ, trà, cao, ngọc */
static int shopTab,shopSel,shopN;static u8 shopL[16];   /* tab 0 mua, 1 bán, 2 đồ trang trí nhà (home.h) */
static void decoBuy(int k);static int decoHas(int k);enum{NDECO_=12};
static void shopBuild(void){shopN=0;
  if(shopTab==2){for(int k=0;k<NDECO_;k++)if(!decoHas(k))shopL[shopN++]=k;}
  else if(!shopTab){shopL[shopN++]=I_HATSAO;if(S.les[SJ_THAO]>=1||caveOpen(0))shopL[shopN++]=I_HATDEN;if(S.les[SJ_THAO]>=3||caveOpen(2))shopL[shopN++]=I_HATSAM;shopL[shopN++]=I_COM;}   /* tới chương cần hoa đèn, sâm mây thì chợ bán hạt */
  else for(int k=0;k<NIT;k++)if(item[k].sell&&*itp(k))shopL[shopN++]=k;
  if(shopSel>=shopN)shopSel=shopN?shopN-1:0;}
static void shopAct(void){if(shopSel>=shopN)return;int k=shopL[shopSel];
  if(shopTab==2){decoBuy(k);shopBuild();return;}
  if(!shopTab){if(S.money<item[k].buy||*itp(k)>=99){sfx(SFX_BAD);return;}S.money-=item[k].buy;give(k,1);sfx(SFX_COIN);}
  else{(*itp(k))--;S.money=S.money+item[k].sell>9999?9999:S.money+item[k].sell;sfx(SFX_COIN);}
  shopBuild();}
static void shopStep(void){shopBuild();
  if(rep&K_DOWN&&shopN){shopSel=(shopSel+1)%shopN;sfx(SFX_MOVE);}if(rep&K_UP&&shopN){shopSel=(shopSel+shopN-1)%shopN;sfx(SFX_MOVE);}
  if(down&(K_LEFT|K_RIGHT|K_L|K_R)){shopTab=(shopTab+(down&(K_LEFT|K_L)?2:1))%3;shopSel=0;sfx(SFX_MOVE);shopBuild();}
  if(rep&K_A)shopAct();
  if(down&K_TOUCH){int top=shopSel>4?shopSel-4:0;
    if(ty<28){if(tx<55){shopTab=0;shopSel=0;}else if(tx<104){shopTab=1;shopSel=0;}else if(tx<153){shopTab=2;shopSel=0;}else if(tx<202){mode=PLAY;aGuard=6;}sfx(SFX_MOVE);shopBuild();}
    else if(ty>=34&&ty<34+5*24&&(ty-34)/24+top<shopN){shopSel=(ty-34)/24+top;shopAct();}}
  if(down&(K_B|K_START)){mode=PLAY;aGuard=6;}
  if(down|rep)botDirty=1;}
/* ------------------------------------------------------------ sổ tay (START): túi đồ, bạn bè, môn học, bốn nhà */
enum{NBOOK=5};   /* trang sổ tay: túi đồ, bạn bè, môn học, phép, bốn nhà */
static int bookPage,bookSel,bookN,bookP,bookTale,bookSp;static u8 bookL[NIT];
/* nhãn trang: rộng theo chữ, chia đều phần thừa, nằm gọn trong khung giấy (x từ 6 tới 250). tabX(k) là mép trái nhãn k, tabX(NBOOK) là mép phải nhãn cuối + 1 */
static const char*const bookTab[NBOOK]={"Túi đồ","Bạn bè","Môn học","Phép","Bốn nhà"};
static int tabX(int k){int w=0,x=6;for(int j=0;j<NBOOK;j++)w+=textw(bookTab[j]);int pad=(245-(NBOOK-1)-w)/NBOOK;
  for(int j=0;j<k;j++)x+=textw(bookTab[j])+pad+1;return x;}
static void bookBuild(void){bookN=0;for(int k=0;k<NIT;k++)if(*itp(k))bookL[bookN++]=k;if(bookSel>=bookN)bookSel=bookN?bookN-1:0;}
static void bookUse(void){if(bookPage||bookSel>=bookN)return;int k=bookL[bookSel],e=k==I_TRA?40:k==I_CAO?70:k==I_NUOC?EMAX:0;
  if(!e){sfx(SFX_MOVE);return;}
  if(S.energy>=EMAX){sfx(SFX_BAD);return;}
  (*itp(k))--;S.energy=S.energy+e>EMAX?EMAX:S.energy+e;sfx(SFX_WIN);bookBuild();}
/* trang Bạn bè: chọn một người rồi bấm A để nghe lại truyện người ấy đã kể (bấm nữa thì sang truyện kia) */
static void bookRetell(void){int n=S.told[bookP];if(!n){sfx(SFX_BAD);say_("Chưa nghe truyện nào. Thân thêm một tim nữa nhé.");mode=PLAY;return;}
  bookTale=(bookTale+1)%n;dialog(npcName[pnpc[bookP]],taleOf(bookP,bookTale),A_NONE);}
static void bookStep(void){bookBuild();
  if(down&(K_R|K_L)){bookPage=(bookPage+(down&K_R?1:NBOOK-1))%NBOOK;sfx(SFX_MOVE);}
  if(!bookPage&&bookN){if(rep&K_DOWN)bookSel=(bookSel+1)%bookN;if(rep&K_UP)bookSel=(bookSel+bookN-1)%bookN;
    if(rep&K_RIGHT&&bookSel+6<bookN)bookSel+=6;if(rep&K_LEFT&&bookSel>=6)bookSel-=6;if(down&K_A)bookUse();}
  else{if(down&K_RIGHT)bookPage=(bookPage+1)%NBOOK;if(down&K_LEFT)bookPage=(bookPage+NBOOK-1)%NBOOK;}
  if(bookPage==3&&S.sp2&&(down&(K_UP|K_DOWN|K_A))){bookSp^=1;sfx(SFX_MOVE);}
  if(bookPage==1){if(rep&K_DOWN)bookP=(bookP+1)%NPP;if(rep&K_UP)bookP=(bookP+NPP-1)%NPP;if(down&K_A){bookRetell();return;}}
  if(down&K_TOUCH){if(ty<26){int k=NBOOK-1;while(k&&tx<tabX(k))k--;bookPage=k;sfx(SFX_MOVE);}
    else if(bookPage==1&&ty>=28&&ty<28+NPP*13){int p=(ty-28)/13;if(p==bookP){bookRetell();return;}bookP=p;sfx(SFX_MOVE);}
    else if(!bookPage&&ty>=30&&ty<150){int c=(tx>=128)*6+(ty-30)/20;if(c<bookN){if(c==bookSel)bookUse();else{bookSel=c;sfx(SFX_MOVE);}}}}
  if(down&(K_B|K_START)){mode=PLAY;aGuard=6;}
  if(down|rep)botDirty=1;}
