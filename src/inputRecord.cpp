#include "inputRecord.hpp"
#include "model.hpp"

namespace Minesweeper {

	InputRecord::InputRecord(InputType input, Vector2 mousePos) : 
		recordedInput{ input }, recordedMousePos{ mousePos }
	{}

	InputRecord::InputType InputRecord::RecordedInput() const {
		return recordedInput;
	}

	Vector2 InputRecord::RecordedMousePos() const {
		return recordedMousePos;
	}

}