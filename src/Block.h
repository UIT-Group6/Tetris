// Block.h - lop co so Block va 7 lop con cho cac khoi Tetris.
#pragma once

#include <memory>

class Block {
public:
    static const int SIZE  = 4;                // moi khoi nam trong luoi 4x4
    static const int COUNT = 7;                // so loai khoi: I, O, T, S, Z, J, L

    Block(char symbol, int startX = 5, int startY = 0);
    virtual ~Block() = default;

    // Xoay khoi 90 do theo chieu kim dong ho. Ham ao (virtual): lop con
    // override khi can cach xoay rieng (khoi O khong xoay).
    virtual void rotate();

    bool filled(int row, int col) const { return shape[row][col] != ' '; }
    char cell(int row, int col) const   { return shape[row][col]; }

    int  getX() const { return x; }
    int  getY() const { return y; }
    char getSymbol() const { return symbol; }
    void moveBy(int dx, int dy) { x += dx; y += dy; }

    // Tao ngau nhien 1 trong 7 khoi: I, O, T, S, Z, J, L.
    static std::unique_ptr<Block> createRandom();

protected:
    // Dat hinh dang khoi tu 1 dong cua bang BLOCK_SHAPES: 4 chuoi, moi chuoi
    // dung 4 ky tu (' ' la o trong).
    void setShape(const char* const rows[SIZE]);

    char shape[SIZE][SIZE];
    char symbol;
    int  x;
    int  y;
};

class IBlock : public Block { public: IBlock(); };
class OBlock : public Block { public: OBlock(); void rotate() override; };
class TBlock : public Block { public: TBlock(); };
class SBlock : public Block { public: SBlock(); };
class ZBlock : public Block { public: ZBlock(); };
class JBlock : public Block { public: JBlock(); };
class LBlock : public Block { public: LBlock(); };
