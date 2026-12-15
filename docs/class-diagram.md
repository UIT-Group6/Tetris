# Cấu trúc chương trình Tetris

Tài liệu mô tả cách chia class và module. Phần này dùng cho mục **Tài liệu kỹ thuật** trong báo cáo.

## Sơ đồ lớp

```mermaid
classDiagram
    class Block {
        #char shape[4][4]
        #char symbol
        #int x
        #int y
        +rotate() void «virtual»
        +filled(row, col) bool
        +cell(row, col) char
        +getX() int
        +getY() int
        +moveBy(dx, dy) void
        +createRandom()$ unique_ptr~Block~
        #setShape(rows) void
    }
    class IBlock
    class OBlock {
        +rotate() void «override: không xoay»
    }
    class TBlock
    class SBlock
    class ZBlock
    class JBlock
    class LBlock
    Block <|-- IBlock
    Block <|-- OBlock
    Block <|-- TBlock
    Block <|-- SBlock
    Block <|-- ZBlock
    Block <|-- JBlock
    Block <|-- LBlock

    class Board {
        -char grid[20][15]
        +reset() void
        +canPlace(block, dx, dy) bool
        +place(block) void
        +clearFullLines() int
        +at(row, col) char
        -isRowFull(row) bool
        -shiftDown(row) void
    }
    class Renderer {
        +draw(board, current, score, level) void
        +drawMenu(selected) void
        +drawInstructions() void
    }
    class Game {
        -Board board
        -Renderer renderer
        -unique_ptr~Block~ current
        -bool running
        -bool gameOver
        -int fallDelayMs
        -int score
        -int level
        -int linesCleared
        +run() void
        -showMenu() bool
        -playLoop() void
        -showGameOver() void
        -resetGame() void
        -spawnBlock() void
        -handleInput() void
        -update() void
        -tryMove(dx, dy) bool
        -tryRotate() void
        -addScore(cleared) void
        -addLines(cleared) void
    }

    Game --> Board : sử dụng
    Game --> Renderer : sử dụng
    Game o-- Block : khối đang rơi
    Board ..> Block : kiểm tra va chạm
    Renderer ..> Board : đọc để vẽ
    Renderer ..> Block : vẽ khối đang rơi
```

**Đa hình khi xoay:** `Block::rotate()` là hàm ảo, cài đặt mặc định xoay lưới 4×4 một góc 90° theo chiều kim đồng hồ. `OBlock` override để không làm gì vì khối vuông xoay xong vẫn y nguyên. `Game` chỉ giữ con trỏ `Block*` (qua `unique_ptr<Block>` do `Block::createRandom()` trả về) và gọi `current->rotate()`; hàm nào chạy được quyết định lúc chạy theo loại khối thật.

## Trách nhiệm từng module

| File | Trách nhiệm | Không làm |
|---|---|---|
| `Block.h/.cpp` | Hình dạng, vị trí, xoay của một khối; 7 lớp con I, O, T, S, Z, J, L (đa hình qua `rotate()`) | Không biết gì về bảng chơi |
| `Board.h/.cpp` | Lưới ô, khung tường, kiểm tra va chạm, ghi khối vào bảng, xóa hàng đầy | Không vẽ, không nhận phím |
| `Renderer.h/.cpp` | Vẽ bảng, khối đang rơi, điểm, level; vẽ menu và màn hình hướng dẫn | Không chứa luật chơi |
| `Game.h/.cpp` | Menu, vòng lặp game, nhận phím, điều khiển khối rơi, điểm, level, game over | Không tự vẽ, không tự kiểm tra va chạm |
| `Platform.h` | Các hàm phụ thuộc Windows: phím (`_kbhit`, `_getch`, `flushInput`), `Sleep`, `cls`, màu console, âm thanh `Beep`. Khi test, `-DTETRIS_FAKE_PLATFORM` thay bằng `tests/FakePlatform.h` | |
| `main.cpp` | Tạo `Game` và gọi `run()` | |

Quy tắc phụ thuộc: `Game` gọi `Board` và `Renderer`; `Board` và `Renderer` chỉ biết `Block`; `Block` không phụ thuộc module nào khác. Chỉ `Platform.h` được include `<conio.h>` / `<windows.h>`.

## Luồng chương trình

1. `Game::run()` lặp: `showMenu()` (Chơi / Hướng dẫn / Thoát); chọn Chơi thì gọi `playLoop()`.
2. `playLoop()` gọi `resetGame()` (xóa bảng, điểm 0, level 1, sinh khối đầu tiên) rồi lặp đến khi `running = false`:
   - `update()` cho khối rơi một ô; nếu chạm đáy thì `Board::place`, `Board::clearFullLines`, `addScore`, `addLines`, rồi `spawnBlock()`.
   - `Renderer::draw()` vẽ lại màn hình.
   - Chờ `fallDelayMs` (giảm dần theo level) **trước lần rơi tiếp theo**, nhưng chia thành các lát `INPUT_POLL_MS` (10ms). Mỗi lát, nếu có phím thì `handleInput()` xử lý ngay rồi vẽ lại. Nhờ vậy bấm nhanh nhiều phím không phải chờ từng nhịp rơi, mà tổng thời gian giữa 2 lần rơi vẫn đúng bằng `fallDelayMs`.
   - `handleInput()` đọc phím `a`, `d`, `x` (gọi `tryMove`), `w` (gọi `tryRotate`), `q` (dừng ván); nhận cả chữ hoa khi bật Caps Lock. `tryRotate()` hoàn tác nếu xoay bị vướng; riêng khối vừa sinh (`y = 0`) được hạ xuống 1 ô để xoay.
3. `spawnBlock()` không đặt được khối mới thì `gameOver = true`, `running = false`. `playLoop()` gọi `showGameOver()`: phát âm thanh, vẽ bảng và chữ GAME OVER, dừng `GAME_OVER_PAUSE_MS` (500ms), `flushInput()` bỏ các phím người chơi bấm từ trước, rồi mới chờ một phím để quay về menu.

## Phân công code

| Việc | Người | File chính | Hàm chính |
|---|---|---|---|
| Xoay khối | Tín (TV4) | `Block.cpp`, các lớp con; `Game.cpp` (phím xoay) | `Block::rotate`, `OBlock::rotate`, `Game::tryRotate` |
| Điểm, level, tăng tốc | Tín (TV4) | `Game.cpp` | `Game::addScore`, `Game::addLines` |
| Game over | Tín (TV4), Phương (TV2) | `Game.cpp` | `Game::spawnBlock`, `Game::playLoop`, `Game::showGameOver` |
| Giao diện vuông, màu, menu, hiển thị điểm | Thảo (TV5) | `Renderer.cpp`, `Game.cpp` (menu) | `Renderer::draw`, `Renderer::drawMenu`, `Game::showMenu` |
| Âm thanh | Thảo (TV5) | `Platform.h`, `Game.cpp` | `playClearSound`, `playGameOverSound` |

## Cách build

```bash
g++ -std=c++11 -Isrc src/*.cpp -o tetris.exe
./tetris.exe
```

Code dùng `<conio.h>` và `<windows.h>` nên chạy trên Windows. Cách chạy test: xem [README](../README.md#kiểm-thử).
