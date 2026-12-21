#pragma once
#include <memory>
#include "IGhost.h"

class GhostFactory {
public:
    static std::unique_ptr<IGhost> createGhost(
        GhostPersonality personality,
        PacMan::Position startPos) {

        std::unique_ptr<IGhost> ghost;
        switch (personality) {
        case GhostPersonality::Blinky:
            ghost = std::make_unique<Blinky>();
            break;
        case GhostPersonality::Pinky:
            ghost = std::make_unique<Pinky>();
            break;
        case GhostPersonality::Inky:
            ghost = std::make_unique<Inky>();
            break;
        case GhostPersonality::Clyde:
            ghost = std::make_unique<Clyde>();
            break;
        }

        if (ghost) {
            ghost->initialPosition = startPos;
            ghost->position = startPos;
        }

        return ghost;
    }
};