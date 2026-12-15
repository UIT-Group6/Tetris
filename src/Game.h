// Game.h - dieu phoi tro choi: vong lap, nhan phim, cho khoi roi, goi Board/Renderer.
#pragma once

#include <memory>

#include "Block.h"
#include "Board.h"
#include "Renderer.h"

class Game {
public:
    Game();
    void run();                      // vong lap chinh, ket thuc khi nhan 'q'

private:
    friend struct GameTest;          // cho tests/test_game.cpp kiem tra trang thai ben trong

    bool showMenu();                 // tra ve true neu chon Choi, false neu chon Thoat
    void resetGame();                // khoi tao lai trang thai cho van choi moi
    void playLoop();                 // vong lap choi game
    void showGameOver();             // man hinh thua, cho nguoi choi bam phim de ve menu
    void spawnBlock();
    void handleInput();
    void update();                   // khoi roi 1 o, xu ly khi cham day
    bool tryMove(int dx, int dy);
    void tryRotate();                // xoay khoi, neu bi vuong thi tra ve nhu cu

    // Cong diem khi xoa 'cleared' hang cung luc:
    // 1/2/3/4 hang = 100/300/500/800 diem, nhan voi level.
    void addScore(int cleared);

    // Cong so hang da xoa; moi LINES_PER_LEVEL hang len 1 level,
    // moi level roi nhanh hon (giam fallDelayMs).
    void addLines(int cleared);

    static const int LINES_PER_LEVEL = 5;    // so hang can xoa de len 1 level
    static const int START_DELAY_MS  = 500;  // toc do roi o level 1
    static const int DELAY_STEP_MS   = 50;   // moi level nhanh them
    static const int MIN_DELAY_MS    = 100;  // nhanh nhat
    static const int GAME_OVER_PAUSE_MS = 500; // cho truoc khi nhan phim o man hinh Game Over
    static const int INPUT_POLL_MS   = 10;   // khoang doc phim trong luc cho khoi roi

    Board board;
    Renderer renderer;
    std::unique_ptr<Block> current;

    bool running;
    bool gameOver;                   // true khi khoi moi khong con cho dat
    int  fallDelayMs;                // thoi gian giua 2 lan roi

    int score;
    int level;
    int linesCleared;                // tong so hang da xoa tu dau game
};
