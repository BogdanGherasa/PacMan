#pragma once
#include <memory>
#include <vector>
#include "PacMan/API/GameAPI.h"
#include "PacMan/Internal/IGhost.h"

class GhostController {
public:
    void initialize(const PacMan::IGame& game);
    void reset();
    void update(
        const PacMan::IGame& game,
        PacMan::Position pacManPos,
        bool pacManPoweredUp,
        float dt);

    bool checkCollision(PacMan::Position p) const;
    void catchGhost(PacMan::Position p);
    const std::vector<PacMan::Position>& getPositions() const;

private:
    PacMan::Direction chooseDirectionAtIntersection(
        const PacMan::IGame& game,
        PacMan::Position currentTile,
        PacMan::Direction currentDirection,
        PacMan::Position targetTile,
        bool isFrightened) const;

    bool isValidMove(const PacMan::IGame& game, PacMan::Position pos) const;
    std::vector<PacMan::Direction> getValidDirections(
        const PacMan::IGame& game,
        PacMan::Position currentTile,
        PacMan::Direction currentDirection,
        bool allowReversal) const;

    float euclideanDistance(PacMan::Position a, PacMan::Position b) const;
    PacMan::Position getAdjacentTile(PacMan::Position pos, PacMan::Direction dir) const;

    std::vector<std::unique_ptr<IGhost>> ghosts;
    std::vector<PacMan::Position> cachedPositions;

    PacMan::Position ghostHouseCenter{ 0, 0 };
    int maxWidth = 0;
    int maxHeight = 0;

    float movementTimer = 0.0f;
    float modeTimer = 0.0f;
    float startDelayTimer = 0.0f;
    bool gameStarted = false;
    bool chasingMode = false;

    static constexpr float START_DELAY = 1.0f;
    static constexpr float SCATTER_DURATION = 7.0f;
    static constexpr float CHASE_DURATION = 20.0f;
    static constexpr float RESPAWN_DURATION = 3.0f;
    static constexpr float MOVEMENT_UPDATE_INTERVAL = 0.45f;
};