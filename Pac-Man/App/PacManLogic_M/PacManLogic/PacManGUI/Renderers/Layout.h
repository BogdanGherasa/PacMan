#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include "PacMan/API/GameAPI.h"

// Dimensiunile labirintului pe ecran, folosite de toate rendererele si de fereastra.
namespace Layout
{
    inline constexpr float CELL_SIZE = 50.f;      // latura unei celule, in pixeli
    inline constexpr float MAZE_TOP = 100.f;      // spatiul de sus, pentru scor si vieti
    inline constexpr float WINDOW_MARGIN = 40.f;  // marginea din stanga, dreapta si jos
    inline constexpr float SPRITE_PADDING = 5.f;  // Pac-Man si fantomele sunt putin mai mici decat celula

    // Coltul stanga-sus al unei celule, cu labirintul centrat pe orizontala.
    inline sf::Vector2f cellTopLeft(const sf::RenderWindow& window, PacMan::Position cell, int mazeWidth)
    {
        const float offsetX = (static_cast<float>(window.getSize().x) - mazeWidth * CELL_SIZE) / 2.f;
        return { offsetX + cell.x * CELL_SIZE, MAZE_TOP + cell.y * CELL_SIZE };
    }
}
