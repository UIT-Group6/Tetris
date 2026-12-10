// Renderer.h - chi lo viec ve man hinh, khong chua luat choi.
#pragma once

#include "Board.h"
#include "Block.h"

class Renderer {
public:
    // Ve bang choi, khoi dang roi (current co the la nullptr) va diem.
    void draw(const Board& board, const Block* current, int score) const;

    // TODO (TV5 - Thao): menu, ve o vuong, mau sac, hien level/khoi ke tiep.
};
