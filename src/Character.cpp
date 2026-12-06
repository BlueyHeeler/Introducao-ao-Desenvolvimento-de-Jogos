// src/Character.cpp
#include "Character.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Collider.h"
#include "Bullet.h"
#include "Gun.h"
#include "Game.h"
#include "State.h"
#include "Camera.h"
#include <algorithm>
#include <cmath>

Character* Character::player = nullptr;

Character::Character(GameObject& associated, std::string sprite)
    : Component(associated),
      speed(0.0f, 0.0f),
      linearSpeed(200.0f),
      hp(100),
      damageOnCooldown(false),
      hitSound("Recursos/audio/Hit1.wav"),
      deathSound("Recursos/audio/Dead.wav"),
      facingLeft(false) {
    if (player == nullptr) {
        player = this;
    }

    SpriteRenderer* sr = new SpriteRenderer(associated, sprite, 3, 4);
    associated.AddComponent(sr);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking", Animation(0, 5, 0.1f, SDL_FLIP_NONE));
    animator->AddAnimation("walking_left", Animation(0, 5, 0.1f, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("idle", Animation(6, 9, 0.2f, SDL_FLIP_NONE));
    animator->AddAnimation("idle_left", Animation(6, 9, 0.2f, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("dead", Animation(10, 11, 0.5f, SDL_FLIP_NONE));
    animator->SetAnimation("idle");
    associated.AddComponent(animator);
}

Character::~Character() {
    if (player == this) {
        Camera::Unfollow();
        player = nullptr;
    }
}

void Character::Start() {
    GameObject* gunGO = new GameObject();
    State& state = Game::GetInstance().GetCurrentState();
    gunGO->AddComponent(new Gun(*gunGO, state.GetObjectPtr(&associated)));
    gun = state.AddObject(gunGO);

    associated.AddComponent(new Collider(associated, Vec2(0.75f, 0.85f), Vec2(0.0f, 4.0f)));
}

void Character::Damage(int damage) {
    if (hp <= 0 || damage <= 0) {
        return;
    }

    hp -= damage;
    hitSound.Play(1);

    if (hp <= 0) {
        hp = 0;
        deathSound.Play(1);
        deathTimer.Restart();

        Animator* animator = static_cast<Animator*>(associated.GetComponent("Animator"));
        if (animator) {
            animator->SetAnimation("dead");
        }

        Component* collider = associated.GetComponent("Collider");
        if (collider) {
            associated.RemoveComponent(collider);
        }

        if (!gun.expired()) {
            gun.lock()->RequestDelete();
        }

        if (player == this) {
            Camera::Unfollow();
        }
    }
}

void Character::Update(float dt) {
    Animator* animator = static_cast<Animator*>(associated.GetComponent("Animator"));

    if (damageOnCooldown) {
        damageCooldown.Update(dt);
        if (damageCooldown.Get() >= 0.75f) {
            damageOnCooldown = false;
        }
    }

    speed = Vec2(0.0f, 0.0f);
    bool moved = false;

    while (!taskQueue.empty()) {
        Command task = taskQueue.front();
        taskQueue.pop();

        if (task.type == Command::MOVE && hp > 0) {
            speed = speed + task.pos;
            moved = true;
        } else if (task.type == Command::SHOOT && hp > 0) {
            if (!gun.expired()) {
                Gun* gunComp = static_cast<Gun*>(gun.lock()->GetComponent("Gun"));
                if (gunComp) {
                    gunComp->Shoot(task.pos);
                }
            }
        }
    }

    if (hp <= 0) {
        if (animator) {
            animator->SetAnimation("dead");
        }
        deathTimer.Update(dt);
        if (deathTimer.Get() > 3.0f) {
            associated.RequestDelete();
        }
        return;
    }

    if (moved && (speed.x != 0.0f || speed.y != 0.0f)) {
        // Normaliza o vetor direção e multiplica por linearSpeed para manter velocidade constante
        speed = speed.Normalized() * linearSpeed;

        // Limites do mapa: retângulo 1280x1536 começando em (640, 512)
        const float minX = 640.0f;
        const float minY = 512.0f;
        const float maxX = 640.0f + 1280.0f;
        const float maxY = 512.0f + 1536.0f;

        float nextX = associated.box.x + speed.x * dt;
        float nextY = associated.box.y + speed.y * dt;

        if (speed.x < 0.0f) {
            if (associated.box.x >= minX) nextX = std::max(nextX, minX);
            else nextX = associated.box.x;
        } else if (speed.x > 0.0f) {
            if (associated.box.x + associated.box.w <= maxX) nextX = std::min(nextX, maxX - associated.box.w);
            else nextX = associated.box.x;
        }

        if (speed.y < 0.0f) {
            if (associated.box.y >= minY) nextY = std::max(nextY, minY);
            else nextY = associated.box.y;
        } else if (speed.y > 0.0f) {
            if (associated.box.y + associated.box.h <= maxY) nextY = std::min(nextY, maxY - associated.box.h);
            else nextY = associated.box.y;
        }

        associated.box.x = nextX;
        associated.box.y = nextY;

        if (speed.x < 0.0f) {
            facingLeft = true;
        } else if (speed.x > 0.0f) {
            facingLeft = false;
        }

        if (animator) {
            animator->SetAnimation(facingLeft ? "walking_left" : "walking");
        }
    } else {
        if (animator) {
            animator->SetAnimation(facingLeft ? "idle_left" : "idle");
        }
    }
}

void Character::Render() {}

bool Character::Is(std::string type) {
    return type == "Character";
}

void Character::NotifyCollision(GameObject& other) {
    if (hp <= 0) {
        return;
    }

    Bullet* bullet = static_cast<Bullet*>(other.GetComponent("Bullet"));
    if (bullet != nullptr) {
        if ((bullet->targetsPlayer && this == player) ||
            (!bullet->targetsPlayer && this != player)) {
            Damage(bullet->GetDamage());
        }
        return;
    }

    if (other.GetComponent("Zombie") != nullptr) {
        if (!damageOnCooldown) {
            Damage(20);
            damageOnCooldown = true;
            damageCooldown.Restart();
        }
    }
}

void Character::Issue(Command task) {
    taskQueue.push(task);
}

Vec2 Character::GetPosition() const {
    return associated.box.Center();
}

bool Character::IsAlive() const {
    return hp > 0;
}
