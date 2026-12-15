# Danh sách Test Case - Tetris

Người thực hiện: **Trương Thanh Thảo** (TV5 - UI/QA, MSSV: 26730131)  
Tài liệu kiểm thử tự động:
- `tests/test_board.cpp` (44/44 kiểm tra đạt)
- `tests/test_gameplay.cpp` (18/18 kiểm tra đạt)

Cách biên dịch và chạy test:
```bash
g++ -std=c++11 -Isrc tests/test_board.cpp src/Board.cpp src/Block.cpp -o test_board.exe
test_board.exe

g++ -std=c++11 -Isrc tests/test_gameplay.cpp src/Board.cpp src/Block.cpp -o test_gameplay.exe
test_gameplay.exe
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
