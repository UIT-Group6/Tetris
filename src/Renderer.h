// Renderer.h - chi lo viec ve man hinh, khong chua luat choi.
#pragma once

#include "Board.h"
#include "Block.h"

class Renderer {
public:
    // Ve bang choi, khoi dang roi (current co the la nullptr), diem va level.
    void draw(const Board& board, const Block* current, int score, int level) const;

    // TODO (TV5 - Thao): menu, ve o vuong, mau sac, hien khoi ke tiep.
};
