#pragma once

#include "timer.h"

class RoundManager
{
public:
    int update(int livingEnemyCount);

    int getRoundNumber() const { return roundNumber; }
    int getRemainingToSpawn() const { return remainingToSpawn; }
    bool isIntermission() const { return intermission; }
    int getIntermissionSecondsRemaining() const;

    void reset();

    // Every 3rd round (3, 6, 9...) has one drone boss
    bool isDroneRound() const { return roundNumber >= 3 && roundNumber % 3 == 0; }

private:
    // These all grow as the rounds go up, so later rounds get faster and bigger
    int batchSize() const;        // zombies per wave
    float spawnInterval() const;  // seconds between waves
    int maxAlive() const;         // most zombies alive at once
    int roundTotal() const;       // zombies in the whole round

    static constexpr float spawnIntervalSeconds {8.0f};
    static constexpr float intermissionDurationSeconds {10.0f};

    int roundNumber {1};
    int remainingToSpawn {10};
    bool firstBatch {true};
    bool intermission {false};
    Timer spawnTimer {spawnIntervalSeconds};
    Timer intermissionTimer {intermissionDurationSeconds};
};
