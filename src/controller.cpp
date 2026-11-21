#include "controller.hpp"
#include "raylib.h"

void Minesweeper::MinesweeperController::handleInput(MinesweeperModel& model) {

	const Vector2 mousePos{ GetMouseX(), GetMouseY() };

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){

		// Chording

	} else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

		// Left Click

	} else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {

		// Right Click

	}

}
