#include "Car.h"
#include "raymath.h"

// Funkcja odpowiedzialna za przyspieszenie, tarcie i ograniczenie prędkości
void Car::HandleThread(CarInput input, Vector2& velocity, Vector2 forward, float acceleration, float friction, float dt)
{
	float throttle = input.throttle;

	velocity += forward * throttle * acceleration * dt;
	float velocityLength = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);

	if (velocityLength <= friction * dt)
	{
		velocity = {0.0f, 0.0f};
	}
	else
	{
		velocity -= Vector2Normalize(velocity) * friction * dt;
	}
}

// Funkcja odpowiedzialna za rotację pojazdu i hamowanie boczne (grip)
void Car::HandleRotation(float& rotation, Vector2& velocity, float steering, float rotationSpeed, float maxSpeed, Vector2 right, Vector2 forward, float grip, float dt)
{
	// Obliczanie prędkości dołu i bocznej
	float longitudalSpeed = forward.x * velocity.x + forward.y * velocity.y;
	float lateralSpeed = right.x * velocity.x + right.y * velocity.y;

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
	float acceleration, float friction, float grip)
	: position(position),
	  maxSpeed(maxSpeed),
	  width(width),
	  height(height),
	  rotationSpeed(rotationSpeed),
	  acceleration(acceleration),
	  friction(friction),
	  grip(grip)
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
	// Obliczanie wektorów kierunkowych
	Vector2 forward = Vector2Rotate({0.0f, -1.0f}, rotation * DEG2RAD);
	Vector2 right = Vector2Rotate({1.0f, 0.0f}, rotation * DEG2RAD);

	// Obsługa przyspieszenia i tarcia (gaz/kotwiczenie)
	HandleThread(input, velocity, forward, acceleration, friction, dt);

	// Rotacja pojazdu na podstawie sterowania
	HandleRotation(rotation, velocity, input.steering, rotationSpeed, maxSpeed, right, forward, grip, dt);

	// Aktualizacja pozycji pojazdu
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
