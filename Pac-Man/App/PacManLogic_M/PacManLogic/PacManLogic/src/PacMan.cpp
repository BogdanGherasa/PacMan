#include "PacMan/Internal/PacMan.h"

#include <algorithm>

namespace PacMan {

    PacMan::PacMan()
        : position{ PACMAN_START_POSITION }, m_direction(Direction::Right), score(0), lives(STARTING_LIVES), powerUpActive(false), state(GameState::Ready){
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
        const bool hadPowerUp = powerUpActive;

        maze = Maze();
        position = PACMAN_START_POSITION;
        m_direction = Direction::Right;
        score = 0;
        state = GameState::Ready;
        lives = STARTING_LIVES;
        powerUpActive = false;
        powerUpRemaining = 0.0;
        ghostCombo = 0;

        ghosts.reset();

        if (hadPowerUp) {
            notifyPowerUpDeactivated();
        }
        notifyLivesChanged();
        notifyPositionChanged();
        notifyScoreChanged();
        notifyGameStateChanged();
    }

    void PacMan::update(float dt) {
        if (powerUpActive) {
            powerUpRemaining -= dt;
            if (powerUpRemaining <= 0.0) {
                powerUpActive = false;
                powerUpRemaining = 0.0;
                notifyPowerUpDeactivated();
            }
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
            int points = GHOST_BASE_POINTS * (1 << std::min(ghostCombo, MAX_GHOST_COMBO));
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
            position = PACMAN_START_POSITION;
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
        return powerUpActive ? powerUpRemaining : 0.0;
    }
    
    void PacMan::activatePowerUp() {
        powerUpActive = true;
        powerUpRemaining = POWER_UP_DURATION;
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
            score += DOT_POINTS;
            maze.collectItem(position);
            notifyScoreChanged();
        }
        else if (destination == CellType::PowerPellet) {
            score += POWER_PELLET_POINTS;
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

    
    void PacMan::notifyObservers(const std::function<void(IGameObserver&)>& event) const {
        // Copie a listei: un observator se poate dezabona chiar in timpul notificarii.
        const auto currentObservers = observers;
        for (IGameObserver* observer : currentObservers) {
            if (observer != nullptr) {
                event(*observer);
            }
        }
    }

    void PacMan::notifyPowerUpActivated() {
        notifyObservers([](IGameObserver& o) { o.onPowerUpActivated(POWER_UP_DURATION); });
    }

    void PacMan::notifyPowerUpDeactivated() {
        notifyObservers([](IGameObserver& o) { o.onPowerUpDeactivated(); });
    }

    void PacMan::notifyLivesChanged() {
        notifyObservers([this](IGameObserver& o) { o.onLivesChanged(lives); });
    }

    void PacMan::notifyPositionChanged() {
        notifyObservers([this](IGameObserver& o) { o.onPositionChanged(position); });
    }

    void PacMan::notifyScoreChanged() {
        notifyObservers([this](IGameObserver& o) { o.onScoreChanged(score); });
    }

    void PacMan::notifyGameStateChanged() {
        notifyObservers([this](IGameObserver& o) { o.onGameStateChanged(state); });
    }

    std::unique_ptr<IGame> IGame::createGame() {
        return std::make_unique<PacMan>();
    }

}
