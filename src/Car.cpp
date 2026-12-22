#include "Car.h"
#include "raylib.h"
#include "raymath.h"

// Funkcja odpowiedzialna za przyspieszenie, tarcie i ograniczenie prędkości
void Car::HandleThread(CarInput input, Vector2& velocity, Vector2 forward, Vector2 right, float acceleration, float friction, float dt)
{
	float throttle = input.throttle;

	// Obliczanie prędkości dołu i bocznej
	longitudalSpeed = forward.x * velocity.x + forward.y * velocity.y;
	lateralSpeed = right.x * velocity.x + right.y * velocity.y;
	Vector2 longitudalVelocity = forward * longitudalSpeed;
	Vector2 lateralVelocity = right * lateralSpeed;
	float longitudalVelocityLength = sqrtf(longitudalVelocity.x * longitudalVelocity.x + longitudalVelocity.y * longitudalVelocity.y);

	if ((input.throttle * longitudalSpeed) < 0 && longitudalSpeed != 0)
	{
		if (longitudalVelocityLength <= brakeForce * dt)
		{
			longitudalVelocity = {0.0f, 0.0f};
		}
		else
		{
			longitudalVelocity -= Vector2Normalize(longitudalVelocity) * brakeForce * dt;
		}
	}
	else
	{
		longitudalVelocity += forward * throttle * acceleration * dt;
		longitudalVelocityLength = sqrtf(longitudalVelocity.x * longitudalVelocity.x + longitudalVelocity.y * longitudalVelocity.y);
		// float velocityLength = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);

		if (longitudalVelocityLength <= friction * dt)
		{
			longitudalVelocity = {0.0f, 0.0f};
		}
		else
		{
			longitudalVelocity -= Vector2Normalize(longitudalVelocity) * friction * dt;
		}
	}

	velocity = longitudalVelocity + lateralVelocity;
}

// Funkcja odpowiedzialna za rotację pojazdu i hamowanie boczne (grip)
void Car::HandleRotation(float& rotation, Vector2& velocity, float steering, float rotationSpeed, float maxSpeed, Vector2 right, Vector2 forward, float grip, float dt)
{
	// Ograniczenie prędkości maksymalnej
	float velocityLength = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);
	if (velocityLength > maxSpeed)
	{
		velocity = Vector2Normalize(velocity) * maxSpeed;
	}

	// Obliczanie bocznej siły oporu
	Vector2 lateralVelocity = right * lateralSpeed;
	float rotationRatio = longitudalSpeed / maxSpeed;

	// Modyfikacja rotacji na podstawie sterowania
	rotation += steering * rotationSpeed * rotationRatio * dt;

	// Zastosowanie oporu bocznego (grip)
	velocity -= lateralVelocity * grip * dt;
}

Car::Car(Vector2 position, float maxSpeed, float width, float height, float rotationSpeed,
	float acceleration, float friction, float grip, float brakeForce)
	: position(position),
	  maxSpeed(maxSpeed),
	  width(width),
	  height(height),
	  rotationSpeed(rotationSpeed),
	  acceleration(acceleration),
	  friction(friction),
	  grip(grip),
	  brakeForce(brakeForce)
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

void Car::HandleMovement(float dt)
{
	// Obliczanie wektorów kierunkowych
	Vector2 forward = Vector2Rotate({0.0f, -1.0f}, rotation * DEG2RAD);
	Vector2 right = Vector2Rotate({1.0f, 0.0f}, rotation * DEG2RAD);

	// Obsługa przyspieszenia i tarcia (gaz/kotwiczenie)
	HandleThread(input, velocity, forward, right, acceleration, friction, dt);

	// Rotacja pojazdu na podstawie sterowania
	HandleRotation(rotation, velocity, input.steering, rotationSpeed, maxSpeed, right, forward, grip, dt);

	// Aktualizacja pozycji pojazdu
	position += velocity * dt;
}

void Car::Update(CarInput input, float dt)
{
	this->input = input;
	HandleMovement(dt);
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
