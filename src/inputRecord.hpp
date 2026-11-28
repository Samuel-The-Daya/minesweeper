#pragma once

#include "raylib.h"

namespace Minesweeper {

	struct InputRecord {
	public:

		enum InputType { Reveal, Flag, Chord, FirstClick };

		void RecordInput(InputType input, Vector2 mousePos);
		
		InputType RecordedInput() const;
		Vector2 RecordedMousePos() const;

	private:

		InputType recordedInput;
		Vector2 recordedMousePos;

	};

}