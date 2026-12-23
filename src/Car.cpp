#include "Car.h"
#include "raylib.h"
#include "raymath.h"

void Car::HandleThrottle(CarInput input, Vector2& velocity, Vector2 forward, Vector2 right, float acceleration, float friction, float dt)
{
    float throttle = input.throttle;

    // Calculate longitudinal and lateral speed
    longitudinalSpeed = forward.x * velocity.x + forward.y * velocity.y;
    lateralSpeed = right.x * velocity.x + right.y * velocity.y;
    Vector2 longitudinalVelocity = forward * longitudinalSpeed;
    Vector2 lateralVelocity = right * lateralSpeed;
    float longitudinalVelocityLength = sqrtf(longitudinalVelocity.x * longitudinalVelocity.x + longitudinalVelocity.y * longitudinalVelocity.y);

    if ((throttle * longitudinalSpeed) < 0 && longitudinalSpeed != 0)
    {
        // Braking when throttle opposes motion direction
        float brakeDistance = brakeForce * dt;
        if (longitudinalVelocityLength <= brakeDistance)
        {
            longitudinalVelocity = {0.0f, 0.0f};
        }
        else
        {
            longitudinalVelocity -= Vector2Normalize(longitudinalVelocity) * brakeForce * dt;
        }
    }
    else
    {
        // Acceleration or no throttle input
        longitudinalVelocity += forward * throttle * acceleration * dt;
        float velocityLength = sqrtf(longitudinalVelocity.x * longitudinalVelocity.x + longitudinalVelocity.y * longitudinalVelocity.y);

        if (velocityLength <= friction * dt)
        {
            longitudinalVelocity = {0.0f, 0.0f};
        }
        else
        {
            longitudinalVelocity -= Vector2Normalize(longitudinalVelocity) * friction * dt;
        }
    }

	velocity = longitudinalVelocity + lateralVelocity;
}

// Handle rotation and lateral grip (traction)
void Car::HandleRotation(float& rotation, Vector2& velocity, float steering, float rotationSpeed, float maxSpeed, Vector2 right, Vector2 forward, float grip, float dt)
{
	// Ograniczenie prędkości maksymalnej
	float velocityLength = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);
	if (velocityLength > maxSpeed)
	{
		velocity = Vector2Normalize(velocity) * maxSpeed;
	}

	// Rozkład prędkości na składową wzdłużną (przód/tył) i boczną
	longitudinalSpeed = forward.x * velocity.x + forward.y * velocity.y;
	lateralSpeed = right.x * velocity.x + right.y * velocity.y;
	Vector2 lateralVelocity = right * lateralSpeed;

	// Ograniczenie prędkości cofania - samochód cofa się wolniej niż jedzie do przodu
	if (longitudinalSpeed < 0)
	{
		longitudinalSpeed = (longitudinalSpeed < -maxReverseSpeed) ? -maxReverseSpeed : longitudinalSpeed;
		velocity = forward * longitudinalSpeed + lateralVelocity;
	}

	// Obliczanie bocznej siły oporu
	float rotationRatio = longitudinalSpeed / maxSpeed;

	// Modyfikacja rotacji na podstawie sterowania
	rotation += steering * rotationSpeed * rotationRatio * dt;

	// Zastosowanie oporu bocznego (grip)
	velocity -= lateralVelocity * grip * dt;
}

Car::Car(Vector2 position, float maxSpeed, float width, float height, float rotationSpeed,
    float acceleration, float friction, float grip, float brakeForce, float maxReverseSpeed)
    : position{position},
      maxSpeed(maxSpeed),
      width(width),
      height(height),
      rotationSpeed(rotationSpeed),
      acceleration(acceleration),
      friction(friction),
      grip(grip),
      brakeForce(brakeForce),
      maxReverseSpeed(maxReverseSpeed)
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
    // Calculate direction vectors
    Vector2 forward = Vector2Rotate({0.0f, -1.0f}, rotation * DEG2RAD);
    Vector2 right = Vector2Rotate({1.0f, 0.0f}, rotation * DEG2RAD);

    // Handle acceleration and friction (gas/friction)
    HandleThrottle(input, velocity, forward, right, acceleration, friction, dt);

    // Vehicle rotation based on steering input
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
