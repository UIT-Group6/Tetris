# Cấu trúc chương trình Tetris

Tài liệu mô tả cách chia class và module. Phần này dùng cho mục **Tài liệu kỹ thuật** trong báo cáo.

## Sơ đồ lớp

```mermaid
classDiagram
    class Block {
        <<abstract-like>>
        #char shape[4][4]
        #char symbol
        #int x
        #int y
        +rotate()* void
        +filled(row, col) bool
        +cell(row, col) char
        +moveBy(dx, dy) void
        +createRandom()$ unique_ptr~Block~
    }
    class IBlock
    class OBlock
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
        +canPlace(block, dx, dy) bool
        +place(block) void
        +clearFullLines() int
        +at(row, col) char
    }
    class Renderer {
        +draw(board, current) void
    }
    class Game {
        -Board board
        -Renderer renderer
        -unique_ptr~Block~ current
        -int score
        -int level
        +run() void
    }

    Game --> Board : sử dụng
    Game --> Renderer : sử dụng
    Game o-- Block : khối đang rơi
    Board ..> Block : kiểm tra va chạm
    Renderer ..> Board : đọc để vẽ
    Renderer ..> Block : vẽ khối đang rơi
```

## Trách nhiệm từng module

| File | Trách nhiệm | Không làm |
|---|---|---|
| `Block.h/.cpp` | Hình dạng, vị trí, xoay của một khối; 7 lớp con I, O, T, S, Z, J, L (đa hình qua `rotate()`) | Không biết gì về bảng chơi |
| `Board.h/.cpp` | Lưới ô, khung tường, kiểm tra va chạm, ghi khối vào bảng, xóa hàng đầy | Không vẽ, không nhận phím |
| `Renderer.h/.cpp` | Vẽ bảng và khối đang rơi ra màn hình | Không chứa luật chơi |
| `Game.h/.cpp` | Vòng lặp game, nhận phím, điều khiển khối rơi, điểm và level | Không tự vẽ, không tự kiểm tra va chạm |
| `Platform.h` | Các hàm phụ thuộc Windows (`_kbhit`, `_getch`, `Sleep`, `cls`) | |
| `main.cpp` | Tạo `Game` và gọi `run()` | |

Quy tắc phụ thuộc: `Game` gọi `Board` và `Renderer`; `Board` và `Renderer` chỉ biết `Block`; `Block` không phụ thuộc module nào khác.

## Luồng một vòng lặp game

1. `Game::handleInput()` đọc phím (`a`, `d`, `x`, `q`) và gọi `tryMove`.
2. `Game::update()` cho khối rơi một ô; nếu chạm đáy thì `Board::place`, `Board::clearFullLines`, rồi sinh khối mới.
3. `Renderer::draw()` vẽ lại màn hình.
4. `sleepMs(fallDelayMs)` chờ rồi lặp lại.

## Nơi mỗi thành viên bổ sung code

| Việc | Người | File chính | Vị trí đánh dấu `TODO` |
|---|---|---|---|
| Xoay khối | Tín (TV4) | `Block.cpp`, các lớp con; `Game.cpp` (phím xoay) | `Block::rotate`, `Game::handleInput` |
| Điểm, level, tăng tốc | Tín (TV4) | `Game.cpp` | `Game::update` |
| Game over | Tín (TV4) | `Game.cpp` | `Game::spawnBlock` |
| Giao diện vuông, màu, menu, hiển thị điểm | Thảo (TV5) | `Renderer.cpp` (và `Game.cpp` cho menu) | `Renderer.h` |
| Âm thanh, tính năng thêm | Thảo (TV5) | `Platform.h`, `Game.cpp` | |

## Cách build

```bash
g++ -std=c++11 src/*.cpp -o tetris.exe
tetris.exe
```

Code dùng `<conio.h>` và `<windows.h>` nên chạy trên Windows.
