#include "minesweeper_cell.hpp"

namespace Minesweeper {

	MinesweeperCell::Cell MinesweeperCell::Type() const
	{
		return MinesweeperCell::type;
	}

	MinesweeperCell::CellState MinesweeperCell::State() const {
		return MinesweeperCell::state;
	}

	int MinesweeperCell::NearbyMineCount() const {
		return MinesweeperCell::minesNearby;
	}

	void MinesweeperCell::detonate() {

		type = MinesweeperCell::Cell::Detonated;

	}

	void MinesweeperCell::setBomb() {

		type = MinesweeperCell::Cell::Bomb;

	}

	void MinesweeperCell::reveal() {

		type = MinesweeperCell::Cell::Revealed;
		state = MinesweeperCell::CellState::Empty;
	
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

	void MinesweeperCell::flag()
	{
		state = CellState::Flagged;
	}

	void MinesweeperCell::increaseCount() {
		minesNearby++;
	}
}
