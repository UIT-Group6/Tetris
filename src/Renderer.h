// Renderer.h - chi lo viec ve man hinh, khong chua luat choi.
#pragma once

#include "Board.h"
#include "Block.h"

class Renderer {
public:
    // Ve bang choi, khoi dang roi (current co the la nullptr), diem va level.
    void draw(const Board& board, const Block* current, int score, int level) const;

    // Ve man hinh menu chinh voi muc dang chon (0: Choi, 1: Huong dan, 2: Thoat).
    void drawMenu(int selected) const;

    // Ve man hinh huong dan cac phim dieu khien.
    void drawInstructions() const;
};
