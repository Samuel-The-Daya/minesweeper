#include "minesweeper_model.hpp"
#include "minesweeper_cell.hpp"
#include <optional>
#include <vector>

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

	std::optional<MinesweeperCell> MinesweeperModel::cellAt(int index) const {

		if (isIndexValid) {
			return board[index];
		}

		return std::nullopt;
	}
	void MinesweeperModel::chord(MinesweeperCell cell) const {
	}

	void MinesweeperModel::initializeNeighbours(int index) {

		if (!cellAt(index - 1)) {

		}

		if (!cellAt(index + 1)) {

		}

		if (!cellAt(index - collumns - 1)) {

		}

		if (!cellAt(index - collumns)) {

		}

		if (!cellAt(index - collumns + 1)) {

		}

		if (!cellAt(index + collumns - 1)) {

		}

		if (!cellAt(index + collumns)) {

		}

		if (!cellAt(index + collumns + 1)) {

		}

	}

	void MinesweeperModel::cascade(int index) {
	}

	bool MinesweeperModel::setupBoard() const {
		return false;
	}

	constexpr bool MinesweeperModel::isIndexValid(int index) {
		return index >= 0 && index < rows * collumns;
	}

	bool MinesweeperModel::isCellRevealed(int index) const {
		if (!cellAt(index)) {
			return false;
		}

		return cellAt(index).value().Revealed();
	}

	bool MinesweeperModel::isBoardRevealed() const {
		int cellCounter{ 0 };

		for (auto i = 0; i < rows * board.size(); i++) {

			if (!cellAt(i))
				continue;

			if (cellAt(i).value().Revealed() && cellAt(i).value().Type() != MinesweeperCell::Cell::Bomb) {
				cellCounter++;
			}
		}

		return (cellCounter == board.size() - mineCount) ? true : false;
	}
}