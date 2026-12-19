# Nhật ký thay đổi

## Chưa phát hành

- Việc làng cả năm: sau chương mở đầu (sửa đình), 15 việc làng rải từ tháng Giêng đến tháng Chạp. Người nhờ việc là bác Trưởng thôn, bà Cả, cụ Đồ, bé Tí. Có lễ xuống đồng, góp cỗ hội làng, bánh chay Tết Hàn thực, chuyện Thanh minh và Giỗ Tổ, quỹ khuyến học, rượu nếp Tết Đoan Ngọ, đồng dao "Nu na nu nống", hộ đê mùa lũ (cầm cuốc lên đê đắp đất 3 ngày), cỗ chay Vu Lan, rước đèn đêm Trung thu, gieo su hào, Tết Cơm mới, lát đường làng, thả cá chép tiễn ông Táo, tất niên. Lỡ hạn thì để năm sau, sang năm mới thì làm lại từ đầu
- Thêm 2 ngày lễ: Hội làng (mồng 10 tháng Hai) và Tất niên (28 tháng Chạp). Lời kể 11 ngày lễ viết lại cho trẻ em, nói rõ phong tục và món ăn
- Lời thoại dài được chia nhiều trang, bấm A để sang trang
- Người có việc nhờ thì hiện dấu chấm than trên đầu; ô "Việc làng" ở màn dưới ghi việc đang làm và tiến độ
- Nhổ cây: cầm cuốc bấm A hai lần vào ô có cây (bấm hai lần để khỏi lỡ tay)
- Mã lưu thêm phần việc làng ở cuối. Mã lưu của bản 0.1.0 vẫn nạp được (việc làng bắt đầu từ đầu)
- Bot pace có chế độ chơi trọn năm (`./build/pace year`): làm được 14/15 việc làng, mất khoảng 2 giờ 45 phút với bot (người thật chậm hơn nhiều); câu cá chiếm 17-18% tiền bán hàng cả năm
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
