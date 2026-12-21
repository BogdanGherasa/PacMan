#pragma once

namespace PacMan {

    enum class Direction {
        Up,
        Down,
        Left,
        Right,
        None
    };

    enum class CellType {
        Wall,
        Empty,
        Dot,
        PowerPellet
    };

    enum class GameState {
        Ready,
        Running,
        Won,
        Lost
    };

}
