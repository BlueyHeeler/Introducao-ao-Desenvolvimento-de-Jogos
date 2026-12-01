// src/State.cpp
#include "State.h"
#include "InputManager.h"
#include "Camera.h"
#include "TileMap.h"
#include "TileSet.h"
#include "Zombie.h"
#include "Character.h"
#include "PlayerController.h"
#include "WaveSpawner.h"
#include "Collider.h"
#include "Collision.h"
#include <algorithm>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

State::State() : quitRequested(false), started(false) {
    // Mapa (TileMap)
    GameObject* bgGO = new GameObject();
    bgGO->box.x = 0;
    bgGO->box.y = 0;
    TileSet* tileSet = new TileSet(64, 64, "Recursos/img/Tileset.png");
    TileMap* tileMap = new TileMap(*bgGO, "Recursos/map/map.txt", tileSet);
    tileMap->SetParallax(0, 0.5f);
    tileMap->SetParallax(1, 1.0f);
    bgGO->AddComponent(tileMap);
    AddObject(bgGO);

    // Personagem Jogável em (1280, 1280) com foco da câmera
    GameObject* playerGO = new GameObject();
    playerGO->box.x = 1280;
    playerGO->box.y = 1280;
    playerGO->AddComponent(new Character(*playerGO, "Recursos/img/Player.png"));
    playerGO->AddComponent(new PlayerController(*playerGO));
    AddObject(playerGO);

    Camera::Follow(playerGO);

    // WaveSpawner para gerenciar as ondas de Zombies e NPCs
    GameObject* spawnerGO = new GameObject();
    spawnerGO->AddComponent(new WaveSpawner(*spawnerGO));
    AddObject(spawnerGO);

    music.Open("Recursos/audio/BGM.wav");
    music.Play();
}

State::~State() {
    objectArray.clear();
}

void State::LoadAssets() {
    // Carregamento prévio de assets caso necessário
}

void State::Start() {
    LoadAssets();
    for (size_t i = 0; i < objectArray.size(); i++) {
        objectArray[i]->Start();
    }
    started = true;
}

std::weak_ptr<GameObject> State::AddObject(GameObject* go) {
    std::shared_ptr<GameObject> ptr(go);
    objectArray.push_back(ptr);
    if (started) {
        ptr->Start();
    }
    return std::weak_ptr<GameObject>(ptr);
}

std::weak_ptr<GameObject> State::GetObjectPtr(GameObject* go) {
    for (size_t i = 0; i < objectArray.size(); i++) {
        if (objectArray[i].get() == go) {
            return std::weak_ptr<GameObject>(objectArray[i]);
        }
    }
    return std::weak_ptr<GameObject>();
}

void State::Update(float dt) {
    InputManager& input = InputManager::GetInstance();
    Camera::Update(dt);

    if (input.QuitRequested() || input.KeyPress(ESCAPE_KEY)) {
        quitRequested = true;
    }

    for (size_t i = 0; i < objectArray.size(); i++) {
        objectArray[i]->Update(dt);
    }

    // Detecção de colisões (cada par testado uma única vez)
    const float degToRad = static_cast<float>(M_PI / 180.0);
    for (size_t i = 0; i < objectArray.size(); i++) {
        if (objectArray[i]->IsDead()) continue;
        Collider* colliderA = static_cast<Collider*>(objectArray[i]->GetComponent("Collider"));
        if (colliderA == nullptr) continue;

        for (size_t j = i + 1; j < objectArray.size(); j++) {
            if (objectArray[j]->IsDead()) continue;
            Collider* colliderB = static_cast<Collider*>(objectArray[j]->GetComponent("Collider"));
            if (colliderB == nullptr) continue;

            float angleA = static_cast<float>(objectArray[i]->angleDeg) * degToRad;
            float angleB = static_cast<float>(objectArray[j]->angleDeg) * degToRad;

            if (Collision::IsColliding(colliderA->box, colliderB->box, angleA, angleB)) {
                objectArray[i]->NotifyCollision(*objectArray[j]);
                objectArray[j]->NotifyCollision(*objectArray[i]);

                if (objectArray[i]->IsDead()) break;
                colliderA = static_cast<Collider*>(objectArray[i]->GetComponent("Collider"));
                if (colliderA == nullptr) break;
            }
        }
    }

    for (size_t i = 0; i < objectArray.size(); i++) {
        if (objectArray[i]->IsDead()) {
            objectArray.erase(objectArray.begin() + i);
            i--;
        }
    }

    // Extra: Y-Sorting para efeito isométrico (mantendo o TileMap sempre ao fundo)
    if (objectArray.size() > 1) {
        std::stable_sort(objectArray.begin(), objectArray.end(),
            [](const std::shared_ptr<GameObject>& a, const std::shared_ptr<GameObject>& b) {
                bool aTile = (a->GetComponent("TileMap") != nullptr);
                bool bTile = (b->GetComponent("TileMap") != nullptr);
                if (aTile != bTile) return aTile;
                return (a->box.y + a->box.h) < (b->box.y + b->box.h);
            });
    }
}

void State::Render() {
    for (size_t i = 0; i < objectArray.size(); i++) {
        objectArray[i]->Render();
    }
}

bool State::QuitRequested() {
    return quitRequested;
}
