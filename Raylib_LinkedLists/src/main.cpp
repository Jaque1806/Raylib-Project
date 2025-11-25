#include "raylib.h"
#include "LinkedListsDS.h"

int main() {
    InitWindow(900, 400, "Linked List Visualisation");
    SetTargetFPS(60);

    LinkedListsDS ds;  // our data structure

    while (!WindowShouldClose()) {
        ds.Update();

        BeginDrawing();
        ClearBackground(LIGHTGRAY);

        ds.Draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
