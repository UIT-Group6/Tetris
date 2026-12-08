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

int Board::clearFullLines() {
    int cleared = 0;
    int i = HEIGHT - 2;
    while (i >= 1) {
        bool full = true;
        for (int j = 1; j < WIDTH - 1; j++)
            if (grid[i][j] == ' ') { full = false; break; }

        if (full) {
            // Dich cac hang phia tren xuong, chi dich phan ben trong khung.
            for (int r = i; r > 1; r--)
                for (int j = 1; j < WIDTH - 1; j++)
                    grid[r][j] = grid[r - 1][j];
            for (int j = 1; j < WIDTH - 1; j++)
                grid[1][j] = ' ';
            cleared++;               // kiem tra lai cung hang i (da duoc dich xuong)
        } else {
            i--;
        }
    }
    return cleared;
}
