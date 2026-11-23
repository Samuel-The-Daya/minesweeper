#include "minesweeper_model.hpp"
#include "minesweeper_cell.hpp"
#include "minesweeper_layout.hpp"
#include <optional>
#include <vector>
#include "raylib.h"

namespace Minesweeper {

	int MinesweeperModel::rows() {
		switch (Difficulty()) {
		case GameDifficulty::Beginner:
			return 9;
		case GameDifficulty::Intermediate:
			return 16;
		case GameDifficulty::Expert:
			return 30;
		case GameDifficulty::Samuel:
			return 2;
		}
	}
	int MinesweeperModel::collumns() {
		switch (Difficulty()) {
		case GameDifficulty::Beginner:
			return 9;
		case GameDifficulty::Intermediate:
			return 16;
		case GameDifficulty::Expert:
			return 16;
		case GameDifficulty::Samuel:
			return 2;
		}
	}
	int MinesweeperModel::mineCount() {
		switch (Difficulty()) {
		case GameDifficulty::Beginner:
			return 10;
		case GameDifficulty::Intermediate:
			return 40;
		case GameDifficulty::Expert:
			return 99;
		case GameDifficulty::Samuel:
			return 1;
		}
	}

	int MinesweeperModel::BoardSize()
	{
		return rows() * collumns();
	}

	void MinesweeperModel::reset() {

		board.clear();
		lost = false;
		setupBoard();
	}

	MinesweeperModel::GameDifficulty MinesweeperModel::Difficulty() {
		return { GameDifficulty::Beginner };
	}

	MinesweeperModel::GameState MinesweeperModel::State() const {

		if (lost) {
			return MinesweeperModel::GameState::Lost;
		}

		if (isBoardRevealed()) {
			return MinesweeperModel::GameState::Solved;
		}

		return MinesweeperModel::GameState::Playing;
	}

	std::optional<MinesweeperCell> MinesweeperModel::cellAt(int index) const {

		if (isIndexValid(index)) {
			return board[index];
		}

		return std::nullopt;
	}

	void MinesweeperModel::reveal(int index, int lineMax) {

		if (!cellAt(index)) {
			return;
		}
		

		if (cellAt(index).value().State() == MinesweeperCell::CellState::Flagged) {
			return;
		}

		switch (cellAt(index).value().Type()) {
		case MinesweeperCell::Cell::Hidden:
			board[index].reveal();
			break;
		case MinesweeperCell::Cell::Bomb:
			lost = true;
			board[index].detonate();
			return;
		case MinesweeperCell::Cell::Revealed:
			return;
		}

		if (cellAt(index).value().NearbyMineCount() == 0) {
			cascade(index, lineMax);
		}

		if (isBoardRevealed()) {
			flagAllMines();
		}

	}

	void MinesweeperModel::flag(int index){

		if (!cellAt(index)) {
			return;
		}

		if (isCellRevealed(index)) {
			board[index].toggleState();
		}

	}

	void MinesweeperModel::chord(int index, int lineMax) {

		if (!cellAt(index)) {
			return;
		}

		if (cellAt(index).value().Type() == MinesweeperCell::Cell::Revealed && 
			cellAt(index).value().State() != MinesweeperCell::CellState::Flagged &&
			numberOfFlagNeighbours(index, lineMax) == cellAt(index).value().NearbyMineCount()) {

			cascade(index, lineMax);
		
		}

	}

	void MinesweeperModel::initializeNeighbours(int index, int lineMax) {

		if (cellAt(index - 1) && index % lineMax > 0) {
			board[index - 1].increaseCount();
		}

		if (cellAt(index + 1) && index % lineMax < lineMax - 1) {
			board[index + 1].increaseCount();
		}

		if (cellAt(index - lineMax - 1) && index % lineMax > 0) {
			board[index - lineMax - 1].increaseCount();
		}

		if (cellAt(index - lineMax)) {
			board[index - lineMax].increaseCount();
		}

		if (cellAt(index - lineMax + 1) && index % lineMax < lineMax - 1) {
			board[index - lineMax + 1].increaseCount();
		}

		if (cellAt(index + lineMax - 1) && index % lineMax > 0) {
			board[index + lineMax - 1].increaseCount();
		}

		if (cellAt(index + lineMax)) {
			board[index + lineMax].increaseCount();
		}

		if (cellAt(index + lineMax + 1) && index % lineMax < lineMax - 1) {
			board[index + lineMax + 1].increaseCount();
		}

	}

	void MinesweeperModel::cascade(int index, int lineMax) {

		if (cellAt(index - 1) && index % lineMax > 0) {
			reveal(index - 1, lineMax);
		}

		if (cellAt(index + 1) && index % lineMax < lineMax - 1) {
			reveal(index + 1, lineMax);
		}

		if (cellAt(index - lineMax - 1) && index % lineMax > 0) {
			reveal(index - lineMax - 1, lineMax);
		}

		if (cellAt(index - lineMax)) {
			reveal(index - lineMax, lineMax);
		}

		if (cellAt(index - lineMax + 1) && index % lineMax < lineMax - 1) {
			reveal(index - lineMax + 1, lineMax);
		}

		if (cellAt(index + lineMax - 1) && index % lineMax > 0) {
			reveal(index + lineMax - 1, lineMax);
		}

		if (cellAt(index + lineMax)) {
			reveal(index + lineMax, lineMax);
		}

		if (cellAt(index + lineMax + 1) && index % lineMax < lineMax - 1) {
			reveal(index + lineMax + 1, lineMax);
		}
	}

	void MinesweeperModel::setupBoard() {

		int minePlaced{ 0 };

		for (auto i = 0; i < BoardSize(); i++) {

			board.push_back(MinesweeperCell{});
		}

		for (auto i = 0; i < mineCount(); i++) {

			int bombIndex{ GetRandomValue(0, BoardSize()) };

			if (cellAt(bombIndex)) {
				board[bombIndex].setBomb();
				initializeNeighbours(bombIndex, MinesweeperLayout::referenceLineMax);
			}


		}

	}

	int MinesweeperModel::numberOfFlagNeighbours(int index, int lineMax) const
	{
		int flagCounter{ 0 };

		if (!cellAt(index)) {
			return -1;
		}

		if (cellAt(index - 1) && index % lineMax > 0) {
			if (cellAt(index - 1).value().State() == MinesweeperCell::CellState::Flagged) {
				flagCounter++;
			}
		}

		if (cellAt(index + 1) && index % lineMax < lineMax - 1) {
			if (cellAt(index + 1).value().State() == MinesweeperCell::CellState::Flagged) {
				flagCounter++;
			}
		}

		if (cellAt(index - lineMax - 1) && index % lineMax > 0) {
			if (cellAt(index - lineMax - 1).value().State() == MinesweeperCell::CellState::Flagged) {
				flagCounter++;
			}
		}

		if (cellAt(index - lineMax)) {
			if (cellAt(index - lineMax).value().State() == MinesweeperCell::CellState::Flagged) {
				flagCounter++;
			}
		}

		if (cellAt(index - lineMax + 1) && index % lineMax < lineMax - 1) {
			if (cellAt(index - lineMax + 1).value().State() == MinesweeperCell::CellState::Flagged) {
				flagCounter++;
			}
		}

		if (cellAt(index + lineMax - 1) && index % lineMax > 0) {
			if (cellAt(index + lineMax - 1).value().State() == MinesweeperCell::CellState::Flagged) {
				flagCounter++;
			}
		}

		if (cellAt(index + lineMax)) {
			if (cellAt(index + lineMax).value().State() == MinesweeperCell::CellState::Flagged) {
				flagCounter++;
			}
		}

		if (cellAt(index + lineMax + 1) && index % lineMax < lineMax - 1) {
			if (cellAt(index + lineMax + 1).value().State() == MinesweeperCell::CellState::Flagged) {
				flagCounter++;
			}
		}

		return flagCounter;
	}

	void MinesweeperModel::flagAllMines() {
		for (auto i = 0; i < board.size(); i++) {

			if (!cellAt(i))
				continue;

			if (cellAt(i).value().Type() == MinesweeperCell::Cell::Bomb) {
				board[i].flag();
			}
		}
	}

	constexpr bool MinesweeperModel::isIndexValid(int index) {
		return index >= 0 && index < BoardSize();
	}

	bool MinesweeperModel::isCellRevealed(int index) const {

		if (!cellAt(index)) {
			return false;
		}

		return (cellAt(index).value().Type() != MinesweeperCell::Cell::Revealed) ? true: false;
	}


	// KYLE HOW DOES THIS WORK IDK HOW I AM A GENIUS?????
	// DO NOT TOUCH THIS CODE AT ALL THIS IS THE BEST CODE ALIVE
	// THIS THING IS ALIVE I DO NOT UNDERSTAND IT THIS DOES ITS OWN THING
	// THE NUMBERS DONT MAKE SENSE BRO
	// WHAT THE KECK DOES THIS DO BRO
	// IM LOSING MY MIND WHAT IS THIS THING????
	bool MinesweeperModel::isBoardRevealed() const {
		int cellCounter{ 0 };

		for (auto i = 0; i < board.size(); i++) {

			if (!cellAt(i))
				continue;

			if (isCellRevealed(i) && cellAt(i).value().Type() != MinesweeperCell::Cell::Bomb) {
				cellCounter++;
			}
		}

		return (cellCounter == 0) ? true : false;
	}
}