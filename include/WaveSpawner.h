#ifndef WAVE_SPAWNER_H
#define WAVE_SPAWNER_H

#pragma once
#include <vector>
#include "Component.h"
#include "Timer.h"
#include "Vec2.h"
#include "Wave.h"

class WaveSpawner : public Component {
public:
    WaveSpawner(GameObject& associated);

    void Update(float dt) override;
    void Render() override;
    bool Is(std::string type) override;

private:
    Vec2 GetRandomSpawnPos() const;
    void SpawnZombie();
    void SpawnNPC();

    int zombieCounter;
    std::vector<Wave> waves;
    Timer zombieCooldownTimer;
    int currentWave;
    float currentWait;
};

#endif // WAVE_SPAWNER_H
