#include "view.hpp"
#include "model.hpp"
#include "layout.hpp"
#include "raylib.h"

#include <string>

namespace Minesweeper {

	MinesweeperView::MinesweeperView() {

		bomb = LoadTexture("resources/bomb.png");
		hidden = LoadTexture("resources/hidden.png");
		revealed = LoadTexture("resources/revealed.png");
		detonated = LoadTexture("resources/detonated.png");

		flag = LoadTexture("resources/flag.png");
		wrongFlag = LoadTexture("resources/wrongflag.png");
		confused = LoadTexture("resources/confused.png");

		one = LoadTexture("resources/numbers/one.png");
		two = LoadTexture("resources/numbers/two.png");
		three = LoadTexture("resources/numbers/three.png");
		four = LoadTexture("resources/numbers/four.png");
		five = LoadTexture("resources/numbers/five.png");
		six = LoadTexture("resources/numbers/six.png");
		seven = LoadTexture("resources/numbers/seven.png");
		eight = LoadTexture("resources/numbers/eight.png");

		happy = LoadTexture("resources/happy.png");
		solved = LoadTexture("resources/solved.png");
		worried = LoadTexture("resources/worried.png");
		sad = LoadTexture("resources/sad.png");
		
		boardCover = LoadTexture("resources/ui/boardCover.png");
		pause = LoadTexture("resources/ui/pause.png");
		play = LoadTexture("resources/ui/play.png");
		undo = LoadTexture("resources/ui/undo.png");
		replay = LoadTexture("resources/ui/replay.png");
		stop = LoadTexture("resources/ui/stop.png");
		leave = LoadTexture("resources/ui/exit.png");
		

		font = LoadFont("resources/font/comicsams-Regular.otf");
		font = LoadFontEx("resources/font/comicsams-Regular.otf", 48, NULL, 0);

		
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

		if (IsTextureValid(detonated)) {
			UnloadTexture(detonated);
		}

		if (IsTextureValid(flag)) {
			UnloadTexture(flag);
		}

		if (IsTextureValid(wrongFlag)) {
			UnloadTexture(wrongFlag);
		}

		if (IsTextureValid(confused)) {
			UnloadTexture(confused);
		}

		if (IsTextureValid(one)) {
			UnloadTexture(one);
		}

		if (IsTextureValid(two)) {
			UnloadTexture(two);
		}

		if (IsTextureValid(three)) {
			UnloadTexture(three);
		}

		if (IsTextureValid(four)) {
			UnloadTexture(four);
		}

		if (IsTextureValid(five)) {
			UnloadTexture(five);
		}

		if (IsTextureValid(six)) {
			UnloadTexture(six);
		}

		if (IsTextureValid(seven)) {
			UnloadTexture(seven);
		}

		if (IsTextureValid(eight)) {
			UnloadTexture(eight);
		}

		if (IsTextureValid(happy)) {
			UnloadTexture(happy);
		}

		if (IsTextureValid(solved)) {
			UnloadTexture(solved);
		}

		if (IsTextureValid(worried)) {
			UnloadTexture(worried);
		}

		if (IsTextureValid(sad)) {
			UnloadTexture(sad);
		}

		if (IsTextureValid(boardCover)) {
			UnloadTexture(boardCover);
		}

		if (IsTextureValid(pause)) {
			UnloadTexture(pause);
		}

		if (IsTextureValid(play)) {
			UnloadTexture(play);
		}

		if (IsTextureValid(undo)) {
			UnloadTexture(undo);
		}

		if (IsTextureValid(replay)) {
			UnloadTexture(replay);
		}

		if (IsTextureValid(stop)) {
			UnloadTexture(stop);
		}

		if (IsTextureValid(leave)) {
			UnloadTexture(leave);
		}

		if (IsFontValid(font)) {
			UnloadFont(font);
		}

	}

	void MinesweeperView::draw(const MinesweeperModel& model) {

		switch (model.State()) {
		case MinesweeperModel::GameState::Lost:
			ClearBackground(RED);
			break;
		case MinesweeperModel::GameState::Playing:
			ClearBackground(GRAY);
			break;
		case MinesweeperModel::GameState::Solved:
			ClearBackground(GREEN);
			break;
		case MinesweeperModel::GameState::Paused:
			ClearBackground(GRAY);
			break;
		}

		// Board
		for (auto i = 0; i < MinesweeperModel::BoardSize(); i++) {
			
			if (!model.cellAt(i)) {
				continue;
			}

			// Cell
			switch (model.cellAt(i).value().Type()) {
			case MinesweeperCell::Cell::Hidden:
				DrawTexturePro(hidden,
					Rectangle{ 0, 0, static_cast<float>(hidden.width), static_cast<float>(hidden.height) },
					MinesweeperLayout::cellRect(i),
					Vector2{ 0 , 0 },
					0,
					LIGHTGRAY
				);
				break;
			case MinesweeperCell::Cell::Bomb:
				if (model.State() != MinesweeperModel::GameState::Playing) {
					DrawTexturePro(revealed,
						Rectangle{ 0, 0, static_cast<float>(revealed.width), static_cast<float>(revealed.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE);

					DrawTexturePro(bomb,
						Rectangle{ 0, 0, static_cast<float>(bomb.width), static_cast<float>(bomb.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE
					);
				}
				else {
					DrawTexturePro(hidden,
						Rectangle{ 0, 0, static_cast<float>(hidden.width), static_cast<float>(hidden.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						LIGHTGRAY
					);
				}
				break;
			case MinesweeperCell::Cell::Detonated:
				DrawTexturePro(revealed,
					Rectangle{ 0, 0, static_cast<float>(revealed.width), static_cast<float>(revealed.height) },
					MinesweeperLayout::cellRect(i),
					Vector2{ 0 , 0 },
					0,
					WHITE);

				DrawTexturePro(detonated,
					Rectangle{ 0, 0, static_cast<float>(detonated.width), static_cast<float>(detonated.height) },
					MinesweeperLayout::cellRect(i),
					Vector2{ 0 , 0 },
					0,
					WHITE
				);
				break;
			case MinesweeperCell::Cell::Revealed:

				DrawTexturePro(revealed,
					Rectangle{ 0, 0, static_cast<float>(revealed.width), static_cast<float>(revealed.height) },
					MinesweeperLayout::cellRect(i),
					Vector2{ 0 , 0 },
					0,
					WHITE);

				switch (model.cellAt(i).value().NearbyMineCount()) {
				case 1:
					DrawTexturePro(one,
						Rectangle{ 0, 0, static_cast<float>(one.width), static_cast<float>(one.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE
					);
					break;
				case 2:
					DrawTexturePro(two,
						Rectangle{ 0, 0, static_cast<float>(two.width), static_cast<float>(two.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE
					);
					break;
				case 3:
					DrawTexturePro(three,
						Rectangle{ 0, 0, static_cast<float>(three.width), static_cast<float>(three.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE
					);
					break;
				case 4:
					DrawTexturePro(four,
						Rectangle{ 0, 0, static_cast<float>(four.width), static_cast<float>(four.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE
					);
					break;
				case 5:
					DrawTexturePro(five,
						Rectangle{ 0, 0, static_cast<float>(five.width), static_cast<float>(five.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE
					);
					break;
				case 6:
					DrawTexturePro(six,
						Rectangle{ 0, 0, static_cast<float>(six.width), static_cast<float>(six.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE
					);
					break;
				case 7:
					DrawTexturePro(seven,
						Rectangle{ 0, 0, static_cast<float>(seven.width), static_cast<float>(seven.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE
					);
					break;
				case 8:
					DrawTexturePro(eight,
						Rectangle{ 0, 0, static_cast<float>(eight.width), static_cast<float>(eight.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE
					);
					break;
				}

				break;
			}

			// Flag State
			switch (model.cellAt(i).value().State()) {
			case MinesweeperCell::CellState::Flagged:
				if (model.State() == MinesweeperModel::GameState::Lost && model.cellAt(i).value().Type() != MinesweeperCell::Cell::Bomb) {
					DrawTexturePro(wrongFlag,
						Rectangle{ 0, 0, static_cast<float>(wrongFlag.width), static_cast<float>(wrongFlag.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE
					);
				}
				else {
					DrawTexturePro(flag,
						Rectangle{ 0, 0, static_cast<float>(flag.width), static_cast<float>(flag.height) },
						MinesweeperLayout::cellRect(i),
						Vector2{ 0 , 0 },
						0,
						WHITE
					);
				}
				break;
			case MinesweeperCell::CellState::Confused:
				DrawTexturePro(confused,
					Rectangle{ 0, 0, static_cast<float>(confused.width), static_cast<float>(confused.height) },
					MinesweeperLayout::cellRect(i),
					Vector2{ 0 , 0 },
					0,
					WHITE
				);
				break;
			}
			
		}

		// Pause
		switch (model.State()) {
		case MinesweeperModel::GameState::Playing:
			DrawTexturePro(pause,
				Rectangle{ 0, 0, static_cast<float>(pause.width), static_cast<float>(pause.height) },
				MinesweeperLayout::pauseRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);
			break;
		case MinesweeperModel::GameState::Solved:
			break;
		case MinesweeperModel::GameState::Lost:
			break;
		case MinesweeperModel::GameState::Paused:
			DrawTexturePro(boardCover,
				Rectangle{ 0, 0, static_cast<float>(boardCover.width), static_cast<float>(boardCover.height) },
				MinesweeperLayout::board(),
				Vector2{ 0 , 0 },
				0,
				WHITE);

			DrawTexturePro(play,
				Rectangle{ 0, 0, static_cast<float>(play.width), static_cast<float>(play.height) },
				MinesweeperLayout::pauseRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);
			break;
		case MinesweeperModel::GameState::Replaying:
			break;
		}
		if (model.State() == MinesweeperModel::GameState::Paused) {
			DrawTexturePro(boardCover,
				Rectangle{ 0, 0, static_cast<float>(boardCover.width), static_cast<float>(boardCover.height) },
				MinesweeperLayout::board(),
				Vector2{ 0 , 0 },
				0,
				WHITE);

			DrawTexturePro(play,
				Rectangle{ 0, 0, static_cast<float>(play.width), static_cast<float>(play.height) },
				MinesweeperLayout::pauseRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);
		}
		else if (model.State() == MinesweeperModel::GameState::Playing) {

			DrawTexturePro(pause,
				Rectangle{ 0, 0, static_cast<float>(pause.width), static_cast<float>(pause.height) },
				MinesweeperLayout::pauseRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);

		}

		// Undo
		if (model.State() != MinesweeperModel::GameState::Paused && model.State() != MinesweeperModel::GameState::Replaying) {
			DrawTexturePro(undo,
				Rectangle{ 0, 0, static_cast<float>(undo.width), static_cast<float>(undo.height) },
				MinesweeperLayout::undoRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);
		}

		// Text
		Vector2 textPos{ MinesweeperLayout::board().width + 200, MinesweeperLayout::board().height / 2 };
		float fontSize{ 48 };
		float spacing{ 1 };
		std::string textDisplay{};

		switch (model.State()) {
		case MinesweeperModel::GameState::Playing:
			textDisplay = "Mines: " + std::to_string(model.mineCount() - model.cellsFlagged()) + "\nTimer: " + std::to_string(model.GetTime());
			break;
		case MinesweeperModel::GameState::Solved:
			textDisplay = "You Won!!!\n\nMines : " + std::to_string(model.mineCount() - model.cellsFlagged()) + "\nFinal Time : " + std::to_string(model.GetTime()) + "\nLeft-Click Count: " + std::to_string(model.leftClicks()) + "\nRight-Click Count: " + std::to_string(model.rightClicks());
			break;
		case MinesweeperModel::GameState::Lost:
			textDisplay = "You Lost!!!\n\nMines : " + std::to_string(model.mineCount() - model.cellsFlagged()) + "\nFinal Time : " + std::to_string(model.GetTime()) + "\nLeft-Click Count: " + std::to_string(model.leftClicks()) + "\nRight-Click Count: " + std::to_string(model.rightClicks());
			break;
		case MinesweeperModel::GameState::Paused:
			textDisplay = "Mines: " + std::to_string(model.mineCount() - model.cellsFlagged()) + "\nTimer: " + std::to_string(model.GetTime());
			break;
		case MinesweeperModel::GameState::Replaying:
			textDisplay = "Replaying...";
			break;
		}

		DrawTextEx(font, textDisplay.c_str(), textPos, fontSize, spacing, WHITE);

		// Smiley
		switch (model.State()) {
		case MinesweeperModel::GameState::Playing:
			DrawTexturePro(happy,
				Rectangle{ 0, 0, static_cast<float>(happy.width), static_cast<float>(happy.height) },
				MinesweeperLayout::smileRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);
			break;
		case MinesweeperModel::GameState::Solved:
			DrawTexturePro(solved,
				Rectangle{ 0, 0, static_cast<float>(solved.width), static_cast<float>(solved.height) },
				MinesweeperLayout::smileRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);
			break;
		case MinesweeperModel::GameState::Lost:
			DrawTexturePro(sad,
				Rectangle{ 0, 0, static_cast<float>(sad.width), static_cast<float>(sad.height) },
				MinesweeperLayout::smileRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);
			break;
		case MinesweeperModel::GameState::Paused:
			DrawTexturePro(happy,
				Rectangle{ 0, 0, static_cast<float>(happy.width), static_cast<float>(happy.height) },
				MinesweeperLayout::smileRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);
			break;
		}

		// Mouse
		const Vector2 mousePos{ GetMouseX(), GetMouseY() };

		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonDown(MOUSE_BUTTON_RIGHT) ) {
			if (MinesweeperLayout::cellAt(mousePos) && model.State() == MinesweeperModel::GameState::Playing) {
				DrawRectangleRec(MinesweeperLayout::cellRect(MinesweeperLayout::cellAt(mousePos).value()), Color{ 255, 255, 255, 128 });

				if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
					DrawTexturePro(worried,
						Rectangle{ 0, 0, static_cast<float>(worried.width), static_cast<float>(worried.height) },
						MinesweeperLayout::smileRect(),
						Vector2{ 0 , 0 },
						0,
						WHITE);
				}

			}

			

			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && MinesweeperLayout::onRect(MinesweeperLayout::smileRect(), mousePos)) {
				DrawRectangleRec(MinesweeperLayout::smileRect(), Color{ 255, 255, 255, 128 });
			}

			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && MinesweeperLayout::onRect(MinesweeperLayout::pauseRect(), mousePos)) {
				DrawRectangleRec(MinesweeperLayout::pauseRect(), Color{ 255, 255, 255, 128 });
			}

			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && MinesweeperLayout::onRect(MinesweeperLayout::undoRect(), mousePos) && model.State() != MinesweeperModel::GameState::Paused) {
				DrawRectangleRec(MinesweeperLayout::undoRect(), Color{ 255, 255, 255, 128 });
			}

		}

	}


	int MinesweeperView::windowW() {
		return 1400;
	}

	int MinesweeperView::windowH() {
		return 900;
	}



}
