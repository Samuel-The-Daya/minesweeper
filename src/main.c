/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

by Jeffery Myers is marked with CC0 1.0. To view a copy of this license, visit https://creativecommons.org/publicdomain/zero/1.0/

*/

#include "raylib.h"

#include "resource_dir.h"	// utility header for SearchAndSetResourceDir

int main ()
{
	//MinesweeperModel model;
	//MinesweeperController controller;


	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(800, 600, "Samuel Daya's Super Cool Minesweeper App");
	SetTargetFPS(60);

	// Open a scope !!! This controls the lifetime of the View!
	{
		//MinesweeperView view;

		// game loop
		while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
		{
			//controller.input(model);
			
			//BeginDrawing();
			//view.draw(model);
			//EndDrawing();
		}
	}

	CloseWindow();
	return 0;
}
