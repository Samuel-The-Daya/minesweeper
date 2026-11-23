#pragma once
#include <optional>
#include "raylib.h"

namespace Minesweeper {

	struct MinesweeperLayout {

		static constexpr float CellSize = 40.0f;
		static constexpr float Left = 20.0f;
		static constexpr float Top = 80.0f;

		static int referenceLineMax;

        static Rectangle board();

        static Rectangle cellRect(int index);

        static std::optional<int> cellAt(Vector2 point);
	};

}