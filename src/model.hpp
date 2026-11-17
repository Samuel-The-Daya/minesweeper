#pragma once
#include <array>

namespace Minesweeper {

	class MinesweeperModel {

		static int BoardSize;

		enum class GameState { Playing, Paused, Solved, Lost };

		void reset();

		bool isSolved();

		GameState state() const;

		MinesweeperCell cellAt(int index) const;

	};

	class MinesweeperCell {

		enum class Cell { Empty, Bomb };
		enum class CellState { Hidden, Flagged, Confused };

		CellState state() const;

		bool reveal() const;

		void toggleState();

	};

}