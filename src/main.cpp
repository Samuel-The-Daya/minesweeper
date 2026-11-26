#include "raylib.h"

#include "resource_dir.h"	// utility header for SearchAndSetResourceDir

#include "minesweeper_model.hpp"
#include "controller.hpp"
#include "view.hpp"

namespace Minesweeper {

	int runMinesweeper() {

		MinesweeperModel model;
		MinesweeperController controller;

		// Tell the window to use vsync and work on high DPI displays
		SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

		// Create the window and OpenGL context
		InitWindow(MinesweeperView::windowW(), MinesweeperView::windowH(), "Samuel Daya's Super Cool Minesweeper App");
		SetTargetFPS(60);



		// Open a scope !!! This controls the lifetime of the View!
		{
			MinesweeperView view;

			// game loop
			while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
			{
				model.incrementTime();

				controller.handleInput(model);

				BeginDrawing();
				view.draw(model);
				EndDrawing();
			}
		}

		CloseWindow();
		return 0;
	}

}

int main()
{
	return Minesweeper::runMinesweeper();
}
