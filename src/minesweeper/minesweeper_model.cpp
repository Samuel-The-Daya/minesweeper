#include "minesweeper_model.hpp"
#include "minesweeper_layout.hpp"
#include <optional>
#include <vector>
#include "raylib.h"
#include "inputRecord.hpp"

namespace Minesweeper {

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
		reset();
	}

	MinesweeperModel::GameDifficulty MinesweeperModel::Difficulty() {
		return difficulty;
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

		possibleMineLocations.clear();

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

		for (auto i = 0; i < mineCount(); i++) {

			if (possibleMineLocations.size() <= 0) {
				break;
			}

			int bombIndex;

			bombIndex = GetRandomValue(0, possibleMineLocations.size() - 1);
			
			
			board[possibleMineLocations[bombIndex]].setBomb();
			initializeNeighbours(possibleMineLocations[bombIndex], MinesweeperLayout::referenceLineMax);

			possibleMineLocations.erase(possibleMineLocations.begin() + bombIndex);

		}

	}

	int MinesweeperModel::BoardSize()
	{
		return rows() * collumns();
	}

	void MinesweeperModel::reset() {

		board.clear();

		lost = false;
		paused = false;

		replaying = false;
		replayTimer = 0;
		inputQueue.clear();


		leftClickAmount = 0;
		rightClickAmount = 0;

		timer = 0;

		seed = GetRandomValue(0, 314159);

		setupBoard();
	}

	void MinesweeperModel::undo() {

		if (inputQueue.size() <= 2) {
			return;
		}

		inputQueue.erase(inputQueue.end() - 1);
		
		lost = false;
		
		board.clear();
		setupBoard();

		for (auto i = 0; i < inputQueue.size(); i++) {

			switch (inputQueue[i].RecordedInput()) {
			case InputRecord::InputType::FirstClick:
				firstClick(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax);
				break;
			case InputRecord::InputType::Reveal:
				reveal(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax);
				break;
			case InputRecord::InputType::Flag:
				flag(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value());
				break;
			case InputRecord::InputType::Chord:
				chord(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax);
				break;
			}
		}
	}

	void MinesweeperModel::replay() {

		lost = false;
		replayIndex = 0;

		board.clear();
		setupBoard();
		
		replaying = true;

	}

	void MinesweeperModel::addInputToQueue(InputRecord input) {
	
		inputQueue.push_back(input);

	}

	MinesweeperModel::GameState MinesweeperModel::State() const {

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

		if (!isCellRevealed(index)) {
			board[index].toggleState();
		}

	}

	int MinesweeperModel::cellsFlagged() const {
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

	void MinesweeperModel::incrementTime() {
		
		if (State() == MinesweeperModel::GameState::Playing && leftClicks() > 0) {
			timer += GetFrameTime();
		}

		if (State() == MinesweeperModel::GameState::Replaying) {

			replayTimer += GetFrameTime();

			if (replayTimer >= 0.5f) {

				switch (inputQueue[replayIndex].RecordedInput()) {
				case InputRecord::InputType::FirstClick:
					firstClick(MinesweeperLayout::cellAt(inputQueue[replayIndex].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax);
					break;
				case InputRecord::InputType::Reveal:
					reveal(MinesweeperLayout::cellAt(inputQueue[replayIndex].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax);
					break;
				case InputRecord::InputType::Flag:
					flag(MinesweeperLayout::cellAt(inputQueue[replayIndex].RecordedMousePos()).value());
					break;
				case InputRecord::InputType::Chord:
					chord(MinesweeperLayout::cellAt(inputQueue[replayIndex].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax);
					break;
				}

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

	void MinesweeperModel::endReplay() {

		lost = false;
		replaying = false;
		replayTimer = 0;

		board.clear();
		setupBoard();

		for (auto i = 0; i < inputQueue.size(); i++) {

			switch (inputQueue[i].RecordedInput()) {
			case InputRecord::InputType::FirstClick:
				firstClick(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax);
				break;
			case InputRecord::InputType::Reveal:
				reveal(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax);
				break;
			case InputRecord::InputType::Flag:
				flag(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value());
				break;
			case InputRecord::InputType::Chord:
				chord(MinesweeperLayout::cellAt(inputQueue[i].RecordedMousePos()).value(), MinesweeperLayout::referenceLineMax);
				break;
			}
		}

	}

	void MinesweeperModel::chord(int index, int lineMax) {

		if (!cellAt(index)) {
			return;
		}

		if (isCellRevealed(index) &&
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

		SetRandomSeed(seed);

		int minePlaced{ 0 };

		for (auto i = 0; i < BoardSize(); i++) {

			board.push_back(MinesweeperCell{});
		}

	}

	void MinesweeperModel::pause() {

		switch (paused) {
		case true:
			paused = false;
			return;
		case false:
			paused = true;
			return;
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

		return (cellAt(index).value().Type() == MinesweeperCell::Cell::Revealed) ? true: false;
	}

	bool MinesweeperModel::isBoardRevealed() const {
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