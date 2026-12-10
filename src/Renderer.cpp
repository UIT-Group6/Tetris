#include "Renderer.h"
#include "Platform.h"

#include <iostream>

void Renderer::draw(const Board& board, const Block* current, int score, int level) const {
    char screen[Board::HEIGHT][Board::WIDTH];
    for (int i = 0; i < Board::HEIGHT; i++)
        for (int j = 0; j < Board::WIDTH; j++)
            screen[i][j] = board.at(i, j);

    // Ve khoi dang roi len ban sao, khong sua bang that.
    if (current != nullptr) {
        for (int i = 0; i < Block::SIZE; i++)
            for (int j = 0; j < Block::SIZE; j++) {
                if (!current->filled(i, j)) continue;
                int r = current->getY() + i;
                int c = current->getX() + j;
                if (r >= 0 && r < Board::HEIGHT && c >= 0 && c < Board::WIDTH)
                    screen[r][c] = current->cell(i, j);
            }
    }

    clearScreen();
    for (int i = 0; i < Board::HEIGHT; i++) {
        for (int j = 0; j < Board::WIDTH; j++) {
            char ch = screen[i][j];
            if (ch != ' ') {
                setColorForSymbol(ch);
                std::cout << ch;
                resetColor();
            } else {
                std::cout << ' ';
            }
        }
        std::cout << '\n';
    }
    std::cout << "Diem: " << score << "   Level: " << level << '\n';
    std::cout.flush();
}
