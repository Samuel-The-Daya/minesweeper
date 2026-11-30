#pragma once

namespace Minesweeper {
	class MinesweeperCell {
	public:

		enum class Cell { Hidden, Bomb, Revealed, Detonated };
		enum class CellState { Empty, Flagged, Confused };

		Cell Type() const;

		CellState State() const;

		int NearbyMineCount() const;

		void detonate();

		void setBomb();

		void reveal();

		void toggleState();

		void flag();

		void increaseCount();


	private:
		Cell type { Cell::Hidden };
		CellState state{ CellState::Empty };
		int minesNearby{ 0 };

	};

}