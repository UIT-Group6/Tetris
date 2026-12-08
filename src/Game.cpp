#include "Game.h"
#include "Platform.h"

#include <cstdlib>
#include <ctime>

Game::Game() : running(true), fallDelayMs(500), score(0), level(1) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    spawnBlock();
}

void Game::spawnBlock() {
    current = Block::createRandom();
    // TODO (TV4 - Tin, feature/game-over): neu !board.canPlace(*current, 0, 0)
    // thi ket thuc game (running = false) va hien thong bao.
}

bool Game::tryMove(int dx, int dy) {
    if (!board.canPlace(*current, dx, dy)) return false;
    current->moveBy(dx, dy);
    return true;
}

void Game::handleInput() {
    if (!keyPressed()) return;
    char c = readKey();
    switch (c) {
        case 'a': tryMove(-1, 0); break;
        case 'd': tryMove(1, 0);  break;
        case 'x': tryMove(0, 1);  break;
        case 'q': running = false; break;
        // TODO (TV4 - Tin): them phim xoay khoi, goi current->rotate().
        default: break;
    }
}

void Game::update() {
    if (tryMove(0, 1)) return;

    // Khoi cham day: ghi vao bang, xoa hang day, sinh khoi moi.
    board.place(*current);
    int cleared = board.clearFullLines();
    (void)cleared;                   // TODO (TV4 - Tin): cong diem, len level theo 'cleared'.
    spawnBlock();
}

void Game::run() {
    while (running) {
        handleInput();
        update();
        renderer.draw(board, current.get());
        sleepMs(fallDelayMs);
    }
}
