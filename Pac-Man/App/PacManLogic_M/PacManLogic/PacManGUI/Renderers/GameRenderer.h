#pragma once
#include <SFML/Graphics.hpp>
#include "PacMan/API/GameAPI.h"

class GameRenderer
{
public:
    void drawMaze(sf::RenderWindow& window, const PacMan::IGame& game) const;
};
