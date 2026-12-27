#include <stdbool.h>

#include "raylib.h"

int main(void)
{
    // Configuration
    const Color deepNavy = {0x13, 0x1F, 0x2E, 0xFF};
    const Color lanternAmber = {0xF2, 0xB8, 0x4B, 0xFF};
    const Color warmIvory = {0xFF, 0xE8, 0xB0, 0xFF};

    const int screenWidth = 960;
    const int screenHeight = 540;

    const float groundY = 483.0f;
    const float playerWidth = 24.0f;
    const float playerHeight = 48.0f;

    const float jumpVelocity = -500.0f;
    const float gravity = 1000.0f;
    const float movementSpeed = 200.0f;
    const float cosshairRadius = 10.0f;
    const int targhetFPS = 60;

    const float standingY = groundY - playerHeight;

    //Window initialization
    InitWindow(screenWidth, screenHeight, "Oath of the Wick");
    if (!IsWindowReady()) {
        return 1;
    }
    SetTargetFPS(targetFPS);
    // Persistent game state
    bool useIvory = false;
    float playerX = 120.0f;

    float playerY = standingY;
    float verticalSpeed = 0.0f;

    while (!WindowShouldClose()) {
        // Frame timing
        const float frameTime = GetFrameTime();
        const float step = movementSpeed * frameTime;

        // Input handling
        if (IsKeyDown(KEY_A)) {
            playerX -= step;
        }
        if (IsKeyDown(KEY_D)) {
            playerX += step;
        }
        if (IsKeyPressed(KEY_SPACE) && playerY >= standingY) {
            verticalSpeed = jumpVelocity;
        }

        // Movement and Physics
        verticalSpeed += gravity * frameTime;
        playerY += verticalSpeed * frameTime;

        if (playerY >= standingY) {
            playerY = standingY;
            verticalSpeed = 0.0f;
        }

        // Aiming
        const Vector2 mousePosition = GetMousePosition();
        const Vector2 aimOrigin = {
            playerX + playerWidth / 2, 
            playerY + playerHeight / 2
        };
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            useIvory = !useIvory;
        }

        // Rendering
        BeginDrawing();
        ClearBackground(deepNavy);

        // Draw player
        DrawRectangleV((Vector2){playerX, playerY}, (Vector2){playerWidth, playerHeight}, LIGHTGRAY);

        // Draw ground
        DrawLineEx((Vector2){0, groundY}, (Vector2){screenWidth, groundY}, 1.0f, GRAY);

        // Draw floor
        DrawLineEx((Vector2){0, groundY + 1}, (Vector2){screenWidth, groundY + 1}, 1.0f, GRAY);

        // Draw aim
        DrawCircleV(mousePosition, 10.0f, useIvory ? warmIvory : lanternAmber);
        DrawLineV(aimOrigin, mousePosition, lanternAmber);

        //End of frame
        EndDrawing();
    }
    
        // Cleanup

    CloseWindow();
    return 0;
}
