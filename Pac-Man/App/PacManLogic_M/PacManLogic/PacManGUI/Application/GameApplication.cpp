#include "GameApplication.h"
#include "../Screens/MenuScreen.h"
#include "../Screens/GameScreen.h"
#include "../Renderers/Layout.h"

int GameApplication::run() {
    auto game = PacMan::IGame::createGame();
    GameObserver observer;
    game->addObserver(&observer);

    const unsigned width = static_cast<unsigned>(
        game->getMazeWidth() * Layout::CELL_SIZE + 2.f * Layout::WINDOW_MARGIN);
    const unsigned height = static_cast<unsigned>(
        Layout::MAZE_TOP + game->getMazeHeight() * Layout::CELL_SIZE + Layout::WINDOW_MARGIN);

    sf::RenderWindow window(sf::VideoMode({ width, height }), "Pac-Man");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("assets/arial.ttf")) {
        game->removeObserver(&observer);
        return 1;
    }

    MenuScreen menu(font, static_cast<float>(width));
    GameScreen screen(*game, observer, font);
    bool showMenu = true;

    sf::Clock frameClock;

    while (window.isOpen()) {
        float dt = frameClock.restart().asSeconds();

        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                break;
            }

            if (showMenu) {
                if (const auto* m = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (m->button == sf::Mouse::Button::Left) {
                        auto action = menu.click(window.mapPixelToCoords(m->position));
                        if (action == MenuScreen::Action::Quit) {
                            window.close();
                            break;
                        }
                        if (action == MenuScreen::Action::Start) {
                            screen.start();
                            showMenu = false;
                            frameClock.restart();
                        }
                    }
                }
            }
            else if (const auto* k = event->getIf<sf::Event::KeyPressed>()) {
                showMenu = screen.handleKey(k->code);
            }
        }

        if (!window.isOpen())
            break;

        if (showMenu) {
            menu.draw(window);
        }
        else {
            screen.update(dt);
            screen.draw(window);
        }

        window.display();
    }

    game->removeObserver(&observer);
    return 0;
}