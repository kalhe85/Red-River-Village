# Làng Ven Đê: Red River Village

Game nông trại làng quê Bắc Bộ cho Nintendo DS/DSi. Chủ dự án không phải lập trình viên: trả lời bằng tiếng Việt, giải thích theo kết quả trong game, tránh thuật ngữ mã nguồn.

Kho GitHub này là nơi lưu trữ và cập nhật chính. Xem `README.md` (cách chơi, build, cấu trúc) và `CHANGELOG.md`.

## Lệnh

- `sh test.sh`: tự chơi thử trên PC, ảnh ở `build/shots` (ppm). Chạy trước mỗi commit.
- `sh build.sh`: tạo `release/lang-ven-de.nds`. Commit cả file này khi ra bản mới.
- `python3 tests/emu.py`: chạy ROM trên DeSmuME (`pip install py-desmume`), ảnh ở `build/emu.png`.
- Bot đo độ dài cốt truyện (sau `test.sh`): `gcc -O2 -w -Ibuild -Isrc -Itests tests/pace.c tests/data.s -o build/pace && ./build/pace`

Nếu thiếu công cụ: `clang lld llvm gcc`, `fonts-dejavu`, python `pillow numpy`.

## Kiến trúc

- `src/game.c` là lõi, không đụng phần cứng. Vẽ vào hai khung 256x192, 8 bit màu, 30 khung/giây.
- `src/nds9.c` (hình, phím) và `src/nds7.c` (cảm ứng, nhạc) tự viết, không dùng libnds. Nhạc chỉ phát sóng vuông theo nốt, chưa phát được WAV.
- `tools/art.py` vẽ mọi hình bằng mã và sinh `build/gfx.h`, `build/gfx.bin`. Bảng màu chung tối đa 255 màu; màu cỏ và lá đổi theo mùa.
- RAM máy DS thường là 4 MB; game đang dùng khoảng 0,7 MB.
- Đổi dữ liệu trong `mkcode`/`loadcode` sẽ làm mã lưu cũ hết dùng được: phải giữ tương thích hoặc ghi rõ trong CHANGELOG.

## Tình trạng 0.1.0

- Chạy ổn trên giả lập. Chưa thử trên DSi thật.
- Chưa xử lý chế độ cảm ứng riêng của DSi, nên cảm ứng có thể không nhận. Phím chơi được hết.
- Chưa lưu vào thẻ SD. Bộ khởi động tự viết có thể không hợp với cách trình nạp trên DSi truy cập thẻ SD; hướng dự kiến là chuyển sang BlocksDS, cần chủ dự án đồng ý cho tải.

## Việc cho 0.2

Ba lỗi bot đã tìm ra (`tests/pace.c`):

1. Câu cá lời quá nhiều: câu mỗi ngày thì cá chiếm khoảng 88% tiền bán hàng.
2. Cốt truyện xong sau 13 ngày trong game (bot mất 13-39 phút), chưa qua hết mùa xuân.
3. Chạm bản đồ để tự đi có lúc kẹt giữa đường. Chưa rõ nguyên nhân, nghi do bé Tí đứng chắn (xem `route`, `blocked`).

Nội dung đã đề xuất, chờ chủ dự án chốt thứ tự: thân thiết với dân làng, nuôi gà vịt, nấu ăn, việc làng trải đủ một năm. Mục tiêu 8-12 giờ chơi.

## Nhạc và hình mới

Đặt làm ở một phiên khác, chủ dự án sẽ gửi file vào:

- 4 bài ngũ cung lặp, 30-45 giây (xuân-hạ, thu-đông, chợ phiên/lễ hội, ban đêm): MIDI tối đa 3 bè, kèm WAV mono 16-bit 22050 Hz.
- PNG nền trong suốt, đúng cỡ pixel: chân dung 64x64 tối đa 15 màu (Trưởng thôn, bà Cả, cô Lụa, cụ Đồ, bé Tí); gà, vịt, lợn 16x16; nội thất nhà ba gian 256x192.

## Quy ước

- Hình, nhạc, nhân vật phải tự sáng tác. Không lấy từ Stardew Valley hay game khác.
- Giấy phép: mã nguồn MIT, nội dung sáng tạo CC BY-NC-SA 4.0. Dự án phi thương mại.
