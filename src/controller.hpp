#pragma once
#include "minesweeper_model.hpp"

namespace Minesweeper {
	class MinesweeperController {
	public:
		void handleInput(MinesweeperModel& model);
	};
}