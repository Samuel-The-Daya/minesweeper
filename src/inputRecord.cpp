#include "inputRecord.hpp"
#include "model.hpp"

namespace Minesweeper {



	void InputRecord::RecordInput(InputType input, Vector2 mousePos) {

		recordedInput = input;
		recordedMousePos = mousePos;

	}

	InputType InputRecord::RecordedInput() const {
		return recordedInput;
	}

	Vector2 InputRecord::RecordedMousePos() const {
		return recordedMousePos;
	}

}