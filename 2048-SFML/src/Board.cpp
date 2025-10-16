#include "Board.h"
#include <algorithm>
#include <chrono>
#include <numeric>
#include <stdexcept>

Board::Board(int size) : n(size), grid(n * n, 0), score(0)
{
    std::random_device rd;
    rng.seed(rd());
    reset();
}

void Board::reset()
{
    std::fill(grid.begin(), grid.end(), 0);
    score = 0;
    // spawn two initial tiles
    spawnRandomTile();
    spawnRandomTile();
}

bool Board::hasEmpty() const
{
    return std::any_of(grid.begin(), grid.end(), [](int v)
                       { return v == 0; });
}

bool Board::spawnRandomTile()
{
    std::vector<int> empties;
    for (int i = 0; i < (int)grid.size(); ++i)
        if (grid[i] == 0)
            empties.push_back(i);
    if (empties.empty())
        return false;
    std::uniform_int_distribution<int> distIndex(0, (int)empties.size() - 1);
    int idx = empties[distIndex(rng)];
    // 90% 2, 10% 4
    std::uniform_int_distribution<int> coin(1, 10);
    grid[idx] = (coin(rng) <= 9) ? 2 : 4;
    return true;
}

std::vector<int> Board::row(int r) const
{
    std::vector<int> out(n);
    for (int c = 0; c < n; ++c)
        out[c] = grid[index(r, c)];
    return out;
}

void Board::setRow(int r, const std::vector<int> &vals)
{
    for (int c = 0; c < n; ++c)
        grid[index(r, c)] = vals[c];
}

void Board::rotateClockwise()
{
    std::vector<int> tmp(n * n);
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c)
            tmp[c * n + (n - 1 - r)] = grid[index(r, c)];
    grid.swap(tmp);
}

void Board::rotateCounterClockwise()
{
    std::vector<int> tmp(n * n);
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c)
            tmp[(n - 1 - c) * n + r] = grid[index(r, c)];
    grid.swap(tmp);
}

bool Board::moveLeft()
{
    bool changed = false;
    for (int r = 0; r < n; ++r)
    {
        std::vector<int> line = row(r);
        // compress (remove zeros)
        std::vector<int> compressed;
        for (int v : line)
            if (v != 0)
                compressed.push_back(v);
        // merge
        std::vector<int> merged;
        merged.reserve(n);
        int i = 0;
        while (i < (int)compressed.size())
        {
            if (i + 1 < (int)compressed.size() && compressed[i] == compressed[i + 1])
            {
                int val = compressed[i] + compressed[i + 1];
                merged.push_back(val);
                score += val;
                i += 2;
            }
            else
            {
                merged.push_back(compressed[i]);
                i += 1;
            }
        }
        // pad with zeros
        while ((int)merged.size() < n)
            merged.push_back(0);
        if (merged != line)
        {
            setRow(r, merged);
            changed = true;
        }
    }
    return changed;
}

bool Board::move(Direction dir)
{
    // To simplify, rotate board so that 'dir' becomes LEFT, apply moveLeft, rotate back.
    // LEFT = no rotate, UP = rotate clockwise, RIGHT = rotate 180, DOWN = rotate counterclockwise
    auto before = grid;
    if (dir == Direction::UP)
    {
        rotateClockwise();
    }
    else if (dir == Direction::RIGHT)
    {
        rotateClockwise();
        rotateClockwise();
    }
    else if (dir == Direction::DOWN)
    {
        rotateCounterClockwise();
    }
    bool moved = moveLeft();
    // rotate back
    if (dir == Direction::UP)
    {
        rotateCounterClockwise();
    }
    else if (dir == Direction::RIGHT)
    {
        rotateClockwise();
        rotateClockwise();
    }
    else if (dir == Direction::DOWN)
    {
        rotateClockwise();
    }
    return moved;
}

bool Board::canMove() const
{
    if (hasEmpty())
        return true;
    // check adjacent equals horizontally or vertically
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c)
        {
            int v = grid[index(r, c)];
            if (c + 1 < n && grid[index(r, c + 1)] == v)
                return true;
            if (r + 1 < n && grid[index(r + 1, c)] == v)
                return true;
        }
    return false;
}

bool Board::isWin(int target) const
{
    return std::any_of(grid.begin(), grid.end(), [&](int v)
                       { return v >= target; });
}
