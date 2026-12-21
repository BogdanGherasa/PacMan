#pragma once

#include <functional>
#include <vector>

#include "PacMan/API/GameAPI.h"
#include "PacMan/Internal/Maze.h"
#include "PacMan/Internal/GhostController.h"

namespace PacMan {

    // Implementarea interna a API-ului IGame.
    class PacMan final : public IGame {
    private:
        Maze maze;

        Position position;
        Direction m_direction;

        GhostController ghosts;
        int ghostCombo = 0;
        void checkGhostCollision();

        int score;
        int lives;
        bool powerUpActive;
        static constexpr double POWER_UP_DURATION = 8.0;
        static constexpr int DOT_POINTS = 10;
        static constexpr int POWER_PELLET_POINTS = 50;
        static constexpr int GHOST_BASE_POINTS = 200;  // 200, 400, 800, 1600
        static constexpr int MAX_GHOST_COMBO = 3;      // de cate ori se poate dubla
        double powerUpRemaining = 0.0;   // secunde ramase, scazute in update(dt)

        GameState state;
        std::vector<IGameObserver*> observers;

        // Trimite un eveniment tuturor observatorilor (o singura bucla pentru toate notificarile).
        void notifyObservers(const std::function<void(IGameObserver&)>& event) const;

        void notifyPowerUpActivated();
        void notifyPowerUpDeactivated();
        void notifyLivesChanged();
        void notifyPositionChanged();
        void notifyScoreChanged();
        void notifyGameStateChanged();

    public:
        PacMan();

        void start() override;
        void reset() override;
        void update(float dt) override;
        bool movePacMan(Direction direction) override;

        void loseLife() override;
        int getLives() const override;

        bool isPowerUpActive() const override;
        double getPowerUpRemainingTime() const override;
        void activatePowerUp() override;

        const std::vector<Position>& getGhostPositions() const override;

        Position getPacManPosition() const override;
        int getScore() const override;
        void addScore(int points) override;
        Direction getDirection() const override;
        GameState getGameState() const override;

        int getMazeWidth() const override;
        int getMazeHeight() const override;
        CellType getCellType(Position position) const override;

        void addObserver(IGameObserver* observer) override;
        void removeObserver(IGameObserver* observer) override;
    };

}
