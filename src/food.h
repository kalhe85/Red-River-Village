/* Nấu ăn: đồ bếp mua ở quán bà Cả và chợ phiên, 27 món Việt, món cúng ngày lễ.
   Món dễ thì biết sẵn; món khác do dân làng dạy khi thân thêm tim. Lời kể viết cho trẻ khoảng 9 tuổi, dấu | là sang trang. */
enum{P_NEP,P_BOT,P_DUONG,P_VUNG,P_MAM,P_HANH,P_LADONG,P_GAC,P_THIT,P_TRUNG,P_DAUPHU,P_CUA,P_BUN,P_RAUDAY,NPAN0,P_TRUNGVIT=NPAN0,P_CAM,NPAN1,
     P_TRE=NPAN1,P_CUI,P_MANG,P_SEN,P_HATSEN,P_CHE,P_TRASEN,P_RUOU,P_CO,P_CHEGIONG,P_NGAICUU,P_TIATO,P_KINHGIOI,P_GUNG,P_NGHE,P_KIMNGAN,NPAN};  /* từ NPAN1: đồ tự kiếm, tự làm (0.2) */
/* at: 0 bán ở quán bà Cả, 1 bán ở chợ phiên, 2 không bán (trứng vịt nhà nuôi), 3 tự kiếm, 5 ông lang và cô Hằng bán */
static const struct{const char*n;u8 cost,at;}pan[NPAN]={
 {"Gạo nếp",6,0},{"Bột gạo",4,0},{"Đường",4,0},{"Vừng",3,0},{"Mắm muối",2,0},{"Hành",2,0},{"Lá dong",2,0},
 {"Quả gấc",10,1},{"Thịt lợn",15,1},{"Trứng gà",8,1},{"Đậu phụ",4,1},{"Cua đồng",8,1},{"Bún",4,1},{"Rau đay",3,1},
 {"Trứng vịt",0,2},{"Cám gạo",2,0},
 {"Cây tre",0,3},{"Củi",0,3},{"Măng",0,3},{"Bông sen",0,3},{"Hạt sen",0,3},{"Búp chè",0,3},{"Trà sen",0,3},{"Rượu gạo",0,3},{"Cỏ",0,3},{"Cây chè giống",40,5},
 {"Ngải cứu",0,3},{"Tía tô",0,3},{"Kinh giới",0,3},{"Gừng",0,3},{"Nghệ",0,3},{"Kim ngân",0,3}};
#define PI(p) (NI+(p))   /* nguyên liệu: 0..NI-1 là nông sản, cá trong túi; từ NI trở đi là đồ bếp */
enum{D_COM,D_RAU,D_KHOAI,D_NGO,D_CAMUOI,D_SUHAO,D_DAUPHU,D_CARO,D_CAKHO,D_CANHCHUA,D_CANHCUA,D_BUNRIEU,D_BANHCUON,D_NEM,
     D_GIO,D_THITDONG,D_DUAHANH,D_CHUNG,D_GIAY,D_TROI,D_CHAY,D_TRO,D_XOIGAC,D_XOIDO,D_CHE,D_COM2,D_RUOU,ND0,D_CANHMANG=ND0,D_CHESEN,ND};
typedef struct{const char*n;u8 ing[4][2];s8 who;u8 heart,eat;const char*desc;}Dish;
static const Dish dish[ND]={
 {"Cơm trắng",{{RICE,1}},-1,0,25,"Thóc xay ra gạo, vo sạch rồi nấu thành cơm. Bữa cơm nhà nào cũng có nồi cơm trắng thơm.|Ăn cơm nhớ mời ông bà, bố mẹ trước: “Cháu mời ông bà xơi cơm ạ!”"},
 {"Rau muống luộc",{{RAU,1}},-1,0,20,"Rau muống luộc chấm nước mắm, thêm bát nước rau vắt chanh. Món quen nhất của bữa cơm quê.|Ca dao có câu: “Anh đi anh nhớ quê nhà, nhớ canh rau muống, nhớ cà dầm tương.”"},
 {"Khoai lang luộc",{{KHOAI,1}},-1,0,28,"Khoai lang luộc bùi và ngọt. Ngày xưa nhà nghèo ăn khoai thay cơm.|Mùa đông, trẻ con hay vùi khoai vào bếp tro cho chín, bóc ra thơm phức."},
 {"Ngô luộc",{{NGO,1}},-1,0,26,"Bắp ngô luộc còn nóng hổi, hạt vàng căng mẩy.|Trẻ con chăn trâu hay nướng ngô trên đống lửa rơm ngoài đồng."},
 {"Cà pháo muối",{{CA,2},{PI(P_MAM),1}},-1,0,25,"Cà pháo rửa sạch, ngâm muối trong vại mấy ngày là ăn được. Cắn một miếng nghe giòn tan.|Cà pháo muối ăn với canh cua, rau muống là đúng vị quê."},
 {"Su hào xào",{{SUHAO,1},{PI(P_HANH),1}},N_THIET,1,35,"Su hào thái sợi, xào với hành cho giòn ngọt. Su hào trồng vào mùa đông, lúc trời lạnh.|Củ su hào nằm trên mặt đất, lá mọc tua tủa như cái ô nhỏ."},
 {"Đậu phụ rán",{{PI(P_DAUPHU),1},{PI(P_HANH),1}},N_SU,2,30,"Đậu phụ làm từ hạt đậu nành xay ra, nấu rồi ép thành bìa trắng.|Rán vàng giòn, chấm mắm tôm hoặc nước mắm hành. Món này ăn chay cũng được."},
 {"Cá rô rán",{{RO,2}},N_TI,2,40,"Cá rô đồng nhỏ mà chắc thịt. Rán vàng giòn, ăn cả xương được.|Ngày xưa trẻ con hay rủ nhau đi tát ao, bắt cá rô đồng về cho mẹ rán."},
 {"Cá kho",{{TRAM,1},{PI(P_MAM),1},{PI(P_DUONG),1}},N_BAY,1,70,"Cá kho trong niêu đất, đun liu riu cả ngày bằng lửa nhỏ, cá săn lại, xương mềm.|Ngày Tết, nhiều nhà ở đồng bằng Bắc Bộ có nồi cá kho để ăn dần cả tháng giêng."},
 {"Canh cá nấu chua",{{CHEP,1},{PI(P_HANH),1}},N_BAY,3,45,"Cá chép nấu canh với quả chua như sấu, khế, thêm thì là, hành.|Ngày hè nóng, bát canh chua mát ruột lắm."},
 {"Canh cua rau đay",{{PI(P_CUA),1},{PI(P_RAUDAY),1}},N_MAN,2,40,"Cua đồng bắt ngoài ruộng, giã nhỏ, lọc lấy nước. Đun lên thì gạch cua nổi thành từng mảng.|Nấu với rau đay, mồng tơi, ăn kèm cà pháo. Mùa hè ăn canh cua là mát nhất."},
 {"Bún riêu cua",{{PI(P_CUA),1},{PI(P_BUN),1},{PI(P_HANH),1}},N_LUA,1,55,"Riêu cua là gạch cua đồng nổi lên trong nồi nước dùng chua chua.|Chan riêu lên bún trắng, thêm hành hoa, rau sống. Sáng chợ phiên, hàng bún riêu đông khách nhất."},
 {"Bánh cuốn",{{PI(P_BOT),1},{PI(P_THIT),1},{PI(P_HANH),1}},N_LUA,3,50,"Bột gạo pha loãng, tráng mỏng trên tấm vải căng trên nồi hơi. Bánh chín thì cuốn nhân thịt, mộc nhĩ.|Rắc hành phi, chấm nước mắm pha. Bánh cuốn mỏng như lụa mới là khéo tay."},
 {"Nem rán",{{PI(P_THIT),1},{PI(P_TRUNG),1},{PI(P_BOT),1}},N_TI,4,55,"Thịt băm trộn trứng, miến, mộc nhĩ, cuốn trong bánh đa nem làm từ bột gạo, rồi rán vàng.|Ngày Tết, ngày giỗ, mâm cỗ miền Bắc hay có đĩa nem rán."},
 {"Giò lụa",{{PI(P_THIT),2},{PI(P_LADONG),1},{PI(P_MAM),1}},N_BACA,5,70,"Thịt lợn nạc giã thật nhuyễn với nước mắm, gói chặt trong lá chuối, lá dong rồi luộc.|Cắt ra mặt giò trắng hồng, mịn như lụa nên gọi là giò lụa. Mâm cỗ Tết không thể thiếu."},
 {"Thịt đông",{{PI(P_THIT),1},{PI(P_MAM),1}},N_CHIEF,2,50,"Thịt lợn nấu nhừ với mộc nhĩ, để qua đêm lạnh thì nước đông lại trong như thạch.|Món này chỉ làm được vào mùa đông lạnh, nên thành món Tết của người miền Bắc."},
 {"Dưa hành",{{PI(P_HANH),2},{PI(P_MAM),1}},N_CHIEF,3,20,"Củ hành muối chua trong vại. Ăn kèm bánh chưng, thịt mỡ cho đỡ ngấy.|Câu đối Tết xưa: “Thịt mỡ, dưa hành, câu đối đỏ; cây nêu, tràng pháo, bánh chưng xanh.”"},
 {"Bánh chưng",{{PI(P_NEP),2},{DO,1},{PI(P_THIT),1},{PI(P_LADONG),2}},N_BACA,4,90,"Gói bằng lá dong, nhân đỗ xanh và thịt lợn, luộc suốt một đêm.|Bánh chưng vuông tượng trưng cho đất, theo chuyện Lang Liêu thời vua Hùng. Tết nào cũng phải có để cúng tổ tiên."},
 {"Bánh giầy",{{PI(P_NEP),2},{DO,1}},N_CUDO,4,50,"Xôi nếp giã thật nhuyễn trong cối, nặn thành bánh tròn trắng.|Bánh giầy tròn tượng trưng cho trời, đi đôi với bánh chưng vuông là đất. Ngày Giỗ Tổ hay dâng bánh chưng, bánh giầy."},
 {"Bánh trôi",{{PI(P_NEP),1},{PI(P_DUONG),1}},N_SU,1,30,"Bột nếp nặn viên tròn, giữa có miếng đường, thả vào nồi nước sôi. Bánh chín thì nổi lên.|Bánh trôi làm vào Tết Hàn thực, mồng ba tháng ba âm lịch."},
 {"Bánh chay",{{PI(P_NEP),1},{DO,1},{PI(P_DUONG),1},{PI(P_VUNG),1}},N_SU,3,40,"Viên bột nếp nhân đỗ xanh, luộc chín rồi chan nước đường gừng, rắc vừng trắng.|Bánh chay đi đôi với bánh trôi trong ngày Tết Hàn thực."},
 {"Bánh tro",{{PI(P_NEP),1},{PI(P_LADONG),1},{PI(P_DUONG),1}},N_MIT,4,35,"Gạo nếp ngâm nước tro, gói lá rồi luộc, bánh trong và vàng như hổ phách. Chấm mật hoặc đường.|Bánh tro ăn vào Tết Đoan Ngọ, mồng năm tháng năm."},
 {"Xôi gấc",{{PI(P_NEP),1},{PI(P_GAC),1}},N_MIT,2,45,"Gạo nếp đồ với ruột quả gấc nên đỏ au. Màu đỏ là màu may mắn.|Ngày Tết, đám cưới, đầy tháng em bé, người ta hay nấu xôi gấc."},
 {"Xôi đỗ",{{PI(P_NEP),1},{DO,1}},N_CUDO,2,45,"Gạo nếp đồ với đỗ xanh trong chõ, dẻo và bùi.|Ngày rằm, mồng một, đĩa xôi đỗ thường được đặt lên bàn thờ cúng tổ tiên."},
 {"Chè đỗ",{{DO,1},{PI(P_DUONG),1}},N_BACA,1,30,"Đỗ nấu nhừ với đường, có khi thêm chút gạo nếp. Mùa hè ăn mát, mùa đông ăn nóng.|Ngày rằm, nhà nhà nấu chè, xôi để cúng."},
 {"Cốm",{{RICE,2}},N_MAN,4,30,"Lúa nếp còn non được rang, giã, sàng cho ra hạt cốm xanh dẹt, gói trong lá sen.|Cốm có vào mùa thu. Người Hà Nội xưa coi cốm là quà của mùa thu."},
 {"Rượu nếp",{{PI(P_NEP),2}},N_THIET,3,35,"Gạo nếp cái hoa vàng đồ chín, rắc men, ủ vài ngày thành rượu nếp ngọt thơm.|Sáng Tết Đoan Ngọ, cả nhà ăn rượu nếp để “giết sâu bọ” trong bụng."},
 {"Canh măng",{{PI(P_MANG),1},{PI(P_MAM),1}},-1,0,30,"Măng tre đào lúc còn non, luộc kỹ cho hết đắng rồi nấu canh với chút mắm muối.|Măng phải luộc kỹ mới ăn được. Măng không đào thì lớn thành cây tre, nên đào vừa đủ thôi."},
 {"Chè hạt sen",{{PI(P_HATSEN),2},{PI(P_DUONG),1}},N_SU,4,40,"Hạt sen bóc vỏ, bỏ tâm đắng, nấu với đường phèn thành chè thanh mát.|Sư cô bảo hạt sen giúp ngủ ngon. Chè sen còn hay dùng để cúng rằm."},
};
/* món cúng hợp với từng ngày lễ (theo thứ tự bảng fest) */
#define DM(a) (1u<<(a))
static const u32 festDish[11]={
 DM(D_CHUNG)|DM(D_GIO)|DM(D_THITDONG)|DM(D_DUAHANH),   /* Tết Nguyên Đán */
 DM(D_XOIGAC)|DM(D_XOIDO)|DM(D_CHE),                     /* Rằm tháng Giêng */
 DM(D_XOIDO)|DM(D_GIO)|DM(D_CHUNG),                      /* Hội làng */
 DM(D_TROI)|DM(D_CHAY),                                  /* Hàn thực */
 DM(D_CHUNG)|DM(D_GIAY),                                 /* Giỗ Tổ */
 DM(D_RUOU)|DM(D_TRO),                                   /* Đoan Ngọ */
 DM(D_XOIDO)|DM(D_CHE)|DM(D_DAUPHU),                     /* Rằm tháng Bảy: cỗ chay */
 DM(D_COM2)|DM(D_XOIGAC)|DM(D_CHE),                      /* Trung thu */
 DM(D_COM)|DM(D_COM2),                                   /* Tết Cơm mới */
 DM(D_XOIDO)|DM(D_XOIGAC),                               /* ông Công ông Táo */
 DM(D_CHUNG)|DM(D_GIO)|DM(D_THITDONG)|DM(D_DUAHANH)|DM(D_NEM)};  /* Tất niên */
/* món dân làng thích nhất, món không hợp (nhà chùa ăn chay nên không nhận món có thịt, cá, cua, rượu) */
static const u32 dlove[NPPL]={DM(D_GIO)|DM(D_RUOU)|DM(D_CHUNG), DM(D_CHE)|DM(D_GIAY), DM(D_BUNRIEU)|DM(D_BANHCUON), DM(D_XOIDO)|DM(D_CANHCUA), DM(D_NEM)|DM(D_NGO),
  DM(D_DAUPHU)|DM(D_CHAY)|DM(D_TROI), DM(D_CAKHO)|DM(D_RUOU), DM(D_CANHCUA)|DM(D_CAMUOI), DM(D_THITDONG)|DM(D_CHUNG), DM(D_XOIGAC)|DM(D_TROI)};
static const u32 dhate[NPPL]={0,0,0,0,DM(D_DUAHANH),
  DM(D_CARO)|DM(D_CAKHO)|DM(D_CANHCHUA)|DM(D_CANHCUA)|DM(D_BUNRIEU)|DM(D_BANHCUON)|DM(D_NEM)|DM(D_GIO)|DM(D_THITDONG)|DM(D_CHUNG)|DM(D_RUOU),0,0,0,0};
static const char*const dhateLine[NPPL]={0,0,0,0,"Eo, dưa hành chua lắm, em không ăn đâu!","Nhà chùa ăn chay, không dùng món có thịt, cá hay rượu. Con mang về mời người nhà nhé.",0,0,0,0};
