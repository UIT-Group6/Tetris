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
    void spawnBlock();
    void handleInput();
    void update();                   // khoi roi 1 o, xu ly khi cham day
    bool tryMove(int dx, int dy);

    Board board;
    Renderer renderer;
    std::unique_ptr<Block> current;

    bool running;
    bool gameOver;                   // true khi khoi moi khong con cho dat
    int  fallDelayMs;                // thoi gian giua 2 lan roi

    // TODO (TV4 - Tin): diem, level, tang toc do (feature/score-level).
    int score;
    int level;
};
