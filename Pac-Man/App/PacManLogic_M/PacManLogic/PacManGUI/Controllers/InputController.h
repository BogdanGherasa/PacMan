#pragma once
#include <SFML/Window/Keyboard.hpp>
#include <SFML/System/Clock.hpp>
#include "PacMan/API/GameAPI.h"
class PacManRenderer;

class InputController
{
private:
    PacMan::Direction currentDirection = PacMan::Direction::None;
    PacMan::Direction bufferedDirection = PacMan::Direction::None;
    sf::Clock moveClock;
    static constexpr float MOVE_INTERVAL = 0.4f;
public:
    void reset();
    //void handleKey(sf::Keyboard::Key key, PacMan::IGame& game, PacManRenderer& renderer) const;
    void handleKey(sf::Keyboard::Key key);
    bool update(PacMan::IGame& game, PacManRenderer& renderer);
};
