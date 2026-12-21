#pragma once
#include <SFML/Graphics.hpp>
#include "PacMan/API/GameAPI.h"
class GhostRenderer { public: void drawGhost(sf::RenderWindow&,PacMan::Position,int,sf::Color); };
