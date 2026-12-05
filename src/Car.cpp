#include "Car.h"

Car::Car(Vector2 p, float s, int w, int h, float r) : position(p), speed(s), width(w), height(h), rotationSpeed(r)
{

}

int Car::GetWidth() const
{
	return width;
}

int Car::GetHeight() const
{
	return height;
}

Vector2 Car::GetPosition() const
{
	return position;
}

float Car::GetSpeed() const
{
	return speed;
}

void Car::HandleMovement(float dt)
{
	if (IsKeyDown(KEY_W))
	{
		position.y -= speed * dt;
	}

	if (IsKeyDown(KEY_S))
	{
		position.y += speed * dt;
	}

	if (IsKeyDown(KEY_A))
	{
		rotation -= rotationSpeed * dt;
	}

	if (IsKeyDown(KEY_D))
	{
		rotation += rotationSpeed * dt;
	}
}

void Car::Render() const
{
	Rectangle rec = { (int)position.x, (int)position.y, width, height };
	DrawRectanglePro(rec, { (float)width/2, (float)height/2 }, rotation, RED);
}
