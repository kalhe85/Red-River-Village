# Làng Ven Đê: Red River Village

Game nông trại làng quê Bắc Bộ cho Nintendo DS/DSi: ruộng lúa, ao cá, chợ phiên và mùa vụ theo âm lịch. Sáu khu để đi: trong nhà, nhà mình, xóm làng, đê sông Hồng, cánh đồng, chùa làng. Toàn bộ bằng tiếng Việt.

*A Vietnamese-language farming game for Nintendo DS/DSi, set in a Red River Delta village.*

![Ảnh trong game](docs/screenshots.png)

## Tải và chơi

Bản mới nhất: [`release/lang-ven-de.nds`](release/lang-ven-de.nds)

- **Giả lập:** mở file bằng melonDS hoặc DeSmuME.
- **Máy thật:** cần flashcart, hoặc DSi đã cài homebrew (TWiLight Menu++). Chưa thử trên máy thật.

| Phím | Tác dụng |
|---|---|
| Mũi tên, giữ B | Đi, chạy |
| A | Dùng dụng cụ, nói chuyện, thu hoạch |
| L / R | Đổi dụng cụ, hạt giống |
| X | Túi đồ (nông sản, món ăn), ăn để hồi sức; đứng trước ai thì biếu quà |
| Y | Sổ tay: dân làng, chuyện kể, ngày lễ, món ăn, kỹ năng |
| START | Tạm dừng, lấy mã lưu |
| Chạm bản đồ | Tự đi tới chỗ đó trong khu đang đứng |
| Đi ra mép bản đồ, theo đường đất | Sang khu bên cạnh |
| Cuốc, bấm A hai lần vào cây | Nhổ cây |

Làng có 10 người để làm quen: bác Trưởng thôn, bà Cả, cô Lụa, cụ Đồ, bé Tí, sư cô Tâm, ông Bảy lái đò, chị Mận, bác Thiết thợ rèn, bé Mít. Trò chuyện, biếu quà để thân hơn; mỗi tim mới là một câu chuyện về phong tục làng quê, ghi vào sổ tay.

Bắt đầu chơi thì chọn làm bạn gái hay bạn trai, đặt tên, chọn nuôi chó hay mèo. Vườn nhà có chuồng gà, ao vịt, chuồng lợn cũ của bà: sửa lại, mua con giống ở chợ phiên, cho ăn mỗi ngày để nhặt trứng, nuôi lợn lớn.

Trong nhà có bếp để nấu 27 món Việt (bánh chưng, bánh trôi, xôi gấc, bún riêu, canh cua rau đay...), giường để ngủ và bàn thờ để cúng ngày lễ. Dân làng thân thiết sẽ dạy thêm món; đồ bếp mua ở quán bà Cả và chợ phiên.

Làm việc gì thì kỹ năng đó lên cấp (trồng trọt, câu cá, chăn nuôi, nấu ăn; mỗi kỹ năng 5 cấp, mỗi cấp một cái lợi). Bắt đầu ở nhà tranh vách đất; dành tiền và thóc nhờ bác Thiết làm nhà ngói ba gian, nhà năm gian sân gạch, rồi nhà gỗ lim. Xem trong sổ tay, mục Kỹ năng.

Sau khi sửa xong đình làng, mỗi tháng âm lịch có việc làng và ngày lễ riêng: hội làng, Tết Hàn thực, hộ đê mùa lũ, rước đèn Trung thu, thả cá chép tiễn ông Táo... Ai có việc nhờ thì có dấu chấm than trên đầu.

## Hạn chế hiện tại

- Lưu game bằng mã ký tự, chưa lưu được vào thẻ SD.
- Cảm ứng có thể không nhận trên DSi nếu máy ở chế độ cảm ứng riêng của DSi. Khi đó vẫn chơi được hết bằng phím.

## Build

Trên Ubuntu:

    sudo apt install clang lld llvm gcc python3-pil python3-numpy fonts-dejavu
    sh build.sh     # ra release/lang-ven-de.nds
    sh test.sh      # tự chơi thử trên PC, ảnh nằm ở build/shots

Chạy thử trên giả lập: `pip install py-desmume`, rồi `python3 tests/emu.py`.

## Cấu trúc

- `src/game.c`: lối chơi, lời thoại, giá cả, mùa vụ
- `src/people.h`: dân làng, quà thích, 50 câu chuyện
- `src/food.h`: đồ bếp, 27 món ăn, món cúng ngày lễ, món dân làng thích
- `src/nds9.c`, `src/nds7.c`: phần cứng DS (hình, phím, cảm ứng, nhạc). Không dùng libnds
- `tools/art.py`: vẽ nhân vật, cây trồng, đồ vật
- `tools/zones.py`: vẽ các khu bản đồ, lối đi giữa các khu, chỗ đứng của dân làng. Chạy `python3 tools/art.py xem` để xuất ảnh từng khu ra `build/map_*.png`
- `tools/mknds.py`: đóng gói file `.nds`
- `tests/`: kịch bản tự chơi thử; `tests/pace.c` là bot chơi hết cốt truyện để đo độ dài game

## Cập nhật phiên bản

1. Sửa mã, chạy `sh test.sh`.
2. Chạy `sh build.sh` để làm mới file trong `release/`.
3. Ghi thay đổi vào `CHANGELOG.md`, rồi commit cả ba.

## Giấy phép

- **Mã nguồn** (`src/`, `tools/`, `tests/` và các script): [MIT](LICENSE).
- **Nội dung sáng tạo**: [CC BY-NC-SA 4.0](LICENSE-ASSETS). Gồm hình ảnh trong game và trong `docs/`, kể cả hình do `tools/art.py` vẽ ra; giai điệu trong `src/nds7.c`; cốt truyện và lời thoại trong `src/game.c`.
- **File `.nds`** chứa cả hai phần trên: được chia sẻ phi thương mại, có ghi nguồn `kalhe85`.
- **Phông chữ** lấy từ DejaVu Sans và DejaVu Serif, theo giấy phép riêng của DejaVu Fonts.

*Code is MIT. Art, music, story and dialogue are CC BY-NC-SA 4.0. DejaVu font glyphs keep their own license.*
