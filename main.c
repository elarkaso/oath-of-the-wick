#include <stdbool.h>

#include "raylib.h"

int main(void)
{
    const int screenWidth = 960;
    const int screenHeight = 540;
    const Color deepNavy = {0x13, 0x1F, 0x2E, 0xFF};
    const Color lanternAmber = {0xF2, 0xB8, 0x4B, 0xFF};
    const Color warmIvory = {0xFF, 0xE8, 0xB0, 0xFF};

    InitWindow(screenWidth, screenHeight, "Oath of the Wick");
    if (!IsWindowReady()) {
        return 1;
    }
    SetTargetFPS(60);

    bool useIvory = false;
    float playerX = 120.0f;

    const float standingY = 483.0f - 48.0f;
    float playerY = standingY;
    float verticalSpeed = 0.0f;

    while (!WindowShouldClose()) {
        const float frameTime = GetFrameTime();
        const float step = 200.0f * frameTime;

        // Movement logic
        if (IsKeyDown(KEY_A)) {
            playerX -= step;
        }
        if (IsKeyDown(KEY_D)) {
            playerX += step;
        }
        if (IsKeyDown(KEY_W)) {
            playerY -= step;
        }

        if (IsKeyDown(KEY_S)) {
            playerY += step;
        }

        // Jumping logic
        if (IsKeyPressed(KEY_SPACE) && playerY >= standingY) {
            verticalSpeed = -500.0f;
        }

        verticalSpeed += 1000.0f * frameTime;
        playerY += verticalSpeed * frameTime;

        if (playerY >= standingY) {
            playerY = standingY;
            verticalSpeed = 0.0f;
        }

        // Read input and update the state once per frame.
        const Vector2 mousePosition = GetMousePosition();
        const Vector2 aimOrigin = {playerX + 12.0f, playerY + 24.0f};
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            useIvory = !useIvory;
        }

        // Start of frame
        BeginDrawing();
        ClearBackground(deepNavy);

        // Draw player
        DrawRectangleV((Vector2){playerX, playerY}, (Vector2){24.0f, 48.0f}, LIGHTGRAY);

        // Draw ground
        DrawLine(0, 483, screenWidth, 483, GRAY);

        // Draw aim
        DrawCircleV(mousePosition, 10.0f, useIvory ? warmIvory : lanternAmber);
        DrawLineV(aimOrigin, mousePosition, lanternAmber);

        //End of frame
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
