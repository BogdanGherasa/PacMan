#pragma once

#include <vector>

#include "PacMan/API/GameAPI.h"

namespace PacMan {

    class Maze {
    private:
        std::vector<std::vector<CellType>> grid;

    public:
        Maze();

        bool isInside(Position position) const noexcept;
        bool isWalkable(Position position) const noexcept;
        CellType getCellType(Position position) const noexcept;
        void collectItem(Position position) noexcept;
        bool hasRemainingItems() const noexcept;

        int getWidth() const noexcept;
        int getHeight() const noexcept;
    };

}
