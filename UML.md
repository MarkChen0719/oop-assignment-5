# UML Class Diagram

This diagram summarizes the assignment architecture and highlights the separation between data logic and UI logic.

```mermaid
classDiagram
    class Game {
        +Game(screenWidth, screenHeight)
        +update(deltaTime)
        +render()
    }

    class GameStatus {
        +bool treasureCollected
        +bool playerInsideSafeZone
        +bool missionComplete
        +string message
    }

    class GameWorld {
        -RectF bounds
        -vector~GameObject~ objects
        +addObject(object)
        +update(deltaTime, input)
    }

    class GameObject {
        -string name
        -GameObjectType type
        -Vector2f position
        -Size2f size
        -ColorValue color
        -bool active
        +update(deltaTime, input, worldBounds)
    }

    class Player {
        -float speed
        +update(deltaTime, input, worldBounds)
    }

    class GameObjectFactory {
        +createDecoration(name, position, size, color)
        +createPlayer(name, position, size, color, speed)
    }

    class RaylibInput {
        +poll() InputState
    }

    class GameRenderer {
        +draw(world)
    }

    class InputState {
        +float horizontal
        +float vertical
    }

    Game *-- GameWorld
    Game *-- GameStatus
    Game *-- RaylibInput
    Game *-- GameRenderer
    Game *-- GameObjectFactory
    GameWorld o-- GameObject
    Player --|> GameObject
    RaylibInput ..> InputState
    GameObjectFactory ..> GameObject
    GameObjectFactory ..> Player
    GameRenderer ..> GameWorld
```

## Layer Split

- Data logic: `GameWorld`, `GameObject`, `Player`, `GameObjectFactory`
- UI logic: `RaylibInput`, `GameRenderer`
- Coordination: `Game`
