#include "raylib.h"

int main()
{
    constexpr int screenWidth = 960;
    constexpr int screenHeight = 540;
    constexpr Color deepNavy{0x13, 0x1F, 0x2E, 0xFF};
    constexpr Color lanternAmber{0xF2, 0xB8, 0x4B, 0xFF};
    constexpr Color warmIvory{0xFF, 0xE8, 0xB0, 0xFF};

    InitWindow(screenWidth, screenHeight, "Oath of the Wick");
    if (!IsWindowReady()) {
        return 1;
    }
    SetTargetFPS(60);

    bool useIvory = false;
    float playerX = 120.0f;
    float playerY = 435.0f;

    while (!WindowShouldClose()) {
        const float step = 200.0f * GetFrameTime();

        // Movement logic
        if (IsKeyDown(KEY_A)) {
            playerX -= step;
        }
        if (IsKeyDown(KEY_D)) {
            playerX += step;
        }

        // Jumping logic
        if (IsKeyDown(KEY_W)) {
            playerY -= step;
        }

        if (IsKeyDown(KEY_S)) {
            playerY += step;
        }


        // Read input and update the state once per frame.
        const Vector2 mousePosition = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            useIvory = !useIvory;
        }

        // Draw the current frame.
        BeginDrawing();
        ClearBackground(deepNavy);
        DrawRectangleV({playerX, playerY}, {24.0f, 48.0f}, LIGHTGRAY);
        DrawCircleV(mousePosition, 30.0f, useIvory ? warmIvory : lanternAmber);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
