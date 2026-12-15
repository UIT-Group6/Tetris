# Tetris

Trò chơi Tetris chạy trên console, viết bằng C++. Đây là đồ án nhóm môn **SS004** (lớp SS004.G11.CN1.CNTT, UIT), do 5 sinh viên cùng thực hiện theo quy trình làm việc nhóm với Git/GitHub, Trello, Slack và LaTeX/Overleaf.

## Giới thiệu

Người chơi điều khiển các khối gạch rơi xuống, xếp chúng sao cho lấp đầy một hàng ngang. Hàng đầy sẽ biến mất và các hàng phía trên rơi xuống. Trò chơi kết thúc khi các khối chất đến đỉnh màn hình.

//Cách chạy test
g++ -std=c++11 -Isrc tests/test_board.cpp src/Board.cpp src/Block.cpp -o test_board.exe
test_board.exe

## Điều khiển

| Phím | Chức năng |
|---|---|
| `a` | Di chuyển khối sang trái |
| `d` | Di chuyển khối sang phải |
| `w` | Xoay khối 90° theo chiều kim đồng hồ (không xoay nếu vướng tường hoặc khối khác) |
| `x` | Cho khối rơi nhanh xuống một ô |
| `q` | Thoát game |

Các phím mới (xoay khối, ...) sẽ được bổ sung vào bảng này khi chức năng hoàn thành.

## Các khối gạch

Bảy loại khối chuẩn của Tetris: **I, O, T, S, Z, J, L**.

## Chức năng

Đã có trong code nền:
- [x] Vẽ khung màn hình, sinh khối ngẫu nhiên, khối rơi tự động
- [x] Di chuyển trái/phải, kiểm tra va chạm với tường và các khối khác

Đang thực hiện / dự kiến (theo phân công nhóm):
- [ ] Xóa hàng đầy (`removeLine`)
- [ ] Xoay khối
- [ ] Tính điểm và level, tăng tốc độ rơi
- [ ] Giao diện vuông vức, menu, màu sắc, âm thanh
- [ ] Kết thúc game (game over)
- [ ] Cấu trúc lại thành các class (`Block`, `Board`, `Game`, ...)
- [ ] Các tính năng sáng tạo thêm (lưu high score, ...)

## Yêu cầu hệ thống

- Hệ điều hành **Windows** (code dùng `conio.h`, `system("cls")`, `_sleep`)
- Trình biên dịch C++ (g++ / MinGW, hoặc Visual Studio)

## Cách build và chạy

**Dùng g++ (MinGW):**

```bash
g++ main.cpp -o tetris.exe
tetris.exe
```

**Dùng IDE (Code::Blocks, Dev-C++, Visual Studio):** mở `main.cpp`, biên dịch và chạy như bình thường.

> Nếu gặp lỗi với `_sleep` hoặc `conio.h`, báo cho Tech lead trên Slack để cả nhóm thống nhất trình biên dịch.

## Cấu trúc thư mục

```
Tetris/
├── main.cpp           # mã nguồn chính
├── README.md          # tài liệu này
├── CONTRIBUTING.md    # quy ước làm việc nhóm
├── LICENSE
└── .gitignore
```

Cấu trúc sẽ được mở rộng (thư mục `src/`, `docs/`, ...) khi nhóm tách code thành các module.

## Đóng góp

Mọi thành viên làm việc theo quy ước trong [CONTRIBUTING.md](CONTRIBUTING.md):

- Không push trực tiếp lên `main`.
- Mỗi việc một branch riêng (`feature/...`, `fix/...`), commit nhỏ và rõ ràng.
- Mở Pull Request, được review rồi mới merge.

## Nhóm thực hiện

| Vai trò | Thành viên | MSSV |
|---|---|---|
| TV1 - Trưởng nhóm / Quản lý dự án | Nguyễn Mạnh Cường | 26730092 |
| TV2 - Phụ trách tài liệu (LaTeX/Overleaf) | Nguyễn Đức Hoàng Phương | 26730124 |
| TV3 - Phụ trách Git và kiến trúc code (Tech lead) | Đặng Lâm Triết | 26730141 |
| TV4 - Lập trình Gameplay | Nguyễn Trung Tín | 26730138 |
| TV5 - Lập trình giao diện và kiểm thử (UI/QA) | Trương Thanh Thảo | 26730131 |

Giảng viên hướng dẫn: toannv@uit.edu.vn

## Giấy phép

Xem file [LICENSE](LICENSE).
