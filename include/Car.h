#pragma once

#include "raylib.h"

class Car
{
public:
	Car() = default;
	Car(Vector2 p, float s, float w, float h, float r);

	float GetWidth() const;
	float GetHeight() const;
	Vector2 GetPosition() const;
	float GetSpeed() const;

	void HandleMovement(float dt);
	void Render() const;

private:
	Vector2 position = { 0.0f, 0.0f };
	float speed = 0;
	float width = 0;
	float height = 0;
	float rotationSpeed = 0;
	float rotation = 0;
};