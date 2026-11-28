#include "controller.hpp"
#include "raylib.h"
#include "layout.hpp"

void Minesweeper::MinesweeperController::handleInput(MinesweeperModel& model) {

	mousePos = Vector2{ static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()) };

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
		
		clickedMousePos = Vector2{static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()) };

	}

	if (IsKeyDown(KEY_R)) {
		model.reset();
		return;
	}

	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
		if (MinesweeperLayout::onRect(MinesweeperLayout::smileRect(), mousePos)) {
			model.reset();
		}

		if (model.State() != MinesweeperModel::GameState::Solved && model.State() != MinesweeperModel::GameState::Lost) {
			if (MinesweeperLayout::onRect(MinesweeperLayout::pauseRect(), mousePos)) {
				model.pause();
			}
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

		model.chord(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax);

	// Left Click
	} else if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {

		if (!MinesweeperLayout::cellAt(mousePos) || !MinesweeperLayout::cellAt(clickedMousePos)) {
			return;
		}

		if (MinesweeperLayout::cellAt(mousePos).value() != MinesweeperLayout::cellAt(clickedMousePos).value()) {
			return;
		}

		if (model.leftClicks() == 0) {

			model.firstClick(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax);
		}

		model.addLeftClick();

		model.reveal(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax);

	// Right Click
	} else if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {

		if (!MinesweeperLayout::cellAt(mousePos) || !MinesweeperLayout::cellAt(clickedMousePos)) {
			return;
		}

		if (MinesweeperLayout::cellAt(mousePos).value() != MinesweeperLayout::cellAt(clickedMousePos).value()) {
			return;
		}

		model.addRightClick();

		model.flag(MinesweeperLayout::cellAt(mousePos).value());

	}

}
