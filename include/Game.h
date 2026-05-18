#pragma once

#include "GameObjectFactory.h"
#include "GameRenderer.h"
#include "GameStatus.h"
#include "GameWorld.h"
#include "RaylibInput.h"

class Game {
public:
    Game(int screenWidth, int screenHeight);

    void update(float deltaTime);
    void render() const;

private:
    GameWorld world_;
    GameRenderer renderer_;
    GameObjectFactory factory_;
    RaylibInput input_;
    GameStatus status_;
};
