#ifndef STAGE_STATE_H
#define STAGE_STATE_H

#pragma once
#include <memory>
#include "State.h"
#include "TileSet.h"
#include "Music.h"

class StageState : public State {
public:
    StageState();
    ~StageState() override;

    void LoadAssets() override;
    void Update(float dt) override;
    void Render() override;

    void Start() override;
    void Pause() override;
    void Resume() override;

private:
    TileSet* tileSet;
    Music backgroundMusic;
    std::weak_ptr<GameObject> waveSpawner;
};

#endif // STAGE_STATE_H
