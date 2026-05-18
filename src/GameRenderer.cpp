#include "GameRenderer.h"

#include "raylib.h"

namespace {
Color toRaylibColor(const ColorValue& color) {
    return Color{color.r, color.g, color.b, color.a};
}

Color missionColor(const GameStatus& status) {
    if (status.missionComplete) {
        return Color{54, 179, 126, 255};
    }
    if (status.treasureCollected) {
        return Color{250, 168, 26, 255};
    }
    return Color{62, 100, 255, 255};
}
}

void GameRenderer::draw(const GameWorld& world, const GameStatus& status) const {
    ClearBackground(Color{244, 246, 251, 255});

    DrawRectangleRounded(Rectangle{18.0f, 14.0f, 764.0f, 66.0f}, 0.2f, 10, Color{255, 255, 255, 255});
    DrawRectangleRoundedLinesEx(Rectangle{18.0f, 14.0f, 764.0f, 66.0f}, 0.2f, 10, 2.0f, missionColor(status));
    DrawText("Mission: collect the treasure and return to the safe zone", 32, 26, 24, DARKGRAY);
    DrawText(status.message.c_str(), 32, 54, 18, missionColor(status));

    const RectF& bounds = world.getBounds();
    DrawRectangleLinesEx(
        Rectangle{bounds.x, bounds.y, bounds.width, bounds.height},
        3.0f,
        Color{70, 70, 70, 255}
    );

    for (const auto& object : world.getObjects()) {
        if (!object->isActive()) {
            continue;
        }

        const Vector2f& position = object->getPosition();
        const Size2f& size = object->getSize();
        const Rectangle rectangle{position.x, position.y, size.width, size.height};

        if (object->getType() == GameObjectType::Player) {
            DrawRectangleRounded(rectangle, 0.25f, 8, toRaylibColor(object->getColor()));
            DrawCircleV(Vector2{position.x + 21.0f, position.y + 24.0f}, 5.0f, RAYWHITE);
            DrawCircleV(Vector2{position.x + 49.0f, position.y + 24.0f}, 5.0f, RAYWHITE);
            DrawCircleV(Vector2{position.x + 21.0f, position.y + 24.0f}, 2.0f, BLACK);
            DrawCircleV(Vector2{position.x + 49.0f, position.y + 24.0f}, 2.0f, BLACK);
            DrawLineEx(
                Vector2{position.x + 22.0f, position.y + 48.0f},
                Vector2{position.x + 48.0f, position.y + 48.0f},
                4.0f,
                RAYWHITE
            );
        } else if (object->getType() == GameObjectType::Treasure) {
            DrawRectangleRounded(rectangle, 0.18f, 8, toRaylibColor(object->getColor()));
            DrawCircleV(
                Vector2{position.x + (size.width / 2.0f), position.y + (size.height / 2.0f)},
                15.0f,
                Color{255, 242, 145, 255}
            );
            DrawText("Pick me up", static_cast<int>(position.x - 2.0f), static_cast<int>(position.y - 22.0f), 18, Color{120, 92, 29, 255});
        } else if (object->getType() == GameObjectType::SafeZone) {
            DrawRectangleRounded(rectangle, 0.18f, 8, Color{214, 244, 224, 255});
            DrawRectangleRoundedLinesEx(
                rectangle,
                0.18f,
                8,
                4.0f,
                status.treasureCollected ? Color{54, 179, 126, 255} : Color{123, 142, 132, 255}
            );
            DrawText(
                status.treasureCollected ? "Drop-off point ready" : "Locked until treasure is found",
                static_cast<int>(position.x - 22.0f),
                static_cast<int>(position.y - 22.0f),
                18,
                Color{48, 93, 65, 255}
            );
        } else {
            DrawRectangleRounded(rectangle, 0.18f, 8, toRaylibColor(object->getColor()));
            DrawText(
                object->getName().c_str(),
                static_cast<int>(position.x),
                static_cast<int>(position.y - 22.0f),
                18,
                Color{50, 56, 67, 255}
            );
        }
    }

    DrawText("Controls: WASD or Arrow Keys", 20, 420, 18, Color{90, 99, 116, 255});
    DrawText(status.treasureCollected ? "Treasure: secured" : "Treasure: missing", 300, 420, 18, DARKGRAY);
    DrawText(status.playerInsideSafeZone ? "Safe zone: occupied" : "Safe zone: clear", 520, 420, 18, DARKGRAY);
}
