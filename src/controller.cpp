#include "controller.hpp"
#include "raylib.h"
#include "minesweeper_layout.hpp"

void Minesweeper::MinesweeperController::handleInput(MinesweeperModel& model) {

	const Vector2 mousePos{ GetMouseX(), GetMouseY() };

	if (IsKeyDown(KEY_R)) {
		model.reset();
		return;
	}

	if (model.State() != MinesweeperModel::GameState::Playing) {
		return;
	}

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {

		if (!MinesweeperLayout::cellAt(mousePos)) {
			return;
		}

		model.chord(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax);

	} else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

		if (!MinesweeperLayout::cellAt(mousePos)) {
			return;
		}

		if (model.leftClicks() == 0) {

			model.firstClick(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax);
		}

		model.addLeftClick();

		model.reveal(MinesweeperLayout::cellAt(mousePos).value(), MinesweeperLayout::referenceLineMax);

	} else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {

		if (!MinesweeperLayout::cellAt(mousePos)) {
			return;
		}

		model.addRightClick();

		model.flag(MinesweeperLayout::cellAt(mousePos).value());

	}

}
