#pragma once

#include "raylib.h"

struct CarInput
{
	float throttle = 0.0f;
	float steering = 0.0f;
};

class Car
{
public:
	Car(Vector2 position, float maxSpeed, float width, float height, float rotSpeed,
		float acceleration, float friction, float grip);

	float GetWidth() const;
	float GetHeight() const;
	Vector2 GetPosition() const;

	void HandleMovement(CarInput input, float dt);
	void Update(CarInput input, float dt);
	void Render() const;

private:
	Vector2 position = {0.0f, 0.0f};
	float maxSpeed = 0.0f;
	float width = 0.0f;
	float height = 0.0f;
	float rotationSpeed = 0.0f;
	float acceleration = 0.0f;
	float friction = 0.0f;
	float grip = 0.0f;
	float rotation = 0.0f;
	Vector2 velocity = {0.0f, 0.0f};
};
