#pragma once
#include <optional>
#include "raylib.h"
#include "layout.hpp"

namespace Minesweeper {

	struct MinesweeperLayout : public Base::Layout {

		static constexpr float CellSize = 60.0f;
		static constexpr float Left = 20.0f;
		static constexpr float Top = 80.0f;

		static int referenceLineMax;

        static Rectangle board();

        static Rectangle cellRect(int index);

		static Rectangle smileRect();

		static Rectangle pauseRect();

		static Rectangle undoRect();

		static bool onRect(Rectangle rect, Vector2 point);

        static std::optional<int> cellAt(Vector2 point);
	};

}