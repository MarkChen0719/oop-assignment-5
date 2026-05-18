#include "Game.h"

#include "GameObject.h"

namespace {
RectF toRect(const GameObject& object) {
    const Vector2f& position = object.getPosition();
    const Size2f& size = object.getSize();
    return RectF{position.x, position.y, size.width, size.height};
}

bool intersects(const RectF& lhs, const RectF& rhs) {
    return lhs.x < rhs.x + rhs.width &&
           lhs.x + lhs.width > rhs.x &&
           lhs.y < rhs.y + rhs.height &&
           lhs.y + lhs.height > rhs.y;
}
}

Game::Game(int screenWidth, int screenHeight)
    : world_(RectF{40.0f, 95.0f, static_cast<float>(screenWidth - 80), static_cast<float>(screenHeight - 135)}) {
    world_.addObject(factory_.createTreasure(
        Vector2f{130.0f, 180.0f},
        Size2f{80.0f, 80.0f},
        ColorValue{248, 180, 73, 255}
    ));

    world_.addObject(factory_.createSafeZone(
        Vector2f{540.0f, 280.0f},
        Size2f{110.0f, 70.0f},
        ColorValue{109, 196, 142, 255}
    ));

    world_.addObject(factory_.createPlayer(
        "Player",
        Vector2f{350.0f, 210.0f},
        Size2f{70.0f, 70.0f},
        ColorValue{74, 134, 232, 255},
        240.0f
    ));
}

void Game::update(float deltaTime) {
    world_.update(deltaTime, input_.poll());

    const GameObject* player = world_.findFirstOfType(GameObjectType::Player);
    GameObject* treasure = world_.findFirstOfType(GameObjectType::Treasure);
    const GameObject* safeZone = world_.findFirstOfType(GameObjectType::SafeZone);

    if (player == nullptr || safeZone == nullptr) {
        return;
    }

    status_.playerInsideSafeZone = false;

    if (treasure != nullptr && treasure->isActive() && intersects(toRect(*player), toRect(*treasure))) {
        treasure->setActive(false);
        status_.treasureCollected = true;
        status_.message = "Treasure collected! Move to the safe zone.";
    }

    if (intersects(toRect(*player), toRect(*safeZone))) {
        status_.playerInsideSafeZone = true;

        if (status_.treasureCollected) {
            status_.missionComplete = true;
            status_.message = "Mission complete! You secured the treasure.";
        } else {
            status_.message = "You found the safe zone. Pick up the treasure first.";
        }
    } else if (!status_.missionComplete && status_.treasureCollected) {
        status_.message = "Treasure collected! Move to the safe zone.";
    } else if (!status_.missionComplete) {
        status_.message = "Collect the treasure, then reach the safe zone.";
    }
}

void Game::render() const {
    renderer_.draw(world_, status_);
}
