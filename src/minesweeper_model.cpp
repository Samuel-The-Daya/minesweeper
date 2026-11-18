#include "minesweeper_model.hpp"
#include "minesweeper_cell.hpp"

namespace Minesweeper {

	void MinesweeperModel::reset() {
		// Lol implement reset here bro
	}

	MinesweeperModel::GameState MinesweeperModel::State() const {

		if (MinesweeperModel::isBoardRevealed()) {
			return MinesweeperModel::GameState::Solved;
		}

		return MinesweeperModel::GameState::Playing;
	}

	//MinesweeperCell MinesweeperModel::cellAt(int index) const {

	//}
}