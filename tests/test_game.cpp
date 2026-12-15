// tests/test_game.cpp - kiem thu lop Game (nhan phim, diem/level/toc do, game over) bang FakePlatform.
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

        startWith(g, new OBlock());                    // bat Caps Lock: A/D/X/Q
        fake::pressAt(0, 'A'); g.handleInput();
        CHECK(g.current->getX() == x0 - 1, "A (chu hoa): sang trai 1 o");
        fake::pressAt(0, 'D'); g.handleInput();
        CHECK(g.current->getX() == x0, "D (chu hoa): sang phai 1 o");
        fake::pressAt(0, 'X'); g.handleInput();
        CHECK(g.current->getY() == y0 + 1, "X (chu hoa): roi xuong 1 o");
        fake::pressAt(0, 'Q'); g.handleInput();
        CHECK(!g.running, "Q (chu hoa): dung van choi");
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

    static void testRotateRightAfterSpawn() {
        std::cout << "TC-GAME-6: bam w ngay khi khoi vua sinh (y = 0) van xoay duoc\n";
        Block* blocks[] = { new IBlock(), new TBlock(), new SBlock(), new ZBlock(), new JBlock(), new LBlock() };
        const char* names = "ITSZJL";
        for (int k = 0; k < 6; k++) {
            fake::reset();
            Game g;
            startWith(g, blocks[k]);                   // Game giu khoi, tu giai phong
            Block before = *g.current;                 // ban sao hinh dang truoc khi xoay
            fake::pressAt(0, 'w'); g.handleInput();
            bool changed = false;
            for (int i = 0; i < Block::SIZE; i++)
                for (int j = 0; j < Block::SIZE; j++)
                    if (g.current->cell(i, j) != before.cell(i, j)) changed = true;
            CHECK(changed, names[k] << ": hinh dang da xoay");
            CHECK(g.board.canPlace(*g.current, 0, 0), names[k] << ": vi tri sau xoay hop le");
        }
    }

    static void testSpawnBlockedIsGameOver() {
        std::cout << "TC-GAME-3: vi tri sinh khoi bi chan -> gameOver = true, running = false\n";
        fake::reset();
        Game g;
        g.resetGame();
        // Lap day hang 1: ca 7 loai khoi deu co o o hang 1 khi vua sinh (khoi I chi chiem hang 1).
        for (int c = 1; c < Board::WIDTH - 1; c++) setCell(g.board, 1, c);
        g.spawnBlock();
        CHECK(g.gameOver, "gameOver = true");
        CHECK(!g.running, "running = false");
    }

    static void testScoreTable() {
        std::cout << "TC-SCORE-1: xoa 1/2/3/4 hang = 100/300/500/800 x level\n";
        const int expected[] = { 0, 100, 300, 500, 800 };
        for (int lines = 1; lines <= 4; lines++) {
            Game g;
            g.addScore(lines);
            CHECK(g.score == expected[lines], "level 1, xoa " << lines << " hang = " << expected[lines]);
        }
        Game g;
        g.level = 3;
        g.addScore(4);
        CHECK(g.score == 2400, "level 3, xoa 4 hang = 800 x 3");
        g.addScore(0);
        CHECK(g.score == 2400, "xoa 0 hang khong cong diem");
    }

    static void testLevelAndSpeed() {
        std::cout << "TC-LEVEL-1: moi 5 hang len 1 level, moi level roi nhanh hon 50ms, toi thieu 100ms\n";
        Game g;
        g.addLines(4);
        CHECK(g.level == 1 && g.fallDelayMs == 500, "4 hang: van level 1, 500ms");
        g.addLines(1);
        CHECK(g.level == 2 && g.fallDelayMs == 450, "5 hang: level 2, 450ms");
        g.addLines(10);
        CHECK(g.level == 4 && g.fallDelayMs == 350, "15 hang: level 4, 350ms");
        g.addLines(100);
        CHECK(g.fallDelayMs == 100, "level rat cao: khong nhanh hon 100ms");
    }

    static void testUpdateClearsLineAndScores() {
        std::cout << "TC-SCORE-2: khoi I lap day hang 18 -> xoa hang, cong diem theo level TRUOC khi len level\n";
        fake::reset();
        Game g;
        startWith(g, new IBlock());                    // I ngang o cot 5..8
        for (int c = 1; c < Board::WIDTH - 1; c++)
            if (c < 5 || c > 8) setCell(g.board, 18, c);
        g.current->moveBy(0, 17);                      // hang IIII cua khoi nam o hang 18
        g.linesCleared = 4;                            // con 1 hang nua la len level 2
        g.update();
        CHECK(g.score == 100, "diem tinh theo level 1 (100), khong phai level 2 (200)");
        CHECK(g.linesCleared == 5 && g.level == 2, "tong 5 hang -> level 2");
        CHECK(g.fallDelayMs == 450, "level 2 roi nhanh hon (450ms)");
        CHECK(fake::state().clearSounds == 1, "phat am thanh xoa hang");
        CHECK(g.board.at(18, 1) == ' ', "hang 18 da duoc xoa");
        CHECK(g.current != nullptr && g.current->getY() == 0, "sinh khoi moi o dinh");
    }

    static void testGameOverIgnoresBufferedKeys() {
        std::cout << "TC-GAME-5: phim bam truoc luc thua khong duoc lam mat man hinh Game Over\n";
        fake::reset();
        Game g;
        g.resetGame();
        fake::state().clockMs = 10000;                 // thua o giay thu 10
        fake::pressAt(9990, 'x');                      // nguoi choi dang giu 'x' -> phim con trong bo dem
        fake::pressAt(9995, 'x');
        fake::pressAt(15000, 'k');                     // phim bam sau khi da doc man hinh Game Over
        {
            MuteCout mute;
            g.showGameOver();
        }
        const std::vector<std::pair<long, int>>& log = fake::state().readLog;
        CHECK(!log.empty() && log.back().second == 'k', "man hinh Game Over cho phim bam SAU khi thua ('k'), khong lay 'x' cu");
        CHECK(fake::state().pending.empty(), "phim cu khong con sot lai de tran sang menu");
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

    static void testQuickKeysAreNotDelayed() {
        std::cout << "TC-GAME-7: bam nhanh 4 lan 'a' -> ca 4 phim duoc xu ly ngay, khong doi tung nhip roi\n";
        fake::reset();
        fake::pressAt(0, '1');                         // menu: chon Choi
        for (int i = 0; i < 4; i++) fake::pressAt(0, 'a');
        Game g;
        {
            MuteCout mute;
            g.run();
        }
        int handled = 0;
        long lastTime = 0;
        const std::vector<std::pair<long, int>>& log = fake::state().readLog;
        for (size_t i = 0; i < log.size(); i++)
            if (log[i].second == 'a') { handled++; lastTime = log[i].first; }
        CHECK(handled == 4, "doc du 4 phim 'a'");
        CHECK(lastTime < 100, "phim 'a' thu 4 duoc xu ly trong 100ms (thuc te: " << lastTime << "ms)");
    }

    static void testFallSpeedUnchanged() {
        std::cout << "TC-GAME-8: khong bam phim -> man hinh ve lai dung moi 500ms (toc do roi level 1)\n";
        fake::reset();
        fake::pressAt(0, '1');
        Game g;
        {
            MuteCout mute;
            g.run();
        }
        const std::vector<long>& t = fake::state().screenClears;
        int falls = 0;
        bool onlyFallSteps = true;
        for (size_t i = 1; i < t.size(); i++) {
            long gap = t[i] - t[i - 1];
            if (gap == 500) falls++;
            else if (gap != 0) onlyFallSteps = false;
        }
        CHECK(falls > 10, "khoi roi nhieu nhip truoc khi thua");
        CHECK(onlyFallSteps, "giua 2 lan ve chi cach 0ms hoac dung 500ms");
    }
};

int main() {
    GameTest::testMoveKeys();
    GameTest::testRotateKey();
    GameTest::testRotateRightAfterSpawn();
    GameTest::testSpawnBlockedIsGameOver();
    GameTest::testScoreTable();
    GameTest::testLevelAndSpeed();
    GameTest::testUpdateClearsLineAndScores();
    GameTest::testGameOverIgnoresBufferedKeys();
    GameTest::testFullGameEndsWithGameOver();
    GameTest::testQuickKeysAreNotDelayed();
    GameTest::testFallSpeedUnchanged();

    std::cout << "\nKet qua: " << (checks - failures) << "/" << checks << " kiem tra dat";
    std::cout << (failures == 0 ? "  -> TAT CA DAT\n" : "  -> CO LOI\n");
    return failures == 0 ? 0 : 1;
}
