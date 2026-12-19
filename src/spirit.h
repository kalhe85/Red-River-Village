/* Nghĩa trang làng: mộ bà, kỷ niệm về bà, am thờ, các ngôi mộ trong làng. Giọng nhẹ nhàng, ấm áp, không ma quỷ đáng sợ.
   Người chơi 9 tuổi: câu ngắn, giải thích phong tục thờ cúng tổ tiên của làng quê Bắc Bộ. */
/* 12 kỷ niệm, mỗi tháng một chuyện: thắp hương cho bà ngày mồng một hoặc ngày rằm tháng đó thì nhớ lại */
static const struct{const char*title,*text;}bamem[12]={
 {"Gói bánh chưng","Năm cháu lên năm, bà dạy cháu gói bánh chưng. Lá dong xếp vuông, gạo nếp trắng, đỗ vàng, thịt lợn.|Bà bảo: bánh vuông là đất, lá xanh là cây cỏ. Ăn Tết là nhớ công cha mẹ, ông bà."},
 {"Đi hội làng","Hồi bé, bà dắt cháu đi hội làng. Bà mua cho cháu cái kẹo kéo, rồi bế cháu lên xem đánh đu.|Bà bảo: hội làng là lúc cả làng vui chung. Ai đi xa cũng nhớ ngày hội quê mình."},
 {"Nặn bánh trôi","Tết Hàn thực, bà nặn bánh trôi. Cháu nặn viên to viên nhỏ, bà vẫn khen khéo.|Bánh chín nổi lên, bà vớt ra đĩa, đặt lên bàn thờ trước, rồi mới cho cháu ăn."},
 {"Mùa gặt","Mùa gặt, bà đội nón ra đồng, mang nước chè xanh cho thợ gặt. Cháu chạy theo nhặt bông lúa rơi.|Bà dặn: “Hạt gạo một nắng hai sương. Ăn cơm đừng để rơi vãi nhé.”"},
 {"Rượu nếp mồng năm","Sáng mồng năm tháng năm, bà gọi cháu dậy sớm ăn rượu nếp với quả mận.|Bà bảo ăn thế để “giết sâu bọ” trong bụng. Mận chua quá, cháu nhăn mặt, bà cười mãi."},
 {"Võng trưa hè","Trưa hè, bà mắc võng dưới bóng tre, vừa phe phẩy quạt nan vừa ru cháu ngủ.|“À ơi... Con cò bay lả bay la...” Gió đồng thổi mát rượi, cháu ngủ lúc nào chẳng hay."},
 {"Mưa ngâu","Tháng bảy mưa ngâu rả rích. Bà kể chuyện Ngưu Lang Chức Nữ, mỗi năm gặp nhau một lần trên cầu ô thước.|Bà bảo: mưa ngâu là nước mắt mừng vui của hai người. Thương nhau thì nhớ nhau mãi."},
 {"Đèn ông sao","Trung thu năm ấy, bà vót nan tre, dán giấy bóng kính đỏ, làm cho cháu cái đèn ông sao.|Cháu cầm đèn chạy khắp ngõ. Bà ngồi ở hiên ngắm trăng, bảo trăng rằm tháng tám tròn nhất năm."},
 {"Trà hoa cúc","Tháng chín, hoa cúc vàng nở đầy góc vườn. Bà hái cúc, phơi khô trên nong để pha trà.|Bà bảo: người già uống trà hoa cúc cho sáng mắt, ngủ ngon. Cả gian nhà thơm mùi hoa."},
 {"Cơm gạo mới","Tháng mười gặt lúa mùa. Bà nấu nồi cơm gạo mới đầu tiên, đặt lên bàn thờ cúng tổ tiên.|Bà bảo: được mùa thì nhớ ơn trời đất, ơn người làm ra hạt gạo. Cơm mới dẻo thơm lắm."},
 {"Khoai nướng bếp rơm","Đêm đông lạnh, bà nhóm bếp rơm, vùi mấy củ khoai lang vào tro nóng.|Hai bà cháu ngồi sưởi, bà kể chuyện Tấm Cám. Khoai chín thơm lừng cả gian bếp."},
 {"Tiễn ông Táo","Hăm ba tháng chạp, bà cho cháu cầm chậu cá chép ra ao thả, tiễn ông Táo về trời.|Bà bảo: ông Táo kể với Ngọc Hoàng chuyện cả năm của nhà mình. Sống hiền lành thì ông Táo khen."}};
static const char*const graveLine[4]={
 "Mộ của một cụ trong làng. Ai đó vừa cắm bó cúc vàng. Cháu cúi đầu chào.",
 "Bia mộ khắc tên người đã khuất. Con cháu họ chắc hay ra đây thắp hương.",
 "Ngôi mộ đất phủ cỏ xanh. Tiết Thanh minh con cháu sẽ ra đắp lại.",
 "Có con chuồn chuồn đậu trên bia mộ, rồi bay về phía cánh đồng."};
/* thắp hương ngày thường: lời xoay vòng */
static const char*const incLine[4]={
 "Cháu thắp nén hương, kể cho bà nghe chuyện vườn tược hôm nay.",
 "Khói hương bay lên nhẹ nhàng. Cháu khấn: “Bà ơi, cháu vẫn khỏe.”",
 "Cháu nhổ mấy ngọn cỏ quanh mộ, thắp nén hương. Lòng thấy bình yên.",
 "Gió đồng thổi qua lũy tre xào xạc. Cháu đứng lặng một lúc, nhớ bà."};
#define GRAVE_FIRST "Mộ bà đây rồi. Cháu thắp một nén hương, khấn: “Bà ơi, cháu về rồi. Cháu sẽ chăm vườn nhà mình thật tốt.”|Người quê mình tin ông bà đã khuất vẫn dõi theo, phù hộ con cháu. Mồng một và ngày rằm, con cháu thắp hương tưởng nhớ."
#define GRAVE_BUTTER "Có con bướm trắng bay quanh mộ, rồi đậu lên bát hương. Người xưa bảo: đó là người thân về thăm.|Cháu chợt nhớ một chuyện ngày xưa..."
#define AM_TEXT "Am nhỏ thờ những người đã khuất mà không còn ai hương khói. Cháu vái ba vái.|Làng mình có lòng thương người: ai cũng được một nén hương, chẳng ai bị bỏ quên."
#define AM_RAM7 "Rằm tháng Bảy là ngày xá tội vong nhân. Làng cúng cháo, bỏng, gạo muối ở am này cho những người không còn ai thờ cúng.|Cháu rắc nắm gạo muối, thắp nén hương. Ai cô đơn, nghèo khổ cũng được ấm lòng.|“Thương người như thể thương thân.”"
#define AM_TET "Chiều cuối năm, nhà nhà ra nghĩa trang thắp hương, mời ông bà về ăn Tết với con cháu.|Cháu thắp thêm nén hương ở am, cho cả những người không còn ai mời về."
/* phố huyện: đồ nghề tốt hơn */
static const char*const tlName[3][3]={{"Cuốc sắt","Cuốc thép","Cuốc thép tốt"},{"Gáo dừa","Thùng tưới","Thùng hoa sen"},{"Cần câu tre","Cần trúc","Cần trúc vót kỹ"}};
static const char*const tlPerk[3][2]={{"Cuốc đỡ tốn 1 sức mỗi nhát","Một nhát cuốc được 2 ô liền"},{"Đựng thêm 12 gáo nước","Tưới một lần được 3 ô"},{"Thanh câu rộng hơn, dễ giữ cá","Mỗi ngày câu thêm 1 con"}};
static const u16 tlCost[2]={800,2500};
