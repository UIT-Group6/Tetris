# Hướng dẫn đóng góp (CONTRIBUTING)

Đồ án Tetris - SS004.G11.CN1.CNTT. Tài liệu này quy định cách cả nhóm làm việc trên Git/GitHub và cách viết code theo cấu trúc chung. Mọi thành viên cần đọc và làm theo.

## 1. Nguyên tắc chung

- **Không push trực tiếp lên `main`.** Mọi thay đổi đi qua Pull Request (PR).
- `main` luôn phải **biên dịch và chạy được**. Đây là bản dùng để nộp.
- Mỗi người làm trên **branch riêng**, mỗi branch chỉ làm **một việc**.
- Ai cũng phải code và có commit trên Git (yêu cầu 100% thành viên).
- Tài khoản GitHub dùng email `.uit.edu.vn`, tên hiển thị dạng `UIT MSSV`.
- Trao đổi và thắc mắc ở kênh Slack của nhóm, việc cần làm ghi trên Trello/GitHub Projects.
- Repo chính thức: https://github.com/UIT-Group6/Tetris. Kiểm tra bằng `git remote -v`; nếu còn địa chỉ cũ thì đổi:
  ```bash
  git remote set-url origin https://github.com/UIT-Group6/Tetris.git
  ```

## 2. Đặt tên branch

Dạng: `<loại>/<tên-việc-ngắn-gọn>` (chữ thường, dùng dấu gạch ngang).

| Loại | Dùng khi | Ví dụ |
|---|---|---|
| `feature/` | thêm chức năng mới | `feature/rotate-block` |
| `fix/` | sửa lỗi | `fix/wall-collision` |
| `refactor/` | cấu trúc lại code, không đổi chức năng | `refactor/split-modules` |
| `docs/` | tài liệu, README, báo cáo | `docs/update-readme` |
| `test/` | test case, kiểm thử | `test/collision-cases` |

## 3. Viết commit message

Dạng: `<loại>: <mô tả ngắn, rõ ràng>`

- `feat: thêm hàm xoay khối T`
- `fix: sửa lỗi xoay xuyên tường`
- `refactor: tách hàm vẽ ra Renderer`
- `docs: cập nhật README`
- `test: thêm test va chạm với tường`

Quy tắc:
- Mỗi commit làm **một việc nhỏ**, có ý nghĩa. Không dồn cả ngày vào một commit.
- Commit thường xuyên (mỗi chức năng nhỏ hoặc mỗi lần sửa xong một lỗi).
- Mô tả bằng tiếng Việt hoặc tiếng Anh đều được, nhưng cả nhóm giữ thống nhất.

## 4. Quy trình làm việc hàng ngày

```bash
# 1. Cập nhật main mới nhất
git checkout main
git pull origin main

# 2. Tạo branch mới từ main
git checkout -b feature/ten-viec

# 3. Code, biên dịch và chạy thử, rồi commit
git add .
git commit -m "feat: mô tả ngắn"

# 4. Đẩy branch lên GitHub
git push origin feature/ten-viec
```

5. Lên GitHub, bấm **Compare & pull request**, tạo PR vào `main`.
6. Có ít nhất 1 bạn **review và Approve**; Tech lead (Triết) kiểm tra rồi merge. Tác giả PR không tự approve PR của mình.
7. Sau khi merge, quay về `main`, `git pull` để lấy bản mới và xóa branch cũ nếu không dùng nữa.

## 5. Quy tắc Pull Request

- Tiêu đề rõ ràng, ví dụ: `Thêm chức năng xoay khối`.
- Mô tả ngắn: đã làm gì, ảnh hưởng file nào, đã chạy thử chưa.
- PR **nhỏ, tập trung một việc** thì dễ review hơn.
- Trước khi mở PR: biên dịch (`g++ -std=c++11 src/*.cpp -o tetris.exe`) và chơi thử, đảm bảo game không bị lỗi.
- Cần ít nhất **1 người review/approve** mới được merge. Nên review chéo giữa các thành viên.
- Không dùng tùy chọn bypass rules để merge, trừ khi đã báo cả nhóm.

## 6. Xử lý conflict

Conflict xảy ra khi hai người cùng sửa một đoạn code. Khi gặp:

```bash
git checkout feature/ten-viec
git pull origin main        # kéo main mới về, Git báo conflict
# mở file bị conflict, tìm các dấu <<<<<<<  =======  >>>>>>>
# chọn/ghép đúng nội dung, xóa các dấu đó
git add <file>
git commit -m "fix: giải quyết conflict với main"
git push origin feature/ten-viec
```

- Tự giải quyết trước; nếu không chắc thì hỏi Tech lead trên Slack. Không xóa code của bạn khác khi chưa hỏi.
- **Chụp màn hình** lúc có conflict và lúc giải quyết xong để làm minh chứng cho báo cáo.

## 7. Cấu trúc code và nơi đặt code

Chương trình chia thành các module trong thư mục `src/` (sơ đồ lớp: [docs/class-diagram.md](docs/class-diagram.md)):

| File | Trách nhiệm | Không làm |
|---|---|---|
| `Block.h/.cpp` | Hình dạng, vị trí, xoay của một khối; 7 lớp con I, O, T, S, Z, J, L | Không biết gì về bảng chơi |
| `Board.h/.cpp` | Lưới ô, tường, kiểm tra va chạm, ghi khối vào bảng, xóa hàng đầy | Không vẽ, không nhận phím |
| `Renderer.h/.cpp` | Vẽ màn hình (bảng, khối, sau này là điểm, menu, màu) | Không chứa luật chơi |
| `Game.h/.cpp` | Vòng lặp game, nhận phím, điều khiển khối rơi, điểm, level | Không tự vẽ, không tự kiểm tra va chạm |
| `Platform.h` | Các hàm phụ thuộc Windows (`_kbhit`, `_getch`, `Sleep`, `cls`) | |
| `main.cpp` | Tạo `Game` và gọi `run()` | |

Quy tắc khi viết code:
- **Đặt code đúng module.** Luật chơi ở `Board`/`Game`, vẽ ở `Renderer`, hàm riêng của Windows ở `Platform.h`. Không `#include <conio.h>` hay `<windows.h>` ở file khác.
- **Thêm loại khối mới** bằng cách tạo lớp con của `Block` (không sửa các lớp khác), rồi thêm vào `Block::createRandom()`.
- **Không dùng biến toàn cục.** Trạng thái nằm trong các class.
- **Tìm các chú thích `TODO (...)`** trong code để biết chỗ cần bổ sung cho từng việc.
- Muốn **thêm file hoặc đổi cấu trúc class**, báo Tech lead trên Slack trước để cả nhóm không làm trùng và không conflict.
- Đặt tên: class viết hoa chữ cái đầu (`Board`), hàm và biến viết kiểu `camelCase` (`clearFullLines`), hằng số viết hoa (`WIDTH`).

## 8. Phân công và branch dự kiến

| Thành viên | Vai trò | Việc chính / branch gợi ý |
|---|---|---|
| Nguyễn Mạnh Cường (26730092) | TV1 - Trưởng nhóm/PM | Trello, Slack, hợp đồng nhóm; code: `feature/high-score` |
| Nguyễn Đức Hoàng Phương (26730124) | TV2 - Tài liệu LaTeX | Overleaf, báo cáo, slide; code: một việc nhỏ như `feature/next-block-preview` |
| Đặng Lâm Triết (26730141) | TV3 - Git & kiến trúc (Tech lead) | Review/merge PR; `refactor/split-modules` (tách class, module), sơ đồ lớp trong `docs/` |
| Nguyễn Trung Tín (26730138) | TV4 - Gameplay | `feature/rotate-block`, `feature/score-level`, `feature/game-over` |
| Trương Thanh Thảo (26730131) | TV5 - UI/QA | `feature/ui-square-board`, `feature/menu`, `feature/show-score`, `feature/color-sound`, `test/test-cases` |

(Đây là gợi ý, nhóm có thể điều chỉnh. Mỗi việc nên có thẻ Trello hoặc Issue tương ứng. Chi tiết từng thẻ xem trên Trello.)

## 9. Chỉ tiêu của đồ án (cả nhóm cùng theo dõi)

- 100% thành viên có commit
- Trên 50 commit
- Trên 3 conflict (xuất hiện tự nhiên khi nhiều người cùng làm, đã được giải quyết)
- Trên 6 branch

Hạn nộp báo cáo và slide: **8:00 sáng 16/12/2026**.

## 10. Biên dịch

Cả nhóm dùng **g++ (MinGW) với chuẩn C++11 trở lên**, đứng ở thư mục gốc của repo:

```bash
g++ -std=c++11 src/*.cpp -o tetris.exe
tetris.exe
```

Nếu dùng IDE (Code::Blocks, Dev-C++, Visual Studio, VS Code), thêm toàn bộ file trong `src/` vào project và đặt chuẩn C++11 trở lên. Không commit file `.exe` hoặc thư mục build lên Git.

Lưu ý: code dùng `<conio.h>` và `<windows.h>` nên chỉ chạy trên Windows.
