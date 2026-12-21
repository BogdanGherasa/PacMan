#pragma once

#include "../Controllers/InputController.h"
#include "../Renderers/GameRenderer.h"
#include "../Renderers/PacManRenderer.h"
#include "../Renderers/GhostRenderer.h"
#include "../Renderers/HudRenderer.h"
#include "../Observers/GameObserver.h"

class GameScreen
{
    PacMan::IGame& game;
    GameObserver& observer;

    InputController input;

    GameRenderer maze;
    PacManRenderer pacman;
    GhostRenderer ghostRenderer;
    HudRenderer hud;

public:
    GameScreen(PacMan::IGame& g, GameObserver& o, const sf::Font& f);

    void start();
    bool handleKey(sf::Keyboard::Key key);
    void update(float dt);
    void draw(sf::RenderWindow& w);
};