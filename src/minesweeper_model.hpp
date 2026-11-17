#pragma once

#include <vector>
#include "minesweeper_cell.hpp"


namespace Minesweeper {

	class MinesweeperModel {

		static int rows;
		static int collumns;
		static int mineCount;

		enum class GameState { Playing, Paused, Solved, Lost };

		void reset();

		bool isSolved();

		GameState state() const;

		MinesweeperCell cellAt(int index) const;

	private:

		std::vector<MinesweeperCell> board;

		bool setupBoard() const;

		static constexpr int isIndexValid(int index);

		bool isCellRevealed(int index) const;

		bool isBoardRevealed() const;

	};
}