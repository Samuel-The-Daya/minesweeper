#include "minesweeper_controller.hpp"
#include "raylib.h"
#include "minesweeper_layout.hpp"
#include "inputRecord.hpp"

void Minesweeper::MinesweeperController::handleInput(MinesweeperModel& model) {

	// Get mouse position
	mousePos = Vector2{ static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()) };

	// When mouse is clicked grabs the mouse position only for that point
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {

		clickedMousePos = Vector2{ static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()) };

	}

	// Reset hot key
	if (IsKeyDown(KEY_R)) {
		model.reset();
		return;
	}

	// Beginner difficulty hot key
	if (IsKeyDown(KEY_ONE)) {
		MinesweeperModel::setDifficulty(Minesweeper::MinesweeperModel::GameDifficulty::Beginner);
		model.reset();
		return;
	}

	// Intermediate difficulty hot key
	if (IsKeyDown(KEY_TWO)) {
		MinesweeperModel::setDifficulty(Minesweeper::MinesweeperModel::GameDifficulty::Intermediate);
		model.reset();
		return;
	}

	// Expert difficulty hot key
	if (IsKeyDown(KEY_THREE)) {
		MinesweeperModel::setDifficulty(Minesweeper::MinesweeperModel::GameDifficulty::Expert);
		model.reset();
		return;
	}

	// Click checking for non-board items
	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {

		// Reset
		if (MinesweeperLayout::onRect(MinesweeperLayout::smileRect(), mousePos)) {
			model.reset();
		}

		// Undo
		if (MinesweeperLayout::onRect(MinesweeperLayout::undoRect(), mousePos) && model.State() != MinesweeperModel::GameState::Paused || MinesweeperLayout::onRect(MinesweeperLayout::undoRect(), mousePos) && model.State() != MinesweeperModel::GameState::Replaying) {
			model.undo();
		}

		// Pause, Replay, End Replay depending on state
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

	// Gates the board input depending if the model is in the playing state
	if (model.State() != MinesweeperModel::GameState::Playing) {
		return;
	}

	// Both click for chording
	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && IsMouseButtonReleased(MOUSE_BUTTON_RIGHT) || IsMouseButtonReleased(MOUSE_BUTTON_RIGHT) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {

		if (!MinesweeperLayout::cellAt(mousePos) || !MinesweeperLayout::cellAt(clickedMousePos)) {
			return;
		}

		// If the mouse's position has not matched to the same cell where the mouse clicked then return
		if (MinesweeperLayout::cellAt(mousePos).value() != MinesweeperLayout::cellAt(clickedMousePos).value()) {
			return;
		}

		// Add to the input queue
		model.addInputToQueue(InputRecord{ InputRecord::InputType::Chord, mousePos });

		model.chord(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax());

	}
	// Left Click for revealing
	else if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {

		if (!MinesweeperLayout::cellAt(mousePos) || !MinesweeperLayout::cellAt(clickedMousePos)) {
			return;
		}

		// If the mouse's position has not matched to the same cell where the mouse clicked then return
		if (MinesweeperLayout::cellAt(mousePos).value() != MinesweeperLayout::cellAt(clickedMousePos).value()) {
			return;
		}

		// If it is the first click, then process first click
		if (model.leftClicks() == 0) {

			model.addInputToQueue(InputRecord{ InputRecord::InputType::FirstClick, mousePos });
			model.firstClick(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax());
		}

		// Increment counter
		model.addLeftClick();

		// Add to the input queue
		model.addInputToQueue(InputRecord{ InputRecord::InputType::Reveal, mousePos });

		model.reveal(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax());

	}
	// Right click for flagging
	else if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {

		if (!MinesweeperLayout::cellAt(mousePos) || !MinesweeperLayout::cellAt(clickedMousePos)) {
			return;
		}

		// If the mouse's position has not matched to the same cell where the mouse clicked then return
		if (MinesweeperLayout::cellAt(mousePos).value() != MinesweeperLayout::cellAt(clickedMousePos).value()) {
			return;
		}

		// Increment counter
		model.addRightClick();

		// Add to the input queue
		model.addInputToQueue(InputRecord{ InputRecord::InputType::Flag, mousePos });

		model.flag(MinesweeperLayout::cellAt(mousePos).value());

	}

}
