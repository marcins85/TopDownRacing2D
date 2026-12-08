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
	Car(Vector2 p, float s, float w, float h, float r);

	float GetWidth() const;
	float GetHeight() const;
	Vector2 GetPosition() const;

	void HandleMovement(CarInput input, float dt);
	void Update(CarInput input, float dt);
	void Render() const;

private:
	Vector2 position = { 0.0f, 0.0f };
	Vector2 velocity = { 0.0f, 0.0f };
	float maxSpeed = 0.0f;
	float width = 0.0f;
	float height = 0.0f;
	float rotationSpeed = 0.0f;
	float rotation = 0.0f;
	float acceleration = 80.0f;
	float maxReverseSpeed = 50.0f;
};