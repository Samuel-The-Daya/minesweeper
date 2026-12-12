#include "minesweeper_view.hpp"
#include "minesweeper_model.hpp"
#include "minesweeper_layout.hpp"
#include "raylib.h"

#include <string>

namespace Minesweeper {

	MinesweeperView::MinesweeperView() {

		// Load every texture on construct
		// Must include full file path name for the sake of wasm

		bomb = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/bomb.png");
		hidden = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/hidden.png");
		revealed = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/revealed.png");
		detonated = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/detonated.png");

		flag = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/flag.png");
		wrongFlag = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/wrongflag.png");
		confused = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/confused.png");

		one = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/numbers/one.png");
		two = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/numbers/two.png");
		three = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/numbers/three.png");
		four = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/numbers/four.png");
		five = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/numbers/five.png");
		six = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/numbers/six.png");
		seven = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/numbers/seven.png");
		eight = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/numbers/eight.png");

		happy = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/happy.png");
		solved = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/solved.png");
		worried = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/worried.png");
		sad = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/sad.png");

		boardCover = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/ui/boardCover.png");
		pause = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/ui/pause.png");
		play = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/ui/play.png");
		undo = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/ui/undo.png");
		replay = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/ui/replay.png");
		stop = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/ui/stop.png");
		leave = LoadTexture("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/ui/exit.png");

		font = LoadFontEx("C:/Users/jdaya/Documents/GitHub/minesweeper/resources/font/comicsams-Regular.otf", 48, NULL, 0);


	}

	MinesweeperView::~MinesweeperView() {

		// Unloads all textures on deconstruct
		// Has valid gates to unload an unexisting texture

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

		// Background Drawing based on state
		switch (model.State()) {
		case MinesweeperModel::GameState::Lost:
			ClearBackground(DARKGRAY);
			break;
		case MinesweeperModel::GameState::Playing:
			ClearBackground(GRAY);
			break;
		case MinesweeperModel::GameState::Solved:
			ClearBackground(DARKGREEN);
			break;
		case MinesweeperModel::GameState::Paused:
			ClearBackground(GRAY);
			break;
		case MinesweeperModel::GameState::Replaying:
			ClearBackground(GRAY);
			break;
		}

		// Board Drawing
		for (auto i = 0; i < MinesweeperModel::BoardSize(); i++) {

			// Prevent drawing cells that don't exist
			if (!model.cellAt(i)) {
				continue;
			}

			// Cell drawing based on it's type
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

				// Draws a number based on it's nearby mine count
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

			// Flag state drawing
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

		// Pause button drawing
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
			DrawTexturePro(replay,
				Rectangle{ 0, 0, static_cast<float>(replay.width), static_cast<float>(replay.height) },
				MinesweeperLayout::pauseRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);
			break;
		case MinesweeperModel::GameState::Lost:
			DrawTexturePro(replay,
				Rectangle{ 0, 0, static_cast<float>(replay.width), static_cast<float>(replay.height) },
				MinesweeperLayout::pauseRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);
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

			DrawTexturePro(stop,
				Rectangle{ 0, 0, static_cast<float>(stop.width), static_cast<float>(stop.height) },
				MinesweeperLayout::pauseRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);

			break;
		}

		// Undo button drawing
		if (model.State() != MinesweeperModel::GameState::Paused && model.State() != MinesweeperModel::GameState::Replaying) {
			DrawTexturePro(undo,
				Rectangle{ 0, 0, static_cast<float>(undo.width), static_cast<float>(undo.height) },
				MinesweeperLayout::undoRect(),
				Vector2{ 0 , 0 },
				0,
				WHITE);
		}

		// Text display values
		Vector2 textPos{ MinesweeperLayout::board().width + 200, MinesweeperLayout::board().height / 2 };
		float fontSize{ 48 };
		float spacing{ 1 };
		std::string textDisplay{};

		// Text display based on state
		switch (model.State()) {
		case MinesweeperModel::GameState::Playing:
			textDisplay = "Mines: " + std::to_string(model.mineCount() - model.cellsFlagged()) + "\nTimer: " + std::to_string(model.GetGameTime());
			break;
		case MinesweeperModel::GameState::Solved:
			textDisplay = "You Won!!!\n\nMines : " + std::to_string(model.mineCount() - model.cellsFlagged()) + "\nFinal Time : " + std::to_string(model.GetGameTime()) + "\nLeft-Click Count: " + std::to_string(model.leftClicks()) + "\nRight-Click Count: " + std::to_string(model.rightClicks());
			break;
		case MinesweeperModel::GameState::Lost:
			textDisplay = "You Lost!!!\n\nMines : " + std::to_string(model.mineCount() - model.cellsFlagged()) + "\nFinal Time : " + std::to_string(model.GetGameTime()) + "\nLeft-Click Count: " + std::to_string(model.leftClicks()) + "\nRight-Click Count: " + std::to_string(model.rightClicks());
			break;
		case MinesweeperModel::GameState::Paused:
			textDisplay = "Mines: " + std::to_string(model.mineCount() - model.cellsFlagged()) + "\nTimer: " + std::to_string(model.GetGameTime());
			break;
		case MinesweeperModel::GameState::Replaying:
			textDisplay = "Replaying...";
			break;
		}

		// Draws text display
		DrawTextEx(font, textDisplay.c_str(), textPos, fontSize, spacing, WHITE);

		// Smiley face drawing based on state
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

		// Smiley face drawing based on mouse input
		const Vector2 mousePos{ static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()) };

		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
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


			// Click feedback highlight drawing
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
		return 2500;
	}

	int MinesweeperView::windowH() {
		return 1200;
	}



}
