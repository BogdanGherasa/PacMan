#include "GhostRenderer.h"
#include "Layout.h"

void GhostRenderer::drawGhost(sf::RenderWindow& window, PacMan::Position position, int mazeWidth, sf::Color color)
{
    const sf::Vector2f topLeft = Layout::cellTopLeft(window, position, mazeWidth);
    const float x = topLeft.x + Layout::SPRITE_PADDING;
    const float y = topLeft.y + Layout::SPRITE_PADDING;

    // Deseneaza un cerc pozitionat fata de coltul fantomei.
    auto drawCircle = [&](float radius, float dx, float dy, sf::Color fill)
    {
        sf::CircleShape circle(radius, 40);
        circle.setPosition({ x + dx, y + dy });
        circle.setFillColor(fill);
        window.draw(circle);
    };

    // Marginea de jos a fantomei: 3 cercuri mici
    for (int i = 0; i < 3; ++i)
    {
        drawCircle(7.f, i * 13.f, 31.f, color);
    }

    // Capul si corpul
    drawCircle(20.f, 0.f, 0.f, color);
    sf::RectangleShape body({ 40.f, 22.f });
    body.setPosition({ x, y + 18.f });
    body.setFillColor(color);
    window.draw(body);

    // Ochii: albul si pupila
    drawCircle(7.f, 7.f, 12.f, sf::Color::White);
    drawCircle(7.f, 23.f, 12.f, sf::Color::White);
    drawCircle(3.f, 12.f, 17.f, sf::Color::Blue);
    drawCircle(3.f, 28.f, 17.f, sf::Color::Blue);
}
