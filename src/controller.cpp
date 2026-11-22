#include "controller.hpp"
#include "raylib.h"
#include "minesweeper_layout.hpp"

void Minesweeper::MinesweeperController::handleInput(MinesweeperModel& model) {

	const Vector2 mousePos{ GetMouseX(), GetMouseY() };

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {

		if (!MinesweeperLayout::cellAt(mousePos, MinesweeperModel::rows)) {
			return;
		}

		model.chord(MinesweeperLayout::cellAt(mousePos, MinesweeperModel::rows).value(), MinesweeperModel::rows);

	} else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

		if (!MinesweeperLayout::cellAt(mousePos, MinesweeperModel::rows)) {
			return;
		}

		model.reveal(MinesweeperLayout::cellAt(mousePos, MinesweeperModel::rows).value(), MinesweeperModel::rows);

	} else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {

		if (!MinesweeperLayout::cellAt(mousePos, MinesweeperModel::rows)) {
			return;
		}

		model.flag(MinesweeperLayout::cellAt(mousePos, MinesweeperModel::rows).value());

	}

}
