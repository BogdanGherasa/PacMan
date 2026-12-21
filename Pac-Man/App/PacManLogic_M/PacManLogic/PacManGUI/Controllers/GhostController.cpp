#include "PacMan/Internal/GhostController.h"
#include "PacMan/Internal/GhostFactory.h"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <cmath>
#include <limits>

void GhostController::initialize(const PacMan::IGame& game)
{
    maxWidth = game.getMazeWidth() - 2;
    maxHeight = game.getMazeHeight() - 2;

    const PacMan::Position center{ game.getMazeWidth() / 2, game.getMazeHeight() / 2 };

    // Colectam celulele libere si le sortam dupa distanta fata de centru
    std::vector<std::pair<int, PacMan::Position>> centerCandidates;
    for (int y = 0; y < game.getMazeHeight(); ++y)
    {
        for (int x = 0; x < game.getMazeWidth(); ++x)
        {
            PacMan::Position p{ x, y };
            if (game.getCellType(p) == PacMan::CellType::Wall ||
                p == game.getPacManPosition())
            {
                continue;
            }

            int distance = std::abs(x - center.x) + std::abs(y - center.y);
            centerCandidates.emplace_back(distance, p);
        }
    }

    std::sort(centerCandidates.begin(), centerCandidates.end(),
        [](const auto& a, const auto& b) { return a.first < b.first; });

    ghostHouseCenter = centerCandidates.empty() ? center : centerCandidates[0].second;

    static constexpr std::array<GhostPersonality, 4> kDefaultPersonalities{
        GhostPersonality::Blinky,
        GhostPersonality::Pinky,
        GhostPersonality::Inky,
        GhostPersonality::Clyde
    };

    ghosts.clear();
    for (std::size_t i = 0; i < kDefaultPersonalities.size(); ++i)
    {
        PacMan::Position spawnPos = (i < centerCandidates.size())
            ? centerCandidates[i].second
            : ghostHouseCenter;
        ghosts.push_back(GhostFactory::createGhost(kDefaultPersonalities[i], spawnPos));
    }

    reset();
}

void GhostController::reset()
{
    cachedPositions.clear();
    for (auto& ghost : ghosts)
    {
        ghost->position = ghost->initialPosition;
        ghost->state = GhostState::Scatter;
        ghost->currentDirection = PacMan::Direction::Right;
        ghost->targetTile = { 0, 0 };
        ghost->caught = false;
        ghost->respawnTimer = 0.0f;
        ghost->frightenedTimer = 0.0f;
        cachedPositions.push_back(ghost->position);
    }

    movementTimer = 0.0f;
    modeTimer = 0.0f;
    startDelayTimer = 0.0f;
    gameStarted = false;
    chasingMode = false;
}

void GhostController::update(
    const PacMan::IGame& game,
    PacMan::Position pacManPos,
    bool pacManPoweredUp,
    float dt)
{
    if (ghosts.empty())
        return;

    if (!gameStarted)
    {
        startDelayTimer += dt;
        if (startDelayTimer < START_DELAY)
            return;

        gameStarted = true;
        modeTimer = 0.0f;
    }

    modeTimer += dt;
    const float modeDuration = chasingMode ? CHASE_DURATION : SCATTER_DURATION;
    if (modeTimer >= modeDuration)
    {
        chasingMode = !chasingMode;
        modeTimer = 0.0f;
    }

    const PacMan::Position blinkyPos = ghosts[0]->position;

    for (auto& ghost : ghosts)
    {
        if (ghost->caught)
        {
            ghost->respawnTimer += dt;
            if (ghost->respawnTimer < RESPAWN_DURATION)
                continue;

            ghost->caught = false;
            ghost->currentDirection = PacMan::Direction::None;
        }

        if (pacManPoweredUp)
        {
            if (ghost->state != GhostState::Frightened)
                ghost->frightenedTimer = 0.0f;
            ghost->state = GhostState::Frightened;
        }
        else
        {
            ghost->state = chasingMode ? GhostState::Chase : GhostState::Scatter;
        }

        switch (ghost->state)
        {
        case GhostState::Chase:
            ghost->targetTile = ghost->calculateChaseTarget(
                pacManPos, game.getDirection(), blinkyPos);
            break;

        case GhostState::Scatter:
            ghost->targetTile = ghost->getScatterCorner(maxWidth, maxHeight);
            break;

        case GhostState::Eaten:
            ghost->targetTile = ghostHouseCenter;
            break;

        case GhostState::Frightened:
            break;
        }
    }

    movementTimer += dt;
    if (movementTimer < MOVEMENT_UPDATE_INTERVAL)
        return;

    movementTimer -= MOVEMENT_UPDATE_INTERVAL;

    for (std::size_t i = 0; i < ghosts.size(); ++i)
    {
        if (ghosts[i]->caught)
            continue;

        const bool isFrightened = (ghosts[i]->state == GhostState::Frightened);
        const PacMan::Direction nextDir = chooseDirectionAtIntersection(
            game,
            ghosts[i]->position,
            ghosts[i]->currentDirection,
            ghosts[i]->targetTile,
            isFrightened);

        ghosts[i]->currentDirection = nextDir;
        const PacMan::Position nextPos = getAdjacentTile(ghosts[i]->position, nextDir);

        if (isValidMove(game, nextPos))
        {
            ghosts[i]->position = nextPos;
            cachedPositions[i] = nextPos;
        }
    }
}

PacMan::Direction GhostController::chooseDirectionAtIntersection(
    const PacMan::IGame& game,
    PacMan::Position currentTile,
    PacMan::Direction currentDirection,
    PacMan::Position targetTile,
    bool isFrightened) const
{
    static constexpr float DISTANCE_TIE_EPSILON = 0.1f;

    std::vector<PacMan::Direction> validDirs =
        getValidDirections(game, currentTile, currentDirection, false);

    if (validDirs.empty())
    {
        validDirs = getValidDirections(game, currentTile, currentDirection, true);
        if (validDirs.empty())
            return PacMan::Direction::None;
    }

    if (isFrightened)
    {
        return validDirs[std::rand() % validDirs.size()];
    }

    std::vector<std::pair<PacMan::Direction, float>> dirDistances;
    dirDistances.reserve(validDirs.size());

    float bestDistance = std::numeric_limits<float>::max();
    for (auto dir : validDirs)
    {
        const float distance = euclideanDistance(getAdjacentTile(currentTile, dir), targetTile);
        dirDistances.emplace_back(dir, distance);
        if (distance < bestDistance)
            bestDistance = distance;
    }

    static constexpr std::array<PacMan::Direction, 4> priority{
        PacMan::Direction::Up,
        PacMan::Direction::Left,
        PacMan::Direction::Down,
        PacMan::Direction::Right
    };

    for (auto p : priority)
    {
        for (const auto& [dir, distance] : dirDistances)
        {
            if (dir == p && std::fabs(distance - bestDistance) <= DISTANCE_TIE_EPSILON)
                return dir;
        }
    }

    return dirDistances[0].first;
}

bool GhostController::isValidMove(const PacMan::IGame& game, PacMan::Position pos) const
{
    if (pos.x < 0 || pos.y < 0 ||
        pos.x >= game.getMazeWidth() || pos.y >= game.getMazeHeight())
    {
        return false;
    }
    return game.getCellType(pos) != PacMan::CellType::Wall;
}

std::vector<PacMan::Direction> GhostController::getValidDirections(
    const PacMan::IGame& game,
    PacMan::Position currentTile,
    PacMan::Direction currentDirection,
    bool allowReversal) const
{
    std::vector<PacMan::Direction> valid;
    static constexpr std::array<PacMan::Direction, 4> allDirs{
        PacMan::Direction::Up,
        PacMan::Direction::Left,
        PacMan::Direction::Down,
        PacMan::Direction::Right
    };

    for (auto dir : allDirs)
    {
        if (!allowReversal)
        {
            if ((currentDirection == PacMan::Direction::Up && dir == PacMan::Direction::Down) ||
                (currentDirection == PacMan::Direction::Down && dir == PacMan::Direction::Up) ||
                (currentDirection == PacMan::Direction::Left && dir == PacMan::Direction::Right) ||
                (currentDirection == PacMan::Direction::Right && dir == PacMan::Direction::Left))
            {
                continue;
            }
        }

        const PacMan::Position nextTile = getAdjacentTile(currentTile, dir);
        if (isValidMove(game, nextTile))
            valid.push_back(dir);
    }

    return valid;
}

float GhostController::euclideanDistance(PacMan::Position a, PacMan::Position b) const
{
    const float dx = static_cast<float>(a.x - b.x);
    const float dy = static_cast<float>(a.y - b.y);
    return std::sqrt(dx * dx + dy * dy);
}

PacMan::Position GhostController::getAdjacentTile(PacMan::Position pos, PacMan::Direction dir) const
{
    switch (dir)
    {
    case PacMan::Direction::Up:    return { pos.x, pos.y - 1 };
    case PacMan::Direction::Down:  return { pos.x, pos.y + 1 };
    case PacMan::Direction::Left:  return { pos.x - 1, pos.y };
    case PacMan::Direction::Right: return { pos.x + 1, pos.y };
    default:                       return pos;
    }
}

bool GhostController::checkCollision(PacMan::Position p) const
{
    for (const auto& ghost : ghosts)
    {
        if (!ghost->caught && ghost->position == p)
            return true;
    }
    return false;
}

void GhostController::catchGhost(PacMan::Position p)
{
    for (std::size_t i = 0; i < ghosts.size(); ++i)
    {
        if (!ghosts[i]->caught && ghosts[i]->position == p)
        {
            ghosts[i]->caught = true;
            ghosts[i]->state = GhostState::Eaten;
            ghosts[i]->position = ghostHouseCenter;
            ghosts[i]->targetTile = ghostHouseCenter;
            ghosts[i]->currentDirection = PacMan::Direction::None;
            ghosts[i]->respawnTimer = 0.0f;
            cachedPositions[i] = ghostHouseCenter;
            return;
        }
    }
}

const std::vector<PacMan::Position>& GhostController::getPositions() const
{
    return cachedPositions;
}