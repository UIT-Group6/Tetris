#include "Board.h"

Board::Board() { reset(); }

void Board::reset() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) ? '#' : ' ';
}

bool Board::canPlace(const Block& b, int dx, int dy) const {
    for (int i = 0; i < Block::SIZE; i++)
        for (int j = 0; j < Block::SIZE; j++) {
            if (!b.filled(i, j)) continue;
            int xt = b.getX() + j + dx;
            int yt = b.getY() + i + dy;
            if (xt < 1 || xt >= WIDTH - 1 || yt < 0 || yt >= HEIGHT - 1) return false;
            if (grid[yt][xt] != ' ') return false;
        }
    return true;
}

void Board::place(const Block& b) {
    for (int i = 0; i < Block::SIZE; i++)
        for (int j = 0; j < Block::SIZE; j++)
            if (b.filled(i, j))
                grid[b.getY() + i][b.getX() + j] = b.cell(i, j);
}

bool Board::isRowFull(int row) const {
    for (int j = 1; j < WIDTH - 1; j++)
        if (grid[row][j] == ' ') return false;
    return true;
}

void Board::shiftDown(int row) {
    for (int r = row; r > 1; r--)
        for (int j = 1; j < WIDTH - 1; j++)
            grid[r][j] = grid[r - 1][j];
    for (int j = 1; j < WIDTH - 1; j++)
        grid[1][j] = ' ';            // hang 1 (duoi tuong tren) thanh hang trong
}

int Board::clearFullLines() {
    int cleared = 0;
    int row = HEIGHT - 2;            // hang duoi cung ben trong khung
    while (row >= 1) {
        if (isRowFull(row)) {
            shiftDown(row);
            cleared++;               // khong giam row: kiem tra lai hang vua duoc dich xuong
        } else {
            row--;
        }
    }
    return cleared;
}
