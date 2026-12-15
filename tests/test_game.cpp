// tests/test_game.cpp - kiem thu lop Game (nhan phim, game over) bang FakePlatform.
// Phim va dong ho duoc gia lap nen test chay ngay, khong can console.
//
// Bien dich va chay (o thu muc goc cua repo):
//   g++ -std=c++11 -DTETRIS_FAKE_PLATFORM -Isrc tests/test_game.cpp src/Game.cpp src/Board.cpp src/Block.cpp src/Renderer.cpp -o test_game.exe
//   test_game.exe

#include "Game.h"
#include "Platform.h"

#include <iostream>
#include <sstream>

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
    Dot d(s, col, row - 1);
    b.place(d);
}

// Tat output cua Renderer trong luc game chay de log test de doc.
struct MuteCout {
    std::ostringstream sink;
    std::streambuf* old;
    MuteCout() : old(std::cout.rdbuf(sink.rdbuf())) {}
    ~MuteCout() { std::cout.rdbuf(old); }
};

// GameTest la friend cua Game nen duoc doc/ghi thanh vien private.
struct GameTest {
    // Bat dau van moi voi khoi dang roi la 'b' (thay khoi ngau nhien).
    static void startWith(Game& g, Block* b) {
        g.resetGame();
        g.current.reset(b);
    }

    static void testMoveKeys() {
        std::cout << "TC-GAME-1: phim a/d/x di chuyen khoi, q dung van choi\n";
        fake::reset();
        Game g;
        startWith(g, new OBlock());
        int x0 = g.current->getX(), y0 = g.current->getY();

        fake::pressAt(0, 'a'); g.handleInput();
        CHECK(g.current->getX() == x0 - 1, "a: sang trai 1 o");
        fake::pressAt(0, 'd'); g.handleInput();
        CHECK(g.current->getX() == x0, "d: sang phai 1 o");
        fake::pressAt(0, 'x'); g.handleInput();
        CHECK(g.current->getY() == y0 + 1, "x: roi xuong 1 o");
        g.handleInput();
        CHECK(g.current->getY() == y0 + 1, "khong co phim: khoi dung yen");
        fake::pressAt(0, 'q'); g.handleInput();
        CHECK(!g.running && !g.gameOver, "q: dung van choi nhung khong tinh la thua");
    }

    static void testRotateKey() {
        std::cout << "TC-GAME-2: phim w xoay khoi; bi vuong tuong thi giu nguyen\n";
        fake::reset();
        Game g;
        startWith(g, new IBlock());
        g.current->moveBy(0, 5);                       // xa tuong tren
        fake::pressAt(0, 'w'); g.handleInput();
        CHECK(g.current->filled(0, 2) && g.current->filled(3, 2), "I ngang -> I doc");

        startWith(g, new IBlock());
        g.current->moveBy(0, 5);
        g.current->rotate();                           // I doc o cot 2 cua luoi 4x4
        g.current->moveBy(-6, 0);                      // cot 2 -> cot 1 cua bang (sat tuong trai)
        fake::pressAt(0, 'w'); g.handleInput();
        CHECK(g.current->filled(0, 2) && g.current->filled(3, 2), "xoay ra ngoai tuong -> hoan tac, van la I doc");
    }

    static void testSpawnBlockedIsGameOver() {
        std::cout << "TC-GAME-3: vi tri sinh khoi bi chan -> gameOver = true, running = false\n";
        fake::reset();
        Game g;
        g.resetGame();
        for (int c = 1; c < Board::WIDTH - 1; c++) setCell(g.board, 2, c);
        g.spawnBlock();
        CHECK(g.gameOver, "gameOver = true");
        CHECK(!g.running, "running = false");
    }

    static void testFullGameEndsWithGameOver() {
        std::cout << "TC-GAME-4: choi khong bam phim -> khoi chat dong toi dinh -> Game Over -> ve menu\n";
        fake::reset();
        fake::pressAt(0, '1');                         // menu: chon Choi
        Game g;
        {
            MuteCout mute;
            g.run();                                   // het kich ban -> menu chon Thoat
        }
        CHECK(g.gameOver, "van choi ket thuc vi thua");
        CHECK(fake::state().gameOverSounds == 1, "phat am thanh Game Over dung 1 lan");
    }
};

int main() {
    GameTest::testMoveKeys();
    GameTest::testRotateKey();
    GameTest::testSpawnBlockedIsGameOver();
    GameTest::testFullGameEndsWithGameOver();

    std::cout << "\nKet qua: " << (checks - failures) << "/" << checks << " kiem tra dat";
    std::cout << (failures == 0 ? "  -> TAT CA DAT\n" : "  -> CO LOI\n");
    return failures == 0 ? 0 : 1;
}
