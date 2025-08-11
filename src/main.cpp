

#include "raylib.h"

int main()
{
    // Initialize the window
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Multiplayer Game - CMake Setup Test");
    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Hello CMake + VS Code + Raylib!", 190, 200, 20, LIGHTGRAY);
        DrawText("Press ESC to exit", 300, 230, 16, GRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}