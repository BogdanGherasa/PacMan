#include "GameScreen.h"
#include <array>

GameScreen::GameScreen(
    PacMan::IGame& g,
    GameObserver& o,
    const sf::Font& f)
    : game(g), observer(o), hud(f)
{
    observer.setOnLifeLostCallback([this]() {
        input.reset();
        pacman.setDirection(PacMan::Direction::Right);
        });
}

void GameScreen::start()
{
    game.reset();
    game.start();
    input.reset();
    pacman.setDirection(PacMan::Direction::Right);
}

bool GameScreen::handleKey(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Escape)
    {
        game.reset();
        return true;
    }

    if (key == sf::Keyboard::Key::R)
    {
        start();
        return false;
    }

    if (observer.getState() == PacMan::GameState::Running)
    {
        input.handleKey(key);
    }

    return false;
}

void GameScreen::update(float dt)
{
    if (observer.getState() == PacMan::GameState::Running)
    {
        input.update(game, pacman);
        game.update(dt);
    }
}

void GameScreen::draw(sf::RenderWindow& w)
{
    w.clear(sf::Color::Black);

    // Desenarea hartii
    maze.drawMaze(w, game);

    // Culorile normale ale fantomelor
    const std::array<sf::Color, 4> colors
    {
        sf::Color::Red,
        sf::Color(255, 184, 232),
        sf::Color::Cyan,
        sf::Color(255, 165, 0)
    };

    const sf::Color frightenedColor(25, 25, 166);
    const bool powerUpActive = game.isPowerUpActive();

    // Desenarea fantomelor din API
    const auto& ps = game.getGhostPositions();
    for (std::size_t i = 0; i < ps.size(); ++i)
    {
        sf::Color ghostColor = powerUpActive
            ? frightenedColor
            : colors[i % colors.size()];

        ghostRenderer.drawGhost(
            w,
            ps[i],
            game.getMazeWidth(),
            ghostColor
        );
    }

    // Desenarea lui Pac-Man (directia e deja setata de input.update)
    pacman.draw(
        w,
        observer.getPosition(),
        game.getMazeWidth()
    );

    // Afisarea scorului si a vietilor
    const auto state = observer.getState();
    hud.draw(
        w,
        observer.getScore(),
        state == PacMan::GameState::Won,
        state == PacMan::GameState::Lost,
        observer.getLives()
    );
}