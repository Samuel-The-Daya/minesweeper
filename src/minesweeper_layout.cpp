#include "minesweeper_layout.hpp"
#include "minesweeper_model.hpp"
#include <cassert> // assert() in cellRect()

namespace Minesweeper {

    Rectangle MinesweeperLayout::board() {
        return { Left, Top, MinesweeperModel::rows * CellSize, MinesweeperModel::collumns * CellSize };
    }

    Rectangle MinesweeperLayout::cellRect(int index) {
        // Assert that the index is valid:
        assert(index >= 0 && index < MinesweeperModel::BoardSize());

        // Make this once display has been made lol
        return { };
    }

    std::optional<int> MinesweeperLayout::cellAt(Vector2 point)
    {
        return std::optional<int>();
    }

}
