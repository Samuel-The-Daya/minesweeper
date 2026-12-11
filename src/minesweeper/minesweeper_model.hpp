#pragma once

#include <vector>
#include "minesweeper_cell.hpp"
#include "model.hpp"
#include "inputRecord.hpp"
#include <optional>


namespace Minesweeper {

	class MinesweeperModel {
	public:

		MinesweeperModel();

		static int rows();
		static int collumns();
		static int mineCount();

		int leftClicks() const;
		int rightClicks() const;

		void addLeftClick();
		void addRightClick();

		void firstClick(int index, int lineMax);

		static int BoardSize();

		enum class GameState { Playing, Paused, Solved, Lost, Replaying };
		enum class GameDifficulty { Beginner, Intermediate, Expert, Samuel};

		void setDifficulty(GameDifficulty difficulty);

		void setupBoard();

		void pause();

		void reset();

		void undo();

		void replay();

		void addInputToQueue(InputRecord input);

		static GameDifficulty Difficulty();

		GameState State() const;

		std::optional<MinesweeperCell> cellAt(int index) const;

		void chord(int index, int lineMax);

		void reveal(int index, int lineMax);

		void flag(int index);

		int cellsFlagged() const;

		void incrementTime();

		int GetGameTime() const;

		void endReplay();

	private:

		bool lost{ false };
		bool paused{ false };
		bool replaying{ false };

		int leftClickAmount{ 0 };
		int rightClickAmount{ 0 };

		int seed{ GetRandomValue(0, 314159) };

		float timer{ 0 };
		int replayIndex{ 0 };
		float replayTimer{ 0 };

		inline static GameDifficulty difficulty{GameDifficulty::Beginner};

		std::vector<MinesweeperCell> board;

		std::vector<int> possibleMineLocations;

		std::vector<InputRecord> inputQueue;

		void initializeNeighbours(int index, int lineMax);

		void cascade(int index, int lineMax);

		int numberOfFlagNeighbours(int index, int lineMax) const;

		void flagAllMines();

		static constexpr bool isIndexValid(int index);

		bool isCellRevealed(int index) const;

		bool isBoardRevealed() const;

	};
}