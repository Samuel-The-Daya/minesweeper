#pragma once

namespace Minesweeper {
	class MinesweeperCell {

		enum class Cell { Empty, Bomb };
		enum class CellState { Hidden, Flagged, Confused };

		MinesweeperCell(Cell type);

		CellState State() const;

		bool reveal() const;

		void toggleState();


	private:

		Cell type;
		CellState state{ CellState::Hidden };

	};

}