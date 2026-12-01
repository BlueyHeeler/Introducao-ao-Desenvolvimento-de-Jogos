#include "Collider.h"
#include "GameObject.h"
#include <cmath>

#ifdef DEBUG
#include "Camera.h"
#include "Game.h"
#define INCLUDE_SDL
#include "SDL_include.h"
#endif // DEBUG

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Collider::Collider(GameObject& associated, Vec2 scale, Vec2 offset)
    : Component(associated), scale(scale), offset(offset) {}

void Collider::Update(float dt) {
    box = associated.box;
    box.w = associated.box.w * scale.x;
    box.h = associated.box.h * scale.y;

    float angleRad = static_cast<float>(associated.angleDeg * (M_PI / 180.0));
    Vec2 center = associated.box.Center() + offset.GetRotated(angleRad);
    box.SetCenter(center);
}

void Collider::Render() {
#ifdef DEBUG
    Vec2 center(box.Center());
    SDL_Point points[5];
    float angleRad = static_cast<float>(associated.angleDeg * (M_PI / 180.0));

    Vec2 point = (Vec2(box.x, box.y) - center).GetRotated(angleRad) + center - Camera::pos;
    points[0] = {static_cast<int>(point.x), static_cast<int>(point.y)};
    points[4] = {static_cast<int>(point.x), static_cast<int>(point.y)};

    point = (Vec2(box.x + box.w, box.y) - center).GetRotated(angleRad) + center - Camera::pos;
    points[1] = {static_cast<int>(point.x), static_cast<int>(point.y)};

    point = (Vec2(box.x + box.w, box.y + box.h) - center).GetRotated(angleRad) + center - Camera::pos;
    points[2] = {static_cast<int>(point.x), static_cast<int>(point.y)};

    point = (Vec2(box.x, box.y + box.h) - center).GetRotated(angleRad) + center - Camera::pos;
    points[3] = {static_cast<int>(point.x), static_cast<int>(point.y)};

    SDL_Renderer* renderer = Game::GetInstance().GetRenderer();
    Uint8 r = 0, g = 0, b = 0, a = 255;
    SDL_GetRenderDrawColor(renderer, &r, &g, &b, &a);
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderDrawLines(renderer, points, 5);
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
#endif // DEBUG
}

bool Collider::Is(std::string type) {
    return type == "Collider";
}

void Collider::SetScale(Vec2 scale) {
    this->scale = scale;
}

void Collider::SetOffset(Vec2 offset) {
    this->offset = offset;
}
