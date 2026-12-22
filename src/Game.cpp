#include "Game.h"
#include "raylib.h"

Game::Game(int width, int height, const char *title)
	: width(width),
	  height(height),
	  player({width / 2.0f, height / 2.0f}, 100.0f, 20.0f, 40.0f, 120.0f, 40.0f, 30.0f, 10.0f, 40.0f)
{
	InitWindow(width, height, title);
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
	CarInput input;

	if (IsKeyDown(KEY_W))
		input.throttle += 1.0f;

	if (IsKeyDown(KEY_S))
		input.throttle -= 1.0f;

	if (IsKeyDown(KEY_A))
		input.steering -= 1.0f;

	if (IsKeyDown(KEY_D))
		input.steering += 1.0f;

	player.Update(input, dt);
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
