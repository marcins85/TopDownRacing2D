#include "Car.h"
#include "raymath.h"
#include <iostream>

Car::Car(Vector2 p, float s, float w, float h, float r, float a)
	: position(p),
	  speed(s),
	  width(w),
	  height(h),
	  rotationSpeed(r),
	  acceleration(a)
{
}

float Car::GetWidth() const
{
	return width;
}

float Car::GetHeight() const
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

void Car::HandleMovement(CarInput input, float dt)
{
	Vector2 forward = Vector2Rotate({0.0f, -1.0f}, rotation * DEG2RAD);

	rotation += input.steering * rotationSpeed * dt;
	velocity +=
		position += forward * input.throttle * speed * dt;
}

void Car::Update(CarInput input, float dt)
{
	HandleMovement(input, dt);
}

void Car::Render() const
{
	Rectangle rec = {
		position.x,
		position.y,
		width,
		height};

	Vector2 origin = {
		width / 2.0f,
		height / 2.0f};

	DrawRectanglePro(rec, origin, rotation, RED);
}
