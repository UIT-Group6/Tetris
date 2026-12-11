// tests/test_gameplay.cpp - kiem thu di chuyen trai/phai/xuong, va cham tuong/khoi, game over.
// Bien dich va chay (o thu muc goc cua repo):
//   g++ -std=c++11 -Isrc tests/test_gameplay.cpp src/Board.cpp src/Block.cpp -o test_gameplay.exe
//   test_gameplay.exe

#include "Board.h"
#include "Block.h"

#include <iostream>

static int failures = 0;
static int checks   = 0;

#define CHECK(cond, msg)                                                   \
    do {                                                                   \
        checks++;                                                          \
        if (!(cond)) { failures++; std::cout << "  [FAIL] " << msg << "\n"; } \
    } while (0)

struct Dot : Block {
    Dot(char s, int x, int y) : Block(s, x, y) { shape[1][0] = s; }
};

static void setCell(Board& b, int row, int col, char s = 'X') {
    Dot d(s, col, row - 1);
    b.place(d);
}

static void testMoveLeftRightDown() {
    std::cout << "TC-MOVE-1: di chuyen khoi sang trai trong vung hop le\n";
    Board b;
    OBlock o; // startX = 5, startY = 0; cac o nam o col (5+1)=6, (5+2)=7
    int x0 = o.getX();
    CHECK(b.canPlace(o, -1, 0), "cho phep di chuyen trai 1 o");
    o.moveBy(-1, 0);
    CHECK(o.getX() == x0 - 1, "toa do X giam 1 sau khi sang trai");

    std::cout << "TC-MOVE-2: di chuyen khoi sang phai trong vung hop le\n";
    CHECK(b.canPlace(o, 1, 0), "cho phep di chuyen phai 1 o");
    o.moveBy(1, 0);
    CHECK(o.getX() == x0, "toa do X tang 1 sau khi sang phai");

    std::cout << "TC-MOVE-3: di chuyen khoi xuong duoi trong vung hop le\n";
    int y0 = o.getY();
    CHECK(b.canPlace(o, 0, 1), "cho phep roi xuong 1 o");
    o.moveBy(0, 1);
    CHECK(o.getY() == y0 + 1, "toa do Y tang 1 sau khi roi xuong");
}

static void testWallCollision() {
    std::cout << "TC-WALL-1: va cham tuong trai\n";
    Board b;
    OBlock o; // cac o cua OBlock nam o cot j=1,2 trong luoi 4x4
    while (b.canPlace(o, -1, 0)) o.moveBy(-1, 0);
    CHECK(o.getX() == 0, "OBlock sat tuong trai tai X=0 (cot 1 la o trong)");
    CHECK(!b.canPlace(o, -1, 0), "khong cho phep vuot qua tuong trai");

    std::cout << "TC-WALL-2: va cham tuong phai\n";
    while (b.canPlace(o, 1, 0)) o.moveBy(1, 0);
    CHECK(o.getX() == Board::WIDTH - 4, "OBlock sat tuong phai");
    CHECK(!b.canPlace(o, 1, 0), "khong cho phep vuot qua tuong phai");

    std::cout << "TC-WALL-3: va cham day khung\n";
    while (b.canPlace(o, 0, 1)) o.moveBy(0, 1);
    CHECK(!b.canPlace(o, 0, 1), "khong cho phep roi xuyen qua day khung");
}

static void testBlockCollision() {
    std::cout << "TC-BLOCK-1: va cham ngang voi khoi da dat\n";
    Board b;
    // Dat o chan tai (row=2, col=8)
    setCell(b, 2, 8, 'X');
    OBlock o; // startX = 5, startY = 0 -> chiem cac o (1,6),(1,7),(2,6),(2,7)
    CHECK(b.canPlace(o, 0, 0), "vi tri ban dau hop le");
    CHECK(!b.canPlace(o, 1, 0), "khong the di chuyen phai vi dung o (2,8)");
    CHECK(b.canPlace(o, -1, 0), "van co the di chuyen trai");

    std::cout << "TC-BLOCK-2: va cham doc voi khoi da dat ben duoi\n";
    Board b2;
    setCell(b2, 3, 6, 'X'); // chan ngay duoi o (2,6) cua OBlock
    OBlock o2;
    CHECK(b2.canPlace(o2, 0, 0), "vi tri ban dau hop le");
    CHECK(!b2.canPlace(o2, 0, 1), "khong the roi xuong vi dung o (3,6)");
}

static void testGameOverCondition() {
    std::cout << "TC-GO-1: game over khi vi tri spawn bi chan\n";
    Board b;
    setCell(b, 1, 6, 'X'); // chan ngay vung spawn cua cac khoi (startX=5, startY=0)
    OBlock o;
    CHECK(!b.canPlace(o, 0, 0), "OBlock khong the dat tai vi tri spawn -> Game Over");

    std::cout << "TC-GO-2: game over khi cot giua chat day toi dinh\n";
    Board b2;
    for (int r = 1; r < Board::HEIGHT - 1; r++) {
        setCell(b2, r, 6, 'X');
    }
    IBlock iBlock; // IBlock chiem hang 1 (yt = 1), cot 5..8
    CHECK(!b2.canPlace(iBlock, 0, 0), "IBlock khong the dat tai vi tri spawn -> Game Over");
}

int main() {
    testMoveLeftRightDown();
    testWallCollision();
    testBlockCollision();
    testGameOverCondition();

    std::cout << "\nKet qua: " << (checks - failures) << "/" << checks << " kiem tra dat";
    std::cout << (failures == 0 ? "  -> TAT CA DAT\n" : "  -> CO LOI\n");
    return failures == 0 ? 0 : 1;
}
