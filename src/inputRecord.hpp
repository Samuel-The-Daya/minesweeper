#pragma once

#include "raylib.h"

namespace Minesweeper {

	enum InputType { Reveal, Flag, Chord };

	struct InputRecord {
	public:

		void RecordInput(InputType input, Vector2 mousePos);
		
		InputType RecordedInput() const;
		Vector2 RecordedMousePos() const;

	private:

		InputType recordedInput;
		Vector2 recordedMousePos;

	};

}