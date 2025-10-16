#pragma once
#include <vector>
#include <random>
#include <optional>

enum class Direction
{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Board
{
public:
    Board(int size = 4);
    void reset();
    bool spawnRandomTile(); // returns false if no empty cell
    bool canMove() const;
    bool move(Direction dir); // returns true if board changed
    int getScore() const { return score; }
    const std::vector<int> &getGrid() const { return grid; }
    int size() const { return n; }
    bool isWin(int target = 2048) const;

private:
    int n;
    std::vector<int> grid; // row-major n*n
    int score;
    std::mt19937 rng;

    int index(int r, int c) const { return r * n + c; }
    std::vector<int> row(int r) const;
    void setRow(int r, const std::vector<int> &vals);
    bool moveLeft();
    void rotateClockwise(); // rotate board 90 degrees clockwise
    void rotateCounterClockwise();
    bool hasEmpty() const;
    bool sameGrid(const std::vector<int> &other) const { return grid == other; }
};
