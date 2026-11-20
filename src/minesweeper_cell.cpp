#include "minesweeper_cell.hpp"

namespace Minesweeper {

	MinesweeperCell::Cell MinesweeperCell::Type() const
	{
		return type;
	}

	MinesweeperCell::CellState MinesweeperCell::State() const {
		return state;
	}

	int MinesweeperCell::NearbyMineCount() const {
		return minesNearby;
	}

	bool MinesweeperCell::Revealed() const
	{
		return revealed;
	}

	bool MinesweeperCell::reveal() const {
		return (type == Cell::Bomb) ? true : false;
	}

	void MinesweeperCell::toggleState() {
		switch (state) {
		case CellState::Hidden:
			state = CellState::Flagged;
			return;
		case CellState::Flagged:
			state = CellState::Confused;
			return;
		case CellState::Confused:
			state = CellState::Hidden;
			return;
		}
	}

	void MinesweeperCell::increaseCount() {
		minesNearby++;
	}
}
