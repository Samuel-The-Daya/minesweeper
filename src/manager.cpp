#include "manager.hpp"
#include "raylib.h"
#include "model.hpp"
#include "view.hpp"
#include "controller.hpp"
#include "resource_dir.h"	// utility header for SearchAndSetResourceDir

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

void Manager::start() {
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	//SearchAndSetResourceDir("resources");

	// Create the window and OpenGL context
	InitWindow(Minesweeper::MinesweeperView::windowW(), Minesweeper::MinesweeperView::windowH(), "Samuel Daya's Super Cool Minesweeper App");

#if defined(PLATFORM_WEB)
	emscripten_set_main_loop(update, 0, 1);
#else
	SetTargetFPS(60);
	while (!WindowShouldClose()) update();
#endif

}

void Manager::update() {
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

void Manager::minesweeperUpdate()
{
	
}

void Manager::menuUpdate()
{
}


