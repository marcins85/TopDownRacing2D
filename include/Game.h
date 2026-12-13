#pragma once

#include "Car.h"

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
