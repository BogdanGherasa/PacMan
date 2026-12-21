#include "InputController.h"
#include "../Renderers/PacManRenderer.h"

void InputController::reset() {
    currentDirection = PacMan::Direction::None;
    bufferedDirection = PacMan::Direction::None;
    moveClock.restart();
}

void InputController::handleKey(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Key::W || key == sf::Keyboard::Key::Up)
        bufferedDirection = PacMan::Direction::Up;
    else if (key == sf::Keyboard::Key::S || key == sf::Keyboard::Key::Down)
        bufferedDirection = PacMan::Direction::Down;
    else if (key == sf::Keyboard::Key::A || key == sf::Keyboard::Key::Left)
        bufferedDirection = PacMan::Direction::Left;
    else if (key == sf::Keyboard::Key::D || key == sf::Keyboard::Key::Right)
        bufferedDirection = PacMan::Direction::Right;
}

bool InputController::update(PacMan::IGame& game, PacManRenderer& renderer) {
    if (moveClock.getElapsedTime().asSeconds() < MOVE_INTERVAL) {
        return false;
    }
    moveClock.restart();

    if (bufferedDirection != PacMan::Direction::None && game.movePacMan(bufferedDirection)) {
        currentDirection = bufferedDirection;
        bufferedDirection = PacMan::Direction::None;
        renderer.setDirection(currentDirection);
        return true;
    }

    if (currentDirection != PacMan::Direction::None && game.movePacMan(currentDirection)) {
        renderer.setDirection(currentDirection);
        return true;
    }

    return false;
}