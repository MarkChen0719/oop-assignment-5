#include "GameObject.h"

#include <utility>

GameObject::GameObject(std::string name, GameObjectType type, Vector2f position, Size2f size, ColorValue color)
    : name_(std::move(name)), type_(type), position_(position), size_(size), color_(color) {
}

void GameObject::update(float, const InputState&, const RectF&) {
}

const std::string& GameObject::getName() const {
    return name_;
}

GameObjectType GameObject::getType() const {
    return type_;
}

const Vector2f& GameObject::getPosition() const {
    return position_;
}

const Size2f& GameObject::getSize() const {
    return size_;
}

const ColorValue& GameObject::getColor() const {
    return color_;
}

bool GameObject::isActive() const {
    return active_;
}

void GameObject::setActive(bool active) {
    active_ = active;
}

void GameObject::setPosition(Vector2f position) {
    position_ = position;
}

const Vector2f& GameObject::positionRef() const {
    return position_;
}

const Size2f& GameObject::sizeRef() const {
    return size_;
}
