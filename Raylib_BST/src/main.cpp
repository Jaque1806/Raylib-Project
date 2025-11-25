#include "raylib.h"
#include "BSearchTreeDS.h"
#include <iostream>

int main() {
    InitWindow(1024, 600, "BST Visualization");
    SetTargetFPS(60);

    BSearchTreeDS bstVis;

    while (!WindowShouldClose()) {
        bstVis.Update();

        BeginDrawing();
        ClearBackground(LIGHTGRAY);

        //DrawText( 10, 10, 20, BLACK);

        bstVis.Draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
