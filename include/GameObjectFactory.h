#pragma once

#include "GameObject.h"
#include "Player.h"

#include <memory>
#include <string>

class GameObjectFactory {
public:
    std::unique_ptr<GameObject> createDecoration(
        const std::string& name,
        Vector2f position,
        Size2f size,
        ColorValue color
    ) const;

    std::unique_ptr<GameObject> createTreasure(
        Vector2f position,
        Size2f size,
        ColorValue color
    ) const;

    std::unique_ptr<GameObject> createSafeZone(
        Vector2f position,
        Size2f size,
        ColorValue color
    ) const;

    std::unique_ptr<Player> createPlayer(
        const std::string& name,
        Vector2f position,
        Size2f size,
        ColorValue color,
        float speed
    ) const;
};
