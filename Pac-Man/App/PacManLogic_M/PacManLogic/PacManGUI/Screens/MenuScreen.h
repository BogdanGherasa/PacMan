#pragma once
#include <SFML/Graphics.hpp>

class MenuScreen
{
public:
    enum class Action { None, Start, Quit };

    MenuScreen(const sf::Font& font, float width);

    Action click(sf::Vector2f point) const;
    void draw(sf::RenderWindow& window);

private:
    sf::Text title;
    sf::Text startText;
    sf::Text quitText;

    sf::RectangleShape startButton;
    sf::RectangleShape quitButton;

    sf::CircleShape pacman;
    sf::ConvexShape mouth;
    sf::Clock clock;
};
