#include "GameRenderer.h"

void GameRenderer::drawMaze(sf::RenderWindow& window, const PacMan::IGame& game) const
{
    constexpr float cellSize = 50.f;
    const float offsetX = (static_cast<float>(window.getSize().x) - game.getMazeWidth() * cellSize) / 2.f;
    constexpr float offsetY = 100.f;
    for (int y = 0; y < game.getMazeHeight(); ++y)
    {
        for (int x = 0; x < game.getMazeWidth(); ++x)
        {
            const float px = offsetX + x * cellSize;
            const float py = offsetY + y * cellSize;
            const auto cell = game.getCellType({x, y});
            if (cell == PacMan::CellType::Wall)
            {
                sf::RectangleShape wall({cellSize, cellSize});
                wall.setPosition({px, py});
                wall.setFillColor(sf::Color::Blue);
                window.draw(wall);
            }
            else if (cell == PacMan::CellType::Dot || cell == PacMan::CellType::PowerPellet)
            {
                const float radius = cell == PacMan::CellType::Dot ? 4.f : 10.f;
                sf::CircleShape pellet(radius);
                pellet.setFillColor(sf::Color::White);
                pellet.setPosition({px + cellSize / 2.f - radius, py + cellSize / 2.f - radius});
                window.draw(pellet);
            }
        }
    }
}
