#pragma once

namespace Minesweeper {
	class MinesweeperCell {

		enum class Cell { Empty, Bomb };
		enum class CellState { Hidden, Flagged, Confused };

		CellState state() const;

		bool reveal() const;

		bool chorded() const;

		void toggleState();


	private:

		int checkNeighbours(int index, int max) const;

		bool cascade() const;

	};

}