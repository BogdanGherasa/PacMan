#pragma once
#include <SFML/Graphics.hpp>
#include "PacMan/API/GameAPI.h"

class PacManRenderer
{
    sf::Clock clock_;
    PacMan::Direction facing_ = PacMan::Direction::Right;
public:
    void setDirection(PacMan::Direction direction);
    void draw(sf::RenderWindow& window, PacMan::Position position, int mazeWidth) const;
};
