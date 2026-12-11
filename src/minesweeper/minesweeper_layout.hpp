#pragma once
#include <optional>
#include "raylib.h"
#include "layout.hpp"

namespace Minesweeper {

	/// <summary>
	/// Layout class to help prevent coupling between model, controller, & view
	/// </summary>
	struct MinesweeperLayout {

		static constexpr float CellSize = 60.0f;
		static constexpr float Left = 20.0f;
		static constexpr float Top = 80.0f;

		/// <summary>
		/// The reference max amount of cell in a line for wrapping to find a neighbour
		/// </summary>
		/// <returns>integer (either row or collumn amount)</returns>
		static int referenceLineMax();

        /// <summary>
        /// The board rec
        /// </summary>
        /// <returns>Rectangle</returns>
        static Rectangle board();

        /// <summary>
        /// The cell rect at that index
        /// </summary>
        /// <param name="index"></param>
        /// <returns>Rectangle</returns>
        static Rectangle cellRect(int index);

		/// <summary>
		/// The rect for the smiley face
		/// </summary>
		/// <returns>Rectangle</returns>
		static Rectangle smileRect();

		/// <summary>
		/// The rect for the pause button
		/// </summary>
		/// <returns>Rectangle</returns>
		static Rectangle pauseRect();

		/// <summary>
		/// The rect for the undo button
		/// </summary>
		/// <returns>Rectangle</returns>
		static Rectangle undoRect();

		/// <summary>
		/// The generic collision checker for rectangles. Takes in any rectangle and checks if the inputted Vector2 collides with it
		/// </summary>
		/// <param name="rect"></param>
		/// <param name="point"></param>
		/// <returns>boolean</returns>
		static bool onRect(Rectangle rect, Vector2 point);

        /// <summary>
        /// Returns the index of the cell collided at the Vector2 point. Returns a nullopt if there is no cell there
        /// </summary>
        /// <param name="point"></param>
        /// <returns>std::optional(int)</returns>
        static std::optional<int> cellAt(Vector2 point);
	};

}