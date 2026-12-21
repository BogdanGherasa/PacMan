#include "MenuScreen.h"
#include <cmath>

namespace
{
    const sf::Color BackgroundColor(10, 10, 35);
    const sf::Vector2f ButtonSize{ 240.f, 60.f };
    constexpr float PacManRadius = 35.f;

    // Centreaza un text in punctul (x, y).
    void center(sf::Text& text, float x, float y)
    {
        const auto bounds = text.getLocalBounds();
        text.setOrigin({ bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f });
        text.setPosition({ x, y });
    }
}

MenuScreen::MenuScreen(const sf::Font& font, float width)
    : title(font, "PAC-MAN", 48),
      startText(font, "START GAME", 26),
      quitText(font, "QUIT", 26),
      startButton(ButtonSize),
      quitButton(ButtonSize),
      pacman(PacManRadius, 60)
{
    const float centerX = width / 2.f;

    // Titlul
    title.setFillColor(sf::Color::Yellow);
    title.setStyle(sf::Text::Bold);
    center(title, centerX, 120.f);

    // Butonul START
    startButton.setPosition({ centerX - ButtonSize.x / 2.f, 260.f });
    startButton.setFillColor(sf::Color(255, 215, 0));
    startText.setFillColor(sf::Color::Black);
    center(startText, centerX, 290.f);

    // Butonul QUIT
    quitButton.setPosition({ centerX - ButtonSize.x / 2.f, 350.f });
    quitButton.setFillColor(sf::Color(70, 70, 90));
    center(quitText, centerX, 380.f);

    // Pac-Man-ul animat de sub titlu
    pacman.setPosition({ centerX - PacManRadius, 165.f });
    pacman.setFillColor(sf::Color::Yellow);
    mouth.setPointCount(3);
    mouth.setPosition(pacman.getPosition());
    mouth.setFillColor(BackgroundColor);
}

MenuScreen::Action MenuScreen::click(sf::Vector2f point) const
{
    if (startButton.getGlobalBounds().contains(point))
        return Action::Start;

    if (quitButton.getGlobalBounds().contains(point))
        return Action::Quit;

    return Action::None;
}

void MenuScreen::draw(sf::RenderWindow& window)
{
    window.clear(BackgroundColor);

    // Gura se deschide si se inchide in timp
    const float opening = 3.f + (std::sin(clock.getElapsedTime().asSeconds() * 6.f) + 1.f) * 11.5f;
    mouth.setPoint(0, { PacManRadius, PacManRadius });
    mouth.setPoint(1, { 2.f * PacManRadius, PacManRadius - opening });
    mouth.setPoint(2, { 2.f * PacManRadius, PacManRadius + opening });

    window.draw(title);
    window.draw(pacman);
    window.draw(mouth);
    window.draw(startButton);
    window.draw(startText);
    window.draw(quitButton);
    window.draw(quitText);
}
