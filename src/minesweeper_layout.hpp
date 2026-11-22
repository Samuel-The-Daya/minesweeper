#pragma once
#include <optional>
#include "raylib.h"

namespace Minesweeper {

	struct MinesweeperLayout {

		static constexpr float CellSize = 80.0f; // Width and height of each cell in pixels.
		static constexpr float Left = 20.0f;     // Window x coord of the board's left edge.
		static constexpr float Top = 80.0f;      // Window y coord of the board's top edge.

		static int referenceLineMax;

        static Rectangle board();

        static Rectangle cellRect(int index);

        static std::optional<int> cellAt(Vector2 point);
	};

}