
#pragma once
#include <SFML/Graphics.hpp>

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
        bool won, bool lost, int lives = 3);
};
