#pragma once

#include "Car.h"

/**
 * @brief Game class - main game loop controller
 * 
 * Responsible for managing the game window, input handling, physics updates,
 * and the render cycle. Owns the player Car instance.
 */
class Game
{
public:
    /**
     * @brief Construct a new game
     * 
     * Initializes the game window and creates the player car at the center of the screen.
     * 
     * @param width Window width in pixels
     * @param height Window height in pixels
     * @param title Window title
     */
    Game(int width, int height, const char* title);
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    /** Run the main game loop until the window is closed */
    void Run();

private:
    /** Game window width in pixels */
    int width;

    /** Game window height in pixels */
    int height;

    /** Player-controlled car */
    Car player;

    /** Process input and advance physics for one frame */
    void Update(float dt);

    /** Render the game */
    void Draw() const;
};
