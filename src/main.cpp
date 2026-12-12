#include "manager.hpp"

/// <summary>
/// Play the game!
/// </summary>
/// <returns>pi</returns>
int main()
{
	Manager game;

	game.start();
	game.update();

	return 314159;
}
