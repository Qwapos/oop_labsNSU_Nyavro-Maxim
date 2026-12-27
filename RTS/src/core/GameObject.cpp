#include "core/GameObject.h"
#include <algorithm>
#include <cassert>

GameObject::GameObject(Vec2 position, float health, float radius, PlayerId owner)
    : position_(position), health_(health), radius_(radius), owner_(owner), maxHealth_(health) {}

void GameObject::takeDamage(float damage)
{
    assert(damage >= 0.f);
    health_ = std::max(0.f, health_ - std::max(0.f, damage));
}