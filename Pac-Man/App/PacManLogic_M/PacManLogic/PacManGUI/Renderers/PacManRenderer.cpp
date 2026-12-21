#include "PacManRenderer.h"
#include <cmath>

void PacManRenderer::setDirection(PacMan::Direction direction)
{
    if (direction != PacMan::Direction::None) facing_ = direction;
}

void PacManRenderer::draw(sf::RenderWindow& window, PacMan::Position position, int mazeWidth) const
{
    constexpr float cellSize = 50.f;
    constexpr float radius = 20.f;
    const float offsetX = (static_cast<float>(window.getSize().x) - mazeWidth * cellSize) / 2.f;
    const float x = offsetX + position.x * cellSize + 5.f;
    const float y = 100.f + position.y * cellSize + 5.f;
    sf::CircleShape body(radius, 60);
    body.setFillColor(sf::Color::Yellow);
    body.setPosition({x, y});
    const float amount = (std::sin(clock_.getElapsedTime().asSeconds() * 8.f) + 1.f) / 2.f;
    const float opening = 2.f + amount * 13.f;
    sf::ConvexShape mouth;
    mouth.setPointCount(3);
    mouth.setPoint(0, {radius, radius});
    mouth.setPoint(1, {2.f * radius, radius - opening});
    mouth.setPoint(2, {2.f * radius, radius + opening});
    mouth.setFillColor(sf::Color::Black);
    mouth.setOrigin({radius, radius});
    float angle = 0.f;
    if (facing_ == PacMan::Direction::Up) angle = -90.f;
    else if (facing_ == PacMan::Direction::Down) angle = 90.f;
    else if (facing_ == PacMan::Direction::Left) angle = 180.f;
    mouth.setRotation(sf::degrees(angle));
    mouth.setPosition({x + radius, y + radius});
    window.draw(body);
    window.draw(mouth);
}
