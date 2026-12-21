#pragma once
#include <cmath>
#include "PacMan/API/GameAPI.h"

enum class GhostPersonality {
    Blinky,
    Pinky,
    Inky,
    Clyde
};

enum class GhostState {
    Scatter,
    Chase,
    Frightened,
    Eaten
};

class IGhost {
public:
    virtual ~IGhost() = default;

    virtual PacMan::Position calculateChaseTarget(
        PacMan::Position pacManPos,
        PacMan::Direction pacManDir,
        PacMan::Position blinkyPos) const = 0;

    virtual PacMan::Position getScatterCorner(int maxWidth, int maxHeight) const = 0;

    PacMan::Position position{ 0, 0 };
    PacMan::Position initialPosition{ 0, 0 };
    PacMan::Position targetTile{ 0, 0 };
    PacMan::Position scatterCorner{ 0, 0 };  // coltul propriu, setat o data la initializare
    PacMan::Direction currentDirection = PacMan::Direction::Right;
    GhostState state = GhostState::Scatter;
    bool caught = false;

    float respawnTimer = 0.0f;
    float frightenedTimer = 0.0f;

protected:
    // Celula aflata la "tiles" pasi in fata lui Pac-Man.
    // Ca in jocul original de arcade: cand Pac-Man se uita in sus, tinta se muta
    // si la stanga cu acelasi numar de celule (bug celebru, pastrat intentionat).
    static PacMan::Position getOffsetTile(PacMan::Position pos, PacMan::Direction dir, int tiles) {
        PacMan::Position target = PacMan::nextPosition(pos, dir, tiles);
        if (dir == PacMan::Direction::Up) {
            target.x -= tiles;
        }
        return target;
    }
};

class Blinky : public IGhost {
public:
    PacMan::Position calculateChaseTarget(
        PacMan::Position pacManPos,
        PacMan::Direction,
        PacMan::Position) const override {
        return pacManPos;
    }

    PacMan::Position getScatterCorner(int maxWidth, int) const override {
        return { maxWidth, 1 };
    }
};

class Pinky : public IGhost {
public:
    PacMan::Position calculateChaseTarget(
        PacMan::Position pacManPos,
        PacMan::Direction pacManDir,
        PacMan::Position) const override {
        return getOffsetTile(pacManPos, pacManDir, 4);
    }

    PacMan::Position getScatterCorner(int, int) const override {
        return { 1, 1 };
    }
};

class Inky : public IGhost {
public:
    PacMan::Position calculateChaseTarget(
        PacMan::Position pacManPos,
        PacMan::Direction pacManDir,
        PacMan::Position blinkyPos) const override {
        PacMan::Position pivot = getOffsetTile(pacManPos, pacManDir, 2);
        return {
            pivot.x + (pivot.x - blinkyPos.x),
            pivot.y + (pivot.y - blinkyPos.y)
        };
    }

    PacMan::Position getScatterCorner(int maxWidth, int maxHeight) const override {
        return { maxWidth, maxHeight };
    }
};

class Clyde : public IGhost {
public:
    PacMan::Position calculateChaseTarget(
        PacMan::Position pacManPos,
        PacMan::Direction,
        PacMan::Position) const override {
        // Clyde il urmareste pe Pac-Man doar de departe;
        // cand ajunge prea aproape, se retrage in coltul lui.
        float dx = static_cast<float>(position.x - pacManPos.x);
        float dy = static_cast<float>(position.y - pacManPos.y);
        if (std::sqrt(dx * dx + dy * dy) >= SHY_DISTANCE) {
            return pacManPos;
        }
        return scatterCorner;
    }

    PacMan::Position getScatterCorner(int, int maxHeight) const override {
        return { 1, maxHeight };
    }

private:
    static constexpr float SHY_DISTANCE = 3.0f;
};