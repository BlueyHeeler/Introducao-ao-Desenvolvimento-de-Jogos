#include "EndState.h"
#include "TitleState.h"
#include "GameData.h"
#include "Game.h"
#include "Camera.h"
#include "InputManager.h"
#include "SpriteRenderer.h"
#include "Text.h"
#include "Resources.h"

EndState::EndState() : State() {
    std::string bgFile = GameData::playerVictory ? "Recursos/img/Win.png" : "Recursos/img/Lose.png";
    std::string musicFile = GameData::playerVictory ? "Recursos/audio/endStateWin.ogg" : "Recursos/audio/endStateLose.ogg";

    GameObject* bgGO = new GameObject();
    bgGO->box.x = 0.0f;
    bgGO->box.y = 0.0f;
    SpriteRenderer* bgSprite = new SpriteRenderer(*bgGO, bgFile);
    bgSprite->SetCameraFollower(true);
    bgGO->AddComponent(bgSprite);
    AddObject(bgGO);

    GameObject* textGO = new GameObject();
    SDL_Color white = {255, 255, 255, 255};
    Text* instructionText = new Text(*textGO,
                                     "Recursos/font/neodgm.ttf",
                                     28,
                                     Text::BLENDED,
                                     "Press SPACE to play again or ESC to quit",
                                     white,
                                     0.6f);
    textGO->AddComponent(instructionText);
    textGO->box.SetCenter(Vec2(600.0f, 465.0f));
    AddObject(textGO);

    backgroundMusic.Open(musicFile);
}

EndState::~EndState() {
    backgroundMusic.Stop(0);
    objectArray.clear();
}

void EndState::LoadAssets() {
    if (GameData::playerVictory) {
        Resources::GetImage("Recursos/img/Win.png");
        Resources::GetMusic("Recursos/audio/endStateWin.ogg");
    } else {
        Resources::GetImage("Recursos/img/Lose.png");
        Resources::GetMusic("Recursos/audio/endStateLose.ogg");
    }
    Resources::GetFont("Recursos/font/neodgm.ttf", 28);
}

void EndState::Start() {
    Camera::Unfollow();
    Camera::pos = Vec2(0.0f, 0.0f);
    LoadAssets();
    StartArray();
    started = true;
    backgroundMusic.Play();
}

void EndState::Pause() {
    backgroundMusic.Stop(0);
}

void EndState::Resume() {
    Camera::Unfollow();
    Camera::pos = Vec2(0.0f, 0.0f);
}

void EndState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested() || input.KeyPress(ESCAPE_KEY)) {
        quitRequested = true;
    }

    if (input.KeyPress(SPACE_KEY)) {
        popRequested = true;
        Game::GetInstance().Push(new TitleState());
    }

    UpdateArray(dt);
}

void EndState::Render() {
    RenderArray();
}
