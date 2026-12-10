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

    // Cong diem khi xoa 'cleared' hang cung luc:
    // 1/2/3/4 hang = 100/300/500/800 diem, nhan voi level.
    void addScore(int cleared);

    Board board;
    Renderer renderer;
    std::unique_ptr<Block> current;

    bool running;
    int  fallDelayMs;                // thoi gian giua 2 lan roi

    int score;
    // TODO (TV4 - Tin): tang level va toc do theo so hang da xoa.
    int level;
};
