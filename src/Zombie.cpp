#include "Zombie.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Collider.h"
#include "Bullet.h"
#include "Character.h"

int Zombie::zombieCount = 0;

Zombie::Zombie(GameObject& associated)
    : Component(associated), hitpoints(100), hit(false), facingLeft(false),
      hitSound("Recursos/audio/Hit0.wav"), deathSound("Recursos/audio/Dead.wav") {
    zombieCount++;
    associated.AddComponent(new SpriteRenderer(associated, "Recursos/img/Enemy.png", 3, 2));
    Animator* animator = new Animator(associated);
    associated.AddComponent(animator);
    animator->AddAnimation("walking", Animation(0, 3, 0.15f, SDL_FLIP_NONE));
    animator->AddAnimation("walking_left", Animation(0, 3, 0.15f, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("hit", Animation(4, 4, 0, SDL_FLIP_NONE));
    animator->AddAnimation("hit_left", Animation(4, 4, 0, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("dead", Animation(5, 5, 0, SDL_FLIP_NONE));
    animator->AddAnimation("dead_left", Animation(5, 5, 0, SDL_FLIP_HORIZONTAL));
    animator->SetAnimation("walking");
}

Zombie::~Zombie() {
    zombieCount--;
}

void Zombie::Start() {
    associated.AddComponent(new Collider(associated, Vec2(0.75f, 0.9f), Vec2(0.0f, 0.0f)));
}

void Zombie::Damage(int damage)
{
    if (hitpoints <= 0 || damage <= 0)
        return;
    hitSound.Play(1);
    hitpoints = damage >= hitpoints ? 0 : hitpoints - damage;
    Animator* animator = static_cast<Animator*>(associated.GetComponent("Animator"));

    if (hitpoints == 0)
    {
        hit = false;
        deathTimer.Restart();
        if (animator) animator->SetAnimation(facingLeft ? "dead_left" : "dead");
        deathSound.Play(1);

        Component* collider = associated.GetComponent("Collider");
        if (collider) {
            associated.RemoveComponent(collider);
        }
    }
    else
    {
        hit = true;
        hitTimer.Restart();
        if (animator) animator->SetAnimation(facingLeft ? "hit_left" : "hit");
    }
}

void Zombie::Update(float dt)
{
    hitTimer.Update(dt);
    if (hitpoints <= 0)
    {
        deathTimer.Update(dt);
        if (deathTimer.Get() > 3.0f) associated.RequestDelete();
        return;
    }

    if (Character::player != nullptr && Character::player->IsAlive())
    {
        Vec2 direction = Character::player->GetPosition() - associated.box.Center();
        if (direction.Mag() > 1.0f)
        {
            const float zombieSpeed = 90.0f;
            Vec2 velocity = direction.Normalized() * zombieSpeed;
            associated.box.x += velocity.x * dt;
            associated.box.y += velocity.y * dt;

            if (velocity.x < 0.0f) {
                facingLeft = true;
            } else if (velocity.x > 0.0f) {
                facingLeft = false;
            }
        }
    }

    if (hit && hitTimer.Get() >= 0.5f)
    {
        hit = false;
    }

    if (!hit)
    {
        Animator* animator = static_cast<Animator*>(associated.GetComponent("Animator"));
        if (animator) animator->SetAnimation(facingLeft ? "walking_left" : "walking");
    }
}

void Zombie::Render() {}

bool Zombie::Is(std::string type)
{
    return type == "Zombie";
}

void Zombie::NotifyCollision(GameObject& other)
{
    Bullet* bullet = static_cast<Bullet*>(other.GetComponent("Bullet"));
    if (bullet != nullptr) {
        Damage(bullet->GetDamage());
    }
}
