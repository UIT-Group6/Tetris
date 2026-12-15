// tests/test_board.cpp - kiem thu Board::clearFullLines() (xoa hang day).
// Chi dung ham public cua Board va Block, khong phu thuoc cach cai dat ben trong.
//
// Bien dich va chay (o thu muc goc cua repo):
//   g++ -std=c++11 -Isrc tests/test_board.cpp src/Board.cpp src/Block.cpp -o test_board.exe
//   test_board.exe

#include "Board.h"

#include <iostream>

static int failures = 0;
static int checks   = 0;

#define CHECK(cond, msg)                                                   \
    do {                                                                   \
        checks++;                                                          \
        if (!(cond)) { failures++; std::cout << "  [FAIL] " << msg << "\n"; } \
    } while (0)

// Khoi chi co 1 o, dung de to tung o cua bang.
struct Dot : Block {
    Dot(char s, int x, int y) : Block(s, x, y) { shape[1][0] = s; }
};

static void setCell(Board& b, int row, int col, char s = 'X') {
    Dot d(s, col, row - 1);              // o nam o (row+1, col) cua Block
    b.place(d);
}

static void fillRow(Board& b, int row, char s = 'X') {
    for (int c = 1; c < Board::WIDTH - 1; c++) setCell(b, row, c, s);
}

static bool rowEmpty(const Board& b, int row) {
    for (int c = 1; c < Board::WIDTH - 1; c++)
        if (b.at(row, c) != ' ') return false;
    return true;
}

static bool wallsIntact(const Board& b) {
    for (int c = 0; c < Board::WIDTH; c++)
        if (b.at(0, c) != '#' || b.at(Board::HEIGHT - 1, c) != '#') return false;
    for (int r = 0; r < Board::HEIGHT; r++)
        if (b.at(r, 0) != '#' || b.at(r, Board::WIDTH - 1) != '#') return false;
    return true;
}

static void testEmptyBoard() {
    std::cout << "TC1: bang trong\n";
    Board b;
    CHECK(b.clearFullLines() == 0, "bang trong phai xoa 0 hang");
    CHECK(wallsIntact(b), "tuong con nguyen");
}

static void testPartialRowNotCleared() {
    std::cout << "TC2: hang thieu 1 o khong bi xoa\n";
    Board b;
    for (int c = 1; c < Board::WIDTH - 2; c++) setCell(b, 18, c);   // thieu cot cuoi
    CHECK(b.clearFullLines() == 0, "hang chua day phai tra ve 0");
    CHECK(b.at(18, 1) == 'X' && b.at(18, Board::WIDTH - 3) == 'X', "cac o van con nguyen");
}

static void testSingleLine() {
    std::cout << "TC3: xoa 1 hang o day\n";
    Board b;
    fillRow(b, 18);
    CHECK(b.clearFullLines() == 1, "xoa dung 1 hang");
    CHECK(rowEmpty(b, 18), "hang day bang trong sau khi xoa");
    CHECK(wallsIntact(b), "tuong con nguyen");
}

static void testBlocksFallAfterClear() {
    std::cout << "TC4: o phia tren roi xuong sau khi xoa hang\n";
    Board b;
    fillRow(b, 18);
    setCell(b, 17, 5, 'M');              // o le nam tren hang day
    CHECK(b.clearFullLines() == 1, "xoa dung 1 hang");
    CHECK(b.at(18, 5) == 'M', "o le roi xuong hang 18");
    CHECK(b.at(17, 5) == ' ', "vi tri cu cua o le da trong");
}

static void testTwoAdjacentLines() {
    std::cout << "TC5: xoa 2 hang lien nhau\n";
    Board b;
    fillRow(b, 18); fillRow(b, 17);
    setCell(b, 16, 3, 'M');
    CHECK(b.clearFullLines() == 2, "xoa dung 2 hang");
    CHECK(b.at(18, 3) == 'M', "o le roi xuong 2 hang");
    CHECK(rowEmpty(b, 17) && rowEmpty(b, 16), "cac hang phia tren trong");
}

static void testNonAdjacentLines() {
    std::cout << "TC6: 2 hang day cach nhau boi 1 hang thieu\n";
    Board b;
    fillRow(b, 18);
    for (int c = 1; c < Board::WIDTH - 2; c++) setCell(b, 17, c, 'P');   // hang thieu 1 o
    fillRow(b, 16);
    CHECK(b.clearFullLines() == 2, "xoa dung 2 hang");
    CHECK(b.at(18, 1) == 'P' && b.at(18, Board::WIDTH - 3) == 'P', "hang thieu roi xuong day");
    CHECK(b.at(18, Board::WIDTH - 2) == ' ', "o con thieu van trong");
    CHECK(rowEmpty(b, 17), "hang 17 trong sau khi roi");
}

static void testFourLines() {
    std::cout << "TC7: xoa 4 hang cung luc\n";
    Board b;
    for (int r = 15; r <= 18; r++) fillRow(b, r);
    CHECK(b.clearFullLines() == 4, "xoa dung 4 hang");
    for (int r = 1; r < Board::HEIGHT - 1; r++)
        CHECK(rowEmpty(b, r), "bang trong hoan toan");
    CHECK(wallsIntact(b), "tuong con nguyen");
}

static void testTopRow() {
    std::cout << "TC8: hang tren cung ben trong khung (hang 1)\n";
    Board b;
    fillRow(b, 1);
    CHECK(b.clearFullLines() == 1, "xoa duoc hang 1");
    CHECK(rowEmpty(b, 1), "hang 1 trong");
    CHECK(wallsIntact(b), "hang tuong tren cung (hang 0) khong bi anh huong");
}

static void testFullBoard() {
    std::cout << "TC9: bang day het\n";
    Board b;
    for (int r = 1; r < Board::HEIGHT - 1; r++) fillRow(b, r);
    CHECK(b.clearFullLines() == Board::HEIGHT - 2, "xoa het moi hang (khong lap vo han)");
    CHECK(wallsIntact(b), "tuong con nguyen");
}

static void testCallTwice() {
    std::cout << "TC10: goi lai lan 2 khong xoa them\n";
    Board b;
    fillRow(b, 18); setCell(b, 17, 2, 'M');
    b.clearFullLines();
    CHECK(b.clearFullLines() == 0, "lan goi thu 2 tra ve 0");
    CHECK(b.at(18, 2) == 'M', "o le khong bi mat");
}

int main() {
    testEmptyBoard();
    testPartialRowNotCleared();
    testSingleLine();
    testBlocksFallAfterClear();
    testTwoAdjacentLines();
    testNonAdjacentLines();
    testFourLines();
    testTopRow();
    testFullBoard();
    testCallTwice();

    std::cout << "\nKet qua: " << (checks - failures) << "/" << checks << " kiem tra dat";
    std::cout << (failures == 0 ? "  -> TAT CA DAT\n" : "  -> CO LOI\n");
    return failures == 0 ? 0 : 1;
}
