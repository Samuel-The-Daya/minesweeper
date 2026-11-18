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

		GameState State() const;

		MinesweeperCell cellAt(int index) const;

		void chord(MinesweeperCell cell) const;

	private:

		std::vector<MinesweeperCell> board;

		int countMines(MinesweeperCell cell) const;

		void cascade(MinesweeperCell cell) const;

		bool setupBoard() const;

		static constexpr int isIndexValid(int index);

		bool isCellRevealed(int index) const;

		bool isBoardRevealed() const;

	};
}