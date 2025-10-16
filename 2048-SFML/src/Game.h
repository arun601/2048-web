#pragma once
#include "Board.h" // ✅ Needed so Board & Direction are known

class Game
{
public:
    Game(int size = 4);
    void reset();
    bool stepMove(Direction dir);       // now compiler knows what Direction is
    Board &getBoard() { return board; } // non-const
private:
    Board board; // and what Board is
};
