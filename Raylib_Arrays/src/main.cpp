// main.cpp
#include "ArrayDS.h"
#include "raylib.h"

int main() {
    // Initialize window
    const int screenWidth = 900;
    const int screenHeight = 400;
    InitWindow(screenWidth, screenHeight, "Array Visualisation");
    SetTargetFPS(60);

    // Create the data-structure visualizer
    ArrayDS arrayDS;

    // Main loop
    while (!WindowShouldClose()) {
        // Input & logic update
        arrayDS.Update();

        // Drawing
        BeginDrawing();
        ClearBackground(LIGHTGRAY);

        arrayDS.Draw();

        EndDrawing();
    }

    // Cleanup and exit
    CloseWindow();
    return 0;
}
