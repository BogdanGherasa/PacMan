#include "GameRenderer.h"
#include "Layout.h"

void GameRenderer::drawMaze(sf::RenderWindow& window, const PacMan::IGame& game) const
{
    constexpr float cellSize = Layout::CELL_SIZE;
    for (int y = 0; y < game.getMazeHeight(); ++y)
    {
        for (int x = 0; x < game.getMazeWidth(); ++x)
        {
            const sf::Vector2f topLeft = Layout::cellTopLeft(window, { x, y }, game.getMazeWidth());
            const auto cell = game.getCellType({x, y});
            if (cell == PacMan::CellType::Wall)
            {
                sf::RectangleShape wall({cellSize, cellSize});
                wall.setPosition(topLeft);
                wall.setFillColor(sf::Color::Blue);
                window.draw(wall);
            }
            else if (cell == PacMan::CellType::Dot || cell == PacMan::CellType::PowerPellet)
            {
                const float radius = cell == PacMan::CellType::Dot ? 4.f : 10.f;
                sf::CircleShape pellet(radius);
                pellet.setFillColor(sf::Color::White);
                pellet.setPosition({ topLeft.x + cellSize / 2.f - radius, topLeft.y + cellSize / 2.f - radius });
                window.draw(pellet);
            }
        }
    }
}
