#pragma once
#include "minesweeper_model.hpp"
#include "controller.hpp"
#include "raylib.h"

namespace Minesweeper {

	/// <summary>
	/// The controller class for minesweeper.
	/// </summary>
	class MinesweeperController {
	public:

		/// <summary>
		/// Input handler to control the minesweeper model
		/// </summary>
		/// <param name="model"></param>
		void handleInput(MinesweeperModel& model);

	private:

		/// <summary>
		/// Vector2 reference for mouse position
		/// </summary>
		Vector2 mousePos;

		/// <summary>
		///  Vector2 reference for mouse position held down
		/// </summary>
		Vector2 clickedMousePos;
	};
}