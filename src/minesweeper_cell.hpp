#pragma once

namespace Minesweeper {
	struct MinesweeperCell {
	public:
		enum class Cell { Empty, Bomb, Revealed };
		enum class CellState { Hidden, Flagged, Confused };

		MinesweeperCell(Cell type);


		Cell Type() const;
		CellState State() const;

		int NearbyMineCount() const;

		void reveal();

		void toggleState();

		void increaseCount();


	private:
		Cell type;
		CellState state{ CellState::Hidden };
		int minesNearby{ 0 };

	};

}