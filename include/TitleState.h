#ifndef TITLE_STATE_H
#define TITLE_STATE_H

#pragma once
#include "State.h"

class TitleState : public State {
public:
    TitleState();
    ~TitleState() override;

    void LoadAssets() override;
    void Update(float dt) override;
    void Render() override;

    void Start() override;
    void Pause() override;
    void Resume() override;
};

#endif // TITLE_STATE_H
