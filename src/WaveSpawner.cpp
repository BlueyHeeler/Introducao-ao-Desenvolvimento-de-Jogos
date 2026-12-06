#include "WaveSpawner.h"
#include "GameObject.h"
#include "Game.h"
#include "State.h"
#include "Camera.h"
#include "Zombie.h"
#include "Character.h"
#include "AIController.h"
#include <cmath>
#include <cstdlib>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

WaveSpawner::WaveSpawner(GameObject& associated)
    : Component(associated), zombieCounter(0), currentWave(0), currentWait(0.0f) {
    // Wave 1: comeca devagar, aumenta ritmo e introduz o primeiro NPC
    Wave wave1;
    wave1.AddWait(1.0f);
    wave1.AddZombie(1);
    wave1.AddWait(2.5f);
    wave1.AddZombie(1);
    wave1.AddWait(2.0f);
    wave1.AddZombie(2);
    wave1.AddWait(2.5f);
    wave1.AddNPC(1);
    wave1.AddZombie(1);
    waves.push_back(wave1);

    // Wave 2: grupos maiores de zumbis e multiplos NPCs
    Wave wave2;
    wave2.AddWait(1.5f);
    wave2.AddZombie(2);
    wave2.AddWait(2.0f);
    wave2.AddNPC(1);
    wave2.AddZombie(2);
    wave2.AddWait(2.0f);
    wave2.AddZombie(3);
    wave2.AddWait(1.5f);
    wave2.AddNPC(1);
    wave2.AddZombie(2);
    waves.push_back(wave2);

    // Wave 3: climax com grupos simultaneos e varios NPCs
    Wave wave3;
    wave3.AddWait(1.5f);
    wave3.AddZombie(3);
    wave3.AddNPC(1);
    wave3.AddWait(2.0f);
    wave3.AddZombie(4);
    wave3.AddWait(1.5f);
    wave3.AddNPC(2);
    wave3.AddZombie(2);
    wave3.AddWait(2.0f);
    wave3.AddZombie(5);
    wave3.AddNPC(1);
    waves.push_back(wave3);
}

Vec2 WaveSpawner::GetRandomSpawnPos() const {
    int width = 1200, height = 900;
    SDL_Renderer* renderer = Game::GetInstance().GetRenderer();
    if (renderer != nullptr) {
        SDL_GetRendererOutputSize(renderer, &width, &height);
    }

    float halfW = width / 2.0f;
    float halfH = height / 2.0f;
    float spawnDist = std::sqrt(halfW * halfW + halfH * halfH) + 80.0f;
    float angle = (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX)) * 2.0f * static_cast<float>(M_PI);

    Vec2 center(Camera::pos.x + halfW, Camera::pos.y + halfH);
    return Vec2(center.x + std::cos(angle) * spawnDist,
                center.y + std::sin(angle) * spawnDist);
}

void WaveSpawner::SpawnZombie() {
    Vec2 spawnPos = GetRandomSpawnPos();
    GameObject* zombieGO = new GameObject();
    zombieGO->AddComponent(new Zombie(*zombieGO));
    zombieGO->box.SetCenter(spawnPos);
    Game::GetInstance().GetCurrentState().AddObject(zombieGO);
    zombieCounter++;
}

void WaveSpawner::SpawnNPC() {
    Vec2 spawnPos = GetRandomSpawnPos();
    GameObject* npcGO = new GameObject();
    npcGO->AddComponent(new Character(*npcGO, "Recursos/img/NPC.png"));
    npcGO->AddComponent(new AIController(*npcGO));
    npcGO->box.SetCenter(spawnPos);
    Game::GetInstance().GetCurrentState().AddObject(npcGO);
}

void WaveSpawner::Update(float dt) {
    if (Character::player == nullptr || !Character::player->IsAlive()) {
        return;
    }

    if (currentWave >= static_cast<int>(waves.size())) {
        associated.RequestDelete();
        return;
    }

    zombieCooldownTimer.Update(dt);

    if (currentWait > 0.0f) {
        if (zombieCooldownTimer.Get() < currentWait) {
            return;
        }
        currentWait = 0.0f;
    }

    Wave& wave = waves[currentWave];
    while (!wave.commands.empty()) {
        Wave::Command cmd = wave.commands.front();
        wave.commands.pop();

        if (cmd.type == Wave::Command::SPAWN_ZOMBIE) {
            SpawnZombie();
        } else if (cmd.type == Wave::Command::SPAWN_NPC) {
            SpawnNPC();
        } else if (cmd.type == Wave::Command::WAIT) {
            currentWait = cmd.duration;
            zombieCooldownTimer.Restart();
            return;
        }
    }

    // So avanca para a proxima wave quando todos os inimigos da wave atual forem eliminados
    if (wave.commands.empty() && Zombie::zombieCount == 0 && AIController::GetNPCCount() == 0) {
        currentWave++;
        zombieCounter = 0;
        currentWait = 0.0f;
        zombieCooldownTimer.Restart();

        if (currentWave >= static_cast<int>(waves.size())) {
            associated.RequestDelete();
        }
    }
}

void WaveSpawner::Render() {}

bool WaveSpawner::Is(std::string type) {
    return type == "WaveSpawner";
}
