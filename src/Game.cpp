#include "Game.h"
#include "Platform.h"

#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iostream>

Game::Game()
    : running(true),
      gameOver(false),
      fallDelayMs(START_DELAY_MS),
      score(0),
      level(1),
      linesCleared(0) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

void Game::resetGame() {
    board.reset();
    running = true;
    gameOver = false; // Dat lai trang thai chua thua khi bat dau van moi
    fallDelayMs = START_DELAY_MS;
    score = 0;
    level = 1;
    linesCleared = 0;
    spawnBlock();
}

void Game::spawnBlock() {
    current = Block::createRandom();

    // Kiem tra va cham ngay khi khoi moi vua sinh ra.
    // Neu khong the dat khoi tai vi tri mac dinh -> Tran bang -> Game Over.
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

void Game::tryRotate() {
    current->rotate();
    if (board.canPlace(*current, 0, 0)) return;

    // Khoi vua sinh (y = 0): xoay xong hang dau cua luoi 4x4 cham tuong tren,
    // nen ha khoi xuong 1 o neu cho do trong. Cac vi tri khac khong doi.
    if (current->getY() == 0 && board.canPlace(*current, 0, 1)) {
        current->moveBy(0, 1);
        return;
    }

    for (int k = 0; k < 3; k++) current->rotate();   // van vuong: tra ve nhu cu
}

void Game::handleInput() {
    if (!keyPressed()) return;
    // Nhan ca chu hoa (bat Caps Lock) giong nhu menu dang nhan W/S.
    char c = static_cast<char>(std::tolower(static_cast<unsigned char>(readKey())));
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
    if (cleared > 0) {
        playClearSound(cleared);
    }
    addScore(cleared);               // tinh diem theo level hien tai
    addLines(cleared);               // roi moi xet len level
    spawnBlock();
}

void Game::addScore(int cleared) {
    static const int LINE_POINTS[] = { 0, 100, 300, 500, 800 };
    if (cleared <= 0) return;
    if (cleared > 4) cleared = 4;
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
        update();
        renderer.draw(board, current.get(), score, level);

        // Cho du fallDelayMs toi lan roi tiep theo, nhung chia thanh cac lat INPUT_POLL_MS
        // va doc phim trong moi lat: bam nhanh nhieu phim khong bi doi tung nhip roi.
        for (int waited = 0; running && waited < fallDelayMs; waited += INPUT_POLL_MS) {
            if (keyPressed()) {
                handleInput();
                renderer.draw(board, current.get(), score, level);
            }
            sleepMs(INPUT_POLL_MS);
        }
    }

    // Hien thi man hinh ket thuc ngay sau khi thua truoc khi quay lai Menu
    if (gameOver) showGameOver();
}

void Game::showGameOver() {
    playGameOverSound();
    renderer.draw(board, current.get(), score, level);

    std::cout << "\n===============================\n";
    std::cout << "          GAME OVER!           \n";
    std::cout << "   Bang da day, khong the tiep tuc.\n";
    std::cout << "===============================\n";
    std::cout << "Nhan phim bat ky de quay lai Menu...";
    std::cout.flush();

    // Nguoi choi thuong dang bam/giu phim luc thua: cho mot chut roi bo cac phim cu,
    // neu khong readKey() doc ngay phim cu va man hinh Game Over bien mat.
    sleepMs(GAME_OVER_PAUSE_MS);
    flushInput();
    readKey();
}

void Game::run() {
    while (showMenu()) {
        playLoop();
    }
}