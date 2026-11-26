#pragma once
#include "minesweeper_model.hpp"
#include "raylib.h"

namespace Minesweeper {
	class MinesweeperController {
	public:
		void handleInput(MinesweeperModel& model);

	private:
		Vector2 mousePos;
		Vector2 clickedMousePos;
	};
}