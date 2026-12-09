#include "roundManager.h"

#include <algorithm>
#include <cmath>

// ------------------------ scaling ------------------------
// Round 1: waves of 5 every 8s. Round 5: waves of 13 every 5s. Round 8+: waves of 19-20 every 2.5s

int RoundManager::batchSize() const
{
    return std::min(5 + 2 * (roundNumber - 1), 20);
}

float RoundManager::spawnInterval() const
{
    return std::max(2.5f, spawnIntervalSeconds - 0.75f * (roundNumber - 1));
}

int RoundManager::maxAlive() const
{
    return std::min(20 + 5 * (roundNumber - 1), 60);
}

int RoundManager::roundTotal() const
{
    return 10 + 6 * (roundNumber - 1);
}

int RoundManager::update(int livingEnemyCount)
{
    if (intermission)
    {
        if (!intermissionTimer.done())
        {
            return 0;
        }

        intermission = false;
        ++roundNumber;
        remainingToSpawn = roundTotal();
        firstBatch = true;
    }

    if (remainingToSpawn == 0 && livingEnemyCount == 0)
    {
        intermission = true;
        intermissionTimer.restart();
        return 0;
    }

    if (remainingToSpawn == 0 || livingEnemyCount >= maxAlive())
    {
        return 0;
    }

    // Next wave comes when the timer runs out, or right away if you've nearly cleared the last one
    const bool almostCleared = livingEnemyCount <= 2;
    if (!firstBatch && !spawnTimer.done() && !almostCleared)
    {
        return 0;
    }

    const int spawnCount = std::min({batchSize(), remainingToSpawn, maxAlive() - livingEnemyCount});
    remainingToSpawn -= spawnCount;
    firstBatch = false;
    spawnTimer.setDuration(spawnInterval());
    spawnTimer.restart();

    return spawnCount;
}

int RoundManager::getIntermissionSecondsRemaining() const
{
    const float secondsRemaining = intermissionTimer.getDuration() - intermissionTimer.delta();
    return static_cast<int>(std::ceil(std::max(0.0f, secondsRemaining)));
}




void RoundManager::reset()
{
    firstBatch = true;

    roundNumber = 1;
    remainingToSpawn = roundTotal();
    firstBatch = true;
    intermission = false;
    spawnTimer = spawnIntervalSeconds;
    intermissionTimer = intermissionDurationSeconds;
}