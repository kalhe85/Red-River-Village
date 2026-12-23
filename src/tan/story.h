/* Trường Mây: lời thoại chương 1. Dấu | ngăn trang, dấu @ thay bằng tên nhà của bạn nhỏ (Long, Lân, Quy, Phượng).
   Câu ngắn, dễ hiểu cho trẻ 9 tuổi; mỗi trang tối đa 4 dòng (tests/tan_test.h kiểm). */
#pragma once
static const char*const houseName[4]={"Long","Lân","Quy","Phượng"};
static const char*const houseDesc[4]={
 "Màu chàm. Rồng bay trong mây, làm mưa cho ruộng đồng. Học trò nhà Long dũng cảm, hay giúp bạn.",
 "Màu đỏ. Kỳ lân hiền lành, đi không giẫm lên cỏ non. Học trò nhà Lân tốt bụng và công bằng.",
 "Màu ngọc. Rùa đi chậm mà chắc, cõng được cả bia đá. Học trò nhà Quy chăm chỉ, ham đọc sách.",
 "Màu vàng. Chim phượng múa thì trời yên, gió lặng. Học trò nhà Phượng khéo tay, yêu cái đẹp."};

#define T_BAY0 "Tới bến mây rồi cháu ạ! Trường Mây ở ngay trên kia, trên đỉnh núi Tản.|Người làng kể: thần núi Tản Viên dạy dân trồng lúa, đắp đê. Trường này giữ những phép ấy.|Cháu cầm chắc cây sáo trúc của bà nhé. Cứ theo lối đá mà lên, thầy Tùng đang đợi."
#define T_BAY1 "Cứ theo lối đá mà lên, cháu ạ. Thầy Tùng đang đợi ở sân trường.|Ông chở đò ở bến sông làng mình bao năm, mà ít ai biết đò ông còn lên được tới đây."
#define T_BAY2 "Ngày xưa bà cháu cũng ngồi đò của ông lên núi học đấy. Bà cháu nghe được tiếng đất, giỏi nhất trường.|Tết ông lại chở cháu về thăm làng."

#define T_TUNG0 "Chào con! Thầy là Tùng, trông nom Trường Mây. Thầy đã nghe hạc kể về con.|Ngày mai mới làm lễ nhập học. Hôm nay con cứ đi một vòng cho quen.|Con nghe được tiếng đất như bà con ngày trước. Chỗ nào có dấu phép cổ sẽ lấp lánh trước mắt con.|Ở bến mây và sân trường có 10 chỗ như thế. Tìm đủ rồi về kể thầy nghe nhé."
#define T_TUNG_FOUND "Con tìm đủ cả 10 chỗ rồi! Tai con thính thật, giống hệt bà con.|Sáng mai làm lễ nhập học. Con sẽ chọn một trong bốn nhà: Long, Lân, Quy, Phượng.|Gian nhà sàn của con ở xóm phía tây, đi qua cầu mây là tới. Con về ngủ sớm nhé."
#define T_TUNG_REST "Con về gian nhà sàn ở phía tây mà nghỉ. Tới bên giường, bấm A là ngủ."
#define T_TUNG_ENROLL "Hôm nay Trường Mây đón học trò mới. Cả trường cùng mừng con!|Đầu năm, người xưa có tục khai bút: viết nét chữ đầu tiên, mong cả năm học giỏi.|Trường mình có bốn nhà, theo bốn con vật thiêng: Long, Lân, Quy, Phượng.|Nhà nào cũng quý. Con hãy chọn nhà hợp với lòng mình."
#define T_TUNG_HOUSE "Nhà @ chào đón con! Đây là áo học trò của nhà @, con mặc vào đi.|Học tốt, giúp bạn thì nhà con được thêm điểm. Cuối năm, nhà nhiều điểm nhất được giữ cờ của trường.|Giờ con vào giảng đường nhé. Cô Vân đang đợi ở lớp Bùa chú."
#define T_TUNG_STUDY "Con chăm học, chăm vườn là thầy vui rồi. Có gì lạ trên núi thì về kể thầy nghe."
#define T_TUNG_END "Rùa Con chịu mở mắt nói chuyện với con ư? Mấy chục năm rồi nó chỉ ngủ.|Con biết chuyện Sơn Tinh, Thủy Tinh chứ? Nước dâng cao bao nhiêu, núi lại cao lên bấy nhiêu.|Người kể chuyện chỉ nói tới thắng thua. Còn thầy nghĩ: núi với sông phải hòa thuận thì dân mới yên.|Bốn hang của Long, Lân, Quy, Phượng sẽ lần lượt mở theo bốn mùa. Con cứ học cho giỏi đã.|Nhà @ được thêm 20 điểm. Hôm nay con làm thầy rất vui."
#define T_TUNG_DONE "Sang mùa hạ, hang đầu tiên sẽ mở. Từ giờ tới đó, con cứ chăm vườn, chăm học."

#define T_SIM0 "Bạn là học trò mới à? Tớ là Sim, ở bản dưới chân núi. Tớ lên trước bạn có một hôm thôi.|Tớ thích nhà Quy, vì nhà Quy có nhiều sách. Còn bạn thích nhà nào?"
#define T_SIM_REST "Mai nhập học rồi, hồi hộp quá! Tối nay bạn nhớ ngủ sớm nhé."
#define T_SIM_ENROLL "Thầy Tùng đang đợi bạn ở giữa sân kìa. Tớ vào nhà Quy rồi!"
#define T_SIM_SAME "Bạn cũng vào nhà Quy à? Mình cùng nhà rồi, thích quá!|Lớp Bùa chú ở trong giảng đường. Cô Vân hiền lắm."
#define T_SIM_OTHER "Bạn vào nhà @ à? Áo đẹp thế! Tớ ở nhà Quy.|Lớp Bùa chú ở trong giảng đường. Cô Vân hiền lắm."
#define T_SIM_CAVE "Bạn biết không, trong rừng trúc phía đông có hang Đom Đóm. Tối om, mà lấp lánh như sao.|Các anh chị bảo trong hang có con rùa đá biết nói. Tớ chưa dám vào."
#define T_SIM_RAM "Hôm nay Rằm tháng Giêng, trăng tròn đầu tiên của năm đấy!|Ở bản tớ, nhà nào cũng thổi xôi, nấu chè cúng rằm. Ông bà bảo: cúng cả năm không bằng Rằm tháng Giêng."
#define T_SIM_END "Rùa đá nói được thật à? Lần sau cho tớ đi cùng với nhé!"

#define T_VAN_INTRO "Chào con, cô là Vân. Cô dạy môn Bùa chú.|Bùa là nét vẽ gửi lời nhờ tới trời đất. Vẽ đúng nét, nhờ thật lòng, thì mây gió sẽ nghe.|Hôm nay cô dạy bùa Gọi mưa. Con cầm bút, vẽ theo nét mờ ở màn hình dưới nhé."
#define T_VAN_MUA "Giỏi lắm! Con đã học được phép Gọi mưa. Nhà @ được thêm 10 điểm.|Đứng ở chỗ trống, bấm X là gọi được một đám mưa nhỏ. Mỗi lần gọi mưa tốn một ít sức.|Thầy Sâm ở xóm nhà sàn đang cần người tưới vườn. Con sang giúp thầy nhé."
#define T_VAN_WAIT "Hôm nay con học thế là đủ. Ngủ một giấc, mai quay lại, cô dạy bùa Gọi nắng."
#define T_VAN_BUSY "Con sang xóm nhà sàn giúp thầy Sâm tưới vườn đã nhé. Học phải đi đôi với làm."
#define T_VAN_INTRO2 "Hôm nay cô dạy bùa Gọi nắng. Một đốm nắng nhỏ thôi, đủ thắp một ngọn đèn, sưởi một luống cây.|Người xưa chia muôn vật làm năm hành: Kim, Mộc, Thủy, Hỏa, Thổ. Mưa thuộc Thủy, nắng thuộc Hỏa.|Con vẽ theo nét mờ nhé."
#define T_VAN_NANG "Con học được phép Gọi nắng rồi! Nhà @ thêm 10 điểm. Bấm L hoặc R để đổi phép.|Cây đã tưới mà được sưởi nắng thì lớn nhanh hơn. Mỗi ngày sưởi một lần thôi.|Con nhớ nhé: Thủy làm dịu Hỏa. Gặp lửa nghịch thì gọi mưa, đừng gọi nắng."
#define T_VAN_DONE "Con siêng tập vẽ bùa nhé. Sang mùa hạ cô dạy phép mới."

#define T_SAM_HI "Thầy là Sâm, dạy môn Thảo dược. Vườn thuốc này là của cả trường.|Con học xong bùa Gọi mưa thì sang đây, thầy có việc nhờ."
#define T_SAM_SEED "A, học trò mới! Thầy là Sâm, dạy môn Thảo dược. Vườn thuốc này là của cả trường.|Thầy cho con 8 hạt cỏ sao. Cỏ sao chỉ mọc trên núi cao, lá sáng như sao đêm.|Trước nhà sàn của con có mảnh vườn nhỏ. Con gieo hạt rồi gọi mưa tưới cho cây nhé."
#define T_SAM_PLANT "Con gieo ít nhất 3 hạt ở mảnh vườn trước nhà sàn. Gieo xong thì đứng cạnh vườn, bấm X gọi mưa."
#define T_SAM_GOOD "Đất ướt đều rồi, khéo lắm! Nhà @ thêm 5 điểm.|Ông bà mình dặn: nhất nước, nhì phân, tam cần, tứ giống. Trồng cây thì nước là quan trọng nhất.|Mỗi sáng con nhớ tưới. Cây đủ nước ba hôm thì hái được lá. Mai cô Vân dạy con phép mới đấy."
#define T_SAM_GROW "Cỏ sao ưa nước lắm, sáng nào cũng phải tưới. Lá chín thì sáng lên, lúc ấy mới hái.|Hái rồi con được lại hạt, gieo tiếp được."
#define T_SAM_DONE "Lá cỏ sao con cứ để dành. Sau này học Bào chế sẽ cần tới."

#define T_DOOR_HALL "Cửa gỗ lim khép kín, thơm mùi trầm. Bên trong vọng ra tiếng lật sách.|Làm lễ nhập học xong, con mới được vào lớp."
#define T_CAVE_DARK "Trong hang tối om, chỉ thấy vài đốm sáng xanh. Chưa biết phép thắp đèn thì chưa nên vào."
#define T_BIEN "Biển gỗ ghi: “Hang Đom Đóm. Trong hang tối, nhớ thắp đèn đá.”"
#define T_CUADA "Cửa đá khắc hình mặt trời. Bên dưới có dòng chữ: “Ba ngọn đèn cùng sáng, cửa mới mở.”"
#define T_DOM_SEE "Một đốm lửa nhỏ nhảy nhót chắn lối. Nó cười khanh khách, không cho ai qua.|Lửa nghịch thế này, phải dùng phép nào cho nó dịu lại nhỉ?"
#define T_DOM_CALM "Mưa rơi lộp độp. Đốm lửa dịu lại, ngáp một cái rõ to.|“Tớ là Đốm. Tớ nghịch vì ở đây một mình buồn lắm. Bạn chơi với tớ nhé!”|Đốm bay sang bên, nhường lối cho cháu."
#define T_DOM_FRIEND "“Bạn lại vào chơi à? Tớ soi đường cho bạn nhé!” Đốm lượn một vòng, sáng rực."
#define T_BIA_HANG "Bia khắc: “Suối sâu hai sải. Kê hai tảng đá thẳng một hàng mới qua được.”|“Đá kẹt thì chạm tay vào bia, đá về chỗ cũ.”"
#define T_RUA_SLEEP "Rùa đá ngủ say. Trên mai có ba vết lõm hình ngôi sao.|Hình như phải đặt ba lá cỏ sao vào đây."
#define T_RUA_WAKE "Cháu đặt ba lá cỏ sao lên mai rùa. Lá sáng dần. Rùa đá mở mắt!|“Lâu lắm mới có đứa trẻ nghe được tiếng đất. Ta là Rùa Con, giữ cửa hang này.”|“Nhìn bức vẽ trên vách đi. Nước sông mỗi năm một dữ hơn. Đê làng cháu rồi sẽ khó giữ.”|“Ngày xưa bốn linh vật Long, Lân, Quy, Phượng giữ cho núi sông hòa thuận. Nay các ngài ngủ cả rồi.”|“Mỗi ngài để lại một thử thách trong một hang đá. Qua đủ bốn hang, cháu sẽ hiểu vì sao sông giận.”|“Về kể với thầy Tùng. Và nhớ lấy: nước không phải kẻ thù.”"
#define T_RUA_AGAIN "“Đi đi, cháu. Bốn hang đang đợi. Còn ta ngủ thêm một giấc đã.”"
#define T_BICHHOA "Bức vẽ cổ trên vách: sóng nước dâng quanh chân núi. Bốn góc là rồng, lân, rùa, phượng."
#define T_KHAI_MEET "Em là học trò mới à? Anh là Khải, lớp trên, nhà Long. Anh đứng ngoài nghe hết rồi.|Quê anh ở bãi sông. Năm nào lũ cũng cuốn mất ruộng ngô nhà anh.|Trong núi có viên ngọc nước. Ai giữ ngọc thì bảo được sông đứng yên. Anh sẽ tìm ra nó.|Em nghe được tiếng đất, đúng không? Khi nào anh cần, em giúp anh nhé."
#define T_KHAI_WAIT "Em về kể thầy Tùng đi. Còn chuyện viên ngọc nước, em khoan nói với ai nhé."
#define T_KHAI_DONE "Em cứ nghĩ đi. Ngọc nước mà về tay anh, bãi sông quê anh sẽ không còn lũ nữa."
#define T_FAINT "Cháu mệt quá, ngủ gục lúc nào không hay. Cô Vân đã cõng cháu về nhà sàn.|Cô để lại mảnh giấy: “Sức yếu thì đừng cố. Ngủ đủ giấc rồi hãy đi tiếp, con nhé.”"
#define T_LATE "Khuya quá rồi! Thầy Sâm đi tuần thấy cháu, liền đưa cháu về nhà sàn ngủ."
#define T_DESK "Trên bàn có giấy dó, bút lông, nghiên mực. Cây sáo trúc của bà nằm ngay ngắn bên cạnh.|Giấy dó làm từ vỏ cây dó, dai và bền. Tranh Đông Hồ cũng in trên giấy này."
#define T_CHEST "Hòm gỗ đựng quần áo. Mẹ gói thêm cho cháu túi bánh khảo, ăn dần cho đỡ nhớ nhà."
#define T_WINDOW "Ngoài cửa sổ, mây trôi ngang tầm mắt. Xa xa là dòng sông Hồng đỏ nặng phù sa."
#define T_HOANH "Bức hoành phi sơn son thếp vàng đề: “Tiên học lễ, hậu học văn.”|Nghĩa là: trước học lễ phép, sau mới học chữ."
#define T_SHELF "Giá sách toàn sách cũ, giấy đã ngả vàng: Sử tích, Thảo dược, Bùa chú, Linh thú, Bào chế.|Năm môn học của Trường Mây đấy."
#define T_END1 "Hết chương 1"
#define T_END2 "Mùa xuân lên núi"
#define T_END3 "Bốn hang của Long, Lân, Quy, Phượng đang đợi ở chương 2. Bạn vẫn chơi tiếp được: chăm vườn, thăm thầy cô."
