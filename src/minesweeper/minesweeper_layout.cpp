#include "minesweeper_layout.hpp"
#include "minesweeper_model.hpp"
#include "raylib.h"
#include <cmath>
#include <cassert> // assert() in cellRect()

namespace Minesweeper {

    int MinesweeperLayout::referenceLineMax() {

        return MinesweeperModel::rows();

    }

    Rectangle MinesweeperLayout::board() {
        return { Left, Top, MinesweeperModel::rows() * CellSize, MinesweeperModel::collumns() * CellSize };
    }

    Rectangle MinesweeperLayout::cellRect(int index) {
        // Assert that the index is valid:
        assert(index >= 0 && index < MinesweeperModel::BoardSize());

        // You know I will be honest I got no clue what I typed in here in the past. It works, and apparently the past Samuel knows this better than present Samuel
        // My current assumption is that the cell is given the index and with some math, places it in the actual location of the array if it was a 2D array instead of 1D
        return { Left + (CellSize * (index % MinesweeperLayout::referenceLineMax())), Top + static_cast<int>(CellSize * floor(index / MinesweeperLayout::referenceLineMax())), CellSize, CellSize};
    }

    Rectangle MinesweeperLayout::smileRect()
    {
        return { Left + MinesweeperLayout::board().width + 200, Top, CellSize * 2, CellSize * 2 };
    }

    Rectangle MinesweeperLayout::pauseRect()
    {
        return { Left + MinesweeperLayout::board().width / 2 - (CellSize / 2), Top + MinesweeperLayout::board().height, CellSize, CellSize };
    }

    Rectangle MinesweeperLayout::undoRect() {
        return { Left + MinesweeperLayout::board().width / 2 - (CellSize / 2) + CellSize, Top + MinesweeperLayout::board().height, CellSize, CellSize };
    }

    bool MinesweeperLayout::onRect(Rectangle rect, Vector2 point)
    {
        return CheckCollisionPointRec(point, rect);
    }

    std::optional<int> MinesweeperLayout::cellAt(Vector2 point)
    {

        if (CheckCollisionPointRec(point, board())) {

            // Checks which cell is point colliding with
            for (auto i = 0; i < MinesweeperModel::BoardSize(); i++) {

                if (CheckCollisionPointRec(point, cellRect(i))) {
                    return i;
                }
            }
        }

        return std::nullopt;
    }

}
