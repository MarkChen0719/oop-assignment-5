#include "Game.h"
#include "raylib.h"

int main() {
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Raylib OOP Assignment 5");
    SetTargetFPS(60);

    Game game(screenWidth, screenHeight);

    while (!WindowShouldClose()) {
        game.update(GetFrameTime());

        BeginDrawing();
        game.render();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
