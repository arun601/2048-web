#include "Game.h"

Game::Game(int size) : board(size) {}

void Game::reset()
{
    board.reset();
}

bool Game::stepMove(Direction dir)
{
    bool changed = board.move(dir);
    if (changed)
    {
        board.spawnRandomTile();
    }
    return changed;
}
