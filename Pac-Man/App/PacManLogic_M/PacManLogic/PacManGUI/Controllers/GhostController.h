
#pragma once
#include <SFML/System.hpp>
#include <vector>
#include <cmath>
#include "PacMan/API/GameTypes.h"

class GhostController
{
public:
    enum class GhostPersonality
    {
        Blinky,
        Pinky,
        Inky,
        Clyde
    };

    enum class GhostState
    {
        Scatter,
        Chase,
        Frightened,
        Eaten
    };

private:
    std::vector<PacMan::Position> positions, initial;
    std::vector<GhostPersonality> personalities;
    std::vector<GhostState> states;
    std::vector<PacMan::Position> targetTiles;
    std::vector<PacMan::Direction> currentDirections;

    std::vector<bool> caught;
    std::vector<float> respawnTimers;
    std::vector<float> frightenedTimers;

    PacMan::Position ghostHouseExit;
    PacMan::Position ghostHouseCenter{ 0, 0 };

    std::vector<PacMan::Position> redZoneTiles;

    float movementClock = 0.0f;
    float modeTimer = 0.0f;
    float startDelayTimer = 0.0f;

    bool gameStarted = false;
    bool chasingMode = false;

    int maxWidth = 0;
    int maxHeight = 0;

    static constexpr float CHASE_DURATION = 20.0f;
    static constexpr float SCATTER_DURATION = 3.0f;
    static constexpr float START_DELAY = 1.5f;
    static constexpr float MOVEMENT_UPDATE_INTERVAL = 1.0f;
    static constexpr float FRIGHTENED_DURATION = 8.0f;
    static constexpr float RESPAWN_DURATION = 3.0f;

public:
    void initialize(const PacMan::IGame& game);

    void reset();

    void update(
        const PacMan::IGame& game,
        PacMan::Position pacManPos,
        bool pacManPoweredUp, float dt);

    bool checkCollision(PacMan::Position p) const;

    const std::vector<PacMan::Position>& getPositions() const
    {
        return positions;
    }

    void catchGhost(PacMan::Position p);

private:
    PacMan::Position calculateBlinkyTarget(
        PacMan::Position pacManPos
    );

    PacMan::Position calculatePinkyTarget(
        PacMan::Position pacManPos,
        PacMan::Direction pacManDirection
    );

    PacMan::Position calculateInkyTarget(
        PacMan::Position pacManPos,
        PacMan::Direction pacManDirection,
        PacMan::Position blinkyPos
    );

    PacMan::Position calculateClydeTarget(
        PacMan::Position pacManPos,
        PacMan::Position clydePos
    );

    PacMan::Direction chooseDirectionAtIntersection(
        const PacMan::IGame& game,
        PacMan::Position currentTile,
        PacMan::Direction currentDirection,
        PacMan::Position targetTile,
        bool isFreightened
    );

    PacMan::Position getOffsetTile(
        PacMan::Position pos,
        PacMan::Direction dir,
        int tiles
    ) const;

    PacMan::Position getScatterCorner(
        GhostPersonality personality
    );

    bool isValidMove(
        const PacMan::IGame& game,
        PacMan::Position pos
    );

    std::vector<PacMan::Direction> getValidDirections(
        const PacMan::IGame& game,
        PacMan::Position currentTile,
        PacMan::Direction currentDirection,
        bool allowReversal = false
    );

    float euclideanDistance(
        PacMan::Position a,
        PacMan::Position b
    ) const;

    PacMan::Position getAdjacentTile(
        PacMan::Position pos,
        PacMan::Direction dir
    ) const;
};
