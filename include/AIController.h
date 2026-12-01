#ifndef AI_CONTROLLER_H
#define AI_CONTROLLER_H

#pragma once
#include "Component.h"
#include "Timer.h"
#include "Vec2.h"

class AIController : public Component {
public:
    AIController(GameObject& associated);
    ~AIController() override;

    void Update(float dt) override;
    void Render() override;
    bool Is(std::string type) override;

    static int GetNPCCount();

private:
    static int npcCounter;
    enum AIState { MOVING, RESTING };
    AIState state;
    Timer restTimer;
    Vec2 destination;
};

#endif // AI_CONTROLLER_H
