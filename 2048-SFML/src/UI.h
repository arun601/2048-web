#pragma once
#include "Board.h"
#include <SFML/Graphics.hpp>
#include <string>

class UI
{
public:
    UI(int winWidth = 500, int winHeight = 650);
    void run(Board &board);

private:
    void drawBoard(sf::RenderWindow &window, const Board &board);
    sf::Font font;
    int width, height;
};
