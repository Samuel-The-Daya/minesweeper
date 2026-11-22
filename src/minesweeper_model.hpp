#pragma once

#include <vector>
#include "minesweeper_cell.hpp"
#include <optional>


namespace Minesweeper {

	class MinesweeperModel {
	public:

		static int rows;
		static int collumns;
		static int mineCount;

		static constexpr int BoardSize();

		enum class GameState { Playing, Paused, Solved, Lost };

		void setupBoard();

		void reset();

		GameState State() const;

		std::optional<MinesweeperCell> cellAt(int index) const;

		void chord(int index, int lineMax);

		void reveal(int index, int lineMax);

		void flag(int index);

	private:

		bool lost{ false };

		std::vector<MinesweeperCell> board;

		void initializeNeighbours(int index, int lineMax);

		void cascade(int index, int lineMax);

		int numberOfFlagNeighbours(int index, int lineMax) const;

		static constexpr bool isIndexValid(int index);

		bool isCellRevealed(int index) const;

		bool isBoardRevealed() const;

	};
}