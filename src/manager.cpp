
#include "manager.hpp"
#include "raylib.h"
#include "minesweeper_model.hpp"
#include "view.hpp"
#include "controller.hpp"

void Main::Manager::start()
{
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(Minesweeper::MinesweeperView::windowW(), Minesweeper::MinesweeperView::windowH(), "Samuel Daya's Super Cool Minesweeper App");
	SetTargetFPS(60);
}

void Main::Manager::update() {
	Minesweeper::MinesweeperModel msModel;
	Minesweeper::MinesweeperController msController;

	// Open a scope !!! This controls the lifetime of the View!
	{
		Minesweeper::MinesweeperView msView;

		// game loop
		while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
		{
			msModel.incrementTime();
			msController.handleInput(msModel);

			BeginDrawing();
			msView.draw(msModel);
			EndDrawing();
		}
	}
}
