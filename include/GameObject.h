#pragma once

#include "InputState.h"
#include "MathTypes.h"

#include <string>

enum class GameObjectType {
    Decoration,
    Treasure,
    SafeZone,
    Player
};

class GameObject {
public:
    GameObject(std::string name, GameObjectType type, Vector2f position, Size2f size, ColorValue color);
    virtual ~GameObject() = default;

    virtual void update(float deltaTime, const InputState& input, const RectF& worldBounds);

    const std::string& getName() const;
    GameObjectType getType() const;
    const Vector2f& getPosition() const;
    const Size2f& getSize() const;
    const ColorValue& getColor() const;
    bool isActive() const;
    void setActive(bool active);

protected:
    void setPosition(Vector2f position);

private:
    std::string name_;
    GameObjectType type_;
    Vector2f position_;
    Size2f size_;
    ColorValue color_;
    bool active_ = true;

protected:
    const Vector2f& positionRef() const;
    const Size2f& sizeRef() const;
};
