#pragma once

#include "model.hpp"
#include "controller.hpp"
#include  "view.hpp"

class Manager {

public:

	enum class AppState {Menu, Minesweeper};

	void start();
	static void update();

	static void minesweeperUpdate(Minesweeper::MinesweeperModel& model, Minesweeper::MinesweeperController& controller, Minesweeper::MinesweeperView& view);
	static void menuUpdate(Menu::MenuModel& model, Menu::MenuController& controller, Menu::MenuView& view);
};