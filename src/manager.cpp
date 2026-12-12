#include "manager.hpp"
#include "raylib.h"
#include "model.hpp"
#include "view.hpp"
#include "controller.hpp"
#include "resource_dir.h"	// utility header for SearchAndSetResourceDir

// Gates for web build to include the emsdk
#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

void Manager::start() {
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	//SearchAndSetResourceDir("resources");

	// Create the window and OpenGL context
	InitWindow(Minesweeper::MinesweeperView::windowW(), Minesweeper::MinesweeperView::windowH(), "Samuel Daya's Super Cool Minesweeper App");

	// Switches style of loops depending for debugging or web build
#if defined(PLATFORM_WEB)
	emscripten_set_main_loop(update, 0, 1);
#else
	SetTargetFPS(60);
	while (!WindowShouldClose()) update();
#endif

}

void Manager::update() {

	Manager::AppState state{AppState::Minesweeper};

	// Minesweeper MVC
	Minesweeper::MinesweeperModel msModel{};
	Minesweeper::MinesweeperController msController{};
	Minesweeper::MinesweeperView msView{};

	// Menu MVC
	Menu::MenuModel mModel{};
	Menu::MenuController mController{};
	Menu::MenuView mView{};

	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		

		BeginDrawing();
		switch (state) {
		case AppState::Menu:
			Manager::menuUpdate(mModel, mController, mView);
				break;
		case AppState::Minesweeper:
			Manager::minesweeperUpdate(msModel, msController, msView);
			break;
		}

		EndDrawing();
	}
}

void Manager::minesweeperUpdate(Minesweeper::MinesweeperModel& model, Minesweeper::MinesweeperController& controller, Minesweeper::MinesweeperView& view)
{
	model.incrementTime();
	controller.handleInput(model);
	view.draw(model);
}

void Manager::menuUpdate(Menu::MenuModel& model, Menu::MenuController& controller, Menu::MenuView& view)
{
	// Nothing :( Didn't have enough time to exist before submissions
}


