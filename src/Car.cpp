#include "Car.h"
#include "raymath.h"
#include <iostream>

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
	Vector2 forward = Vector2Rotate({0.0f, -1.0f}, rotation * DEG2RAD);
	if (IsKeyDown(KEY_W))
	{
		position.y += forward.y * speed * dt;
		position.x += forward.x * speed * dt;
	}

	if (IsKeyDown(KEY_S))
	{
		position.y -= forward.y * speed * dt;
		position.x -= forward.x * speed * dt;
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
	Rectangle rec = { 
		position.x, 
		position.y, 
		static_cast<float>(width), 
		static_cast<float>(height)
	};

	Vector2 origin = {
		width / 2.0f,
		height / 2.0f
	};

	DrawRectanglePro(rec, origin, rotation, RED);
}
