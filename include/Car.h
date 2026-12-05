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
	float GetSpeed() const;

	void HandleMovement(CarInput input, float dt);
	void Update(CarInput input, float dt);
	void Render() const;

private:
	Vector2 position = { 0.0f, 0.0f };
	float speed = 0;
	float width = 0;
	float height = 0;
	float rotationSpeed = 0;
	float rotation = 0;
};