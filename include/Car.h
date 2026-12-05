#pragma once

#include "raylib.h"

class Car
{
public:
	Car() = default;
	Car(Vector2 p, float s, int w, int h, float r);

	int GetWidth() const;
	int GetHeight() const;
	Vector2 GetPosition() const;
	float GetSpeed() const;

	void HandleMovement(float dt);
	void Render() const;

private:
	Vector2 position = { 0.0f, 0.0f };
	float speed = 0;
	int width = 0;
	int height = 0;
	float rotationSpeed = 0;
	float rotation = 0;
};