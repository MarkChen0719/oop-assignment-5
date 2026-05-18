#include "GameWorld.h"

#include <memory>
#include <utility>

GameWorld::GameWorld(RectF bounds) : bounds_(bounds) {
}

void GameWorld::addObject(std::unique_ptr<GameObject> object) {
    objects_.push_back(std::move(object));
}

void GameWorld::update(float deltaTime, const InputState& input) {
    for (const std::unique_ptr<GameObject>& object : objects_) {
        object->update(deltaTime, input, bounds_);
    }
}

GameObject* GameWorld::findFirstOfType(GameObjectType type) {
    for (const std::unique_ptr<GameObject>& object : objects_) {
        if (object->getType() == type) {
            return object.get();
        }
    }

    return nullptr;
}

const GameObject* GameWorld::findFirstOfType(GameObjectType type) const {
    for (const std::unique_ptr<GameObject>& object : objects_) {
        if (object->getType() == type) {
            return object.get();
        }
    }

    return nullptr;
}

const std::vector<std::unique_ptr<GameObject>>& GameWorld::getObjects() const {
    return objects_;
}

const RectF& GameWorld::getBounds() const {
    return bounds_;
}
