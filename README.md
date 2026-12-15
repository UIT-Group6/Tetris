# Tetris

[![CI](https://github.com/UIT-Group6/Tetris/actions/workflows/ci.yml/badge.svg)](https://github.com/UIT-Group6/Tetris/actions/workflows/ci.yml)

Trò chơi Tetris chạy trên console, viết bằng C++. Đây là đồ án nhóm môn **SS004** (lớp SS004.G11.CN1.CNTT, UIT), do 5 sinh viên cùng thực hiện theo quy trình làm việc nhóm với Git/GitHub, Trello, Slack và LaTeX/Overleaf.

## Giới thiệu

Người chơi điều khiển các khối gạch rơi xuống, xếp chúng sao cho lấp đầy một hàng ngang. Hàng đầy sẽ biến mất và các hàng phía trên rơi xuống. Trò chơi kết thúc khi các khối chất đến đỉnh màn hình.

## Điều khiển

**Menu chính:** `W`/`S` hoặc mũi tên Lên/Xuống để chọn, `Enter` để xác nhận (hoặc bấm thẳng `1` Chơi, `2` Hướng dẫn, `3` Thoát).

**Trong lúc chơi:**

| Phím | Chức năng |
|---|---|
| `a` | Di chuyển khối sang trái |
| `d` | Di chuyển khối sang phải |
| `w` | Xoay khối 90° theo chiều kim đồng hồ (không xoay nếu vướng tường hoặc khối khác) |
| `x` | Cho khối rơi nhanh xuống một ô |
| `q` | Dừng ván đang chơi, quay lại menu |

Khi thua, màn hình **GAME OVER** hiện ra; bấm phím bất kỳ để quay lại menu.

## Các khối gạch

Bảy loại khối chuẩn của Tetris: **I, O, T, S, Z, J, L**.

## Chức năng

- [x] Vẽ khung màn hình, sinh khối ngẫu nhiên, khối rơi tự động
- [x] Di chuyển trái/phải/xuống, kiểm tra va chạm với tường và các khối khác
- [x] Xóa hàng đầy (1 đến 4 hàng cùng lúc, kể cả các hàng không liền nhau)
- [x] Xoay khối (đa hình: `Block::rotate()` là hàm ảo, khối O override để không xoay)
- [x] Tính điểm 100/300/500/800 × level; mỗi 5 hàng lên 1 level, khối rơi nhanh hơn 50ms (tối thiểu 100ms)
- [x] Giao diện ô vuông, màu riêng cho từng loại khối, menu, màn hình hướng dẫn, âm thanh xóa hàng và thua
- [x] Kết thúc game (game over) khi khối mới không còn chỗ xuất hiện
- [x] Cấu trúc thành các class `Block` (7 lớp con), `Board`, `Renderer`, `Game`
- [ ] Các tính năng sáng tạo thêm (lưu high score, ...)

## Yêu cầu hệ thống

- Hệ điều hành **Windows** (code dùng `conio.h`, `windows.h`: `Sleep`, `Beep`, màu console)
- Trình biên dịch **g++ (MinGW-w64)** hỗ trợ C++11 trở lên

## Cách build và chạy

Mở terminal ở thư mục gốc của repo.

**PowerShell / cmd:**

```powershell
g++ -std=c++11 -Isrc src/main.cpp src/Game.cpp src/Board.cpp src/Block.cpp src/Renderer.cpp -o tetris.exe
.\tetris.exe
```

**Git Bash:**

```bash
g++ -std=c++11 -Isrc src/*.cpp -o tetris.exe
./tetris.exe
```

Nên chạy trong cửa sổ console của Windows (PowerShell/cmd) để thấy màu và nghe âm thanh.

## Kiểm thử

Chạy toàn bộ test (Git Bash), giống hệt bước mà CI chạy mỗi lần push/PR:

```bash
bash scripts/run-tests.sh
```

Hoặc build và chạy riêng một file test (mỗi file test có `main()` riêng, không link `src/main.cpp`):

```bash
g++ -std=c++11 -Isrc tests/test_board.cpp src/Board.cpp src/Block.cpp -o test_board.exe
./test_board.exe
```

Danh sách test case: [docs/test-cases.md](docs/test-cases.md).

## Cấu trúc thư mục

```
Tetris/
├── src/
│   ├── main.cpp           # tạo Game và gọi run()
│   ├── Block.h/.cpp       # lớp Block và 7 lớp con I, O, T, S, Z, J, L
│   ├── Board.h/.cpp       # lưới, tường, va chạm, xóa hàng
│   ├── Renderer.h/.cpp    # vẽ bảng, menu, hướng dẫn
│   ├── Game.h/.cpp        # vòng lặp game, phím, điểm, level, game over
│   └── Platform.h         # hàm phụ thuộc Windows (phím, sleep, màu, âm thanh)
├── tests/                 # test tự động (test_*.cpp)
├── docs/                  # sơ đồ lớp, danh sách test case
├── scripts/run-tests.sh   # build game và chạy toàn bộ test
├── .github/workflows/     # CI (GitHub Actions)
├── README.md
├── CONTRIBUTING.md        # quy ước làm việc nhóm
└── LICENSE
```

Chi tiết các lớp và luồng game: [docs/class-diagram.md](docs/class-diagram.md).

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
