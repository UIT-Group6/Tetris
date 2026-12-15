# Danh sách Test Case - Tetris

Người thực hiện: **Trương Thanh Thảo** (TV5 - UI/QA, MSSV: 26730131)  
Tài liệu kiểm thử tự động:
- `tests/test_board.cpp` (44/44 kiểm tra đạt)
- `tests/test_gameplay.cpp` (18/18 kiểm tra đạt)
- `tests/test_game.cpp` (lớp `Game`, dùng bàn phím/đồng hồ giả `tests/FakePlatform.h`)
- `tests/test_block.cpp` (45/45 kiểm tra đạt)

Cách biên dịch và chạy test (hoặc chạy tất cả bằng `bash scripts/run-tests.sh`):
```bash
g++ -std=c++11 -Isrc tests/test_block.cpp src/Block.cpp src/Board.cpp -o test_block.exe
test_block.exe

g++ -std=c++11 -Isrc tests/test_board.cpp src/Board.cpp src/Block.cpp -o test_board.exe
test_board.exe

g++ -std=c++11 -Isrc tests/test_gameplay.cpp src/Board.cpp src/Block.cpp -o test_gameplay.exe
test_gameplay.exe

g++ -std=c++11 -DTETRIS_FAKE_PLATFORM -Isrc tests/test_game.cpp src/Game.cpp src/Board.cpp src/Block.cpp src/Renderer.cpp -o test_game.exe
test_game.exe
```

---

## 1. Di chuyển trái / phải / xuống

| ID | Tên test case | Các bước thực hiện | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
|---|---|---|---|---|---|
| TC-MOVE-1 | Di chuyển khối sang trái | 1. Tạo `Board` trống và `OBlock` tại vị trí mặc định (`x = 5, y = 0`).<br>2. Kiểm tra `board.canPlace(o, -1, 0)` và gọi `o.moveBy(-1, 0)`. | `canPlace` trả về `true`, tọa độ `x` giảm 1 (`x == 4`). | `canPlace` trả về `true`, `o.getX() == 4`. | Đạt |
| TC-MOVE-2 | Di chuyển khối sang phải | 1. Từ vị trí `x = 4`, kiểm tra `board.canPlace(o, 1, 0)`.<br>2. Gọi `o.moveBy(1, 0)`. | `canPlace` trả về `true`, tọa độ `x` tăng 1 (`x == 5`). | `canPlace` trả về `true`, `o.getX() == 5`. | Đạt |
| TC-MOVE-3 | Di chuyển khối xuống dưới | 1. Tạo `Board` trống và `OBlock` tại `y = 0`.<br>2. Kiểm tra `board.canPlace(o, 0, 1)` và gọi `o.moveBy(0, 1)`. | `canPlace` trả về `true`, tọa độ `y` tăng 1 (`y == 1`). | `canPlace` trả về `true`, `o.getY() == 1`. | Đạt |

---

## 2. Va chạm tường và khối

| ID | Tên test case | Các bước thực hiện | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
|---|---|---|---|---|---|
| TC-WALL-1 | Va chạm tường trái | 1. Tạo `Board` trống và `OBlock`.<br>2. Di chuyển khối sang trái liên tục cho đến khi `canPlace(o, -1, 0)` trả về `false`. | Khối dừng sát tường trái tại `x = 0` và `canPlace(o, -1, 0)` trả về `false`. | Khối dừng tại `x = 0`, `canPlace(o, -1, 0) == false`. | Đạt |
| TC-WALL-2 | Va chạm tường phải | 1. Tạo `Board` trống và `OBlock`.<br>2. Di chuyển khối sang phải liên tục cho đến khi `canPlace(o, 1, 0)` trả về `false`. | Khối dừng sát tường phải tại `x = Board::WIDTH - 4` và `canPlace(o, 1, 0)` trả về `false`. | Khối dừng tại `x = 11`, `canPlace(o, 1, 0) == false`. | Đạt |
| TC-WALL-3 | Va chạm đáy khung | 1. Tạo `Board` trống và `OBlock`.<br>2. Cho khối rơi xuống liên tục cho đến khi `canPlace(o, 0, 1)` trả về `false`. | Khối dừng ngay trên đáy khung và `canPlace(o, 0, 1)` trả về `false`. | Khối dừng đúng đáy, `canPlace(o, 0, 1) == false`. | Đạt |
| TC-BLOCK-1 | Va chạm ngang với khối đã đặt | 1. Đặt một ô `'X'` tại vị trí `(row=2, col=8)`.<br>2. Tạo `OBlock` tại `(5, 0)` (chiếm cột 6, 7 ở hàng 1, 2).<br>3. Kiểm tra `canPlace(o, 1, 0)` và `canPlace(o, -1, 0)`. | `canPlace(o, 1, 0)` trả về `false` (vướng ô `(2, 8)`), `canPlace(o, -1, 0)` trả về `true`. | `canPlace(o, 1, 0) == false`, `canPlace(o, -1, 0) == true`. | Đạt |
| TC-BLOCK-2 | Va chạm dọc với khối bên dưới | 1. Đặt một ô `'X'` tại vị trí `(row=3, col=6)`.<br>2. Tạo `OBlock` tại `(5, 0)` (chiếm cột 6, 7 ở hàng 1, 2).<br>3. Kiểm tra `canPlace(o, 0, 1)`. | `canPlace(o, 0, 1)` trả về `false` (không rơi xuyên qua khối bên dưới). | `canPlace(o, 0, 1) == false`. | Đạt |

---

## 3. Xóa hàng (1 hàng, nhiều hàng)

| ID | Tên test case | Các bước thực hiện | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
|---|---|---|---|---|---|
| TC-LINE-1 | Xóa 1 hàng đầy ở đáy | 1. Điền đầy hàng 18 (từ cột 1 đến `WIDTH - 2`).<br>2. Gọi `board.clearFullLines()`. | Trả về `1`, hàng 18 trở thành trống, tường `#` còn nguyên. | Trả về `1`, hàng 18 trống, tường còn nguyên. | Đạt |
| TC-LINE-2 | Ô phía trên rơi xuống sau khi xóa 1 hàng | 1. Điền đầy hàng 18.<br>2. Đặt thêm ô `'M'` tại `(17, 5)`.<br>3. Gọi `board.clearFullLines()`. | Trả về `1`, ô `'M'` rơi xuống `(18, 5)`, vị trí `(17, 5)` trống. | Trả về `1`, `board.at(18, 5) == 'M'`, `board.at(17, 5) == ' '`. | Đạt |
| TC-LINE-3 | Xóa 2 hàng đầy liền nhau | 1. Điền đầy hàng 17 và 18.<br>2. Đặt ô `'M'` tại `(16, 3)`.<br>3. Gọi `board.clearFullLines()`. | Trả về `2`, ô `'M'` rơi xuống `(18, 3)`, hàng 16 và 17 trống. | Trả về `2`, `board.at(18, 3) == 'M'`, hàng 16 và 17 trống. | Đạt |
| TC-LINE-4 | Xóa 4 hàng đầy cùng lúc (Tetris) | 1. Điền đầy 4 hàng liên tiếp từ hàng 15 đến hàng 18.<br>2. Gọi `board.clearFullLines()`. | Trả về `4`, toàn bộ bảng bên trong khung trống, tường còn nguyên. | Trả về `4`, bảng trống, tường còn nguyên. | Đạt |

---

## 4. Game Over

| ID | Tên test case | Các bước thực hiện | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
|---|---|---|---|---|---|
| TC-GO-1 | Game over khi vị trí spawn bị chặn | 1. Đặt một ô `'X'` tại `(row=1, col=6)` ngay vùng sinh khối mặc định.<br>2. Sinh khối `OBlock` tại vị trí mặc định `(5, 0)` và kiểm tra `board.canPlace(o, 0, 0)`. | `canPlace(o, 0, 0)` trả về `false` -> `Game::spawnBlock()` đặt `running = false`, `gameOver = true`, phát âm thanh và hiện màn hình Game Over. | `canPlace(o, 0, 0) == false`. | Đạt |
| TC-GO-2 | Game over khi cột giữa chất đầy tới đỉnh | 1. Điền các ô `'X'` dọc cột 6 từ hàng `1` đến `HEIGHT - 2`.<br>2. Sinh khối `IBlock` tại vị trí mặc định `(5, 0)` và kiểm tra `board.canPlace(iBlock, 0, 0)`. | `canPlace(iBlock, 0, 0)` trả về `false` -> kích hoạt Game Over. | `canPlace(iBlock, 0, 0) == false`. | Đạt |

---

## 5. Lớp Game: phím, điểm, level, tốc độ rơi (`tests/test_game.cpp`)

Chạy bằng `tests/FakePlatform.h`: phím được "bấm" theo kịch bản và đồng hồ là đồng hồ ảo, nên test chạy ngay, không cần console.

| ID | Tên test case | Các bước thực hiện | Kết quả mong đợi | Trạng thái |
|---|---|---|---|---|
| TC-GAME-1 | Phím di chuyển và thoát | Bấm lần lượt `a`, `d`, `x`, `q`, gọi `handleInput()` sau mỗi phím; lặp lại với chữ hoa `A`, `D`, `X`, `Q` (bật Caps Lock). | Khối sang trái, sang phải, rơi 1 ô; `q` đặt `running = false` nhưng `gameOver = false`. Chữ hoa cho kết quả giống chữ thường. | Đạt |
| TC-GAME-2 | Phím xoay | Bấm `w` với khối I ở giữa bảng; rồi với khối I dọc sát tường trái. | Giữa bảng: I ngang thành I dọc. Sát tường: xoay bị hoàn tác, vẫn là I dọc. | Đạt |
| TC-GAME-3 | Vị trí sinh khối bị chặn | Lấp đầy hàng 1 (mọi loại khối đều có ô ở hàng 1 khi vừa sinh), gọi `spawnBlock()`. | `gameOver = true`, `running = false`. | Đạt |
| TC-GAME-4 | Chơi đến khi thua | Chọn "Chơi" ở menu, không bấm phím nào, gọi `run()`. | Khối chất đến đỉnh, Game Over, phát âm thanh đúng 1 lần, quay lại menu rồi thoát. | Đạt |
| TC-SCORE-1 | Bảng điểm | Gọi `addScore(1..4)` ở level 1; `addScore(4)` ở level 3; `addScore(0)`. | 100/300/500/800; 2400; không đổi. | Đạt |
| TC-LEVEL-1 | Lên level và tốc độ rơi | Gọi `addLines` để tổng là 4, 5, 15, 115 hàng. | Level 1/500ms, level 2/450ms, level 4/350ms, tối thiểu 100ms. | Đạt |
| TC-SCORE-2 | Xóa hàng trong `update()` | Đã xóa 4 hàng; khối I lấp đầy hàng 18; gọi `update()`. | +100 điểm (tính theo level 1 trước khi lên level 2), level 2, 450ms, có âm thanh, hàng 18 trống, sinh khối mới. | Đạt |
| TC-GAME-5 | Phím cũ không làm mất màn hình Game Over | Thua ở giây 10, trong bộ đệm còn 2 phím `x` bấm lúc 9,99s; người chơi bấm `k` lúc 15s. Gọi `showGameOver()`. | Màn hình chờ đến phím `k`; các phím `x` cũ bị bỏ, không tràn sang menu. | Đạt (trước khi sửa: Lỗi, đọc ngay `x`) |
| TC-GAME-6 | Xoay ngay khi khối vừa sinh | Với từng khối I, T, S, Z, J, L ở vị trí sinh (`y = 0`), bấm `w`. | Khối xoay được (hạ xuống 1 ô nếu hàng đầu chạm tường trên), vị trí sau xoay hợp lệ. | Đạt (trước khi sửa: Lỗi, 6/7 khối không xoay) |
| TC-GAME-7 | Bấm nhanh nhiều phím | Chọn "Chơi", bấm 4 lần `a` cùng lúc ở giây 0, chạy `run()`. | Cả 4 phím được xử lý trong 100ms. | Đạt (trước khi sửa: Lỗi, phím thứ 4 phải chờ 1500ms) |
| TC-GAME-8 | Tốc độ rơi không đổi | Chọn "Chơi", không bấm phím, ghi lại thời điểm mỗi lần vẽ màn hình. | Giữa 2 lần vẽ cách nhau 0ms hoặc đúng 500ms (tốc độ level 1). | Đạt |

---

## 6. Xoay khối (`tests/test_block.cpp`)

| ID | Tên test case | Các bước thực hiện | Kết quả mong đợi | Trạng thái |
|---|---|---|---|---|
| TC-ROT-1 | Xoay không làm mất/thêm ô | Với từng khối I, O, T, S, Z, J, L: gọi `rotate()` 4 lần, đếm số ô sau mỗi lần. | Số ô không đổi sau mỗi lần xoay. | Đạt |
| TC-ROT-2 | Xoay 4 lần về hình cũ | Với từng khối: lưu hình dạng, gọi `rotate()` 4 lần. | Hình dạng giống hệt ban đầu. | Đạt |
| TC-ROT-3 | Khối O không xoay (đa hình) | Gọi `rotate()` trên `OBlock`. | Hình dạng không đổi (`OBlock::rotate()` override). | Đạt |
| TC-ROT-4 | Hướng xoay của I, T, L | Xoay `IBlock` 1 và 2 lần; xoay `TBlock`, `LBlock` 1 lần. | I ngang thành I dọc ở cột 2, xoay tiếp về ngang ở hàng 2; T và L xoay đúng chiều kim đồng hồ. | Đạt |
| TC-ROT-5 | Xoay sát tường | Đặt I sát tường trái, xoay dọc rồi dịch ra cột 1, xoay tiếp. | Vị trí dọc hợp lệ; xoay về ngang thì `canPlace` trả về `false` (Game sẽ hoàn tác). | Đạt |
