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
		float acceleration, float friction, float grip, float brakeForce);

	float GetWidth() const;
	float GetHeight() const;
	Vector2 GetPosition() const;

	void HandleMovement(float dt);
	void Update(CarInput input, float dt);
	void Render() const;

private:
	// Podstawowe właściwości
	Vector2 position = {0.0f, 0.0f};
	float maxSpeed = 0.0f;
	float width = 0.0f;
	float height = 0.0f;
	float rotationSpeed = 0.0f;
	float acceleration = 0.0f;
	float friction = 0.0f;
	float grip = 0.0f;
	float brakeForce = 0.0f;
	float rotation = 0.0f;
	Vector2 velocity = {0.0f, 0.0f};
	CarInput input;
	float longitudalSpeed = 0.0f;
	float lateralSpeed = 0.0f;

	// Pomocnicze funkcje do obsługi ruchu
	void HandleThread(CarInput input, Vector2& velocity, Vector2 forward, Vector2 right, float acceleration, float friction, float dt);
	void HandleRotation(float& rotation, Vector2& velocity, float steering, float rotationSpeed, float maxSpeed, Vector2 right, Vector2 forward, float grip, float dt);

};
