#include "raylib.h"

void MyDrawing(int width, int height)
{
	BeginDrawing();
	ClearBackground(DARKGREEN);

	constexpr int recWidth = 800;
	constexpr int recHeight = 600;
	DrawRectangle(width / 2 - recWidth / 2, height / 2 - recHeight / 2, recWidth, recHeight, DARKGRAY);

	EndDrawing();
}

void Update()
{

}

int main()
{
	int width = 1280;
	int height = 720;
	InitWindow(width, height, "Top Down Racing");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		Update();
		MyDrawing(width, height);
	}

	CloseWindow();

	return 0;
}
