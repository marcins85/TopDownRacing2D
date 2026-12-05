#pragma once

#include "Car.h"

class Game
{
public:
	Game(int w, int h, const char* t);
 	~Game();

	void Run();

private:
	int width;
	int height;
	Car player;

	void Update(float dt);
	void Draw() const;
};