# Tetris

Trò chơi Tetris chạy trên console, viết bằng C++. Đây là đồ án nhóm môn **SS004** (lớp SS004.G11.CN1.CNTT, UIT), do 5 sinh viên cùng thực hiện theo quy trình làm việc nhóm với Git/GitHub, Trello, Slack và LaTeX/Overleaf.

## Giới thiệu

Người chơi điều khiển các khối gạch rơi xuống, xếp chúng sao cho lấp đầy một hàng ngang. Hàng đầy sẽ biến mất và các hàng phía trên rơi xuống. Trò chơi kết thúc khi các khối chất đến đỉnh màn hình.

## Điều khiển

| Phím | Chức năng |
|---|---|
| `a` | Di chuyển khối sang trái |
| `d` | Di chuyển khối sang phải |
| `x` | Cho khối rơi nhanh xuống một ô |
| `q` | Thoát game |

Các phím mới (xoay khối, ...) sẽ được bổ sung vào bảng này khi chức năng hoàn thành.

Lưu ý: game chỉ nhận phím khi cửa sổ console đang được chọn (click vào cửa sổ trước khi chơi).

## Các khối gạch

Bảy loại khối chuẩn của Tetris: **I, O, T, S, Z, J, L**, mỗi loại là một lớp con của `Block`.

## Chức năng

Đã hoàn thành:
- [x] Vẽ khung màn hình, sinh khối ngẫu nhiên đủ 7 loại, khối rơi tự động
- [x] Di chuyển trái/phải/xuống, kiểm tra va chạm với tường và các khối khác
- [x] Xóa hàng đầy
- [x] Cấu trúc lại thành các class và module (`Block`, `Board`, `Renderer`, `Game`)

Đang thực hiện / dự kiến (theo phân công nhóm):
- [ ] Xoay khối
- [ ] Tính điểm và level, tăng tốc độ rơi
- [ ] Kết thúc game (game over)
- [ ] Giao diện vuông vức, menu, màu sắc, hiển thị điểm và khối kế tiếp
- [ ] Âm thanh và các tính năng sáng tạo thêm (lưu high score, ...)

## Yêu cầu hệ thống

- Hệ điều hành **Windows** (code dùng `<conio.h>`, `<windows.h>`, `system("cls")`)
- Trình biên dịch C++11 trở lên (g++ / MinGW, hoặc Visual Studio)

## Cách build và chạy

**Dùng g++ (MinGW)**, đứng ở thư mục gốc của repo:

```bash
g++ -std=c++11 src/*.cpp -o tetris.exe
tetris.exe
```

**Dùng IDE (Code::Blocks, Dev-C++, Visual Studio, VS Code):** thêm toàn bộ file trong thư mục `src/` vào project, đặt chuẩn C++11 trở lên, biên dịch và chạy.

> Nếu gặp lỗi biên dịch liên quan đến `conio.h` hoặc `windows.h`, báo cho Tech lead trên Slack để cả nhóm thống nhất trình biên dịch.

## Cấu trúc thư mục

```
Tetris/
├── src/
│   ├── main.cpp         # điểm vào chương trình
│   ├── Game.h/.cpp      # vòng lặp game, nhận phím, điều khiển khối rơi
│   ├── Board.h/.cpp     # bảng chơi, va chạm, xóa hàng đầy
│   ├── Block.h/.cpp     # lớp Block và 7 lớp con I, O, T, S, Z, J, L
│   ├── Renderer.h/.cpp  # vẽ màn hình
│   └── Platform.h       # các hàm phụ thuộc Windows (phím, sleep, xóa màn hình)
├── docs/
│   └── class-diagram.md # sơ đồ lớp và mô tả module
├── README.md
├── CONTRIBUTING.md
├── LICENSE
└── .gitignore
```

Chi tiết cách chia class và trách nhiệm từng module xem [docs/class-diagram.md](docs/class-diagram.md).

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
