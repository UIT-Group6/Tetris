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
            setColorForSymbol(ch);   // ' ' roi vao default -> giu mau mac dinh
            std::cout << ch << ch;
            resetColor();
        }
        std::cout << '\n';
    }
    std::cout << "Diem: " << score << "   Level: " << level << '\n';
    std::cout.flush();
}

void Renderer::drawMenu(int selected) const {
    static const char* const ITEMS[3] = {
        "Choi",
        "Huong dan",
        "Thoat"
    };

    clearScreen();
    std::cout << "==============================\n";
    std::cout << "           TETRIS             \n";
    std::cout << "==============================\n\n";
    for (int i = 0; i < 3; i++) {
        if (i == selected) {
            std::cout << "  > " << (i + 1) << ". " << ITEMS[i] << "\n";
        } else {
            std::cout << "    " << (i + 1) << ". " << ITEMS[i] << "\n";
        }
    }
    std::cout << "\nDung W/S hoac phim mui ten Len/Xuong de chon.\n";
    std::cout << "Nhan Enter (hoac phim 1, 2, 3) de xac nhan.\n";
    std::cout.flush();
}

void Renderer::drawInstructions() const {
    clearScreen();
    std::cout << "==============================\n";
    std::cout << "         HUONG DAN            \n";
    std::cout << "==============================\n\n";
    std::cout << "Phim dieu khien:\n";
    std::cout << "  a : Di chuyen khoi sang trai\n";
    std::cout << "  d : Di chuyen khoi sang phai\n";
    std::cout << "  w : Xoay khoi 90 do theo chieu kim dong ho\n";
    std::cout << "  x : Cho khoi roi nhanh xuong 1 o\n";
    std::cout << "  q : Thoat man choi hien tai\n\n";
    std::cout << "Luat choi:\n";
    std::cout << "  Xep cac khoi lap day hang ngang de xoa hang va ghi diem.\n";
    std::cout << "  Xoa 1/2/3/4 hang cung luc: 100/300/500/800 x level.\n\n";
    std::cout << "Nhan phim bat ky de quay lai menu...\n";
    std::cout.flush();
}
