#pragma once

#include "GameObject.h"

class Player : public GameObject {
public:
    Player(std::string name, Vector2f position, Size2f size, ColorValue color, float speed);

    void update(float deltaTime, const InputState& input, const RectF& worldBounds) override;

private:
    float speed_ = 0.0f;
};
