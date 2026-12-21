#include "PacMan/Internal/Game.h"

#include <algorithm>

namespace PacMan {

    Game::Game()
        : position{ PACMAN_START_POSITION }, m_direction(Direction::Right), score(0), lives(STARTING_LIVES), powerUpActive(false), state(GameState::Ready){
        ghosts.initialize(*this);
    }

    void Game::start() {
        if (state != GameState::Ready) {
            return;
        }

        state = maze.hasRemainingItems() ? GameState::Running : GameState::Won;
        notifyGameStateChanged();
    }

    void Game::reset() {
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

    void Game::update(float dt) {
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

    void Game::checkGhostCollision() {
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

    const std::vector<Position>& Game::getGhostPositions() const {
        return ghosts.getPositions();
    }

    void Game::loseLife() {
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

    int Game::getLives() const {
        return lives;
    }

    bool Game::isPowerUpActive() const {
        return powerUpActive;
    }

    double Game::getPowerUpRemainingTime() const {
        return powerUpActive ? powerUpRemaining : 0.0;
    }
    
    void Game::activatePowerUp() {
        powerUpActive = true;
        ghostCombo = 0;   // fiecare bulina mare porneste combo-ul de la 200
        powerUpRemaining = POWER_UP_DURATION;
        notifyPowerUpActivated();
    }

    bool Game::movePacMan(Direction direction) {
        if (state != GameState::Running || direction == Direction::None) {
            return false;
        }

        const Position next = nextPosition(position, direction);

        if (!maze.isWalkable(next)) {
            return false;
        }

        m_direction = direction;

        position = next;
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

    Position Game::getPacManPosition() const {
        return position;
    }

    int Game::getScore() const {
        return score;
    }

    Direction Game::getDirection() const {
        return m_direction;
    }

    void Game::addScore(int points) {
        score += points;

        notifyScoreChanged();
    }

    GameState Game::getGameState() const {
        return state;
    }

    int Game::getMazeWidth() const {
        return maze.getWidth();
    }

    int Game::getMazeHeight() const {
        return maze.getHeight();
    }

    CellType Game::getCellType(Position cellPosition) const {
        return maze.getCellType(cellPosition);
    }

    void Game::addObserver(IGameObserver* observer) {
        if (observer != nullptr &&
            std::find(observers.begin(), observers.end(), observer) == observers.end()) {
            observers.push_back(observer);
        }
    }

    void Game::removeObserver(IGameObserver* observer) {
        observers.erase(
            std::remove(observers.begin(), observers.end(), observer),
            observers.end());
    }

    
    void Game::notifyObservers(const std::function<void(IGameObserver&)>& event) const {
        // Copie a listei: un observator se poate dezabona chiar in timpul notificarii.
        const auto currentObservers = observers;
        for (IGameObserver* observer : currentObservers) {
            if (observer != nullptr) {
                event(*observer);
            }
        }
    }

    void Game::notifyPowerUpActivated() {
        notifyObservers([](IGameObserver& o) { o.onPowerUpActivated(POWER_UP_DURATION); });
    }

    void Game::notifyPowerUpDeactivated() {
        notifyObservers([](IGameObserver& o) { o.onPowerUpDeactivated(); });
    }

    void Game::notifyLivesChanged() {
        notifyObservers([this](IGameObserver& o) { o.onLivesChanged(lives); });
    }

    void Game::notifyPositionChanged() {
        notifyObservers([this](IGameObserver& o) { o.onPositionChanged(position); });
    }

    void Game::notifyScoreChanged() {
        notifyObservers([this](IGameObserver& o) { o.onScoreChanged(score); });
    }

    void Game::notifyGameStateChanged() {
        notifyObservers([this](IGameObserver& o) { o.onGameStateChanged(state); });
    }

    std::unique_ptr<IGame> IGame::createGame() {
        return std::make_unique<Game>();
    }

}
