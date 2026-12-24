/* Trường Mây: lời thoại chương 2-5 (bốn hang thử thách và đoạn kết). Dấu | ngăn trang, dấu @ là tên nhà.
   Câu ngắn, dễ hiểu cho trẻ 9 tuổi; mỗi trang tối đa 4 dòng (tests/tan_test.h kiểm).
   Ngũ hành tương khắc dùng để dỗ tinh linh: nước dập lửa, lửa nung kim, kim chặt cây, rễ cây giữ đất, đất ngăn nước. */
#pragma once
/* ---- thầy Tùng gọi vào chương (chỉ số 0..3 là chương 2..5) */
static const char*const T_CALL[4]={
 "Con lại đây. Hè về rồi, hang đầu tiên đã mở: hang Phượng, trên đỉnh núi.|Chim phượng giữ lửa cho núi Tản. Trong hang có mấy tinh linh lửa hay nghịch.|Tinh linh không xấu đâu con. Chúng chỉ nghịch như trẻ nhỏ. Dỗ đúng cách là chúng hiền ngay.|Con vào giảng đường trước đã. Cô Vân có phép mới cho con.",
 "Con ơi, gió heo may về rồi. Hang thứ hai đã mở: hang Lân.|Hang Lân nằm trong rừng trúc, sương che kín lối. Phải gọi gió thổi tan sương mới thấy cửa.|Kỳ lân giữ đất cho núi. Rằm tháng Tám, trẻ con múa lân, rước đèn là để nhớ ơn lân mang điều lành.|Con vào gặp cô Vân nhé. Cô dạy con phép Rung chuông.",
 "Gió bấc về rồi con ạ. Hang thứ ba đã mở: hang Quy, sau thác Bạc.|Từ chợ chân núi, con đi về phía đông là tới thác.|Rùa thần giữ nước cho núi. Rùa đã thấy cả nghìn mùa lũ, biết nhiều chuyện lắm.|Lần này cô Vân dạy con phép Đắp đất. Con vào giảng đường đi.",
 "Tháng Chạp rồi, sắp Tết. Hang cuối cùng đã mở: hang Long, ngay dưới giếng mây.|Thầy lo quá. Sáng nay Khải đã xuống giếng một mình. Nó quyết lấy viên ngọc nước.|Ba dấu ấn của con sẽ mở đường. Con tới bên giếng mây, bấm A là xuống được.|Con mang theo cây sáo trúc của bà. Bà con từng thổi sáo cho rồng nghe đấy."};
/* ---- tấm bìa mở chương: tên chương, mùa, một câu kể */
static const char*const T_CARD1[4]={"Chương 2","Chương 3","Chương 4","Chương 5"};
static const char*const T_CARD2[4]={"Mùa hạ: hang Phượng","Mùa thu: hang Lân","Mùa đông: hang Quy","Tháng Chạp: hang Long"};
static const char*const T_CARD3[4]={
 "Xuân qua, hạ tới. Ve kêu râm ran khắp núi Tản. Một sáng đầu hạ, bạn nhỏ thức dậy, sẵn sàng học phép mới.",
 "Hạ qua, thu tới. Lá trúc ngả vàng, sương về nhiều hơn. Một sáng đầu thu, bạn nhỏ thức dậy trong gian nhà sàn.",
 "Thu qua, đông tới. Gió bấc thổi qua mái lá. Một sáng đầu đông, bạn nhỏ thức dậy, kéo áo ấm lên vai.",
 "Một năm sắp hết. Dưới núi, người ta đã gói bánh chưng. Một sáng tháng Chạp, bạn nhỏ thức dậy, cầm chắc cây sáo trúc."};
#define T_CARD_NOJUMP "Thầy Tùng đã gọi. Một thử thách mới đang đợi bạn nhỏ trên núi Tản."
/* ---- cô Vân dạy phép của chương */
static const char*const T_VAN_CH[3]={
 "Hôm nay cô dạy con phép Gọi mầm. Hạt ngủ trong đất nghe phép này sẽ nảy mầm, vươn dây.|Người xưa nói muôn vật có năm hành: Kim, Mộc, Thủy, Hỏa, Thổ. Mỗi hành lại chịu thua một hành.|Nước dập được lửa. Lửa nung chảy kim. Kim chặt được cây. Rễ cây giữ được đất. Đất ngăn được nước.|Gặp tinh linh nghịch, con nhớ mấy câu ấy mà chọn phép. Giờ ta vẽ bùa nhé.",
 "Hôm nay cô dạy con phép Rung chuông. Tiếng chuông đồng ngân xa, đá pha lê nghe là vỡ.|Chuông thuộc hành Kim. Kim chặt được cây, nên tinh linh cây nghe chuông là hết nghịch.|Làng nào cũng có chuông chùa. Tiếng chuông sớm chiều làm lòng người dịu lại. Ta vẽ bùa nhé.",
 "Hôm nay cô dạy con phép Đắp đất. Phép này gom đất lại thành bờ, thành lối đi.|Đất ngăn được nước. Ông cha ta gánh từng gánh đất, đắp nên con đê dài dọc sông Hồng.|Làng Ven Đê của con cũng nằm sau một con đê như thế. Ta vẽ bùa nhé."};
static const char*const T_VAN_CHDONE[3]={
 "Con vẽ đẹp lắm! Đứng cạnh vườn mà gọi mầm, hạt giống tự gieo kín cả luống.|Chim phượng thích hoa đèn, vì hoa sáng như lửa. Con mang 2 bông hoa đèn lên hang làm quà.|Cô cho con 3 hạt hoa đèn. Tưới và sưởi nắng mỗi ngày thì hoa mau nở. Lối lên đỉnh núi ở phía bắc xóm nhà sàn.",
 "Chuông ngân trong lắm! Ở xóm nhà sàn, con rung chuông là nghê con chạy lại ngay.|Mùa thu là mùa cốm. Kỳ lân hiền lành, thích quà quê. Con mang 2 chiếc bánh cốm vào hang nhé.|Bánh cốm có bán ở chợ chân núi. Vào rừng trúc, con nhớ gọi gió cho tan sương.",
 "Vững tay lắm! Đứng cạnh vườn mà đắp đất, luống giữ ẩm tới tận hôm sau.|Rùa sống lâu, quý củ sâm mây lắm. Con mang 1 củ sâm mây tới hang làm quà.|Cô cho con 2 hạt sâm mây. Sâm lớn chậm, con chịu khó tưới và sưởi nắng nhé."};
#define T_VAN_GIO "À, con chưa học phép Gọi gió. Cô dạy luôn: con chụm tay, thổi nhẹ theo chiều lá bay. Thế là được rồi!"
#define T_VAN_CHWAIT "Con chuẩn bị quà cho linh vật chưa? Vào hang nhớ đọc biển gỗ, và nhớ câu năm hành cô dạy."
/* ---- nhắc việc ở màn dưới: [chương][bước gọi, học phép, vào hang, báo thầy] */
static const char*const T_TODO[4][4]={
 {"Thầy Tùng gọi! Ra sân trường gặp thầy.","Vào giảng đường học phép Gọi mầm với cô Vân.","Mang 2 hoa đèn lên hang Phượng ở đỉnh núi, phía bắc xóm nhà sàn.","Về sân trường kể thầy Tùng nghe lời chim Phượng."},
 {"Thầy Tùng gọi! Ra sân trường gặp thầy.","Vào giảng đường học phép Rung chuông với cô Vân.","Mang 2 bánh cốm vào hang Lân ở rừng trúc. Nhớ gọi gió tan sương.","Về sân trường kể thầy Tùng nghe lời kỳ Lân."},
 {"Thầy Tùng gọi! Ra sân trường gặp thầy.","Vào giảng đường học phép Đắp đất với cô Vân.","Mang 1 củ sâm mây tới hang Quy ở thác Bạc, phía đông chợ.","Về sân trường kể thầy Tùng nghe lời rùa Quy."},
 {"Thầy Tùng gọi! Ra sân trường gặp thầy.","","Tới giếng mây ở sân trường, bấm A để xuống hang Long.","Lên sân trường gặp thầy Tùng."}};
/* ---- cửa hang chưa mở, lối đi */
#define T_SHUT_PHUONG "Cửa hang có hình chim phượng xòe cánh. Đá lạnh ngắt, đóng im. Chưa tới lúc vào."
#define T_SHUT_LAN "Cửa hang có dấu chân kỳ lân in trên đá. Đá đóng im. Chưa tới lúc vào."
#define T_SHUT_QUY "Sau màn nước có một cửa hang, khắc hình mai rùa. Đá đóng im. Chưa tới lúc vào."
#define T_FOG_LAN "Sương dày quá, không thấy lối vào hang. Phải gọi gió thổi tan sương đã."
#define T_BIADINH "Bia đá trên đỉnh núi Tản: “Lên cao để nhìn xa. Nhìn xa để thương lấy đất dưới chân mình.”|Từ đây nhìn xuống thấy sông Đà, sông Hồng uốn quanh như hai dải lụa."
#define T_WELL_GO "Mây trong giếng rẽ ra, lộ một lối bậc đá xoáy xuống lòng núi. Ba dấu ấn trong tay cháu ấm dần lên."
#define T_WELL_WAIT "Mây trong giếng xoáy nhẹ. Có tiếng thở rất sâu ở dưới, như ai đang ngủ."
/* ---- biển gỗ trong hang: [hang][biển 1, biển 2] */
static const char*const T_SIGN[4][2]={
 {"Hang Phượng. Tinh linh lửa nghịch thì gọi mưa: nước dập được lửa.|Đèn đá sáng hết thì cửa đá mở. Phép nào thắp được đèn nhỉ?","Khe sâu quá, không nhảy qua được. Bên mép khe có một hạt mầm đang ngủ.|Phòng trên có bệ đá: đẩy tảng đá đè lên bệ thì cửa mở. Chuông đồng kêu inh ỏi thì gọi nắng: lửa làm mềm kim."},
 {"Hang Lân. Đá pha lê chắn lối: tiếng chuông ngân sẽ làm nó vỡ.|Giữ phím đi tới để đẩy tảng đá. Đẩy sai thì tìm bia đá, đá sẽ lăn về chỗ cũ.","Nước ở đây nông: đẩy tảng đá xuống là có chỗ kê chân.|Tinh linh đất nghịch thì gọi mầm: rễ cây giữ được đất. Phòng trên có hai bệ đá, cần hai tảng đá."},
 {"Hang Quy. Chỗ nước lấp lánh là bãi cạn: đắp đất lên là qua được.|Tinh linh nước nghịch thì đắp đất: đất ngăn được nước.","Có ngọn đèn đứng giữa nước. Phép bay xa được hai bước chân đấy.|Tinh linh cây nghịch thì rung chuông: kim chặt được cây."},
 {"Hang Long. Cả năm hành cùng ở đây. Nhớ lấy:|Nước dập lửa. Lửa nung kim. Kim chặt cây. Rễ cây giữ đất. Đất ngăn nước.",""}};
/* ---- tinh linh năm hành: 0 Thủy, 1 Hỏa, 2 Mộc, 3 Kim, 4 Thổ */
static const char*const elName[5]={"Tinh linh nước","Tinh linh lửa","Tinh linh cây","Chuông đồng con","Tinh linh đất"};
static const char*const elSee[5]={
 "Một giọt nước to bằng quả bưởi, nhảy tưng tưng làm ướt hết lối đi.|Đất ngăn được nước. Phép nào gom được đất nhỉ?",
 "Một đốm lửa nhỏ nhảy nhót chắn lối, cười khanh khách.|Nước dập được lửa. Phép nào mang nước tới nhỉ?",
 "Một búi dây leo quấn kín lối đi, vừa quấn vừa lè lưỡi trêu.|Kim chặt được cây. Phép nào có tiếng kim khí nhỉ?",
 "Một quả chuông đồng tí hon lăn qua lăn lại, kêu inh ỏi.|Lửa làm mềm được kim. Phép nào mang hơi ấm tới nhỉ?",
 "Một cục đất tròn lăn ra chắn lối, tung bụi mù mịt.|Rễ cây giữ được đất. Phép nào gọi được cây lên nhỉ?"};
static const char*const elCalm[5]={
 "Đất quây lại thành cái ao nhỏ. Giọt nước nằm yên trong ao, lim dim ngủ. Lối đi khô ráo rồi!",
 "Mưa rơi lộp độp. Đốm lửa xèo một tiếng rồi dịu lại, chỉ còn ấm như hòn than hồng. Nó tránh sang bên.",
 "Tiếng chuông ngân dài. Búi dây leo giật mình, cuộn tròn lại, nở ra một bông hoa trắng. Lối đi mở rồi!",
 "Nắng ấm chiếu vào. Quả chuông thôi kêu, ngáp một cái rồi nằm sưởi nắng. Nó lăn sang bên nhường lối.",
 "Một mầm xanh mọc lên trên đầu cục đất. Nó thích quá, đứng im cho rễ cây ôm lấy mình. Lối đi mở rồi!"};
static const char*const elWrong[5]={
 "Giọt nước vẫn nhảy tưng tưng. Đất mới ngăn được nước.","Đốm lửa vẫn nhảy nhót. Nước mới dập được lửa.","Búi dây leo vẫn quấn kín. Kim mới chặt được cây.",
 "Quả chuông vẫn kêu inh ỏi. Lửa mới làm mềm được kim.","Cục đất vẫn tung bụi. Rễ cây mới giữ được đất."};
static const char*const elBump[5]={"Ối, ướt hết rồi! Đừng lại gần giọt nước đang nghịch.","Ối, nóng quá! Đừng lại gần đốm lửa đang nghịch.","Ối, dây leo quất vào tay! Đừng lại gần nó.","Ối, chói tai quá! Đừng lại gần quả chuông đang kêu.","Ối, bụi bay vào mắt! Đừng lại gần cục đất đang nghịch."};
static const char*const elFriend[5]={"Giọt nước ngủ ngon trong cái ao nhỏ.","Đốm lửa ấm áp, vẫy vẫy cháu.","Bông hoa trắng trên búi dây leo khẽ rung.","Quả chuông đồng nằm sưởi nắng, kêu “coong” một tiếng nhỏ.","Cục đất đứng im, mầm xanh trên đầu đung đưa."};
/* ---- đồ vật trong hang */
#define T_C_LAMP "Đèn đá chưa sáng. Muốn thắp đèn phải gọi nắng."
#define T_C_DOORL "Cửa đá đóng im. Thắp sáng hết đèn đá thì cửa mở."
#define T_C_DOORP "Cửa đá đóng im. Mỗi bệ đá phải có một tảng đá đè lên thì cửa mới mở."
#define T_C_PLATE "Bệ đá lún xuống được, nhưng cháu nhẹ quá. Phải đẩy một tảng đá lên đây."
#define T_C_SEED "Hạt mầm to bằng nắm tay nằm bên mép khe. Gọi mầm thì dây leo sẽ vươn sang bờ bên kia."
#define T_C_CRYSTAL "Đá pha lê trong vắt chắn kín lối. Gõ vào kêu “coong”. Tiếng chuông ngân sẽ làm nó vỡ."
#define T_C_SLOT "Nước ở đây nông, thấy cả đáy. Đẩy một tảng đá xuống là có chỗ kê chân."
#define T_C_SHOAL "Bãi cạn lấp lánh dưới nước. Đắp đất lên là thành lối đi."
#define T_C_STONE "Tảng đá nặng. Giữ phím đi tới là đẩy được."
#define T_C_RESET "Bia khắc: “Đẩy sai thì đừng lo. Chạm vào bia, đá lăn về chỗ cũ.”"
/* ---- lễ vật và lời bốn linh vật */
static const char*const altName[4]={"Tượng Phượng","Tượng Lân","Tượng Quy","Rồng đá"};
static const char*const altWant[4]={
 "Tượng chim phượng bằng đá, cổ vươn cao. Dưới chân tượng có chiếc đĩa đá trống.|Cô Vân dặn mang 2 bông hoa đèn làm quà. Cháu chưa có đủ.",
 "Tượng kỳ lân bằng đá nằm khoanh chân, mắt hiền như mắt nghê. Trước tượng có chiếc đĩa đá trống.|Cô Vân dặn mang 2 chiếc bánh cốm làm quà. Cháu chưa có đủ.",
 "Tượng rùa đá to bằng cái nong, mai phủ rêu. Trước tượng có chiếc đĩa đá trống.|Cô Vân dặn mang 1 củ sâm mây làm quà. Cháu chưa có.",
 ""};
static const char*const altTalk[4]={
 "Cháu đặt hai bông hoa đèn lên đĩa đá. Hoa sáng rực. Tượng đá ấm dần lên.|“Ta là Phượng. Ta giữ lửa cho núi Tản. Cảm ơn cháu đã dỗ lũ nhỏ nhà ta.”|“Lửa nấu cơm, sưởi ấm. Lửa cũng đốt được rừng. Lửa không tốt, không xấu. Tốt xấu là ở người giữ lửa.”|“Nước cũng thế, cháu ạ. Cháu cầm lấy dấu ấn Lửa. Còn ba hang nữa đang đợi.”",
 "Cháu đặt hai chiếc bánh cốm lên đĩa đá. Mùi cốm thơm khắp hang. Tượng đá khẽ rung.|“Ta là Lân. Ta giữ đất cho núi Tản. Ta bước đi không nỡ giẫm lên cỏ non.”|“Đất ôm lấy nước thì thành sông, thành hồ. Con đê không đánh nhau với sông. Đê chỉ đường cho sông đi.”|“Cháu cầm lấy dấu ấn Đất. Muốn nước hiền thì bờ phải vững.”",
 "Cháu đặt củ sâm mây lên đĩa đá. Tượng rùa chớp mắt, chậm rãi ngẩng đầu.|“Ta là Quy. Ta giữ nước cho núi Tản. Ta đã thấy cả nghìn mùa lũ.”|“Lũ dữ thật. Nhưng lũ chở phù sa về bồi cho ruộng. Không có sông thì không có đồng bằng.”|“Viên ngọc nước nằm dưới giếng mây, chỗ Long ngủ. Ngọc không phải cái khóa. Ngọc là trái tim của sông.”|“Cháu cầm lấy dấu ấn Nước. Và nhanh lên: có người cũng đang tìm ngọc.”",
 ""};
static const char*const altAgain[4]={"“Giữ lửa cho khéo nhé, cháu.” Tượng phượng lại im lặng, nhưng đá vẫn còn ấm.","“Bờ vững thì nước hiền.” Tượng lân lại nằm im, mắt như đang cười.","“Đi chậm mà chắc, cháu ạ.” Tượng rùa lại rụt cổ vào mai.","Rồng đá nằm cuộn tròn, thở đều. Viên ngọc nước sáng dịu trên bệ đá."};
static const char*const sealName[4]={"Lửa","Đất","Nước","Rồng"};
/* ---- anh Khải ở cửa hang sau mỗi thử thách (chương 2, 3, 4) */
static const char*const T_KHAI_CH[3]={
 "Em qua được hang Phượng rồi à? Anh thử ba lần mà cửa đá không mở.|Phượng nói gì với em? Lửa không tốt, không xấu ư? Anh chẳng hiểu.|Anh chỉ biết nước sông đang dữ lên từng năm. Anh phải tìm ra viên ngọc.",
 "Lại là em. Em có bánh cốm à? Thơm quá. Mẹ anh cũng hay gói cốm trong lá sen.|Mùa lũ vừa rồi, nước lên tới mái nhà anh. Bố mẹ anh ngồi trên nóc nhà chờ thuyền.|Em hiểu vì sao anh cần viên ngọc rồi chứ? Anh không muốn mẹ anh phải sợ nữa.",
 "Anh nghe hết rồi! Ngọc nước nằm dưới giếng mây, chỗ Long ngủ.|Cảm ơn em nhé. Em đừng cản anh. Có ngọc trong tay, anh sẽ bảo sông đứng yên mãi mãi."};
static const char*const T_KHAI_CHWAIT[3]={"Em về đi. Anh ngồi đây nghĩ thêm một lát.","Bánh cốm mẹ anh gói ngon nhất bãi sông đấy. Tết này anh sẽ về.","Em đừng cản anh."};
/* ---- thầy Tùng nghe kể, hết chương 2, 3, 4 */
static const char*const T_TUNG_CHEND[3]={
 "Dấu ấn Lửa! Con làm được rồi. Phượng nói đúng lắm: tốt xấu là ở người giữ lửa.|Khải cũng lên hang à? Thằng bé thương bố mẹ, nhưng nó vội quá. Con đừng giận nó.|Nhà @ được thêm 20 điểm. Thầy thưởng con 30 đồng. Sang thu, hang thứ hai sẽ mở.",
 "Dấu ấn Đất! Bờ vững thì nước hiền. Người làng con đắp đê cũng vì thế.|Nhà Khải bị ngập tới mái à... Thầy hiểu rồi. Người đang sợ thì khó nghe ai lắm.|Nhà @ được thêm 20 điểm. Thầy thưởng con 30 đồng. Sang đông, hang thứ ba sẽ mở.",
 "Dấu ấn Nước! Ngọc là trái tim của sông ư? Vậy thì không ai được lấy nó đi.|Khải đã biết chỗ cất ngọc rồi sao? May mà Long chỉ thức vào dịp cuối năm.|Nhà @ được thêm 20 điểm. Thầy thưởng con 30 đồng. Tháng Chạp, thầy trò mình cùng lo việc này."};
static const char*const T_TUNG_CHWAIT[4]={"Hang Phượng ở trên đỉnh núi. Con nhớ mang quà cho chim phượng.","Hang Lân ở trong rừng trúc. Con nhớ gọi gió cho tan sương.","Hang Quy ở sau thác Bạc, phía đông chợ chân núi.","Con xuống giếng mây đi. Khải ở dưới đó một mình, thầy lo lắm."};
#define T_TUNG_REST2 "Con nghỉ ngơi vài hôm đã. Cứ chăm vườn, chăm học. Tới lúc thầy sẽ gọi."
/* ---- đoạn kết trong hang Long */
#define T_FIN_KHAI "Em đừng cản anh! Chỉ cần cầm viên ngọc này, anh sẽ bảo sông đứng yên. Bãi sông quê anh hết lũ mãi mãi!|Nhưng... sao anh nhấc mãi mà ngọc không rời bệ đá?"
#define T_FIN_SAO "Cháu không giằng lấy ngọc. Cháu đưa cây sáo trúc của bà lên môi.|Tiếng sáo vang trong hang. Tiếng đất rì rầm đáp lại. Ba dấu ấn Lửa, Đất, Nước cùng sáng lên.|Rồng đá mở mắt. Vảy đá hóa thành vảy xanh như lá."
#define T_FIN_LONG "“Lâu lắm ta mới nghe lại tiếng sáo ấy. Cháu là cháu của bà giáo núi Tản phải không?”|“Cậu bé kia, nghe ta nói. Sông đứng yên là sông chết. Không còn phù sa, không còn cá tôm, ruộng làng cậu cũng khô.”|“Sông dữ vì đâu? Vì rừng đầu nguồn bị chặt. Vì ao hồ bị lấp. Nước không còn chỗ nghỉ nên mới chạy ào xuống làng.”|“Trồng lại rừng. Khơi lại ao. Giữ lấy đê. Ta sẽ dạy cậu gọi nước đi đúng đường.”"
#define T_FIN_KHAI2 "Em... em xin lỗi. Em chỉ muốn mẹ không phải ngồi trên nóc nhà nữa.|Em nghe được tiếng đất. Còn anh chỉ nghe thấy nỗi sợ của mình. Anh sai rồi.|Anh sẽ trồng rừng. Em giúp anh với nhé?"
#define T_FIN_LONG2 "“Ngọc ở lại với sông. Còn hai đứa, mỗi đứa cầm lấy một giọt mưa đầu mùa của ta.”|“Cháu nhận lấy dấu ấn Rồng. Nước không phải kẻ thù. Nước là bạn, nếu ta biết giữ chỗ cho nước.”|Rồng cuộn mình ngủ lại. Viên ngọc nước sáng dịu, như một trái tim đang đập."
#define T_KHAI_FIN "Mình lên gặp thầy Tùng đi em. Anh sẽ tự kể hết với thầy."
#define T_KHAI_AFTER "Ra Giêng anh xuống đầu nguồn trồng cây. Em có hạt giống nào tốt thì để phần anh nhé!"
#define T_TUNG_FIN "Khải kể hết với thầy rồi. Biết sai mà nhận, thế là lớn rồi đấy.|Sang xuân, cả trường xuống đầu nguồn trồng rừng. Khải sẽ dẫn đường.|Con đã qua đủ bốn hang. Bà con ở trên cao chắc đang mỉm cười. Nhà @ được thêm 50 điểm!|Giờ thì về ăn Tết thôi. Ông Bảy đợi con ở bến mây rồi."
#define T_TUNG_AFTER "Năm mới rồi! Con cứ chăm vườn, chăm học, thăm bạn bè. Núi Tản lúc nào cũng có điều để học."
#define T_ENDCH1 "Hết chương 2"
#define T_ENDCH2 "Hết chương 3"
#define T_ENDCH3 "Hết chương 4"
static const char*const T_ENDSUB[3]={"Dấu ấn Lửa","Dấu ấn Đất","Dấu ấn Nước"};
static const char*const T_ENDTXT[3]={
 "Còn ba hang nữa. Trong lúc chờ mùa thu, bạn cứ chăm vườn, đi học, thăm bạn bè.",
 "Còn hai hang nữa. Trong lúc chờ mùa đông, bạn cứ chăm vườn, đi học, thăm bạn bè.",
 "Còn một hang nữa. Tháng Chạp, thầy Tùng sẽ gọi."};
#define T_FINAL1 "Hết truyện"
#define T_FINAL2 "Tết về Làng Ven Đê"
#define T_FINAL3 "Ông Bảy chở bạn nhỏ về làng ăn Tết. Cây sáo trúc lại nằm bên ảnh bà. Ra Giêng, đò lại lên núi. Bạn vẫn chơi tiếp được."
