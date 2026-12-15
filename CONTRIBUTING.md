# Hướng dẫn đóng góp (CONTRIBUTING)

Đồ án Tetris - SS004.G11.CN1.CNTT. Tài liệu này quy định cách cả nhóm làm việc trên Git/GitHub. Mọi thành viên cần đọc và làm theo.

## 1. Nguyên tắc chung

- **Không push trực tiếp lên `main`.** Mọi thay đổi đi qua Pull Request (PR).
- `main` luôn phải **biên dịch và chạy được**. Đây là bản dùng để nộp.
- Mỗi người làm trên **branch riêng**, mỗi branch chỉ làm **một việc**.
- Ai cũng phải code và có commit trên Git (yêu cầu 100% thành viên).
- Tài khoản GitHub dùng email `.uit.edu.vn`, tên hiển thị dạng `UIT MSSV`.
- Trao đổi và thắc mắc ở kênh Slack của nhóm, việc cần làm ghi trên Trello/GitHub Projects.

## 2. Đặt tên branch

Dạng: `<loại>/<tên-việc-ngắn-gọn>` (chữ thường, dùng dấu gạch ngang).

| Loại | Dùng khi | Ví dụ |
|---|---|---|
| `feature/` | thêm chức năng mới | `feature/rotate-block` |
| `fix/` | sửa lỗi | `fix/remove-line` |
| `refactor/` | cấu trúc lại code, không đổi chức năng | `refactor/block-class` |
| `docs/` | tài liệu, README, báo cáo | `docs/contributing` |
| `test/` | test case, kiểm thử | `test/collision-cases` |

## 3. Viết commit message

Dạng: `<loại>: <mô tả ngắn, rõ ràng>`

- `feat: thêm hàm xoay khối T`
- `fix: sửa lỗi removeLine xóa hàng tường`
- `refactor: chuyển struct Blocks thành class Block`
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

# 3. Code, rồi commit
git add .
git commit -m "feat: mô tả ngắn"

# 4. Đẩy branch lên GitHub
git push origin feature/ten-viec
```

5. Lên GitHub, bấm **Compare & pull request**, tạo PR vào `main`.
6. Tech lead (Triết) review. Sửa theo góp ý nếu có, rồi được **approve và merge**.
7. Sau khi merge, quay về `main`, `git pull` để lấy bản mới và xóa branch cũ nếu không dùng nữa.

## 5. Quy tắc Pull Request

- Tiêu đề rõ ràng, ví dụ: `Thêm chức năng xoay khối`.
- Mô tả ngắn: đã làm gì, ảnh hưởng file nào, đã chạy thử chưa.
- PR **nhỏ, tập trung một việc** thì dễ review hơn.
- Trước khi mở PR: biên dịch và chạy thử, đảm bảo game không bị lỗi.
- Cần ít nhất **1 người review/approve** mới được merge.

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

- Tự giải quyết trước; nếu không chắc thì hỏi Tech lead trên Slack.
- **Chụp màn hình** lúc có conflict và lúc giải quyết xong để làm minh chứng cho báo cáo.

## 7. Phân công và branch dự kiến

| Thành viên | Vai trò | Việc chính / branch gợi ý |
|---|---|---|
| Nguyễn Mạnh Cường (26730092) | TV1 - Trưởng nhóm/PM | Trello, Slack, hợp đồng nhóm; code: `feature/high-score` |
| Nguyễn Đức Hoàng Phương (26730124) | TV2 - Tài liệu LaTeX | Overleaf, báo cáo, slide; code: `feature/game-over` |
| Đặng Lâm Triết (26730141) | TV3 - Git & kiến trúc (Tech lead) | Review/merge PR; `refactor/block-class`, `refactor/split-modules` |
| Nguyễn Trung Tín (26730138) | TV4 - Gameplay | `fix/blocks-table`, `fix/remove-line`, `feature/rotate-block`, `feature/score-level` |
| Trương Thanh Thảo (26730131) | TV5 - UI/QA | `feature/ui-square-board`, `feature/menu`, `feature/speed-up`, `test/...` |

(Đây là gợi ý, nhóm có thể điều chỉnh. Mỗi việc nên có thẻ Trello hoặc Issue tương ứng.)

## 8. Cấu trúc thư mục

```
Tetris/
├── README.md
├── CONTRIBUTING.md
├── .gitignore
├── docs/            # sơ đồ lớp, danh sách test case
├── src/
│   ├── main.cpp
│   ├── Block.h / Block.cpp
│   ├── Board.h / Board.cpp
│   ├── Game.h / Game.cpp
│   ├── Renderer.h / Renderer.cpp
│   └── Platform.h
├── tests/           # test tự động test_*.cpp
└── scripts/         # run-tests.sh
```

Báo cáo LaTeX được viết trên Overleaf.

## 9. Chỉ tiêu của đồ án (cả nhóm cùng theo dõi)

- 100% thành viên có commit
- Trên 50 commit
- Trên 3 conflict (xuất hiện tự nhiên khi nhiều người cùng làm, đã được giải quyết)
- Trên 6 branch

Hạn nộp báo cáo và slide: **8:00 sáng 16/12/2026**.

## 10. Biên dịch

Cả nhóm dùng **một trình biên dịch chung**: **g++ (MinGW-w64)**, chuẩn **C++11** (`-std=c++11`). CI trên GitHub Actions cũng build bằng MinGW g++ trên Windows.

Lưu ý: code dùng `conio.h` và `windows.h` (qua `src/Platform.h`) nên chỉ chạy trên Windows.

Trước khi mở PR, chạy toàn bộ test bằng Git Bash và đảm bảo tất cả đều đạt:

```bash
bash scripts/run-tests.sh
```
