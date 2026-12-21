
#pragma once
#include <SFML/Graphics.hpp>
#include "PacMan/API/GameAPI.h"

class HudRenderer
{
private:
    sf::Text score_;
    sf::Text controls_;
    sf::Text win_;
    sf::Text lost_;

    void drawLives(sf::RenderWindow& w, int lives);

public:
    explicit HudRenderer(const sf::Font&);

    void draw(sf::RenderWindow& w, int score,
        bool won, bool lost, int lives = PacMan::STARTING_LIVES);
};
