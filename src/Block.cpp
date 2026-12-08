#include "Block.h"

#include <cstdlib>

Block::Block(char sym, int startX, int startY)
    : symbol(sym), x(startX), y(startY) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            shape[i][j] = ' ';
}

void Block::setShape(const char* r0, const char* r1, const char* r2, const char* r3) {
    const char* rows[SIZE] = { r0, r1, r2, r3 };
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            shape[i][j] = rows[i][j];
}

void Block::rotate() {
    // TODO (TV4 - Tin): viet logic xoay. Hien tai chua xoay.
}

std::unique_ptr<Block> Block::createRandom() {
    switch (std::rand() % 7) {
        case 0:  return std::unique_ptr<Block>(new IBlock());
        case 1:  return std::unique_ptr<Block>(new OBlock());
        case 2:  return std::unique_ptr<Block>(new TBlock());
        case 3:  return std::unique_ptr<Block>(new SBlock());
        case 4:  return std::unique_ptr<Block>(new ZBlock());
        case 5:  return std::unique_ptr<Block>(new JBlock());
        default: return std::unique_ptr<Block>(new LBlock());
    }
}

IBlock::IBlock() : Block('I') { setShape("    ",
                                         "IIII",
                                         "    ",
                                         "    "); }
OBlock::OBlock() : Block('O') { setShape("    ",
                                         " OO ",
                                         " OO ",
                                         "    "); }
TBlock::TBlock() : Block('T') { setShape("    ",
                                         " T  ",
                                         "TTT ",
                                         "    "); }
SBlock::SBlock() : Block('S') { setShape("    ",
                                         " SS ",
                                         "SS  ",
                                         "    "); }
ZBlock::ZBlock() : Block('Z') { setShape("    ",
                                         "ZZ  ",
                                         " ZZ ",
                                         "    "); }
JBlock::JBlock() : Block('J') { setShape("    ",
                                         "J   ",
                                         "JJJ ",
                                         "    "); }
LBlock::LBlock() : Block('L') { setShape("    ",
                                         "  L ",
                                         "LLL ",
                                         "    "); }
