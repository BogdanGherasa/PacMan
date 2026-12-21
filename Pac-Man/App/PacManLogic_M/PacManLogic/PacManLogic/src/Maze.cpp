#include "PacMan/Internal/Maze.h"

#include <string>
#include <utility>

namespace PacMan {

    Maze::Maze() {
        // '#' = perete, '.' = punct, 'o' = power pellet, ' ' = liber.
        const std::vector<std::string> layout = {
     "###################",
     "#o.......#.......o#",
     "#.##.###.#.###.##.#",
     "#.................#",
     "#.##.#.#####.#.##.#",
     "#....#.#   #.#....#",
     "#.##.#.#   #.#.##.#",
     "#.................#",
     "#.##.###.#.###.##.#",
     "#o.......#.......o#",
     "###################"
        };

        grid.reserve(layout.size());

        for (const std::string& row : layout) {
            std::vector<CellType> gridRow;
            gridRow.reserve(row.size());

            for (char cell : row) {
                switch (cell) {
                case '#': gridRow.push_back(CellType::Wall); break;
                case '.': gridRow.push_back(CellType::Dot); break;
                case 'o': gridRow.push_back(CellType::PowerPellet); break;
                default:  gridRow.push_back(CellType::Empty); break;
                }
            }

            grid.push_back(std::move(gridRow));
        }
    }

    bool Maze::isInside(Position position) const noexcept {
        return position.y >= 0 && position.y < getHeight() &&
               position.x >= 0 && position.x < getWidth();
    }

    bool Maze::isWalkable(Position position) const noexcept {
        return isInside(position) && getCellType(position) != CellType::Wall;
    }

    CellType Maze::getCellType(Position position) const noexcept {
        if (!isInside(position)) {
            return CellType::Wall;
        }

        return grid[static_cast<std::size_t>(position.y)]
                   [static_cast<std::size_t>(position.x)];
    }

    void Maze::collectItem(Position position) noexcept {
        if (!isInside(position)) {
            return;
        }

        CellType& cell = grid[static_cast<std::size_t>(position.y)]
                             [static_cast<std::size_t>(position.x)];
        if (cell == CellType::Dot || cell == CellType::PowerPellet) {
            cell = CellType::Empty;
        }
    }

    bool Maze::hasRemainingItems() const noexcept {
        for (const auto& row : grid) {
            for (CellType cell : row) {
                if (cell == CellType::Dot || cell == CellType::PowerPellet) {
                    return true;
                }
            }
        }
        return false;
    }

    int Maze::getWidth() const noexcept {
        return grid.empty() ? 0 : static_cast<int>(grid.front().size());
    }

    int Maze::getHeight() const noexcept {
        return static_cast<int>(grid.size());
    }

}
