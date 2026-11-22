#include "view.hpp"
#include "minesweeper_model.hpp"
#include "minesweeper_layout.hpp"
#include "raylib.h"

namespace Minesweeper {

	MinesweeperView::MinesweeperView() {

		bomb = LoadTexture("resources/bomb.png");
		hidden = LoadTexture("resources/hidden.png");
		revealed = LoadTexture("resources/reveal.png");

		flag = LoadTexture("resources/flag.png");
		confused = LoadTexture("resources/confused.png");

		one = LoadTexture("resources/numbers/one.png");
		two = LoadTexture("resources/numbers/two.png");
		three = LoadTexture("resources/numbers/three.png");
		four = LoadTexture("resources/numbers/four.png");
		five = LoadTexture("resources/numbers/five.png");
		six = LoadTexture("resources/numbers/six.png");
		seven = LoadTexture("resources/numbers/seven.png");
		eight = LoadTexture("resources/numbers/eight.png");
		nine = LoadTexture("resources/numbers/nine.png");
		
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

	void MinesweeperView::draw(const MinesweeperModel& model) {

		ClearBackground(WHITE);
		// Board

		const Vector2 mousePos{ GetMouseX(), GetMouseY() };

		if (MinesweeperLayout::cellAt(mousePos)) {

			DrawRectangleRec(MinesweeperLayout::cellRect(MinesweeperLayout::cellAt(mousePos).value()), YELLOW);
		}

		for (auto i = 0; i < MinesweeperModel::BoardSize(); i++) {
			DrawRectangleLinesEx(MinesweeperLayout::cellRect(i),
				2,
				DARKBLUE
			);
		}

	}


	int MinesweeperView::windowW() {
		return 900;
	}

	int MinesweeperView::windowH() {
		return 900;
	}



}
