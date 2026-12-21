
#include "GhostController.h"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <cmath>
#include <limits>

void GhostController::initialize(const PacMan::IGame& game)
{
    initial.clear();
    personalities.clear();

    for (int y = 0; y < game.getMazeHeight(); ++y)
    {
        for (int x = 0; x < game.getMazeWidth(); ++x)
        {
            PacMan::Position p{ x, y };

            if (game.getCellType(p) != PacMan::CellType::Wall &&
                p != game.getPacManPosition())
            {
                initial.push_back(p);
            }
        }
    }

    maxWidth = game.getMazeWidth() - 2;
    maxHeight = game.getMazeHeight() - 2;

    // Pozitiile initiale ale fantomelor
    std::vector<PacMan::Position> corners
    {
        { maxWidth, 1 },
        { 1, 1 },
        { maxWidth, maxHeight },
        { 1, maxHeight }
    };

    std::vector<PacMan::Position> chosen;

    for (auto corner : corners)
    {
        if (chosen.size() >= initial.size())
            break;

        PacMan::Position closest = initial[0];

        int closestDist = std::numeric_limits<int>::max();

        for (auto pos : initial)
        {
            if (std::find(chosen.begin(), chosen.end(), pos)
                != chosen.end())
            {
                continue;
            }

            int dist =
                std::abs(pos.x - corner.x) +
                std::abs(pos.y - corner.y);

            if (dist < closestDist)
            {
                closestDist = dist;
                closest = pos;
            }
        }

        chosen.push_back(closest);
    }

    initial = chosen;

    static constexpr std::array<GhostPersonality, 4>
        kDefaultPersonalities
    {
        GhostPersonality::Blinky,
        GhostPersonality::Pinky,
        GhostPersonality::Inky,
        GhostPersonality::Clyde
    };

    for (std::size_t i = 0; i < initial.size(); ++i)
    {
        personalities.push_back(kDefaultPersonalities[i]);
    }

    // Identificarea centrului hartii
    const PacMan::Position center
    {
        game.getMazeWidth() / 2,
        game.getMazeHeight() / 2
    };

    ghostHouseCenter = center;

    int bestDistance = std::numeric_limits<int>::max();

    // Cautam o celula valida in centrul hartii
    for (int y = 0; y < game.getMazeHeight(); ++y)
    {
        for (int x = 0; x < game.getMazeWidth(); ++x)
        {
            PacMan::Position p{ x, y };

            if (game.getCellType(p) == PacMan::CellType::Wall)
                continue;

            int distance =
                std::abs(x - center.x) +
                std::abs(y - center.y);

            if (distance < bestDistance)
            {
                bestDistance = distance;
                ghostHouseCenter = p;
            }
        }
    }

    ghostHouseExit = ghostHouseCenter;

    reset();
}

void GhostController::reset()
{
    positions = initial;

    states.assign(
        positions.size(),
        GhostState::Scatter
    );

    currentDirections.assign(
        positions.size(),
        PacMan::Direction::Right
    );

    targetTiles.assign(
        positions.size(),
        PacMan::Position{ 0, 0 }
    );

    caught.assign(positions.size(), false);


    respawnTimers.assign(
        positions.size(),
        sf::Clock()
    );

    frightenedTimers.assign(
        positions.size(),
        sf::Clock()
    );

    movementClock = 0.0f;
    modeTimer = 0.0f;
    startDelayTimer = 0.0f;

    gameStarted = false;
    chasingMode = false;
}

void GhostController::update(
    const PacMan::IGame& game,
    PacMan::Position pacManPos,
    bool pacManPoweredUp, float dt)
{
    if (!gameStarted) {
        startDelayTimer += dt;
        if(startDelayTimer < START_DELAY)
        {
            return;
        }
        gameStarted = true;
        modeTimer = 0.0f;
    }

    modeTimer += dt;

    float modeDuration =
        chasingMode ? CHASE_DURATION : SCATTER_DURATION;

    if (modeTimer > modeDuration)
    {
        chasingMode = !chasingMode;
        modeTimer = 0.0f;
    }

    for (std::size_t i = 0; i < positions.size(); ++i)
    {
        // Fantoma se regenereaza in Ghost House
        if (caught[i])
        {
            if (respawnTimers[i].getElapsedTime().asSeconds()
                < RESPAWN_DURATION)
            {
                continue;
            }

            // Fantoma revine in joc dupa 3 secunde
            caught[i] = false;

            currentDirections[i] =
                PacMan::Direction::None;
        }

        // Stabilirea starii fantomei
        if (pacManPoweredUp)
        {
            if (states[i] != GhostState::Frightened)
            {
                frightenedTimers[i].restart();
            }

            states[i] = GhostState::Frightened;
        }
        else
        {
            states[i] = chasingMode
                ? GhostState::Chase
                : GhostState::Scatter;
        }

        // Stabilirea tintei fiecarei fantome
        switch (states[i])
        {
        case GhostState::Chase:

            switch (personalities[i])
            {
            case GhostPersonality::Blinky:

                targetTiles[i] =
                    calculateBlinkyTarget(pacManPos);

                break;

            case GhostPersonality::Pinky:

                targetTiles[i] =
                    calculatePinkyTarget(
                        pacManPos,
                        game.getDirection()
                    );

                break;

            case GhostPersonality::Inky:

                targetTiles[i] =
                    calculateInkyTarget(
                        pacManPos,
                        game.getDirection(),
                        positions[0]
                    );

                break;

            case GhostPersonality::Clyde:

                targetTiles[i] =
                    calculateClydeTarget(
                        pacManPos,
                        positions[i]
                    );

                break;
            }

            break;

        case GhostState::Scatter:

            targetTiles[i] =
                getScatterCorner(personalities[i]);

            break;

        case GhostState::Eaten:

            targetTiles[i] = ghostHouseCenter;

            break;

        case GhostState::Frightened:

            break;
        }
    }

    // Intervalul dintre deplasarile fantomelor
    if (movementClock.getElapsedTime().asSeconds()
        < MOVEMENT_UPDATE_INTERVAL)
    {
        return;
    }

    movementClock.restart();

    for (std::size_t i = 0; i < positions.size(); ++i)
    {
        // Fantomele prinse nu se deplaseaza
        if (caught[i])
            continue;

        bool isFrightened =
            states[i] == GhostState::Frightened;

        PacMan::Direction nextDirection =
            chooseDirectionAtIntersection(
                game,
                positions[i],
                currentDirections[i],
                targetTiles[i],
                isFrightened
            );

        currentDirections[i] = nextDirection;

        PacMan::Position nextPos =
            getAdjacentTile(
                positions[i],
                nextDirection
            );

        if (isValidMove(game, nextPos))
        {
            positions[i] = nextPos;
        }
    }
}

PacMan::Direction GhostController::chooseDirectionAtIntersection(
    const PacMan::IGame& game,
    PacMan::Position currentTile,
    PacMan::Direction currentDirection,
    PacMan::Position targetTile,
    bool isFrightened)
{
    static constexpr float DISTANCE_TIE_EPSILON = 0.1f;

    std::vector<PacMan::Direction> validDirs =
        getValidDirections(
            game,
            currentTile,
            currentDirection,
            false
        );

    if (validDirs.empty())
    {
        validDirs = getValidDirections(
            game,
            currentTile,
            currentDirection,
            true
        );

        if (validDirs.empty())
            return PacMan::Direction::None;
    }

    // Miscare aleatorie cand fantomele sunt vanate
    if (isFrightened)
    {
        return validDirs[
            std::rand() % validDirs.size()
        ];
    }

    std::vector<std::pair<PacMan::Direction, float>>
        dirDistances;

    dirDistances.reserve(validDirs.size());

    float bestDistance =
        std::numeric_limits<float>::max();

    for (auto dir : validDirs)
    {
        float distance =
            euclideanDistance(
                getAdjacentTile(currentTile, dir),
                targetTile
            );

        dirDistances.emplace_back(dir, distance);

        if (distance < bestDistance)
        {
            bestDistance = distance;
        }
    }

    static constexpr std::array<PacMan::Direction, 4>
        priority
    {
        PacMan::Direction::Up,
        PacMan::Direction::Left,
        PacMan::Direction::Down,
        PacMan::Direction::Right
    };

    for (auto p : priority)
    {
        for (const auto& [dir, distance] : dirDistances)
        {
            if (dir == p &&
                std::fabs(distance - bestDistance)
                <= DISTANCE_TIE_EPSILON)
            {
                return dir;
            }
        }
    }

    return dirDistances[0].first;
}

// BLINKY - urmareste direct Pac-Man
PacMan::Position GhostController::calculateBlinkyTarget(
    PacMan::Position pacManPos)
{
    return pacManPos;
}

PacMan::Position GhostController::getOffsetTile(
    PacMan::Position pos,
    PacMan::Direction dir,
    int tiles) const
{
    switch (dir)
    {
    case PacMan::Direction::Up:

        pos.y -= tiles;
        pos.x -= tiles;

        break;

    case PacMan::Direction::Down:

        pos.y += tiles;

        break;

    case PacMan::Direction::Left:

        pos.x -= tiles;

        break;

    case PacMan::Direction::Right:

        pos.x += tiles;

        break;

    default:

        break;
    }

    return pos;
}

// PINKY - incearca sa anticipeze miscarea
PacMan::Position GhostController::calculatePinkyTarget(
    PacMan::Position pacManPos,
    PacMan::Direction pacManDirection)
{
    return getOffsetTile(
        pacManPos,
        pacManDirection,
        4
    );
}

// INKY - foloseste pozitia lui Blinky
PacMan::Position GhostController::calculateInkyTarget(
    PacMan::Position pacManPos,
    PacMan::Direction pacManDirection,
    PacMan::Position blinkyPos)
{
    PacMan::Position pivot =
        getOffsetTile(
            pacManPos,
            pacManDirection,
            2
        );

    return PacMan::Position
    {
        pivot.x + (pivot.x - blinkyPos.x),
        pivot.y + (pivot.y - blinkyPos.y)
    };
}

// CLYDE - urmareste si se retrage
PacMan::Position GhostController::calculateClydeTarget(
    PacMan::Position pacManPos,
    PacMan::Position clydePos)
{
    float distance =
        euclideanDistance(clydePos, pacManPos);

    if (distance >= 3.0f)
    {
        return pacManPos;
    }

    return getScatterCorner(
        GhostPersonality::Clyde
    );
}

PacMan::Position GhostController::getScatterCorner(
    GhostPersonality personality)
{
    switch (personality)
    {
    case GhostPersonality::Blinky:

        return { maxWidth, 1 };

    case GhostPersonality::Pinky:

        return { 1, 1 };

    case GhostPersonality::Inky:

        return { maxWidth, maxHeight };

    case GhostPersonality::Clyde:

        return { 1, maxHeight };
    }

    return { 1, 1 };
}

bool GhostController::isValidMove(
    const PacMan::IGame& game,
    PacMan::Position pos)
{
    if (pos.x < 0 ||
        pos.y < 0 ||
        pos.x >= game.getMazeWidth() ||
        pos.y >= game.getMazeHeight())
    {
        return false;
    }

    return game.getCellType(pos)
        != PacMan::CellType::Wall;
}

std::vector<PacMan::Direction>
GhostController::getValidDirections(
    const PacMan::IGame& game,
    PacMan::Position currentTile,
    PacMan::Direction currentDirection,
    bool allowReversal)
{
    std::vector<PacMan::Direction> valid;

    const std::array<PacMan::Direction, 4> allDirs
    {
        PacMan::Direction::Up,
        PacMan::Direction::Left,
        PacMan::Direction::Down,
        PacMan::Direction::Right
    };

    for (auto dir : allDirs)
    {
        if (!allowReversal)
        {
            if (
                (currentDirection == PacMan::Direction::Up &&
                    dir == PacMan::Direction::Down) ||

                (currentDirection == PacMan::Direction::Down &&
                    dir == PacMan::Direction::Up) ||

                (currentDirection == PacMan::Direction::Left &&
                    dir == PacMan::Direction::Right) ||

                (currentDirection == PacMan::Direction::Right &&
                    dir == PacMan::Direction::Left)
                )
            {
                continue;
            }
        }

        PacMan::Position nextTile =
            getAdjacentTile(currentTile, dir);

        if (isValidMove(game, nextTile))
        {
            valid.push_back(dir);
        }
    }

    return valid;
}

float GhostController::euclideanDistance(
    PacMan::Position a,
    PacMan::Position b) const
{
    float dx = static_cast<float>(a.x - b.x);
    float dy = static_cast<float>(a.y - b.y);

    return std::sqrt(dx * dx + dy * dy);
}

PacMan::Position GhostController::getAdjacentTile(
    PacMan::Position pos,
    PacMan::Direction dir) const
{
    switch (dir)
    {
    case PacMan::Direction::Up:

        return { pos.x, pos.y - 1 };

    case PacMan::Direction::Down:

        return { pos.x, pos.y + 1 };

    case PacMan::Direction::Left:

        return { pos.x - 1, pos.y };

    case PacMan::Direction::Right:

        return { pos.x + 1, pos.y };

    default:

        return pos;
    }
}

bool GhostController::checkCollision(
    PacMan::Position p) const
{
    for (std::size_t i = 0; i < positions.size(); ++i)
    {
        // Fantomele aflate in regenerare
        // nu pot interactiona cu Pac-Man
        if (!caught[i] && positions[i] == p)
        {
            return true;
        }
    }

    return false;
}

void GhostController::catchGhost(PacMan::Position p)
{
    for (std::size_t i = 0; i < positions.size(); ++i)
    {
        if (!caught[i] && positions[i] == p)
        {
            caught[i] = true;

            states[i] = GhostState::Eaten;

            // TELEPORTARE DIRECTA IN GHOST HOUSE
            positions[i] = ghostHouseCenter;

            targetTiles[i] = ghostHouseCenter;

            currentDirections[i] =
                PacMan::Direction::None;

            // Pornirea regenerarii
            respawnTimers[i] = 0.0f;

            return;
        }
    }
}
