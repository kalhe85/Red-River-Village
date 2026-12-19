# Nhật ký thay đổi

## Chưa phát hành

- Lưu vào thẻ nhớ: mỗi sáng (sau khi ngủ) game tự lưu vào tệp `lang-ven-de.sav` cạnh file `.nds`. Màn tiêu đề có thêm "Chơi tiếp" khi có bài lưu. Chọn "Chơi mới" khi đã có bài lưu thì game hỏi lại một lần. "Lấy mã lưu" trong menu tạm dừng cũng lưu luôn vào thẻ. Tệp lưu chính là mã lưu, nên mã lưu ký tự vẫn dùng được như cũ, kể cả mã cũ
- Chuyển phần máy DS sang BlocksDS (libnds) thay cho phần tự viết: game chạy ở chế độ DSi trên máy DSi (CPU nhanh gấp đôi), cảm ứng chế độ DSi và thẻ SD do thư viện lo. Nhạc và tiếng động giữ nguyên. Trên giả lập khung nặng nhất còn 28 ms (trước 32,5 ms). Bỏ `src/nds9.c`, `src/nds7.c`, `src/crt*.s`, `src/ld*.ld`, `src/rt.c`, `tools/mknds.py`; thêm `src/ds9.c`, `src/ds7.c`, `tools/icon.py`
- Biểu tượng game trên menu máy DS là bạn gái áo hồng. Lá thư của bà chia hai trang để tên dài vẫn vừa khung
- Kỹ năng: 4 kỹ năng (Trồng trọt, Câu cá, Chăn nuôi, Nấu ăn), mỗi kỹ năng 5 cấp. Làm việc nào thì kỹ năng đó lên dần; lên cấp thì báo kèm cái lợi mới:
  - Trồng trọt: gáo chứa 18 nước, cuốc bớt sức, có lúc thu hoạch gấp đôi, tưới không tốn sức
  - Câu cá: cá cắn câu nhanh hơn, thanh câu rộng hơn, mỗi ngày câu thêm được 1-2 con
  - Chăn nuôi: gà vịt ăn no là đẻ, lợn lớn nhanh hơn, có lúc được trứng đôi, bán lợn và trứng được giá hơn
  - Nấu ăn: món ăn hồi sức nhiều hơn, nấu nhanh hơn, có lúc nấu được hai phần
- Nhà 4 cấp theo kiểu nhà xưa Bắc Bộ. Chơi mới bắt đầu ở nhà tranh vách đất (lá thư của bà sửa theo). Nhờ bác Thiết ở xóm làng làm nhà: lần đầu bác nói giá, lần sau trả tiền và thóc, thợ làm 3 ngày rồi làm lễ cất nóc
  - Nhà ngói ba gian (2.000đ, 20 thóc): mái không dột, ngủ muộn vẫn dậy đủ sức
  - Nhà ngói năm gian, sân gạch (5.000đ, 30 thóc): phơi thóc, bán thóc được giá hơn; trong nhà treo tranh Đông Hồ, câu đối
  - Nhà gỗ lim chạm khắc (12.000đ, 40 thóc): khách quý hay ghé, trò chuyện thân nhanh gấp đôi; trong nhà có hoành phi
  - Mỗi cấp nhà thêm 10 sức tối đa. Nhà bên ngoài, sân, vách và nền trong nhà đổi theo cấp
- Sổ tay thêm mục Kỹ năng: cấp, thanh kinh nghiệm, cái lợi cấp kế tiếp của từng kỹ năng, và cấp nhà; bấm A để xem lợi từng cấp
- Mã lưu thêm cấp nhà, nhà đang làm, kinh nghiệm 4 kỹ năng ở cuối. Mã cũ vẫn nạp được: nhà là nhà ngói ba gian như trước, kỹ năng bắt đầu từ cấp 0
- Bot pace cả năm có nuôi và làm nhà: lên nhà ngói ba gian khoảng ngày 63, năm gian ngày 78-80, nhà gỗ lim khoảng ngày 92 (một lượt thiếu thóc nên chưa lên); Trồng trọt cấp 5 khoảng ngày 69, Câu cá cấp 5 ngày 89, Chăn nuôi cấp 5 ngày 108. Bot còn 9.500-21.700đ cuối năm, cả năm 6 giờ 25 phút
- `test.sh` thêm kỹ năng (lời báo lên cấp vừa khung, từng cái lợi) và làm nhà đủ 3 lần (ảnh 80-87)
- Tạo nhân vật khi chơi mới: chọn bạn gái (áo hồng, tóc tết) hay bạn trai, đặt tên; chọn thú cưng là chó hay mèo, đặt tên. Bàn phím có đủ chữ cái tiếng Việt và 5 dấu thanh (gõ chữ rồi bấm dấu). Chưa đặt tên thì dùng tên mặc định: Mai hoặc Nam, chó Vàng hoặc mèo Mướp. Lá thư của bà gọi đúng tên
- Thú cưng: trò chuyện mỗi ngày thì thân hơn; đủ 10 và 30 ngày thì có lời kể về chó giữ nhà, mèo bắt chuột giữ thóc
- Nuôi gà vịt lợn ở vườn nhà: chuồng gà, ao vịt, chuồng lợn cũ của bà đã hỏng, sửa lại hết 300đ, 400đ, 600đ (bấm A ở chuồng hai lần)
  - Gà con 60đ, vịt con 60đ (tối đa 6 con mỗi loại), lợn con 250đ (tối đa 2 con) bán ở chợ phiên, chỗ cô Lụa
  - Cho ăn ở máng mỗi ngày: gà vịt ăn cám hoặc thóc, lợn ăn cám, rau muống, khoai, ngô, su hào. Cám gạo 2đ bán ở quán bà Cả
  - Gà vịt được ăn thì sáng hôm sau đẻ trứng trong ổ, bấm A ở chuồng để nhặt. Trứng gà dùng nấu ăn (nem rán) hoặc bán; trứng vịt bán được giá hơn
  - Lợn được ăn đủ khoảng 24 ngày thì lớn, bán cho lái lợn ở chợ phiên được 900đ
  - Vuốt ve con nào (bấm A khi đứng trước nó) thì con đó đẻ chắc trứng, lợn lớn nhanh gấp đôi. Mỗi lần vuốt ve hiện một câu đồng dao, chuyện vui
  - Lời kể khi sửa chuồng: vịt thả đồng nhặt thóc rơi, nuôi lợn như bỏ ống tiết kiệm Tết, “Nhất nước, nhì phân, tam cần, tứ giống”
- Cửa hàng: quán bà Cả bán thêm cám; chợ phiên bán gà con, vịt con, lợn con, mua trứng và lợn lớn. "Trứng" đổi tên thành "Trứng gà", giá mua 8đ
- Mã lưu thêm chuồng trại, đàn gà vịt lợn, trứng trong ổ, giới tính, thú cưng và hai cái tên ở cuối; mã cũ vẫn nạp được (nhân vật là bạn trai, chó tên Vàng như trước). Màn mã lưu giờ 8 dòng, nhận tới 224 ký tự
- Bot pace cả năm có nuôi gà vịt lợn: sửa đủ 3 chuồng vào khoảng ngày 28-38, bán trứng và lợn được khoảng 10.000đ cả năm (nhưng tốn cám, thóc, rau cho ăn, tiền con giống); bot mất 6 giờ 27 phút cả năm
- `test.sh` thêm màn tạo nhân vật, gõ tên có dấu, sửa 3 chuồng, mua con giống, cho ăn, vuốt ve, nhặt trứng, bán lợn, thú cưng
- Nấu ăn: 27 món Việt. Món thường ngày: cơm trắng, rau muống luộc, khoai lang luộc, ngô luộc, cà pháo muối, su hào xào, đậu phụ rán, cá rô rán, cá kho, canh cá nấu chua, canh cua rau đay, bún riêu cua, bánh cuốn, nem rán. Món ngày lễ: giò lụa, thịt đông, dưa hành, bánh chưng, bánh giầy, bánh trôi, bánh chay, bánh tro, xôi gấc, xôi đỗ, chè đỗ, cốm, rượu nếp
- Khu mới "Trong nhà": vào cửa nhà ở khu nhà mình. Có bếp kiềng, chạn bát, bàn thờ tổ tiên, giường, chum nước, hòm gỗ. Ngủ ở giường (thay cho bấm A ở cửa nhà), sáng thức dậy trong nhà. Chum nước múc bằng gáo như giếng
- 5 món biết sẵn; 22 món còn lại do dân làng dạy khi đủ tim (ví dụ bà Cả dạy chè đỗ, bánh chưng, giò lụa; sư cô dạy bánh trôi, bánh chay; ông Bảy dạy cá kho). Học được món mới thì báo ngay sau câu chuyện
- Bếp (bấm A ở bếp hoặc chạn): danh sách món, món nào đủ đồ thì nấu được; dòng dưới ghi đồ cần và đồ đang có. Nấu một món mất 10 phút trong game
- Đồ bếp: quán bà Cả bán đồ khô (gạo nếp, bột gạo, đường, vừng, mắm muối, hành, lá dong), chợ phiên bán đồ tươi (gấc, thịt lợn, trứng, đậu phụ, cua đồng, bún, rau đay). Nông sản và cá trong túi cũng dùng để nấu
- Túi có hai ngăn: Nông sản và Món ăn (L/R). Ăn món nấu hồi nhiều sức hơn ăn đồ sống (20-90 sức, bánh chưng nhiều nhất)
- Biếu món ăn: món người đó thích nhất được 12 điểm thân, món khác 5 điểm, ngày lễ gấp đôi. Sư cô không nhận món có thịt, cá, cua, rượu; bé Tí không ăn dưa hành
- Cúng ngày lễ: ngày lễ bày một món hợp lễ lên bàn thờ (Tết có bánh chưng, giò lụa; Hàn thực có bánh trôi, bánh chay; Đoan Ngọ có rượu nếp, bánh tro; Trung thu có cốm, xôi gấc...). Cúng xong hạ lộc, sức hồi đầy. Không có món thì bàn thờ nói cần nấu món gì
- Sổ tay thêm mục Món ăn: món đã học đọc được chuyện món ăn (ăn khi nào, vì sao), xem đồ cần; món chưa học ghi ai dạy, mấy tim. Mục Lễ Tết ghi món cúng, ngày lễ đã cúng thì tô xanh
- Mã lưu thêm đồ bếp, món ăn, ngày lễ đã cúng ở cuối; mã cũ vẫn nạp được. Màn nhập mã giờ 28 ký tự một dòng, nhận tới 196 ký tự
- Bot pace cả năm có cúng ngày lễ: bot thăm dân làng cúng được 6/11 ngày lễ năm đầu, cả năm 5 giờ 48 phút (trước 5 giờ 37 phút)
- `test.sh` nấu đủ 27 món, kiểm tra mọi trang chuyện món ăn vừa khung, biếu món, mua đồ bếp, cúng đủ 11 ngày lễ, ngủ ở giường, múc nước ở chum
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
