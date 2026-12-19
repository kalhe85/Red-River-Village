# Nhật ký thay đổi

## Chưa phát hành

- Thân thiết với dân làng: 10 người, mỗi người 5 tim. Trò chuyện mỗi ngày và biếu quà thì thân dần; lên một tim thì người đó kể một chuyện về phong tục làng quê Bắc Bộ, tổng 50 chuyện (cây đa giếng nước sân đình, lũy tre, trầu cau, bánh chưng, chợ phiên, áo tứ thân, ông đồ cho chữ, lịch nhà nông, thả diều, ô ăn quan, ăn chay, Vu Lan, phù sa sông Hồng, đò ngang, cấy lúa, tát nước, lò rèn, làng nghề, “Có công mài sắt”, hoa sen, lời ru...)
- 5 dân làng mới, mỗi người một khu: sư cô Tâm (chùa làng), ông Bảy lái đò (đê sông Hồng), chị Mận và bé Mít (cánh đồng), bác Thiết thợ rèn (xóm làng, có lò rèn). Cô Lụa ngày thường ở nhà cuối xóm, ngày chợ phiên ra chợ
- Biếu quà: đứng trước ai đó, mở túi (X), chọn món rồi bấm A. Mỗi người mỗi ngày nhận một món. Món thích nhất được nhiều tim nhất; ngày lễ biếu quà được gấp đôi. Món người ta không hợp thì họ không nhận (nhà chùa không nhận cá, bảo thả về ao)
- Người có chuyện muốn kể thì hiện trái tim trên đầu; khung tên trong lời thoại có 5 tim
- Thân đủ 5 tim thì được quà: tiền, hạt giống, cá; bà Cả bán hạt giống rẻ hơn, cô Lụa mua nông sản đắt hơn ngày chợ, bác Thiết tặng cuốc nhẹ (cuốc tốn 2 sức thay vì 3)
- Sổ tay (Y, nút “Sổ” ở màn dưới, hoặc trong menu tạm dừng): dân làng và số tim, chỗ ở, món thích (từ 2 tim); 50 chuyện kể, đọc lại được; 11 ngày lễ, đã qua thì đọc lại được
- Mã lưu thêm phần thân thiết và sổ tay ở cuối, mã cũ vẫn nạp được. Mã dài nhất lên khoảng 135 ký tự, màn nhập mã nhận tới 168 ký tự
- Bot pace (`./build/pace year`) có lượt thăm dân làng: đủ 50 tim, nghe hết 50 chuyện vào khoảng ngày 91; bot mất 5 giờ 37 phút cả năm
- Bản đồ nhiều khu: thay bức tranh 40x30 ô bằng 5 khu ghép từ ô hình 16x16, đi ra mép bản đồ hoặc qua lối đi thì tối dần rồi sang khu bên cạnh:
  - Nhà mình (40x30): nhà, vườn, ruộng, ao, giếng như cũ
  - Xóm làng (56x40): đình và sân đình, cây đa, quán bà Cả, chợ phiên, nhà cụ Đồ, bé Tí, cô Lụa, giếng làng, ao làng
  - Đê sông Hồng (60x22): sông, bến đò, bãi bồi trồng ngô, mặt đê, miếu
  - Cánh đồng (56x40): ruộng lúa, đầm sen, cây gạo đầu làng, trâu
  - Chùa làng (40x30): tam quan, chùa, gác chuông, ao sen, cây đa
- Bác Trưởng thôn, bà Cả, cô Lụa, cụ Đồ, bé Tí giờ ở xóm làng; hộ đê thì lên khu đê. Bản đồ nhỏ ở màn dưới vẽ khu đang đứng và ghi tên khu; chạm bản đồ nhỏ vẫn tự đi được trong khu đó
- Mã lưu không đổi. Nạp mã thì bắt đầu ngày ở nhà như trước
- Bot pace đi bộ qua các khu như người chơi: cả năm mất 3 giờ 25 phút đến 4 giờ 35 phút với bot (trước 2 giờ 45 phút)
- `test.sh` đi thăm từng khu, kiểm tra mỗi lối sang khu đều có lối về, chạm bản đồ ngẫu nhiên ở cả 5 khu
- Việc làng cả năm: sau chương mở đầu (sửa đình), 15 việc làng rải từ tháng Giêng đến tháng Chạp. Người nhờ việc là bác Trưởng thôn, bà Cả, cụ Đồ, bé Tí. Có lễ xuống đồng, góp cỗ hội làng, bánh chay Tết Hàn thực, chuyện Thanh minh và Giỗ Tổ, quỹ khuyến học, rượu nếp Tết Đoan Ngọ, đồng dao "Nu na nu nống", hộ đê mùa lũ (cầm cuốc lên đê đắp đất 3 ngày), cỗ chay Vu Lan, rước đèn đêm Trung thu, gieo su hào, Tết Cơm mới, lát đường làng, thả cá chép tiễn ông Táo, tất niên. Lỡ hạn thì để năm sau, sang năm mới thì làm lại từ đầu
- Thêm 2 ngày lễ: Hội làng (mồng 10 tháng Hai) và Tất niên (28 tháng Chạp). Lời kể 11 ngày lễ viết lại cho trẻ em, nói rõ phong tục và món ăn
- Lời thoại dài được chia nhiều trang, bấm A để sang trang
- Người có việc nhờ thì hiện dấu chấm than trên đầu; ô "Việc làng" ở màn dưới ghi việc đang làm và tiến độ
- Nhổ cây: cầm cuốc bấm A hai lần vào ô có cây (bấm hai lần để khỏi lỡ tay)
- Mã lưu thêm phần việc làng ở cuối. Mã lưu của bản 0.1.0 vẫn nạp được (việc làng bắt đầu từ đầu)
- Bot pace có chế độ chơi trọn năm (`./build/pace year`): làm được 14/15 việc làng, người thật chậm hơn bot nhiều; câu cá chiếm 17-18% tiền bán hàng cả năm
- Thêm giấy phép: MIT cho mã nguồn, CC BY-NC-SA 4.0 cho hình, nhạc, lời thoại
- Thêm `tests/pace.c`, bot đo độ dài cốt truyện
- Cân lại câu cá: mỗi ngày ao chỉ cho câu 3 con ("Cá trong ao no mồi rồi, mai hẵng câu tiếp."), giá cá giảm (rô 12→6, chép 28→12, trê 38→18, trắm 65→30). Bot câu cá mỗi ngày: cá từ 88% còn 35-39% tiền bán hàng, trồng trọt là nguồn thu chính
- Sửa lỗi chạm bản đồ để tự đi bị kẹt giữa đường: tìm đường giờ tránh bé Tí và cô Lụa (trước chỉ tránh đúng ô người đứng, trong khi cô Lụa đứng sát mép ô nên chắn cả ô bên cạnh); bị chắn giữa chừng thì tìm đường vòng, chờ tới 5 giây thay vì bỏ cuộc sau chưa đầy 1 giây; bé Tí bước sang bên nhường đường và không còn đứng sững khi đứng sát người chơi. Thử 38.000 lần chạm ngẫu nhiên: trước kẹt 13%, nay 0
- `test.sh` thêm hai kịch bản tự đi: bé Tí chắn đường ra chợ phiên (dựng lại đúng lỗi bot gặp) và 200 lần chạm bản đồ ngẫu nhiên
- Bot pace in thêm phần trăm tiền cá trong tiền bán hàng
- Mã lưu cũ vẫn dùng được (không đổi dữ liệu lưu)

## 0.1.0 (2026-12-19)

Bản chơi được đầu tiên.

- Vườn 24 ô, ruộng 40 ô, 7 loại cây gieo theo tháng âm lịch, trâu cày thuê
- Ngày đêm, thời tiết, 4 mùa, tuần trăng, 9 ngày lễ
- Chợ phiên ngày 3 và 8, quán bà Cả, câu cá (4 loại)
- Chuỗi việc làng của bác Trưởng thôn
- Lưu bằng mã ký tự
- Thêm tên tiếng Anh "Red River Village" ở màn tiêu đề
