#pragma once

#include "model.hpp"
#include "controller.hpp"
#include  "view.hpp"

class Manager {

public:

	enum class AppState {Menu, Minesweeper};

	void start();
	static void update();

	void minesweeperUpdate();
	void menuUpdate();
};