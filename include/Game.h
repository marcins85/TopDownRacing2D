#pragma once

#include "Car.h"
#include <algorithm>

// Game class - main game loop controller
// Responsible for managing the game window, input handling, and rendering cycle
class Game
{
public:
	Game(int width, int height, const char* title);
 	~Game();

	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

	void Run();

private:
	int width;
	int height;
	Car player;

	void Update(float dt);
	void Draw() const;
};
