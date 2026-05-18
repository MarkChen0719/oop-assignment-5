#pragma once

#include <string>

struct GameStatus {
    bool treasureCollected = false;
    bool playerInsideSafeZone = false;
    bool missionComplete = false;
    std::string message = "Collect the treasure, then reach the safe zone.";
};
