#include "pch.h"
#include "PacMan/API/GameAPI.h"
#include "PacMan/Internal/GhostFactory.h"

using namespace PacMan;

TEST(PacManStart, StartsInRunningState)
{
    auto game = IGame::createGame();

    EXPECT_EQ(GameState::Ready, game->getGameState());

    game->start();

    EXPECT_EQ(GameState::Running, game->getGameState());
}

TEST(PacManMovement, MovingOntoDotCollectsIt)
{
    auto game = IGame::createGame();
    game->start();

    const bool moved = game->movePacMan(Direction::Right);

    EXPECT_TRUE(moved);
    EXPECT_EQ(2, game->getPacManPosition().x);
    EXPECT_EQ(1, game->getPacManPosition().y);
    EXPECT_EQ(10, game->getScore());
    EXPECT_EQ(CellType::Empty, game->getCellType({ 2, 1 }));
}

TEST(PacManMovement, CannotMoveThroughWall)
{
    auto game = IGame::createGame();
    game->start();

    const bool moved = game->movePacMan(Direction::Left);

    EXPECT_FALSE(moved);
    EXPECT_EQ(1, game->getPacManPosition().x);
    EXPECT_EQ(1, game->getPacManPosition().y);
}

TEST(PacManMovement, CannotMoveBeforeStarting)
{
    auto game = IGame::createGame();

    EXPECT_FALSE(game->movePacMan(Direction::Right));
    EXPECT_EQ(1, game->getPacManPosition().x);
    EXPECT_EQ(1, game->getPacManPosition().y);
}

TEST(PacManMovement, NoneDirectionDoesNotMove)
{
    auto game = IGame::createGame();
    game->start();

    EXPECT_FALSE(game->movePacMan(Direction::None));
    EXPECT_EQ(1, game->getPacManPosition().x);
    EXPECT_EQ(1, game->getPacManPosition().y);
    EXPECT_EQ(0, game->getScore());
}

TEST(PacManLives, LosingLifeDecrementsLivesAndReturnsToStart)
{
    auto game = IGame::createGame();
    game->start();
    game->movePacMan(Direction::Right); // Move off the starting tile.

    game->loseLife();

    EXPECT_EQ(2, game->getLives());
    EXPECT_EQ(1, game->getPacManPosition().x);
    EXPECT_EQ(1, game->getPacManPosition().y);
    EXPECT_EQ(10, game->getScore());
}

TEST(PacManLives, LosingLastLifeEndsGame)
{
    auto game = IGame::createGame();

    game->loseLife();
    game->loseLife();
    game->loseLife();

    EXPECT_EQ(0, game->getLives());
    EXPECT_EQ(GameState::Lost, game->getGameState());
}

TEST(PacManReset, RestoresInitialGameState)
{
    auto game = IGame::createGame();
    game->start();
    game->movePacMan(Direction::Right);
    game->addScore(15);

    game->reset();

    EXPECT_EQ(GameState::Ready, game->getGameState());
    EXPECT_EQ(3, game->getLives());
    EXPECT_EQ(0, game->getScore());
    EXPECT_EQ(1, game->getPacManPosition().x);
    EXPECT_EQ(1, game->getPacManPosition().y);
    EXPECT_EQ(Direction::Right, game->getDirection());
    EXPECT_EQ(CellType::Dot, game->getCellType({ 2, 1 }));
}

TEST(GhostFactory, CreatesTheRequestedGhostTypes)
{
    auto blinky = GhostFactory::createGhost(GhostPersonality::Blinky, { 1, 1 });
    auto pinky = GhostFactory::createGhost(GhostPersonality::Pinky, { 2, 2 });
    auto inky = GhostFactory::createGhost(GhostPersonality::Inky, { 3, 3 });
    auto clyde = GhostFactory::createGhost(GhostPersonality::Clyde, { 4, 4 });

    ASSERT_NE(nullptr, blinky);
    ASSERT_NE(nullptr, pinky);
    ASSERT_NE(nullptr, inky);
    ASSERT_NE(nullptr, clyde);

    EXPECT_NE(nullptr, dynamic_cast<Blinky*>(blinky.get()));
    EXPECT_NE(nullptr, dynamic_cast<Pinky*>(pinky.get()));
    EXPECT_NE(nullptr, dynamic_cast<Inky*>(inky.get()));
    EXPECT_NE(nullptr, dynamic_cast<Clyde*>(clyde.get()));
}

TEST(GhostFactory, InitializesGhostPositions)
{
    const PacMan::Position start{ 5, 6 };
    auto ghost = GhostFactory::createGhost(GhostPersonality::Blinky, start);

    ASSERT_NE(nullptr, ghost);
    EXPECT_EQ(start.x, ghost->position.x);
    EXPECT_EQ(start.y, ghost->position.y);
    EXPECT_EQ(start.x, ghost->initialPosition.x);
    EXPECT_EQ(start.y, ghost->initialPosition.y);
}

TEST(PacManPowerUp, ActivationStartsFullTimer)
{
    auto game = IGame::createGame();

    game->activatePowerUp();

    EXPECT_TRUE(game->isPowerUpActive());
    EXPECT_DOUBLE_EQ(8.0, game->getPowerUpRemainingTime());
}

TEST(PacManPowerUp, RemainingTimeDecreasesWithUpdate)
{
    auto game = IGame::createGame();
    game->activatePowerUp();

    game->update(3.0f);

    EXPECT_TRUE(game->isPowerUpActive());
    EXPECT_NEAR(5.0, game->getPowerUpRemainingTime(), 1e-6);
}

TEST(PacManPowerUp, ExpiresAfterDuration)
{
    auto game = IGame::createGame();
    game->activatePowerUp();

    game->update(7.9f);
    EXPECT_TRUE(game->isPowerUpActive());

    game->update(0.2f);
    EXPECT_FALSE(game->isPowerUpActive());
    EXPECT_DOUBLE_EQ(0.0, game->getPowerUpRemainingTime());
}

namespace
{
    // Observator de test: numara notificarile primite.
    class CountingObserver : public IGameObserver
    {
    public:
        int powerUpActivated = 0;
        int powerUpDeactivated = 0;
        int scoreChanges = 0;
        int lastScore = -1;

        void onPowerUpActivated(double) override { ++powerUpActivated; }
        void onPowerUpDeactivated() override { ++powerUpDeactivated; }
        void onLivesChanged(int) override {}
        void onPositionChanged(Position) override {}
        void onScoreChanged(int score) override { ++scoreChanges; lastScore = score; }
        void onGameStateChanged(GameState) override {}
    };
}

TEST(PacManObservers, NotifiesEveryRegisteredObserver)
{
    auto game = IGame::createGame();
    CountingObserver first;
    CountingObserver second;
    game->addObserver(&first);
    game->addObserver(&second);

    game->addScore(25);

    EXPECT_EQ(1, first.scoreChanges);
    EXPECT_EQ(25, first.lastScore);
    EXPECT_EQ(1, second.scoreChanges);
    EXPECT_EQ(25, second.lastScore);
}

TEST(PacManObservers, RemovedObserverIsNotNotified)
{
    auto game = IGame::createGame();
    CountingObserver observer;
    game->addObserver(&observer);
    game->removeObserver(&observer);

    game->addScore(10);

    EXPECT_EQ(0, observer.scoreChanges);
}

TEST(PacManObservers, ResetDeactivatesRunningPowerUp)
{
    auto game = IGame::createGame();
    CountingObserver observer;
    game->addObserver(&observer);
    game->activatePowerUp();

    game->reset();

    EXPECT_FALSE(game->isPowerUpActive());
    EXPECT_EQ(1, observer.powerUpActivated);
    EXPECT_EQ(1, observer.powerUpDeactivated);
}

TEST(PacManRules, NewGameUsesStartingRules)
{
    auto game = IGame::createGame();

    EXPECT_EQ(STARTING_LIVES, game->getLives());
    EXPECT_TRUE(PACMAN_START_POSITION == game->getPacManPosition());
    EXPECT_EQ(0, game->getScore());
}

TEST(PositionHelpers, NextPositionMovesOneCellByDefault)
{
    const Position start{ 5, 5 };

    EXPECT_TRUE((Position{ 5, 4 }) == nextPosition(start, Direction::Up));
    EXPECT_TRUE((Position{ 5, 6 }) == nextPosition(start, Direction::Down));
    EXPECT_TRUE((Position{ 4, 5 }) == nextPosition(start, Direction::Left));
    EXPECT_TRUE((Position{ 6, 5 }) == nextPosition(start, Direction::Right));
    EXPECT_TRUE(start == nextPosition(start, Direction::None));
}

TEST(PositionHelpers, NextPositionCanMoveSeveralCells)
{
    EXPECT_TRUE((Position{ 9, 5 }) == nextPosition({ 5, 5 }, Direction::Right, 4));
}

TEST(GhostBehaviour, ClydeChasesPacManFromFarAway)
{
    auto clyde = GhostFactory::createGhost(GhostPersonality::Clyde, { 1, 1 });
    clyde->scatterCorner = { 1, 7 };

    const Position target = clyde->calculateChaseTarget({ 10, 1 }, Direction::Right, { 0, 0 });

    EXPECT_TRUE((Position{ 10, 1 }) == target);
}

TEST(GhostBehaviour, ClydeRetreatsToHisCornerWhenClose)
{
    auto clyde = GhostFactory::createGhost(GhostPersonality::Clyde, { 5, 5 });
    clyde->scatterCorner = { 1, 7 };

    const Position target = clyde->calculateChaseTarget({ 5, 6 }, Direction::Right, { 0, 0 });

    EXPECT_TRUE((Position{ 1, 7 }) == target);
}
