#include "AIController.h"
#include "GameObject.h"
#include "Character.h"

int AIController::npcCounter = 0;

AIController::AIController(GameObject& associated)
    : Component(associated), state(RESTING), destination(0.0f, 0.0f) {
    npcCounter++;
}

AIController::~AIController() {
    npcCounter--;
}

void AIController::Update(float dt) {
    if (Character::player == nullptr || !Character::player->IsAlive()) {
        return;
    }

    Character* character = static_cast<Character*>(associated.GetComponent("Character"));
    if (character == nullptr || !character->IsAlive()) {
        return;
    }

    const float restCooldown = 1.5f;
    const float arrivalRadius = 120.0f;

    if (state == RESTING) {
        restTimer.Update(dt);
        if (restTimer.Get() >= restCooldown) {
            destination = Character::player->GetPosition();
            state = MOVING;
        }
    } else if (state == MOVING) {
        Vec2 currentPos = associated.box.Center();
        Vec2 diff = destination - currentPos;

        if (diff.Mag() > arrivalRadius) {
            character->Issue(Character::Command(Character::Command::MOVE, diff.x, diff.y));
        } else {
            Vec2 playerPos = Character::player->GetPosition();
            character->Issue(Character::Command(Character::Command::SHOOT, playerPos.x, playerPos.y));
            restTimer.Restart();
            state = RESTING;
        }
    }
}

void AIController::Render() {}

bool AIController::Is(std::string type) {
    return type == "AIController";
}

int AIController::GetNPCCount() {
    return npcCounter;
}
