#pragma once

#include <memory>
#include <vector>

#include "PacMan/API/GameEnums.h"

namespace PacMan {

    // Coordonatele unei celule din labirint.
    struct Position {
        int x;
        int y;

        bool operator==(const Position& other) const noexcept {
            return x == other.x && y == other.y;
        }

        bool operator!=(const Position& other) const noexcept {
            return !(*this == other);
        }
    };

    // Celula aflata la "steps" pasi de "from", in directia data.
    inline Position nextPosition(Position from, Direction direction, int steps = 1) {
        switch (direction) {
        case Direction::Up:    from.y -= steps; break;
        case Direction::Down:  from.y += steps; break;
        case Direction::Left:  from.x -= steps; break;
        case Direction::Right: from.x += steps; break;
        case Direction::None:  break;
        }
        return from;
    }

    // Regulile de start, folosite si de logica, si de interfata.
    inline constexpr int STARTING_LIVES = 3;
    inline constexpr Position PACMAN_START_POSITION{ 1, 1 };

    // Observer-ul este notificat atunci cand starea jocului se modifica.
    class IGameObserver {
    public:
        virtual ~IGameObserver() = default;

        virtual void onLivesChanged(int lives) = 0;
        virtual void onPowerUpActivated(double duration) = 0;
        virtual void onPowerUpDeactivated() = 0;

        virtual void onPositionChanged(Position position) = 0;
        virtual void onScoreChanged(int score) = 0;
        virtual void onGameStateChanged(GameState state) = 0;
    };

    // API-ul public prin care UI-ul si alte proiecte controleaza jocul.
    class IGame {
    public:
        virtual ~IGame() = default;

        static std::unique_ptr<IGame> createGame();

        virtual void start() = 0;
        virtual void reset() = 0;
        virtual void update(float dt) = 0;
        virtual bool movePacMan(Direction direction) = 0;

        virtual void loseLife() = 0;
        virtual int getLives() const = 0;

        virtual bool isPowerUpActive() const = 0;
        virtual double getPowerUpRemainingTime() const = 0;
        virtual void activatePowerUp() = 0;

        virtual const std::vector<Position>& getGhostPositions() const = 0;

        virtual Position getPacManPosition() const = 0;
        virtual int getScore() const = 0;
        virtual void addScore(int points) = 0;
        virtual Direction getDirection() const = 0;
        virtual GameState getGameState() const = 0;

        virtual int getMazeWidth() const = 0;
        virtual int getMazeHeight() const = 0;
        virtual CellType getCellType(Position position) const = 0;

        // Observer-ii sunt non-owning: obiectele observer trebuie sa ramana valide
        // cat timp sunt inregistrate in joc.
        virtual void addObserver(IGameObserver* observer) = 0;
        virtual void removeObserver(IGameObserver* observer) = 0;
    };
   

}
