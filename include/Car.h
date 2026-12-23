#pragma once

#include "raylib.h"

struct CarInput
{
    /** Throttle input ranging from -1.0 (braking) to 1.0 (acceleration) */
    float throttle = 0.0f;

    /** Steering input ranging from -1.0 (left) to 1.0 (right) */
    float steering = 0.0f;
};

/**
 * @brief Car class - A physics-based vehicle for top-down racing game
 * 
 * Handles position, velocity, rotation, and movement simulation with acceleration,
 * friction, grip, and braking mechanics.
 */
class Car
{
public:
    /**
     * @brief Construct a new car with the specified properties
     * 
     * @param position Initial world position (Vector2)
     * @param maxSpeed Maximum speed in units per second
     * @param width Width of the car for rendering
     * @param height Height of the car for rendering
     * @param rotationSpeed How fast the car can turn (degrees per second)
     * @param acceleration Acceleration rate
     * @param friction Friction force that slows down the car
     * @param grip Lateral grip/traction coefficient
     * @param brakeForce Braking force for deceleration
     * @param maxReverseSpeed Maximum speed when driving in reverse (slower than maxSpeed)
     */
    Car(Vector2 position, float maxSpeed, float width, float height, float rotationSpeed,
        float acceleration, float friction, float grip, float brakeForce, float maxReverseSpeed);

    /** Get car width */
    float GetWidth() const;

    /** Get car height */
    float GetHeight() const;

    /** Get current world position */
    Vector2 GetPosition() const;

    /** Handle movement updates (physics, acceleration, rotation) */
    void HandleMovement(float dt);

    /** Update input and advance physics for this frame */
    void Update(CarInput input, float dt);

    /** Render the car to screen */
    void Render() const;

private:
	    // Basic properties
	    Vector2 position{0.0f, 0.0f};
	    float maxSpeed = 0.0f;
	    float width = 0.0f;
	    float height = 0.0f;
	    float rotationSpeed = 0.0f;
	    float acceleration = 0.0f;
	    float friction = 0.0f;
	    float grip = 0.0f;
	    float brakeForce = 0.0f;
	    float maxReverseSpeed = 0.0f;
	    float rotation = 0.0f;
	    Vector2 velocity{0.0f, 0.0f};
	    CarInput input{0.0f, 0.0f};
	    float longitudinalSpeed = 0.0f;
	    float lateralSpeed = 0.0f;

	    // Helper methods for movement handling
	    void HandleThrottle(CarInput input, Vector2& velocity, Vector2 forward, Vector2 right, float acceleration, float friction, float dt);
	    void HandleRotation(float& rotation, Vector2& velocity, float steering, float rotationSpeed, float maxSpeed, Vector2 right, Vector2 forward, float grip, float dt);

};
