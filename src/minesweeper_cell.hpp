#pragma once

namespace Minesweeper {
	struct MinesweeperCell {
	public:
		enum class Cell { Empty, Bomb };
		enum class CellState { Hidden, Flagged, Confused };

		MinesweeperCell(Cell type);


		Cell Type() const;
		CellState State() const;

		int NearbyMineCount() const;

		bool Revealed() const;

		bool reveal() const;

		void toggleState();

		void increaseCount();


	private:
		Cell type;
		CellState state{ CellState::Hidden };
		bool revealed{ false };
		int minesNearby{ 0 };

	};

}