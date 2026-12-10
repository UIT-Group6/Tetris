#include "Game.h"
#include "Platform.h"

#include <cstdlib>
#include <ctime>

Game::Game()
    : running(true), fallDelayMs(START_DELAY_MS), score(0), level(1), linesCleared(0) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

void Game::resetGame() {
    board.reset();
    running = true;
    fallDelayMs = START_DELAY_MS;
    score = 0;
    level = 1;
    linesCleared = 0;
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

void Game::tryRotate() {
    // current co kieu Block*, nhung tro toi IBlock/OBlock/...: goi rotate()
    // se chay dung ham cua lop con (da hinh). OBlock chay ban rong.
    current->rotate();

    // Xoay xong ma dung tuong hoac dung khoi khac thi xoay them 3 lan
    // (tong 4 lan = 360 do) de tro ve hinh cu.
    if (!board.canPlace(*current, 0, 0)) {
        for (int k = 0; k < 3; k++) current->rotate();
    }
}

void Game::handleInput() {
    if (!keyPressed()) return;
    char c = readKey();
    switch (c) {
        case 'a': tryMove(-1, 0); break;
        case 'd': tryMove(1, 0);  break;
        case 'x': tryMove(0, 1);  break;
        case 'w': tryRotate();     break;
        case 'q': running = false; break;
        default: break;
    }
}

void Game::update() {
    if (tryMove(0, 1)) return;

    // Khoi cham day: ghi vao bang, xoa hang day, sinh khoi moi.
    board.place(*current);
    int cleared = board.clearFullLines();
    addScore(cleared);               // tinh diem theo level hien tai
    addLines(cleared);               // roi moi xet len level
    spawnBlock();
}

void Game::addScore(int cleared) {
    // Diem theo so hang xoa cung luc; xoa nhieu hang mot luc duoc thuong.
    static const int LINE_POINTS[] = { 0, 100, 300, 500, 800 };
    if (cleared <= 0) return;
    if (cleared > 4) cleared = 4;    // 1 khoi 4x4 xoa toi da 4 hang
    score += LINE_POINTS[cleared] * level;
}

void Game::addLines(int cleared) {
    if (cleared <= 0) return;
    linesCleared += cleared;
    level = 1 + linesCleared / LINES_PER_LEVEL;

    int delay = START_DELAY_MS - (level - 1) * DELAY_STEP_MS;
    if (delay < MIN_DELAY_MS) delay = MIN_DELAY_MS;
    fallDelayMs = delay;
}

bool Game::showMenu() {
    int selected = 0;
    while (true) {
        renderer.drawMenu(selected);
        int key = readMenuKey();
        if (key == 'w' || key == 'W' || key == 'U') {
            selected = (selected + 2) % 3;
        } else if (key == 's' || key == 'S' || key == 'D') {
            selected = (selected + 1) % 3;
        } else if (key == '1') {
            return true;
        } else if (key == '2') {
            renderer.drawInstructions();
            readMenuKey();
        } else if (key == '3' || key == 'q' || key == 'Q') {
            return false;
        } else if (key == '\r' || key == '\n') {
            if (selected == 0) return true;
            if (selected == 1) {
                renderer.drawInstructions();
                readMenuKey();
            } else {
                return false;
            }
        }
    }
}

void Game::playLoop() {
    resetGame();
    while (running) {
        handleInput();
        if (!running) break;
        update();
        renderer.draw(board, current.get(), score, level);
        if (running) sleepMs(fallDelayMs);
    }
}

void Game::run() {
    while (showMenu()) {
        playLoop();
    }
}
