#pragma once

#include "GameStatus.h"
#include "GameWorld.h"

class GameRenderer {
public:
    void draw(const GameWorld& world, const GameStatus& status) const;
};
