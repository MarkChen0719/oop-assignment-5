#pragma once

#include "GameObject.h"
#include "InputState.h"
#include "MathTypes.h"

#include <memory>
#include <vector>

class GameWorld {
public:
    explicit GameWorld(RectF bounds);

    void addObject(std::unique_ptr<GameObject> object);
    void update(float deltaTime, const InputState& input);
    GameObject* findFirstOfType(GameObjectType type);
    const GameObject* findFirstOfType(GameObjectType type) const;

    const std::vector<std::unique_ptr<GameObject>>& getObjects() const;
    const RectF& getBounds() const;

private:
    RectF bounds_;
    std::vector<std::unique_ptr<GameObject>> objects_;
};
