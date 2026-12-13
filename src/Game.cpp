#include "Game.h"
#include "Platform.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

Game::Game()
    : running(true),
      gameOver(false), // [TV2 - feature/game-over] Khoi tao trang thai chua thua
      fallDelayMs(500),
      score(0),
      level(1) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    spawnBlock();
}

void Game::spawnBlock() {
    current = Block::createRandom();

    // [TV2 - feature/game-over] Kiem tra va cham ngay khi khoi moi vua sinh ra.
    // Neu khong the dat khoi tai vi tri mac dinh (x=5, y=0) -> Tran bang -> Game Over.
    if (!board.canPlace(*current, 0, 0)) {
        gameOver = true;
        running = false;
    }
}

bool Game::tryMove(int dx, int dy) {
    if (current != nullptr && board.canPlace(*current, dx, dy)) {
        current->moveBy(dx, dy);
        return true;
    }
    return false;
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
    if (gameOver) {
        // Ve lai bang lan cuoi de nguoi choi thay khoi bi ket o dinh
        renderer.draw(board, current.get());

        std::cout << "\n===============================\n";
        std::cout << "          GAME OVER!           \n";
        std::cout << "   Bang da day, khong the tiep tuc.\n";
        std::cout << "===============================\n";
        std::cout << "Nhan phim bat ky de thoat...";
        readKey();
    }
}
