#include "Block.h"

#include <cstdlib>

// Bang hinh dang cua 7 khoi chuan, moi khoi xuat hien dung 1 lan.
// Thu tu trung voi cac case trong Block::createRandom().
static const char* const BLOCK_SHAPES[Block::COUNT][Block::SIZE] = {
    {"    ", "IIII", "    ", "    "},  // 0: I
    {"    ", " OO ", " OO ", "    "},  // 1: O
    {"    ", " T  ", "TTT ", "    "},  // 2: T
    {"    ", " SS ", "SS  ", "    "},  // 3: S
    {"    ", "ZZ  ", " ZZ ", "    "},  // 4: Z
    {"    ", "J   ", "JJJ ", "    "},  // 5: J
    {"    ", "  L ", "LLL ", "    "},  // 6: L
};

Block::Block(char sym, int startX, int startY) : symbol(sym), x(startX), y(startY) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) shape[i][j] = ' ';
}

void Block::setShape(const char* const rows[SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) shape[i][j] = rows[i][j];
}

// Xoay khoi 90 do theo chieu kim dong ho trong luoi 4x4.
// O (i, j) moi lay tu o (SIZE-1-j, i) cu. Vi du voi I:
//   "    "      "  I "
//   "IIII"  ->  "  I "
//   "    "      "  I "
//   "    "      "  I "
void Block::rotate() {
    char old[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            old[i][j] = shape[i][j];

    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            shape[i][j] = old[SIZE - 1 - j][i];
}

// Khoi O la hinh vuong, xoay xong van y nguyen: override de khong lam gi.
void OBlock::rotate() {}

std::unique_ptr<Block> Block::createRandom() {
    switch (std::rand() % COUNT) {
        case 0:
            return std::unique_ptr<Block>(new IBlock());
        case 1:
            return std::unique_ptr<Block>(new OBlock());
        case 2:
            return std::unique_ptr<Block>(new TBlock());
        case 3:
            return std::unique_ptr<Block>(new SBlock());
        case 4:
            return std::unique_ptr<Block>(new ZBlock());
        case 5:
            return std::unique_ptr<Block>(new JBlock());
        default:
            return std::unique_ptr<Block>(new LBlock());
    }
}

IBlock::IBlock() : Block('I') { setShape(BLOCK_SHAPES[0]); }
OBlock::OBlock() : Block('O') { setShape(BLOCK_SHAPES[1]); }
TBlock::TBlock() : Block('T') { setShape(BLOCK_SHAPES[2]); }
SBlock::SBlock() : Block('S') { setShape(BLOCK_SHAPES[3]); }
ZBlock::ZBlock() : Block('Z') { setShape(BLOCK_SHAPES[4]); }
JBlock::JBlock() : Block('J') { setShape(BLOCK_SHAPES[5]); }
LBlock::LBlock() : Block('L') { setShape(BLOCK_SHAPES[6]); }
