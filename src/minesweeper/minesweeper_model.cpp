#include "minesweeper_model.hpp"
#include "minesweeper_layout.hpp"
#include <optional>
#include <vector>
#include "raylib.h"
#include "inputRecord.hpp"

#include <iostream>

namespace Minesweeper {

	// Constructor
	MinesweeperModel::MinesweeperModel()
	{
		setupBoard();
	}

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

	
	void MinesweeperModel::setDifficulty(GameDifficulty difficulty) {
		MinesweeperModel::difficulty = difficulty;
	}

	MinesweeperModel::GameDifficulty MinesweeperModel::Difficulty() {
		return difficulty;
	}

	MinesweeperModel::GameState MinesweeperModel::State() const {

		// Based on what's happening, game switches states

		//Prioritize replaying because during replay game could be losing or winning
		if (replaying) {
			return MinesweeperModel::GameState::Replaying;
		}

		if (lost) {
			return MinesweeperModel::GameState::Lost;
		}

		if (isBoardRevealed()) {
			return MinesweeperModel::GameState::Solved;
		}

		if (paused) {
			return MinesweeperModel::GameState::Paused;
		}

		// If nothing special is happening the game is just playing
		return MinesweeperModel::GameState::Playing;
	}

	int MinesweeperModel::BoardSize()
	{
		return rows() * collumns();
	}

	int MinesweeperModel::leftClicks() const {
		return leftClickAmount;
	}

	int MinesweeperModel::rightClicks() const {
		return rightClickAmount;
	}

	void MinesweeperModel::addLeftClick() {

		leftClickAmount++;

	}

	void MinesweeperModel::addRightClick() {

		rightClickAmount++;

	}

	void MinesweeperModel::firstClick(int index, int lineMax) {
		
		// Clears the vector for a clean setup
		possibleMineLocations.clear();

		// For every index that is not or neighbours with the first click location
		// Gets added to the possible mine locations
		for (auto i = 0; i < BoardSize(); i++) {

			if (i == index - 1 && index % lineMax > 0) {
				continue;
			}

			if (i == index) {
				continue;
			}

			if (i == index + 1 && index % lineMax < lineMax - 1) {
				continue;
			}

			if (i == index - lineMax - 1 && index % lineMax > 0) {
				continue;
			}

			if (i == index - lineMax) {
				continue;
			}

			if (i == index - lineMax + 1 && index % lineMax < lineMax - 1) {
				continue;
			}

			if (i == index + lineMax - 1 && index % lineMax > 0) {
				continue;
			}

			if (i == index + lineMax) {
				continue;
			}

			if (i == index + lineMax + 1 && index % lineMax < lineMax - 1) {
				continue;
			}

			possibleMineLocations.push_back(i);

		}

		// For the amount of the mine count
		// Grabs a random index and turns that cell to a mine
		// Then erases that index from the possible mine location vector
		for (auto i = 0; i < mineCount(); i++) {

			if (possibleMineLocations.size() <= 0) {
				break;
			}

			int bombIndex;

			bombIndex = GetRandomValue(0, possibleMineLocations.size() - 1);


			board[possibleMineLocations[bombIndex]].setBomb();
			initializeNeighbours(possibleMineLocations[bombIndex], MinesweeperLayout::referenceLineMax());

			possibleMineLocations.erase(possibleMineLocations.begin() + bombIndex);

		}

	}

	void MinesweeperModel::incrementTime() {

		// If the player has made an input, then the game starts ticking the timer
		if (State() == MinesweeperModel::GameState::Playing && leftClicks() > 0) {
			timer += GetFrameTime();
		}

		// The replay tick
		if (State() == MinesweeperModel::GameState::Replaying) {

			replayTimer += GetFrameTime();

			// If the replay tick hits the threshold,
			if (replayTimer >= 0.5f) {

				// Checks the recorded input at the replay index and chooses the type of function to run based on that recorded input
				switch (inputQueue[replayIndex].RecordedInput()) {
				case InputRecord::InputType::FirstClick:
					firstClick(MinesweeperLayout::cellAt(inputQueue[replayIndex].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax());
					break;
				case InputRecord::InputType::Reveal:
					reveal(MinesweeperLayout::cellAt(inputQueue[replayIndex].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax());
					break;
				case InputRecord::InputType::Flag:
					flag(MinesweeperLayout::cellAt(inputQueue[replayIndex].RecordedMousePos()).value());
					break;
				case InputRecord::InputType::Chord:
					chord(MinesweeperLayout::cellAt(inputQueue[replayIndex].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax());
					break;
				}

				// Then if the replay index is not at the max, increment the index
				// if it is the max, replaying is over
				if (replayIndex < inputQueue.size() - 1) {
					replayIndex++;
				}
				else {
					replaying = false;
				}

				replayTimer = 0;

			}
		}

	}

	int MinesweeperModel::GetGameTime() const {

		return timer;
	}

	void MinesweeperModel::setupBoard() {

		// Set the randomness seed the game's seed
		SetRandomSeed(seed);

		// Then creates an empty board
		for (auto i = 0; i < BoardSize(); i++) {

			board.push_back(MinesweeperCell{});
		}

	}


	void MinesweeperModel::reset() {

		// Empties the vector
		board.clear();

		// Resets values
		lost = false;
		paused = false;

		replaying = false;
		replayTimer = 0;

		// Empties the recorded inputs
		inputQueue.clear();

		// Reset click counters
		leftClickAmount = 0;
		rightClickAmount = 0;

		timer = 0;

		// Grabs another random seed
		seed = GetRandomValue(0, 314159);

		// Sets up the board
		setupBoard();
	}

	void MinesweeperModel::pause() {

		paused = !paused;
	}

	void MinesweeperModel::undo() {

		// Only allowed to undo back down to the first click and not further
		if (inputQueue.size() <= 2) {
			return;
		}

		// Removes the latest input from the input queue
		inputQueue.erase(inputQueue.end() - 1);
		
		// Resets the lost boolean
		lost = false;
		
		// Clear and make a new empty board
		board.clear();
		setupBoard();

		// Quickly iterate through the entire queue and replays the game
		for (auto i = 0; i < inputQueue.size(); i++) {

			switch (inputQueue[i].RecordedInput()) {
			case InputRecord::InputType::FirstClick:
				firstClick(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax());
				break;
			case InputRecord::InputType::Reveal:
				reveal(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax());
				break;
			case InputRecord::InputType::Flag:
				flag(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value());
				break;
			case InputRecord::InputType::Chord:
				chord(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax());
				break;
			}
		}
	}

	void MinesweeperModel::replay() {

		// Sets the game up to replay

		lost = false;
		replayIndex = 0;

		board.clear();
		setupBoard();
		
		replaying = true;

	}

	void MinesweeperModel::endReplay() {

		// Resets the game and quickly replays the entire game over to the final state

		lost = false;
		replaying = false;
		replayTimer = 0;

		board.clear();
		setupBoard();

		for (auto i = 0; i < inputQueue.size(); i++) {

			switch (inputQueue[i].RecordedInput()) {
			case InputRecord::InputType::FirstClick:
				firstClick(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax());
				break;
			case InputRecord::InputType::Reveal:
				reveal(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax());
				break;
			case InputRecord::InputType::Flag:
				flag(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value());
				break;
			case InputRecord::InputType::Chord:
				chord(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax());
				break;
			}
		}

	}

	void MinesweeperModel::addInputToQueue(InputRecord input) {
	
		inputQueue.push_back(input);

	}

	void MinesweeperModel::reveal(int index, int lineMax) {

		// Only allowed to reveal if there is a cell at the index
		if (!cellAt(index)) {
			return;
		}
		
		// Only allowed to reveal if the cell is not flagged
		if (cellAt(index).value().State() == MinesweeperCell::CellState::Flagged) {
			return;
		}

		// Depending on the cell type,
		// Hidden: reveals it
		// Bomb: lose the game and explode the cell
		// Revealed: nothing 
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

		// if the cell does not have any mines nearby then cascade
		if (cellAt(index).value().NearbyMineCount() == 0) {
			cascade(index, lineMax);
		}

		// Check the board if it is revealed then flag all the mines
		if (isBoardRevealed()) {
			flagAllMines();
		}

	}

	void MinesweeperModel::flag(int index){
	
		// Only allowed to reveal if there is a cell at the index
		if (!cellAt(index)) {
			return;
		}

		// If the cell is not reveal go through its states
		if (!isCellRevealed(index)) {
			board[index].toggleState();
		}

	}

	void MinesweeperModel::chord(int index, int lineMax) {

		// Only allowed to reveal if there is a cell at the index
		if (!cellAt(index)) {
			return;
		}

		// If cell is revealed and a has flags nearby that equals to the number of mines nearby, then cascade avoiding the flagged cells(which is chording)
		if (isCellRevealed(index) &&
			numberOfFlagNeighbours(index, lineMax) == cellAt(index).value().NearbyMineCount()) {

			cascade(index, lineMax);
		
		}

	}

	void MinesweeperModel::initializeNeighbours(int index, int lineMax) {

		// Increment each of the cell's neighbours of their mine counters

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

		// Reveals all of the neighbours around the cell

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

	int MinesweeperModel::cellsFlagged() const {

		// Counts how many cells are flagged by iterating through the board

		int flaggedCounter{};
		for (auto i = 0; i < BoardSize(); i++) {

			if (!cellAt(i)) {
				continue;
			}

			if (cellAt(i).value().State() == MinesweeperCell::CellState::Flagged) {
				flaggedCounter++;
			}
		}

		return flaggedCounter;
	}

	int MinesweeperModel::numberOfFlagNeighbours(int index, int lineMax) const
	{
		// Checks each of the cell's neighbours and returns the amount of flagged nearby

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

		// Flag all mines

		for (auto i = 0; i < board.size(); i++) {

			if (!cellAt(i))
				continue;

			if (cellAt(i).value().Type() == MinesweeperCell::Cell::Bomb) {
				board[i].flag();
			}
		}
	}

	std::optional<MinesweeperCell> MinesweeperModel::cellAt(int index) const {

		if (isIndexValid(index)) {
			return board[index];
		}

		return std::nullopt;
	}

	constexpr bool MinesweeperModel::isIndexValid(int index) {
		return index >= 0 && index < BoardSize();
	}

	bool MinesweeperModel::isCellRevealed(int index) const {

		if (!cellAt(index)) {
			return false;
		}

		return (cellAt(index).value().Type() == MinesweeperCell::Cell::Revealed) ? true: false;
	}

	bool MinesweeperModel::isBoardRevealed() const {

		// Cell counter only iterates if the for loop iterates through an unrevealed normal cell
		// If the cell counter is zero it means, every unrevealed cell is a bomb

		int cellCounter{ 0 };

		for (auto i = 0; i < board.size(); i++) {

			if (!cellAt(i))
				continue;

			if (!isCellRevealed(i) && cellAt(i).value().Type() != MinesweeperCell::Cell::Bomb) {
				cellCounter++;
			}
		}

		return (cellCounter == 0) ? true : false;
	}
}