#include "minesweeper_cell.hpp"

namespace Minesweeper {
	MinesweeperCell::MinesweeperCell(Cell type) : type{type}
	{

	}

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

	void MinesweeperCell::setBomb() {

		type = MinesweeperCell::Cell::Bomb;

	}

	void MinesweeperCell::reveal() {
		type = MinesweeperCell::Cell::Revealed;
	}

	void MinesweeperCell::toggleState() {
		switch (state) {
		case CellState::Empty:
			state = CellState::Flagged;
			return;
		case CellState::Flagged:
			state = CellState::Confused;
			return;
		case CellState::Confused:
			state = CellState::Empty;
			return;
		}
	}

	void MinesweeperCell::increaseCount() {
		minesNearby++;
	}
}
