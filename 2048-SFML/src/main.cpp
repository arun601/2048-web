#include "UI.h"
#include "Game.h"
#include <iostream>

int main()
{
    int boardSize = 4;
    Game game(boardSize);
    UI ui(520, 680);
    ui.run(game.getBoard());
    return 0;
}
