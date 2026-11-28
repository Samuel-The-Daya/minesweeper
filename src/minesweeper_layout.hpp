#pragma once
#include <optional>
#include "raylib.h"

namespace Minesweeper {

	struct MinesweeperLayout {

		static constexpr float CellSize = 60.0f;
		static constexpr float Left = 20.0f;
		static constexpr float Top = 80.0f;

		static int referenceLineMax;

        static Rectangle board();

        static Rectangle cellRect(int index);

		static Rectangle smileRect();

		static Rectangle pauseRect();

		static Rectangle undoRect();

		static Rectangle replayRect();

		static bool onSmiley(Vector2 point);

		static bool onPause(Vector2 point);

		static bool onUndo(Vector2 point);

		static bool onReplay(Vector2 point);

        static std::optional<int> cellAt(Vector2 point);
	};

}