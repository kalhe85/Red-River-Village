# Làng Ven Đê: Red River Village

Game nông trại làng quê Bắc Bộ cho Nintendo DS/DSi. Chủ dự án không phải lập trình viên: trả lời bằng tiếng Việt, giải thích theo kết quả trong game, tránh thuật ngữ mã nguồn.

Kho GitHub này là nơi lưu trữ và cập nhật chính. Xem `README.md` (cách chơi, build, cấu trúc) và `CHANGELOG.md`.

## Lệnh

- `sh test.sh`: tự chơi thử trên PC, ảnh ở `build/shots` (ppm). Chạy trước mỗi commit.
- `sh build.sh`: tạo `release/lang-ven-de.nds`. Commit cả file này khi ra bản mới.
- `python3 tests/emu.py`: chạy ROM trên DeSmuME (`pip install py-desmume`), ảnh ở `build/emu.png`.
- Bot đo độ dài cốt truyện (sau `test.sh`): `gcc -O2 -w -Ibuild -Isrc -Itests tests/pace.c tests/data.s -o build/pace && ./build/pace`

Nếu thiếu công cụ: `gcc llvm`, `fonts-dejavu`, python `pillow numpy`, và BlocksDS ở `/opt/wonderful` (cách cài trong README; cần mạng tới `wonderful.asie.pl` và `blocksds.skylyrac.net`).

## Kiến trúc

- `src/game.c` là lõi, không đụng phần cứng. Vẽ vào hai khung 256x192, 8 bit màu, 30 khung/giây.
- `src/ds9.c` (hình, phím, cảm ứng, lưu thẻ) và `src/ds7.c` (nhạc) dùng libnds của BlocksDS. Nhạc (`src/music.h`, `src/waves.h`): ARM7 phát sóng mẫu 32 điểm (đàn bầu, sáo, đàn tranh, trầm) có luyến, rung, ngân; 3 bài (`SONG_DAY`, `SONG_NIGHT`, `SONG_FEST`, chọn bằng `musicSong`). Nghe thử trên PC: `gcc -O2 -Isrc tools/nhac.c -o build/nhac && ./build/nhac` ra `build/nhac_*.wav`. Chưa phát được WAV thu sẵn.
- Lưu game: tệp `lang-ven-de.sav` cạnh tệp `.nds`, nội dung chính là mã lưu; tự lưu mỗi sáng (`autosave`), màn tiêu đề có "Chơi tiếp".
- Màn trên: `game.c` tự nhuộm bảng màu `palTop` theo giờ, mưa, trăng (`tintColor`, `tintAmt`); 4 màu `Q` (đèn, trăng, đom đóm) không bị nhuộm nên sáng trong đêm. Thời tiết `wx` tính từ `rain`, tháng và ngày (không lưu); trăng `moonLv()` theo ngày âm.
- `tools/art.py` vẽ mọi hình bằng mã và sinh `build/gfx.h`, `build/gfx.bin`. Bảng màu chung tối đa 255 màu; màu cỏ và lá đổi theo mùa.
- Bản đồ chia khu (`tools/zones.py`): mỗi khu là lưới ô 16x16, ô trùng nhau chỉ lưu một lần. 9 khu hiện có khoảng 2.140 ô khác nhau (536 KB); mỗi khu mới thêm khoảng 100-400 ô.
- RAM máy DS thường là 4 MB; game đang dùng khoảng 1 MB.
- Đổi dữ liệu trong `mkcode`/`loadcode` sẽ làm mã lưu cũ hết dùng được: phải giữ tương thích hoặc ghi rõ trong CHANGELOG.

## Tình trạng 0.1.0

- Chạy ổn trên giả lập. Chưa thử trên DSi thật.
- Đã chuyển sang BlocksDS: chạy chế độ DSi (CPU nhanh gấp đôi), cảm ứng DSi và thẻ SD do libnds lo. Lưu thẻ chưa thử được trên giả lập (DeSmuME không có thẻ), chưa thử trên máy thật.

## Việc cho 0.2

Đã xong (xem CHANGELOG):

1. Câu cá lời quá nhiều: giới hạn 3 con mỗi ngày (`FISHMAX`) và giảm giá cá. Bot câu mỗi ngày: cá còn 35-39% tiền bán hàng trong chương mở đầu, 17-18% cả năm.
2. Tự đi bị kẹt: nguyên nhân là bé Tí (và cô Lụa ngày chợ) đứng chắn, cách tìm đường không tính tới. Đã sửa trong `route1`, `edgeHit`, `tiYield`; kiểm thử trong `tests/test.h`.
3. Việc làng cả năm (giai đoạn 1 của nội dung mới): bảng `VT` trong `src/game.c`, 15 việc không chồng ngày, lỡ hạn thì để năm sau. Lời thoại nhiều trang (dấu `|`). `test.sh` kiểm tra mọi trang vừa khung 4 dòng và chơi hết 15 việc; `./build/pace year` cho bot chơi trọn năm.

Chủ dự án đã chốt (2026-12-19):

- Làm đủ cả năm âm lịch, mục tiêu 8-12 giờ chơi. Thứ tự: việc làng (xong) → thân thiết với dân làng và sổ tay phong tục → nấu ăn → nuôi gà vịt.
- Người chơi chính là con gái chủ dự án, 9 tuổi: câu ngắn, dễ hiểu, giải thích phong tục làng quê đồng bằng Bắc Bộ.
- Nấu ăn cần nhiều món đặc trưng Việt Nam, ví dụ: bánh chưng, bánh giầy, bánh trôi, bánh chay, bánh tro, xôi gấc, xôi đỗ, chè, cốm, rượu nếp, giò lụa, thịt đông, dưa hành, nem rán, canh cua rau đay, rau muống luộc, cà pháo muối, cá kho, bún riêu, bánh cuốn, canh chua, đậu phụ rán.
- Chủ dự án muốn bản đồ rộng hơn, nhiều khu để khám phá, và game đáng chơi so với Stardew Valley mà con đã chơi. Mục tiêu đã chốt: 6-8 khu khám phá; khoảng 20 loại cây, 10-15 loại cá; 10 dân làng có chuyện thân thiết; nuôi gà vịt lợn; khoảng 25 món ăn Việt.
4. Bản đồ nhiều khu (làm trước theo ý chủ dự án): xong 9 khu (trong nhà, nhà mình, xóm làng, đê sông Hồng, cánh đồng, chùa làng, phố huyện, nghĩa trang làng, đồi núi).
5. Thân thiết và sổ tay: xong. 10 dân làng trong `src/people.h`, 5 tim mỗi người (`HEART` điểm một tim), 50 chuyện phong tục; `test.sh` kiểm tra mọi trang vừa khung và nghe hết 50 chuyện. 
6. Nấu ăn: xong. 29 món (27 món đầu, thêm canh măng và chè hạt sen ở mục 12) trong `src/food.h` (5 biết sẵn, 22 do dân làng dạy theo tim), 14 loại đồ bếp bán ở quán bà Cả và chợ phiên, cúng ngày lễ ở bàn thờ (`festDish`). Bếp, giường, bàn thờ ở khu trong nhà. 
7. Gà vịt lợn: xong (chuồng, con giống, cho ăn, trứng, bán lợn). Tạo nhân vật bạn gái/bạn trai, thú cưng chó/mèo, đặt tên có dấu: xong.
8. Kỹ năng và nhà: xong. 4 kỹ năng x 5 cấp (`skNeed`, `skPerk`, `gainxp`), nhà 4 cấp (`hlv`, `hMoney`, `houseTalk` ở bác Thiết, thợ làm 3 ngày `hb`). Sổ tay có mục Kỹ năng.
9. Chuyển sang BlocksDS và lưu thẻ SD: xong (chủ dự án duyệt 2026-12-19).
10. Cây và cá: xong. 20 cây trong bảng `crop` (13 cây mới từ `NC0`), 12 cá trong `fishd` (8 cá mới từ `NF0`), chỗ câu theo khu (`fishSpot`), sổ tay mục Cá. Mã lưu: hàng mới ghi ở cuối mã, ô ruộng trồng cây mới dùng mã 127 rồi thêm 4 bit loại cây. 
11. Phố huyện, nghĩa trang, nhạc, thời tiết (chủ dự án yêu cầu 2026-12-19): xong. Phố huyện có cô Hằng (`N_HANG`, `shopMkt` 2: chợ ngày nào cũng họp) và chú Hải (`N_SAT`, `shopMkt` 3: đồ nghề `tlv`, 2 cấp mỗi thứ). Nghĩa trang (`src/spirit.h`): mộ bà ô `G` (`graveAct`), mộ làng ô `R`, am thờ ô `I`; 12 kỷ niệm về bà (`bamem`, mở vào mồng một và ngày rằm); việc làng tảo mộ `VG_GRAVE`. Mã lưu thêm `bamem` (13 bit) và `tlv` ở cuối. Giai điệu là tự sáng tác theo phong cách "Bèo dạt mây trôi", không phải bản gốc; nếu chủ dự án gửi bản ký âm thì thay mảng `melDay` trong `src/music.h`.

12. Tre, sen, chè, thuốc nam, rượu, khu Đồi núi (chủ dự án yêu cầu 2026-12-19, học cách chặt cây mọc lại của game nông trại): xong. `src/nature.h`; chỗ khai thác là bảng `nodes` do `tools/zones.py` sinh (`Zone.node`, loại `K_TRE`, `K_SEN`, `K_CHE`, `K_CHENHA`, `K_H0`+). Đồ mới nằm cuối mảng đồ bếp `pan` (từ `NPAN1`, icon `panIcon`) vì mặt nạ thích/ghét quà theo `NI` chỉ có 32 bit. Liềm, rìu là bit trong `S.gear`, không vào thanh dụng cụ. `natureMorning` chạy trong `nextday` (không trong `morning`, vì nạp mã cũng gọi `morning`). Ông lang `N_LANG` (`shopMkt` 5), lò rèn `shopMkt` 4. Nhà cần thêm tre `hTre`.

13. Truyện xưa (chủ dự án yêu cầu 2026-12-20): xong. `src/tales.h` (bảng `tale`: nhân vật, mùa, việc nhờ, đoạn truyện, giới thiệu sách) và `src/talefn.h`. Nhân vật là NPC từ `N_MO` trong `people.h`, ra mặt theo khung ngày (`taleMorning`, ngoài mùa thì `z=255`). Chỉ lấy một đoạn hay của mỗi truyện, bỏ đoạn quá buồn hoặc chưa hợp tuổi (Lão Hạc, Chí Phèo, Tắt đèn). Mã lưu: `S.tale` 2 bit mỗi truyện ở cuối mã.

14. Góp ý 2026-12-20: xong. Sương, mưa không nhuộm trong nhà; mưa tính từ số ngày (`dayRoll`) nên nạp lại đúng thời tiết; câu cá dễ hơn (`fishBar` 42, cá chậm, +3/-2); giờ giấc `awake(i)` (trẻ con 17:30, chợ và quán 18:00 `marketOpen`, mọi người 20:00); `src/crowd.h`: 9 người chợ phiên, 7 trẻ con (`N_KID0`..), cu Tũn thả diều.

15. Chơi thử lần 2 (2026-12-21, phiên Claude trên RP5): xong. Hết giờ người đi bộ ra lối ra rồi mới ẩn khi khuất màn hình (`homeward`, `Npc.gone`, `zoneGone` khi đổi khu), lều chợ dỡ khi khuất (`stallUp`); chiều tà nhuộm liên tục (`tintAmt` 0..64); ô `T` dưới lều và hàng ngay sau lều; không trượt góc khi vướng người; `say_` cắt đúng chữ UTF-8 và kiểm tối đa 2 dòng; chùa: `templeAct`, `bellAct`.

Ghi chú từ bot chơi cả năm: làm đủ nhà (19.000đ) thì cuối năm còn khoảng 9.500đ. Có thể thêm chỗ tiêu tiền: dụng cụ tốt hơn, mở rộng vườn.

## Trường Mây (game thứ hai, chủ dự án yêu cầu 2026-12-23)

Game trường phép trên núi Tản, dựng trên nền Làng Ven Đê, tệp riêng `release/truong-may.nds`. Học kiểu trải nghiệm của Hogwarts Legacy nhưng mọi tên, nhân vật, phép, hình, nhạc tự sáng tác theo truyền thuyết Việt Nam; không lấy gì từ Harry Potter hay Stardew Valley. Không được làm hỏng Làng Ven Đê: sau mỗi thay đổi ở phần dùng chung, `sh test.sh` phải qua và `build/gfx.bin` của Làng không đổi.

- Lệnh: `sh test-tan.sh` (ảnh ở `build/tan/shots`), `sh build-tan.sh`, `python3 tests/emu_tan.py`. Xem bản đồ: `GAME=tan python3 tools/art.py xem` ra `build/tan/map_*.png`.
- Dùng chung: `src/core.h` (vẽ, chữ), `src/plat.h`, `src/ds9.c` (tên tệp lưu đặt bằng `-DSAVE`), `src/ds7.c` và nhạc, `tools/art.py`, `tools/zones.py`.
- Riêng: `src/tan/game.c`, `tools/zones_tan.py` (hình, khu, `KEEP` chọn hình cũ được giữ, `PAINT_EXTRA` vẽ nền mây `y`, sân đá `t`, vách núi `j`), `tests/tan_test.h`.
- Cốt truyện đã chốt: bạn nhỏ từ Làng Ven Đê tìm thấy sáo trúc của bà, hạc mang thư mời, ông Bảy chở đò lên trường; nghe được "tiếng đất" nên thấy dấu phép cổ; nước sông mỗi năm một dữ; bốn linh vật Long, Lân, Quy, Phượng để lại bốn thử thách trong bốn hang; anh học trò lớp trên muốn lấy ngọc nước; kết bằng hòa giải, không ai bị đánh bại. Mở đầu và 5 chương theo mùa, 8-10 giờ chơi.
- Cách chơi đã chốt: 5 môn (Bùa chú vẽ bằng bút cảm ứng, Thảo dược, Bào chế, Linh thú, Sử tích); khoảng 12 phép đổi bằng L/R, dùng được ở vườn và khi khám phá; gian nhà sàn riêng (vườn cây phép, bàn bào chế, chuồng linh thú); khoảng 12 khu; hang giải đố và dỗ tinh linh bằng phép đúng hệ ngũ hành, thua thì tỉnh dậy ở phòng thuốc; khoảng 10 bạn bè, thầy cô, mỗi tim kể một truyền thuyết; bốn nhà thi đua điểm; lịch âm, mùa, thời tiết, trăng, lễ hội như Làng Ven Đê.
- Giai đoạn: 1 nền móng (xong); 2 chương 1 trọn vẹn 45-60 phút (xong 2026-12-23); 3 đời sống ở trường (xong 2026-12-23, chủ dự án bảo làm tiếp không chờ chơi thử); 4 chương 2-5 (xong 2026-12-24); 5 hoàn thiện (xong 2026-12-24: nhạc riêng, sổ tay, bot đo độ dài; chưa thử máy thật); 6 thêm nội dung (xong 2026-12-24: 6 phép, 30 bí mật, 30 việc nhờ); 7 lễ hội và Làng Ven Đê ngày Tết (xong 2026-12-24).
- Chương 1 (`src/tan/story.h` lời thoại, `src/tan/game.c`): việc chính theo `Q_ARRIVE`..`Q_DONE`; 7 khu (Bến mây, Sân trường, Xóm nhà sàn, Gian nhà sàn, Giảng đường, Rừng trúc sương, Hang Đom Đóm); 2 phép `spName` (Gọi mưa, Gọi nắng; `cast`); vẽ bùa `runes`/`runeStep`; vườn 8 ô cỏ sao `S.p`; hang: đèn `S.lamps`, đá đẩy `da`, đá kê `S.br`, Đốm `FL_DOM`. Người mới: cô Vân (`COVAN`), thầy Sâm, anh Khải. Lịch: `ngay()` bắt đầu mồng 5 tháng Giêng, `TICK` khung cho 10 phút.
- Đời sống ở trường (`src/tan/life.h` dữ liệu và luật, `src/tan/lifeui.h` màn hình), mở khi `S.quest==Q_DONE`: 5 môn `SJ_*` xoay theo `S.day%5`, một bài mỗi ngày (`S.lesDay`, `startLesson`, `lessonDone`); câu hỏi `Quiz` (mode `QUIZ`), khuấy nồi (mode `STIR`), bùa thứ ba và phép Gọi gió (`runeMode`); đồ `item[]`/`itp()`; 3 cây `cropNeed`; 10 người `person[]` (tim `S.heart`, 6 điểm một tim, truyện `S.told`); nghê con (`S.pet`, `S.bond`, `petTalk`); chợ (mode `SHOP`); sổ tay (mode `BOOK`). 10 khu: thêm Thư viện, Phòng thuốc, Chợ chân núi. Người mới: bà Mơ (`BAMO`), cụ Thư (`CUTHU`), chú Lộc, cô Mận (`COMAN`).
- Chương 2-5 (`src/tan/cave.h` luật, `src/tan/story2.h` lời thoại), chạy khi `S.quest==Q_DONE`: `S.ch` (0 hoặc 2..5 là chương đang chơi, 6 là hết truyện; dùng `chap()`), `S.cq` (`CQ_CALL` thầy Tùng gọi, `CQ_RUNE` cô Vân dạy phép, `CQ_CAVE` vào hang, `CQ_REPORT` báo thầy), `chReady()` (hai hôm sau chương trước), `chapStart` (lịch trôi tới `chDay`), `chapRuneDone`, `altar`, `chapEnd`, `finale` và `storyEnd`. Hang: Phượng (hạ, Đỉnh núi), Lân (thu, Rừng trúc, cần gọi gió), Quy (đông, Thác Bạc), Long (Chạp, giếng mây, `wellW`). 6 phép: thêm Gọi mầm, Rung chuông, Đắp đất (`elSpell` là phép dỗ từng hành). Hang vẽ bằng chữ ở hàm `cave()` trong `tools/zones_tan.py` (bảng `CT`), đồ vật vào bảng `nodes`; `caveEnter` đọc lại khi vào khu, mỗi đồ vật có trạng thái giữ một bit trong `S.cv[hang]` (tối đa 15, bit 15 là dấu ấn), `cov[]` là ô bị chắn hoặc ô bắc cầu. Tảng đá không lưu; tảng `s` dành cho chỗ nước nông thì kê xong không hiện lại. Phòng nào có đá đẩy phải có bia đặt lại (`R`) với tới được, và lối ra phòng phải là ô có đồ vật để đá không lăn ra ngoài. 16 khu: thêm Đỉnh núi, Thác Bạc, 4 hang (khu 17 là Làng Ven Đê ngày Tết, giai đoạn 7).
- Lưu game riêng: mã `TM5` + toàn bộ `S` dạng hex + 2 ký tự kiểm tra, tệp `truong-may.sav`. Mã `TM4` (136 byte đầu, `OLDSZ4`), `TM3` (114 byte đầu, `OLDSZ3`), `TM2` (98 byte đầu, `OLDSZ2`) và `TM1` (50 byte đầu, `OLDSZ`) vẫn nạp được. Thêm dữ liệu thì thêm vào CUỐI `S` và đổi tên mã (`TM5`), giữ nạp được mã cũ, ghi trong CHANGELOG. `S.day` là lịch (có thể trôi theo chương, quay vòng ở 240), `S.played` là số ngày đã chơi thật.
- Tên hình mới không được trùng tên hình của Làng (đã vấp `VAN`, `FENCE`, `MO`, `MAN`; `zones_tan.py` nay tự báo lỗi).
- Nhạc riêng: `src/tan/music_tan.h` (4 bài: 0 ngày, 1 đêm, 2 vui hội, 3 trong hang), bật bằng `-DTAN` khi dựng `src/ds7.c` và `tools/nhac.c`; kiểu đệm 3 chỉ có trong bản `TAN`. Sửa `src/music.h` thì phải giữ `release/lang-ven-de.nds` không đổi.
- Sổ tay 5 trang (`NBOOK`): Túi đồ, Bạn bè (chọn người, A nghe lại truyện: `bookRetell`), Môn học, Phép (`spNote`), Bốn nhà.
- Đo độ dài (trong `tests/tan_test.h`: `rdTick`, `pace`): chơi thẳng hết truyện mất 91 phút (30 phút đi lại, 61 phút đọc), ngày chơi thứ 28; làm thêm hết giai đoạn 6 (30 ngày chơi nữa) là 201 phút (70 đi lại, 131 đọc), nhà mình 916 điểm. Bot biết sẵn mọi lời giải. Mục tiêu 8-10 giờ CHƯA đạt: muốn dài hơn phải thêm nội dung, không phải kéo giãn.
- Nội dung thêm (giai đoạn 6, xong 2026-12-24; `src/tan/more.h`, mở khi `S.quest==Q_DONE`): 12 phép (`NSP=12`; phép 6..11 Thắp đom đóm, Gọi hạc, Nghe đất, Gọi ong, Gọi sấm, Hát ru nằm ở `S.sp2`, luôn dùng `hasSp(k)`/`learnSp(k)`; học ở bài 2..7 lớp Bùa chú, `buaIntro`/`buaDone`; thanh phép hiện 6 ô, `spBase()`); việc mỗi ngày một lần của phép mới là cờ `S.dayf` (`DF_*`, xóa ở `lifeMorning`); 30 bí mật (`secret[]`, bit `S.sec`); 30 việc nhờ (`errand[người][3]`, kiểu `E_GIVE/E_SPOT/E_CAST/E_TELL`, trạng thái `S.er[người]`, `S.erToday`; `errandTalk`/`errandTell` gọi từ `lifeTalk`). Chỗ đánh dấu là bảng `marks` do `tools/zones.py` tự xếp từ `PLACE` trong `zones_tan.py` (loại 0..29 bí mật đúng thứ tự `secret[]`; 100 + người*3 + việc); thêm bí mật thì thêm vào cuối cả `secret[]` lẫn `SECZ`. `erHold` chỉ để bộ thử tạm khóa phần này.
- Lễ hội và Tết (giai đoạn 7, xong 2026-12-24; `src/tan/fest.h`): bảng `fest[]` 7 hội (tháng, ngày, kiểu `FK_QUIZ/FK_STIR/FK_RUNE/FK_OFFER`), `festToday()`, bệ đá `SPOT_BEDA` ở Sân trường (`tableAct`), xong hội thì bật `DF_FEST` trong `S.dayf` và bit trong `S.fest`. Khu 17 `Z_LANG` (không có lối đi bộ): ông Bảy chở khi `tetTime()` (`tetBay`, cờ `inTet`, `DF_TET`), 7 việc Tết là bit `TB_*` trong `S.tet` (xóa vào tháng Sáu), làm đủ thì bật bit 7 của `S.fest`; dân làng `N_CHIEF`..`N_TI` dùng hình của Làng Ven Đê (thêm vào `KEEP`). Trò chơi dùng lại màn câu hỏi (`festOn`, `quizName`), khuấy nồi (`stirHome` 2, 3) và vẽ bùa (`runeMode` 4, 5; hình 12..14 trong `runes`, tên `runeXName`). `dialog(...,A_FEST)` rồi `festGo()` theo `festGoK`.
- Đồ nhà và góp đê (giai đoạn 8, xong 2026-12-24; `src/tan/home.h`): bảng `deco[]` 12 món (ô đặt, `wall` 1 treo tường, 2 trải sàn không chắn lối), bit `S.deco`, mua ở tab thứ ba của chợ (`shopTab` 2), `decoSolid` trong `solidAt`, `decoDraw`, `decoAct`; hòm `SPOT_HOMQUY` ở Sân trường (mode `DONATE`, `S.gdn` số lần góp 50đ, thư ở mốc `donAt`). Mã lưu `TM5` (140 byte; `TM4` là 136 byte đầu, `OLDSZ4`). `housePts`: ba nhà kia chậm lại sau ngày chơi 40.
- Giai đoạn 9 (xong 2026-12-24): `NTALE=4`, truyện thứ ba, thứ tư ở bảng `tale2` (dùng `taleOf(p,k)`); `sjN` = 7, 8, 3, 6, 10 (thêm câu hỏi vào cuối `thaoQ`, `thuQ`, `suQ`/`suTale`). Bot trong 30 ngày chơi thêm nghe được 33/40 truyện, tổng 210 phút.
- Cỡ `S` phải chia hết cho 4 (`cpy` chép từng 4 byte; đã vấp khi thêm 22 byte).
- Chỗ tiêu tiền: đồ nhà (cả bộ 1.450đ) và hòm góp đê (tới 10.000đ). Bot cuối giai đoạn 7 có 902đ: mua được 9/12 món. Chưa thử trên máy thật.

## Nhạc và hình mới

Đặt làm ở một phiên khác, chủ dự án sẽ gửi file vào:

- 4 bài ngũ cung lặp, 30-45 giây (xuân-hạ, thu-đông, chợ phiên/lễ hội, ban đêm): MIDI tối đa 3 bè, kèm WAV mono 16-bit 22050 Hz.
- PNG nền trong suốt, đúng cỡ pixel: chân dung 64x64 tối đa 15 màu (Trưởng thôn, bà Cả, cô Lụa, cụ Đồ, bé Tí); gà, vịt, lợn 16x16; nội thất nhà ba gian 256x192.

## Quy ước

- Hình, nhạc, nhân vật phải tự sáng tác. Không lấy từ Stardew Valley hay game khác.
- Giấy phép: mã nguồn MIT, nội dung sáng tạo CC BY-NC-SA 4.0. Dự án phi thương mại.
