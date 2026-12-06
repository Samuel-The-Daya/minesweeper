#pragma once
#include "minesweeper_model.hpp"
#include "controller.hpp"
#include "raylib.h"

namespace Minesweeper {
	class MinesweeperController : public Base::Controller {
	public:
		void handleInput(MinesweeperModel& model);

	private:
		Vector2 mousePos;
		Vector2 clickedMousePos;
	};
}