#pragma once
#include <SFML/Graphics.hpp>
class MenuScreen {
    sf::Text title,startText,quitText;
    sf::RectangleShape startButton,quitButton;
    sf::CircleShape pacman;
    sf::ConvexShape mouth;
    sf::Clock clock;
public:
    enum class Action { None, Start, Quit };
    MenuScreen(const sf::Font&,float width);
    Action click(sf::Vector2f) const;
    void draw(sf::RenderWindow&);
};
