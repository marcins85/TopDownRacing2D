#include "Car.h"
#include "raymath.h"

Car::Car(Vector2 position, float maxSpeed, float width, float height, float rotationSpeed,
	float acceleration, float friction)
	: position(position),
	  maxSpeed(maxSpeed),
	  width(width),
	  height(height),
	  rotationSpeed(rotationSpeed),
	  acceleration(acceleration),
	  friction(friction)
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

void Car::HandleMovement(CarInput input, float dt)
{
	Vector2 forward = Vector2Rotate({0.0f, -1.0f}, rotation * DEG2RAD);
	Vector2 right = Vector2Rotate({1.0f, 0.0f}, rotation * DEG2RAD);

	velocity += forward * input.throttle * acceleration * dt;
	float velocityLength = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);

	if (velocityLength <= friction * dt)
	{
		velocity = {0.0f, 0.0f};
	}
	else
	{
		velocity -= Vector2Normalize(velocity) * friction * dt;
	}

	velocityLength = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);

	if (velocityLength > maxSpeed)
	{
		velocity = Vector2Normalize(velocity) * maxSpeed;
		velocityLength = maxSpeed;
	}

	float longitudalSpeed = forward.x * velocity.x + forward.y * velocity.y;
	float lateralSpeed = right.x * velocity.x + right.y * velocity.y;
	Vector2 lateralVelocity = right * lateralSpeed;
	float grip = 10.0f;
	float rotationRatio = longitudalSpeed / maxSpeed;

	if (longitudalSpeed < 0)
	{
		rotation -= input.steering * rotationSpeed * rotationRatio * dt;
	}
	else
	{
		rotation += input.steering * rotationSpeed * rotationRatio * dt;
	}

	velocity -= lateralVelocity * grip * dt;
	position += velocity * dt;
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
