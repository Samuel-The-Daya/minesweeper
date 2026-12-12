#pragma once

#include <vector>
#include "minesweeper_cell.hpp"
#include "model.hpp"
#include "inputRecord.hpp"
#include <optional>


namespace Minesweeper {

	/// <summary>
	/// The Minesweeper Model which controls everything about Minesweeper
	/// </summary>
	class MinesweeperModel {
	public:

		// Constructor
		MinesweeperModel();

		/// <summary>
		/// The amount of cells for a row
		/// </summary>
		/// <returns>integer based on difficulty</returns>
		static int rows();

		/// <summary>
		/// The amount of cells for a collumn
		/// </summary>
		/// <returns>integer based on difficulty</returns>
		static int collumns();

		/// <summary>
		/// The amount of mines the game should have
		/// </summary>
		/// <returns>integer based on difficulty</returns>
		static int mineCount();
		
		/// <summary>
		/// The total size of the board
		/// </summary>
		/// <returns>rows * collumns</returns>
		static int BoardSize();

		/// <summary>
		/// enum class for the state of the game
		/// </summary>
		enum class GameState { Playing, Paused, Solved, Lost, Replaying };
		
		/// <summary>
		/// enum class for the difficulty of the game
		/// </summary>
		enum class GameDifficulty { Beginner, Intermediate, Expert, Samuel};

		/// <summary>
		/// Set the difficulty of the minesweeper game and resets the whole game
		/// </summary>
		/// <param name="difficulty"></param>
		static void setDifficulty(GameDifficulty difficulty);

		/// <summary>
		/// The difficulty of the game
		/// </summary>
		/// <returns>Difficulty</returns>
		static GameDifficulty Difficulty();

		/// <summary>
		/// The current state of the game
		/// </summary>
		/// <returns>GameState</returns>
		GameState State() const;

		/// <summary>
		/// Amount of left clicks recorded
		/// </summary>
		/// <returns>integer</returns>
		int leftClicks() const;

		/// <summary>
		/// Amount of right clicks recorded
		/// </summary>
		/// <returns>integer</returns>
		int rightClicks() const;

		/// <summary>
		/// Increment the amount of left clicks
		/// </summary>
		void addLeftClick();

		/// <summary>
		/// Increment the amount of right clicks
		/// </summary>
		void addRightClick();

		/// <summary>
		/// The first click of the game that is used to initialize the mines of the board
		/// </summary>
		/// <param name="index"></param>
		/// <param name="lineMax"></param>
		void firstClick(int index, int lineMax);

		/// <summary>
		/// The game tick
		/// </summary>
		void incrementTime();

		/// <summary>
		/// Get the current game time
		/// </summary>
		/// <returns>integer</returns>
		int GetGameTime() const;

		/// <summary>
		/// Sets up an empty board
		/// </summary>
		void setupBoard();

		/// <summary>
		/// Resets the whole game and sets up an empty board
		/// </summary>
		void reset();

		/// <summary>
		/// Pauses or unpauses the game based on pause state
		/// </summary>
		void pause();

		/// <summary>
		/// Replays the recorded input from the beginning minus the recent recorded input
		/// </summary>
		void undo();

		/// <summary>
		/// Triggers game state to be replaying
		/// </summary>
		void replay();

		/// <summary>
		/// Ends the replay state and sets the whole board to its final state
		/// </summary>
		void endReplay();

		/// <summary>
		/// Adds an input to the recorded queue of inputs
		/// </summary>
		/// <param name="input"></param>
		void addInputToQueue(InputRecord input);

		/// <summary>
		/// Chords the cell on the index 
		/// </summary>
		/// <param name="index"></param>
		/// <param name="lineMax"></param>
		void chord(int index, int lineMax);

		/// <summary>
		/// Reveals the cell on the index
		/// </summary>
		/// <param name="index"></param>
		/// <param name="lineMax"></param>
		void reveal(int index, int lineMax);

		/// <summary>
		/// Switches through the flag states of the cell on the index
		/// </summary>
		/// <param name="index"></param>
		void flag(int index);

		/// <summary>
		/// Returns either a cell or an nullopt depending if there is a cell on the index
		/// </summary>
		/// <param name="index"></param>
		/// <returns>std::optional(MinesweeperCell)</returns>
		std::optional<MinesweeperCell> cellAt(int index) const;

		/// <summary>
		/// Amount of cells flagged on the whole board
		/// </summary>
		/// <returns>integer</returns>
		int cellsFlagged() const;

	private:

		/// <summary>
		/// Controls the lost state of the game
		/// </summary>
		bool lost{ false };

		/// <summary>
		/// Controls the pausing state of the game
		/// </summary>
		bool paused{ false };

		/// <summary>
		/// Controls the replaying state of the game
		/// </summary>
		bool replaying{ false };

		/// <summary>
		/// Amount of recorded left clicks
		/// </summary>
		int leftClickAmount{ 0 };

		/// <summary>
		/// Amount of recorded right clicks
		/// </summary>
		int rightClickAmount{ 0 };

		/// <summary>
		/// The game's seed which controls the randomness
		/// </summary>
		int seed{ GetRandomValue(0, 314159) };

		/// <summary>
		/// The game's current time
		/// </summary>
		float timer{ 0 };

		/// <summary>
		/// The index of the current displaying input for replay
		/// </summary>
		int replayIndex{ 0 };

		/// <summary>
		/// Ticks only when the game is replaying
		/// </summary>
		float replayTimer{ 0 };

		/// <summary>
		/// The difficulty of the game
		/// </summary>
		inline static GameDifficulty difficulty{GameDifficulty::Beginner};

		/// <summary>
		/// The board itself, a vector of cells
		/// </summary>
		std::vector<MinesweeperCell> board; 
		// It can be one-dimensional due to the fact that it is only in the view that it matters for being two dimensional
		// You just need a reference to the max amount in a row or collumn in order to wrap around to find its neighbour

		/// <summary>
		/// A second copy of the board, minus the safety area around the first click
		/// </summary>
		std::vector<int> possibleMineLocations;

		/// <summary>
		/// The recorded input Queue
		/// </summary>
		std::vector<InputRecord> inputQueue;

		/// <summary>
		/// When a mine is placed, increment the mineCounter for each cell neighbour
		/// </summary>
		/// <param name="index"></param>
		/// <param name="lineMax"></param>
		void initializeNeighbours(int index, int lineMax);

		/// <summary>
		/// Checks the amount of cells around the index which are flagged
		/// </summary>
		/// <param name="index"></param>
		/// <param name="lineMax"></param>
		/// <returns></returns>
		int numberOfFlagNeighbours(int index, int lineMax) const;

		/// <summary>
		/// Flags all the mines on the board
		/// </summary>
		void flagAllMines();

		/// <summary>
		/// Reveals every neighbour if there is no mines nearby
		/// </summary>
		/// <param name="index"></param>
		/// <param name="lineMax"></param>
		void cascade(int index, int lineMax);

		/// <summary>
		/// Checks if the index is within the range of the board size
		/// </summary>
		/// <param name="index"></param>
		/// <returns></returns>
		static constexpr bool isIndexValid(int index);

		/// <summary>
		/// Checks if the cell at the index is revealed
		/// </summary>
		/// <param name="index"></param>
		/// <returns></returns>
		bool isCellRevealed(int index) const;

		/// <summary>
		/// Checks if every cell that is not a mine is revealed
		/// </summary>
		/// <returns></returns>
		bool isBoardRevealed() const;

	};
}