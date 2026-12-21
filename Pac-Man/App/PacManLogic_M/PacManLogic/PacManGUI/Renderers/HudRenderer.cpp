
#include "HudRenderer.h"
#include <string>

HudRenderer::HudRenderer(const sf::Font& f)
    : score_(f, "Score: 0", 24),
    controls_(f, "WASD - Move | R - Restart | ESC - Menu", 18),
    win_(f, "YOU WIN!", 36),
    lost_(f, "GAME OVER", 36)
{
    score_.setPosition({ 15.f, 10.f });
    controls_.setPosition({ 15.f, 45.f });

    win_.setFillColor(sf::Color::Green);
    lost_.setFillColor(sf::Color::Red);
}

void HudRenderer::drawLives(sf::RenderWindow& w, int lives)
{
    const float radius = 14.f;
    const float spacing = 36.f;

    const float startX =
        static_cast<float>(w.getSize().x) - 120.f;

    const float startY = 10.f;

    for (int i = 0; i < PacMan::STARTING_LIVES; i++)
    {
        float x = startX + i * spacing;
        float y = startY;

        // Corpul lui Pac-Man
        sf::CircleShape pacman(radius);

        pacman.setPosition({ x, y });

        if (i < lives)
        {
            pacman.setFillColor(sf::Color::Yellow);
        }
        else
        {
            pacman.setFillColor(sf::Color(55, 55, 55));
        }

        w.draw(pacman);

        // Gura lui Pac-Man
        sf::ConvexShape mouth(3);

        mouth.setPoint(0, { radius, radius });
        mouth.setPoint(1, { radius * 2.f, radius - 9.f });
        mouth.setPoint(2, { radius * 2.f, radius + 9.f });

        mouth.setPosition({ x, y });
        mouth.setFillColor(sf::Color::Black);

        w.draw(mouth);
    }
}

void HudRenderer::draw(sf::RenderWindow& w,
    int score,
    bool won,
    bool lost,
    int lives)
{
    score_.setString("Score: " + std::to_string(score));

    w.draw(score_);
    w.draw(controls_);

    // Afisarea vietilor
    drawLives(w, lives);

    if (won || lost)
    {
        auto& t = lost ? lost_ : win_;

        auto b = t.getLocalBounds();

        t.setOrigin({
            b.position.x + b.size.x / 2.f,
            b.position.y + b.size.y / 2.f
            });

        t.setPosition({
            w.getSize().x / 2.f,
            80.f
            });

        w.draw(t);
    }
}
