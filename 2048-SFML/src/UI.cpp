#include "UI.h"
#include <sstream>
#include <iomanip>

UI::UI(int winWidth, int winHeight) : width(winWidth), height(winHeight)
{
    // load a font shipped with your system or bundle one in assets/
    if (!font.loadFromFile("../assets/Roboto-Regular.ttf"))
    {
        // fallback simple font: use default if not found (SFML requires a font; for production include font)
    }
}

void UI::drawBoard(sf::RenderWindow &window, const Board &board)
{
    window.clear(sf::Color(250, 248, 239));
    int n = board.size();
    int gridSize = std::min(width - 40, height - 200);
    int tileSize = gridSize / n;
    int startX = (width - gridSize) / 2;
    int startY = 120;

    // draw title and score
    sf::Text title("2048 - C++", font, 36);
    title.setPosition(20, 10);
    window.draw(title);

    std::ostringstream ss;
    ss << "Score: " << board.getScore();
    sf::Text scoreTxt(ss.str(), font, 20);
    scoreTxt.setPosition(20, 60);
    window.draw(scoreTxt);

    // draw grid background
    sf::RectangleShape bg(sf::Vector2f(gridSize, gridSize));
    bg.setPosition(startX, startY);
    bg.setFillColor(sf::Color(187, 173, 160));
    window.draw(bg);

    // render tiles
    const auto &g = board.getGrid();
    for (int r = 0; r < n; ++r)
    {
        for (int c = 0; c < n; ++c)
        {
            int val = g[r * n + c];
            sf::RectangleShape tile(sf::Vector2f(tileSize - 10, tileSize - 10));
            tile.setPosition(startX + c * tileSize + 5, startY + r * tileSize + 5);

            // color by value (simple mapping)
            if (val == 0)
                tile.setFillColor(sf::Color(205, 193, 180));
            else if (val == 2)
                tile.setFillColor(sf::Color(238, 228, 218));
            else if (val == 4)
                tile.setFillColor(sf::Color(237, 224, 200));
            else
                tile.setFillColor(sf::Color(242, 177, 121));

            window.draw(tile);

            if (val != 0)
            {
                sf::Text txt(std::to_string(val), font, 24);
                // center text
                sf::FloatRect bounds = txt.getLocalBounds();
                txt.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
                txt.setPosition(tile.getPosition().x + (tileSize - 10) / 2.0f, tile.getPosition().y + (tileSize - 10) / 2.0f - 4);
                txt.setFillColor(sf::Color::Black);
                window.draw(txt);
            }
        }
    }
}

void UI::run(Board &board)
{
    sf::RenderWindow window(sf::VideoMode(width, height), "2048 C++");
    window.setFramerateLimit(60);

    while (window.isOpen())
    {
        sf::Event event;
        bool moved = false;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Escape)
                    window.close();
                if (event.key.code == sf::Keyboard::R)
                {
                    board.reset();
                }
                if (event.key.code == sf::Keyboard::Left)
                {
                    moved = board.move(Direction::LEFT);
                }
                else if (event.key.code == sf::Keyboard::Right)
                {
                    moved = board.move(Direction::RIGHT);
                }
                else if (event.key.code == sf::Keyboard::Up)
                {
                    moved = board.move(Direction::UP);
                }
                else if (event.key.code == sf::Keyboard::Down)
                {
                    moved = board.move(Direction::DOWN);
                }
                if (moved)
                {
                    board.spawnRandomTile();
                }
            }
        }

        // draw
        drawBoard(window, board);

        // check win/lose
        if (board.isWin())
        {
            sf::Text msg("You reached 2048! Press R to restart", font, 20);
            msg.setPosition(20, height - 60);
            window.draw(msg);
        }
        else if (!board.canMove())
        {
            sf::Text msg("Game Over! Press R to restart", font, 20);
            msg.setPosition(20, height - 60);
            window.draw(msg);
        }

        window.display();
    }
}
