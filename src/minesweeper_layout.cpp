#include "minesweeper_layout.hpp"
#include "minesweeper_model.hpp"
#include <cassert> // assert() in cellRect()

namespace Minesweeper {

    Rectangle MinesweeperLayout::board() {
        return { Left, Top, MinesweeperModel::rows * CellSize, MinesweeperModel::collumns * CellSize };
    }

    Rectangle MinesweeperLayout::cellRect(int index, int lineMax) {
        // Assert that the index is valid:
        assert(index >= 0 && index < MinesweeperModel::BoardSize());

        // Make this once display has been made lol
        return { Left + (CellSize * index), Top, CellSize, CellSize };
    }

    std::optional<int> MinesweeperLayout::cellAt(Vector2 point, int lineMax)
    {

        if (CheckCollisionPointRec(point, board())) {

            // Checks which cell is point colliding with
            for (auto i = 0; i < MinesweeperModel::BoardSize(); i++) {

                if (CheckCollisionPointRec(point, cellRect(i, lineMax))) {
                    return i;
                }
            }
        }

        return std::optional<int>();
    }

}
