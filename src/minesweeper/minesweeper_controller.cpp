#include "minesweeper_controller.hpp"
#include "raylib.h"
#include "minesweeper_layout.hpp"
#include "inputRecord.hpp"

void Minesweeper::MinesweeperController::handleInput(MinesweeperModel& model) {

	mousePos = Vector2{ static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()) };

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {

		clickedMousePos = Vector2{ static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()) };

	}

	if (IsKeyDown(KEY_R)) {
		model.reset();
		return;
	}

	if (IsKeyDown(KEY_ONE)) {
		MinesweeperModel::setDifficulty(Minesweeper::MinesweeperModel::GameDifficulty::Beginner);
		model.reset();
		return;
	}

	if (IsKeyDown(KEY_TWO)) {
		MinesweeperModel::setDifficulty(Minesweeper::MinesweeperModel::GameDifficulty::Intermediate);
		model.reset();
		return;
	}

	if (IsKeyDown(KEY_THREE)) {
		MinesweeperModel::setDifficulty(Minesweeper::MinesweeperModel::GameDifficulty::Expert);
		model.reset();
		return;
	}

	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
		if (MinesweeperLayout::onRect(MinesweeperLayout::smileRect(), mousePos)) {
			model.reset();
		}

		if (MinesweeperLayout::onRect(MinesweeperLayout::undoRect(), mousePos) && model.State() != MinesweeperModel::GameState::Paused || MinesweeperLayout::onRect(MinesweeperLayout::undoRect(), mousePos) && model.State() != MinesweeperModel::GameState::Replaying) {
			model.undo();
		}

		switch (model.State()) {
		case MinesweeperModel::GameState::Replaying:
			if (MinesweeperLayout::onRect(MinesweeperLayout::pauseRect(), mousePos)) {
				model.endReplay();
			}
			break;
		case MinesweeperModel::GameState::Playing:
			if (MinesweeperLayout::onRect(MinesweeperLayout::pauseRect(), mousePos)) {
				model.pause();
			}
			break;
		case MinesweeperModel::GameState::Solved:
			if (MinesweeperLayout::onRect(MinesweeperLayout::pauseRect(), mousePos)) {
				model.replay();
			}
			break;
		case MinesweeperModel::GameState::Lost:
			if (MinesweeperLayout::onRect(MinesweeperLayout::pauseRect(), mousePos)) {
				model.replay();
			}
			break;
		case MinesweeperModel::GameState::Paused:
			if (MinesweeperLayout::onRect(MinesweeperLayout::pauseRect(), mousePos)) {
				model.pause();
			}
			break;
		}

	}

	if (model.State() != MinesweeperModel::GameState::Playing) {
		return;
	}

	// Both Clicks
	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && IsMouseButtonReleased(MOUSE_BUTTON_RIGHT) || IsMouseButtonReleased(MOUSE_BUTTON_RIGHT) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {

		if (!MinesweeperLayout::cellAt(mousePos) || !MinesweeperLayout::cellAt(clickedMousePos)) {
			return;
		}

		if (MinesweeperLayout::cellAt(mousePos).value() != MinesweeperLayout::cellAt(clickedMousePos).value()) {
			return;
		}

		model.addInputToQueue(InputRecord{ InputRecord::InputType::Chord, mousePos });

		model.chord(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax());

		// Left Click
	}
	else if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {

		if (!MinesweeperLayout::cellAt(mousePos) || !MinesweeperLayout::cellAt(clickedMousePos)) {
			return;
		}

		if (MinesweeperLayout::cellAt(mousePos).value() != MinesweeperLayout::cellAt(clickedMousePos).value()) {
			return;
		}

		if (model.leftClicks() == 0) {

			model.addInputToQueue(InputRecord{ InputRecord::InputType::FirstClick, mousePos });
			model.firstClick(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax());
		}

		model.addLeftClick();

		model.addInputToQueue(InputRecord{ InputRecord::InputType::Reveal, mousePos });

		model.reveal(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax());

		// Right Click
	}
	else if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {

		if (!MinesweeperLayout::cellAt(mousePos) || !MinesweeperLayout::cellAt(clickedMousePos)) {
			return;
		}

		if (MinesweeperLayout::cellAt(mousePos).value() != MinesweeperLayout::cellAt(clickedMousePos).value()) {
			return;
		}

		model.addRightClick();

		model.addInputToQueue(InputRecord{ InputRecord::InputType::Flag, mousePos });

		model.flag(MinesweeperLayout::cellAt(mousePos).value());

	}

}
