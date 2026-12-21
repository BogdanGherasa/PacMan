#pragma once
#include <SFML/Graphics.hpp>
#include "PacMan/API/GameAPI.h"

class GhostRenderer
{
public:
    void drawGhost(sf::RenderWindow& window, PacMan::Position position, int mazeWidth, sf::Color color);
};
