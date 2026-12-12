#pragma once

namespace Minesweeper {
	/// <summary>
	/// Custom minesweeper cell class to handle individual states
	/// </summary>
	class MinesweeperCell {
	public:

		/// <summary>
		/// enum class to dictate cell type
		/// </summary>
		enum class Cell { Hidden, Bomb, Revealed, Detonated };
		
		/// <summary>
		/// enum class to dictate state of cell
		/// </summary>
		enum class CellState { Empty, Flagged, Confused };

		/// <summary>
		/// Getter for cell type
		/// </summary>
		/// <returns>Cell</returns>
		Cell Type() const;

		/// <summary>
		/// Getter fpr cell state
		/// </summary>
		/// <returns>CellState</returns>
		CellState State() const;

		/// <summary>
		/// Getter for amount of mines neighbouring the cell
		/// </summary>
		/// <returns>integer</returns>
		int NearbyMineCount() const;

		/// <summary>
		/// Set cell type to detonated
		/// </summary>
		void detonate();

		/// <summary>
		/// Set cell type to bomb
		/// </summary>
		void setBomb();

		/// <summary>
		/// Set cell type to revealed
		/// </summary>
		void reveal();

		/// <summary>
		/// Toggle through the different cell states
		/// </summary>
		void toggleState();

		/// <summary>
		/// Deprecated: Flags the cell
		/// </summary>
		void flag();

		/// <summary>
		/// Increment the mine counter for the cell
		/// </summary>
		void increaseCount();


	private:

		/// <summary>
		/// Private value for cell type
		/// </summary>
		Cell type { Cell::Hidden };

		/// <summary>
		/// Private value for cell state
		/// </summary>
		CellState state{ CellState::Empty };

		/// <summary>
		/// Private value for mine counter
		/// </summary>
		int minesNearby{ 0 };

	};

}