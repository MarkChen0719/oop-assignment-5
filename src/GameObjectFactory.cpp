#include "GameObjectFactory.h"

#include <memory>
#include <utility>

std::unique_ptr<GameObject> GameObjectFactory::createDecoration(
    const std::string& name,
    Vector2f position,
    Size2f size,
    ColorValue color
) const {
    return std::make_unique<GameObject>(name, GameObjectType::Decoration, position, size, color);
}

std::unique_ptr<GameObject> GameObjectFactory::createTreasure(
    Vector2f position,
    Size2f size,
    ColorValue color
) const {
    return std::make_unique<GameObject>("Treasure", GameObjectType::Treasure, position, size, color);
}

std::unique_ptr<GameObject> GameObjectFactory::createSafeZone(
    Vector2f position,
    Size2f size,
    ColorValue color
) const {
    return std::make_unique<GameObject>("Safe Zone", GameObjectType::SafeZone, position, size, color);
}

std::unique_ptr<Player> GameObjectFactory::createPlayer(
    const std::string& name,
    Vector2f position,
    Size2f size,
    ColorValue color,
    float speed
) const {
    return std::make_unique<Player>(name, position, size, color, speed);
}
