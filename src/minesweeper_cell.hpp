#pragma once

namespace Minesweeper {
	struct MinesweeperCell {
	public:
		enum class Cell { Hidden, Bomb, Revealed };
		enum class CellState { Empty, Flagged, Confused };

		MinesweeperCell(Cell type);


		Cell Type() const;

		CellState State() const;

		int NearbyMineCount() const;

		void setBomb();

		void reveal();

		void toggleState();

		void increaseCount();


	private:
		Cell type;
		CellState state{ CellState::Empty };
		int minesNearby{ 0 };

	};

}