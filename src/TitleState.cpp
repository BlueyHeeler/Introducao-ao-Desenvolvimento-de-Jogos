#include "TitleState.h"
#include "StageState.h"
#include "Game.h"
#include "Camera.h"
#include "InputManager.h"
#include "SpriteRenderer.h"
#include "Text.h"
#include "Resources.h"

TitleState::TitleState() : State() {
    GameObject* bgGO = new GameObject();
    bgGO->box.x = 0.0f;
    bgGO->box.y = 0.0f;
    SpriteRenderer* bgSprite = new SpriteRenderer(*bgGO, "Recursos/img/Title.png");
    bgSprite->SetCameraFollower(true);
    bgGO->AddComponent(bgSprite);
    AddObject(bgGO);

    GameObject* textGO = new GameObject();
    SDL_Color white = {255, 255, 255, 255};
    Text* promptText = new Text(*textGO,
                                "Recursos/font/neodgm.ttf",
                                32,
                                Text::BLENDED,
                                "Press SPACE to Play",
                                white,
                                0.5f);
    textGO->AddComponent(promptText);
    textGO->box.SetCenter(Vec2(600.0f, 465.0f));
    AddObject(textGO);
}

TitleState::~TitleState() {
    objectArray.clear();
}

void TitleState::LoadAssets() {
    Resources::GetImage("Recursos/img/Title.png");
    Resources::GetFont("Recursos/font/neodgm.ttf", 32);
}

void TitleState::Start() {
    Camera::Unfollow();
    Camera::pos = Vec2(0.0f, 0.0f);
    LoadAssets();
    StartArray();
    started = true;
}

void TitleState::Pause() {}

void TitleState::Resume() {
    Camera::Unfollow();
    Camera::pos = Vec2(0.0f, 0.0f);
}

void TitleState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested() || input.KeyPress(ESCAPE_KEY)) {
        quitRequested = true;
    }

    if (input.KeyPress(SPACE_KEY)) {
        Game::GetInstance().Push(new StageState());
    }

    UpdateArray(dt);
}

void TitleState::Render() {
    RenderArray();
}
