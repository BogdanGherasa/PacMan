#include "pch.h"

#include "GameObserver.h"
#include "GameScreen.h"
#include "MenuScreen.h"
#include "PacMan/API/GameAPI.h"

namespace
{
    constexpr float WindowWidth = 800.f;
    const char* TestFontPath = "arial.ttf";

    bool loadTestFont(sf::Font& font)
    {
        return font.openFromFile(TestFontPath);
    }
}

TEST(GameObserver, TracksGameStatePositionAndScore)
{
    auto game = PacMan::IGame::createGame();
    GameObserver observer;
    game->addObserver(&observer);

    game->start();
    game->movePacMan(PacMan::Direction::Right);
    game->addScore(5);

    EXPECT_EQ(PacMan::GameState::Running, observer.getState());
    EXPECT_EQ(15, observer.getScore());
    EXPECT_EQ(2, observer.getPosition().x);
    EXPECT_EQ(1, observer.getPosition().y);

    game->removeObserver(&observer);
}

TEST(GameObserver, TracksLostLifeAndReset)
{
    auto game = PacMan::IGame::createGame();
    GameObserver observer;
    game->addObserver(&observer);

    game->start();
    game->movePacMan(PacMan::Direction::Right);
    game->loseLife();

    EXPECT_EQ(2, observer.getLives());
    EXPECT_EQ(1, observer.getPosition().x);
    EXPECT_EQ(1, observer.getPosition().y);

    game->reset();

    EXPECT_EQ(PacMan::GameState::Ready, observer.getState());
    EXPECT_EQ(3, observer.getLives());
    EXPECT_EQ(0, observer.getScore());

    game->removeObserver(&observer);
}

TEST(StartMenu, StartButtonReturnsStartAction)
{
    sf::Font font;
    ASSERT_TRUE(loadTestFont(font));
    MenuScreen menu(font, WindowWidth);

    EXPECT_EQ(MenuScreen::Action::Start, menu.click({ WindowWidth / 2.f, 290.f }));
}

TEST(StartMenu, QuitButtonReturnsQuitAction)
{
    sf::Font font;
    ASSERT_TRUE(loadTestFont(font));
    MenuScreen menu(font, WindowWidth);

    EXPECT_EQ(MenuScreen::Action::Quit, menu.click({ WindowWidth / 2.f, 380.f }));
}

TEST(StartMenu, ClickOutsideButtonsReturnsNone)
{
    sf::Font font;
    ASSERT_TRUE(loadTestFont(font));
    MenuScreen menu(font, WindowWidth);

    EXPECT_EQ(MenuScreen::Action::None, menu.click({ 20.f, 20.f }));
}

TEST(GameScreen, StartResetsAndStartsGame)
{
    auto game = PacMan::IGame::createGame();
    GameObserver observer;
    game->addObserver(&observer);

    sf::Font font;
    ASSERT_TRUE(loadTestFont(font));
    GameScreen screen(*game, observer, font);

    game->start();
    game->movePacMan(PacMan::Direction::Right);
    game->addScore(5);

    screen.start();

    EXPECT_EQ(PacMan::GameState::Running, observer.getState());
    EXPECT_EQ(0, observer.getScore());
    EXPECT_EQ(3, observer.getLives());
    EXPECT_EQ(1, observer.getPosition().x);
    EXPECT_EQ(1, observer.getPosition().y);

    game->removeObserver(&observer);
}

TEST(GameScreen, EscapeResetsGameAndReturnsToMenu)
{
    auto game = PacMan::IGame::createGame();
    GameObserver observer;
    game->addObserver(&observer);

    sf::Font font;
    ASSERT_TRUE(loadTestFont(font));
    GameScreen screen(*game, observer, font);
    screen.start();
    game->movePacMan(PacMan::Direction::Right);

    const bool returnToMenu = screen.handleKey(sf::Keyboard::Key::Escape);

    EXPECT_TRUE(returnToMenu);
    EXPECT_EQ(PacMan::GameState::Ready, observer.getState());
    EXPECT_EQ(1, observer.getPosition().x);
    EXPECT_EQ(1, observer.getPosition().y);

    game->removeObserver(&observer);
}

TEST(GameScreen, RRestartsGameWithoutReturningToMenu)
{
    auto game = PacMan::IGame::createGame();
    GameObserver observer;
    game->addObserver(&observer);

    sf::Font font;
    ASSERT_TRUE(loadTestFont(font));
    GameScreen screen(*game, observer, font);
    screen.start();
    game->movePacMan(PacMan::Direction::Right);
    game->addScore(5);

    const bool returnToMenu = screen.handleKey(sf::Keyboard::Key::R);

    EXPECT_FALSE(returnToMenu);
    EXPECT_EQ(PacMan::GameState::Running, observer.getState());
    EXPECT_EQ(0, observer.getScore());
    EXPECT_EQ(1, observer.getPosition().x);
    EXPECT_EQ(1, observer.getPosition().y);

    game->removeObserver(&observer);
}
TEST(GameObserver, LosingLifeWithoutCallbackDoesNotCrash)
{
    auto game = PacMan::IGame::createGame();
    GameObserver observer;   // fara callback setat
    game->addObserver(&observer);

    game->start();
    EXPECT_NO_THROW(game->loseLife());
    EXPECT_EQ(2, observer.getLives());

    game->removeObserver(&observer);
}

TEST(GameObserver, LifeLostCallbackRunsOnlyWhenALifeIsLost)
{
    auto game = PacMan::IGame::createGame();
    GameObserver observer;
    int calls = 0;
    observer.setOnLifeLostCallback([&calls]() { ++calls; });
    game->addObserver(&observer);

    game->start();
    game->loseLife();
    EXPECT_EQ(1, calls);

    game->reset();          // vietile revin la 3: nu e o viata pierduta
    EXPECT_EQ(1, calls);

    game->removeObserver(&observer);
}
