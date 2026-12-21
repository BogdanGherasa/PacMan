#include "PacMan/Internal/PacMan.h"

#include <algorithm>

namespace PacMan {

    PacMan::PacMan()
        : position{ 1, 1 }, startingPosition{ 1, 1 }, m_direction(Direction::Right), score(0), lives(3), powerUpActive(false), state(GameState::Ready){
        ghosts.initialize(*this);
    }

    void PacMan::start() {
        if (state != GameState::Ready) {
            return;
        }

        state = maze.hasRemainingItems() ? GameState::Running : GameState::Won;
        notifyGameStateChanged();
    }

    void PacMan::reset() {
        maze = Maze();
        position = startingPosition;
        m_direction = Direction::Right;
        score = 0;
        state = GameState::Ready;
        lives = 3;
        powerUpActive = false;
        ghostCombo = 0;

        ghosts.reset();

        notifyLivesChanged();
        notifyPositionChanged();
        notifyScoreChanged();
        notifyGameStateChanged();
    }

    void PacMan::update(float dt) {
        if (getPowerUpRemainingTime() <= 0.0f && powerUpActive) {
            powerUpActive = false;
            powerUpTimer.reset();
            notifyPowerUpDeactivated();
        }
        if (state == GameState::Running) {
            ghosts.update(*this, position, powerUpActive, dt);
            checkGhostCollision();
        }
    }

    void PacMan::checkGhostCollision() {
        if (!ghosts.checkCollision(position)) return;

        if (powerUpActive) {
            ghosts.catchGhost(position);
            int points = 200 * (1 << std::min(ghostCombo, 3));
            ghostCombo++;
            addScore(points);
        }
        else {
            loseLife();
            ghostCombo = 0;
            if (state != GameState::Lost) {
                ghosts.reset();
            }
        }
    }

    const std::vector<Position>& PacMan::getGhostPositions() const {
        return ghosts.getPositions();
    }

    void PacMan::loseLife() {
        if (lives > 1) {
            lives--;
            position = startingPosition;
            m_direction = Direction::Right;

            notifyPositionChanged();
            notifyLivesChanged();
        }
        else if(lives == 1){
            lives = 0;
            state = GameState::Lost;

            notifyLivesChanged();
            notifyGameStateChanged();
        }
    }

    int PacMan::getLives() const {
        return lives;
    }

    bool PacMan::isPowerUpActive() const {
        return powerUpActive;
    }

    double PacMan::getPowerUpRemainingTime() const {
        if (!powerUpActive)
            return 0.0;
        double remaining = POWER_UP_DURATION - powerUpTimer.getElapsedTime().asSeconds();
        return remaining > 0.0 ? remaining : 0.0;
    }
    
    void PacMan::activatePowerUp() {
        powerUpActive = true;
        powerUpTimer.restart();
        notifyPowerUpActivated();
    }

    bool PacMan::movePacMan(Direction direction) {
        if (state != GameState::Running || direction == Direction::None) {
            return false;
        }

        Position nextPosition = position;
        switch (direction) {
        case Direction::Up:    --nextPosition.y; break;
        case Direction::Down:  ++nextPosition.y; break;
        case Direction::Left:  --nextPosition.x; break;
        case Direction::Right: ++nextPosition.x; break;
        case Direction::None:  return false;
        }

        if (!maze.isWalkable(nextPosition)) {
            return false;
        }

        m_direction = direction;

        position = nextPosition;
        const CellType destination = maze.getCellType(position);

        if (destination == CellType::Dot) {
            score += 10;
            maze.collectItem(position);
            notifyScoreChanged();
        }
        else if (destination == CellType::PowerPellet) {
            score += 50;
            maze.collectItem(position);
            activatePowerUp();
            notifyScoreChanged();
        }

        notifyPositionChanged();

        if (!maze.hasRemainingItems()) {
            state = GameState::Won;
            notifyGameStateChanged();
        }

        return true;
    }

    Position PacMan::getPacManPosition() const {
        return position;
    }

    int PacMan::getScore() const {
        return score;
    }

    Direction PacMan::getDirection() const {
        return m_direction;
    }

    void PacMan::addScore(int points) {
        score += points;

        notifyScoreChanged();
    }

    GameState PacMan::getGameState() const {
        return state;
    }

    int PacMan::getMazeWidth() const {
        return maze.getWidth();
    }

    int PacMan::getMazeHeight() const {
        return maze.getHeight();
    }

    CellType PacMan::getCellType(Position cellPosition) const {
        return maze.getCellType(cellPosition);
    }

    void PacMan::addObserver(IGameObserver* observer) {
        if (observer != nullptr &&
            std::find(observers.begin(), observers.end(), observer) == observers.end()) {
            observers.push_back(observer);
        }
    }

    void PacMan::removeObserver(IGameObserver* observer) {
        observers.erase(
            std::remove(observers.begin(), observers.end(), observer),
            observers.end());
    }

    
    void PacMan::notifyPowerUpActivated() {
        const auto currentObservers = observers;
        for (IGameObserver* observer : currentObservers) {
            if (observer != nullptr) {
                observer->onPowerUpActivated(POWER_UP_DURATION);
            }
        }
    }

    void PacMan::notifyPowerUpDeactivated() {
        const auto currentObservers = observers;
        for (IGameObserver* observer : currentObservers) {
            if (observer != nullptr) {
                observer->onPowerUpDeactivated();
            }
        }
    }

    void PacMan::notifyLivesChanged() {
        const auto currentObservers = observers;
        for (IGameObserver* observer : currentObservers) {
            if (observer != nullptr) {
                observer->onLivesChanged(lives);
            }
        }
    }

    void PacMan::notifyPositionChanged() {
        const auto currentObservers = observers;
        for (IGameObserver* observer : currentObservers) {
            if (observer != nullptr) {
                observer->onPositionChanged(position);
            }
        }
    }

    void PacMan::notifyScoreChanged() {
        const auto currentObservers = observers;
        for (IGameObserver* observer : currentObservers) {
            if (observer != nullptr) {
                observer->onScoreChanged(score);
            }
        }
    }

    void PacMan::notifyGameStateChanged() {
        const auto currentObservers = observers;
        for (IGameObserver* observer : currentObservers) {
            if (observer != nullptr) {
                observer->onGameStateChanged(state);
            }
        }
    }

    std::unique_ptr<IGame> IGame::createGame() {
        return std::make_unique<PacMan>();
    }

}
