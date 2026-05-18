#include "Player.h"

#include <algorithm>
#include <cmath>
#include <utility>

Player::Player(std::string name, Vector2f position, Size2f size, ColorValue color, float speed)
    : GameObject(std::move(name), GameObjectType::Player, position, size, color), speed_(speed) {
}

void Player::update(float deltaTime, const InputState& input, const RectF& worldBounds) {
    Vector2f direction{input.horizontal, input.vertical};
    const float length = std::sqrt((direction.x * direction.x) + (direction.y * direction.y));

    if (length > 0.0f) {
        direction.x /= length;
        direction.y /= length;
    }

    Vector2f nextPosition{
        positionRef().x + direction.x * speed_ * deltaTime,
        positionRef().y + direction.y * speed_ * deltaTime
    };

    const float minX = worldBounds.x;
    const float minY = worldBounds.y;
    const float maxX = worldBounds.x + worldBounds.width - sizeRef().width;
    const float maxY = worldBounds.y + worldBounds.height - sizeRef().height;

    nextPosition.x = std::clamp(nextPosition.x, minX, maxX);
    nextPosition.y = std::clamp(nextPosition.y, minY, maxY);

    setPosition(nextPosition);
}
