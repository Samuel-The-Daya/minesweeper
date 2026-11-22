#include "view.hpp"
#include "minesweeper_model.hpp"

namespace Minesweeper {

	MinesweeperView::MinesweeperView()
	{

		bomb = LoadTexture("resources/bomb.png");
		hidden = LoadTexture("resources/hidden.png");
		revealed = LoadTexture("resources/reveal.png");

		flag = LoadTexture("resources/flag.png");
		confused = LoadTexture("resources/confused.png");

	}

	MinesweeperView::~MinesweeperView() {

		if (IsTextureValid(bomb)) {
			UnloadTexture(bomb);
		}

		if (IsTextureValid(hidden)) {
			UnloadTexture(hidden);
		}

		if (IsTextureValid(revealed)) {
			UnloadTexture(revealed);
		}

		if (IsTextureValid(flag)) {
			UnloadTexture(flag);
		}

		if (IsTextureValid(confused)) {
			UnloadTexture(confused);
		}

	}

	void MinesweeperView::draw(MinesweeperModel& model)
	{

		// Board

		// Cell

	}


	int MinesweeperView::windowW()
	{
		return 900;
	}

	int MinesweeperView::windowH()
	{
		return 900;
	}



}
