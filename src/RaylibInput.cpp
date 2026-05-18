#include "RaylibInput.h"

#include "raylib.h"

InputState RaylibInput::poll() const {
    InputState state;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
        state.horizontal -= 1.0f;
    }
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
        state.horizontal += 1.0f;
    }
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
        state.vertical -= 1.0f;
    }
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
        state.vertical += 1.0f;
    }

    return state;
}
