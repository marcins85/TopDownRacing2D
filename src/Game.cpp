#include "Game.h"
#include "raylib.h"

Game::Game(int w, int h, const char* t) 
	: width(w), 
	  height(h), 
	  player({ (float)width / 2, (float)height / 2 }, 200.0f, 20, 40, 120.0f)
{
	InitWindow(w, h, t);
	SetTargetFPS(60);
}

Game::~Game()
{
	CloseWindow();
}

void Game::Run()
{
	while (!WindowShouldClose())
	{
		float deltaTime = GetFrameTime();
		Update(deltaTime);
		Draw();
	}
}

void Game::Update(float dt)
{
	player.HandleMovement(dt);
}

void Game::Draw() const
{
	BeginDrawing();
	ClearBackground(DARKGREEN);

	DrawFPS(20, 20);

	constexpr int recWidth = 800;
	constexpr int recHeight = 600;
	DrawRectangle(width / 2 - recWidth / 2, height / 2 - recHeight / 2, recWidth, recHeight, DARKGRAY);

	player.Render();

	EndDrawing();
}
