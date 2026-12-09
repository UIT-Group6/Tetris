// Board.h - bang choi: luoi o, khung tuong, kiem tra va cham, xoa hang day.
#pragma once

#include "Block.h"

class Board {
public:
    static const int WIDTH  = 15;   // gom ca 2 cot tuong
    static const int HEIGHT = 20;   // gom ca hang tren cung va day

    Board();
    void reset();

    // Khoi b co dat duoc neu dich chuyen them (dx, dy) khong?
    bool canPlace(const Block& b, int dx, int dy) const;

    // Ghi khoi vao bang (khi khoi cham day / cham khoi khac).
    void place(const Block& b);

    // Xoa cac hang day, tra ve so hang da xoa.
    int clearFullLines();

    char at(int row, int col) const { return grid[row][col]; }

private:
    // Hang 'row' da day chua? Chi xet ben trong khung (cot 1 den WIDTH-2).
    bool isRowFull(int row) const;

    // Xoa hang 'row' va dich cac hang phia tren xuong 1 hang.
    // Chi dich ben trong khung (cot 1 den WIDTH-2, hang 1 den row),
    // khong dong vao tuong '#'.
    void shiftDown(int row);

    char grid[HEIGHT][WIDTH];
};
