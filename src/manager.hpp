#pragma once

#include "model.hpp"
#include "controller.hpp"
#include  "view.hpp"

/// <summary>
/// The Manager class that handles all of the different models, controllers, and views
/// </summary>
class Manager {

public:

	/// <summary>
	/// State for switching switching MVCs depending on where the game should be.
	/// This is a modular setup so in theory you can load up any different type of game
	/// </summary>
	enum class AppState {Menu, Minesweeper};

	void start();
	static void update();

	/// <summary>
	/// The update loop for minesweeper
	/// </summary>
	/// <param name="model"></param>
	/// <param name="controller"></param>
	/// <param name="view"></param>
	static void minesweeperUpdate(Minesweeper::MinesweeperModel& model, Minesweeper::MinesweeperController& controller, Minesweeper::MinesweeperView& view);
	
	/// <summary>
	/// The update loop for the menu
	/// </summary>
	/// <param name="model"></param>
	/// <param name="controller"></param>
	/// <param name="view"></param>
	static void menuUpdate(Menu::MenuModel& model, Menu::MenuController& controller, Menu::MenuView& view);
};