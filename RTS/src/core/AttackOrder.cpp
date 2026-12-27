#include "core/AttackOrder.h"
#include <algorithm>
#include "core/GameObject.h"
#include "core/Unit.h"
#include "core/WorldContext.h"

AttackOrder::AttackOrder(const ObjectId target, const float damage, const float range, const float cooldown)
    : target_(target), damage_(damage), range_(range), cooldown_(cooldown) {}

bool AttackOrder::update(Unit& unit, WorldContext& ctx, const float dt)
{
    GameObject* target = ctx.find(target_);
    if (!target || !target->isAlive()) return true;           // цели нет: приказ закончен
    if (target->owner() == unit.owner()) return true;         // по своим не бьём

    cooldownLeft_ = std::max(0.f, cooldownLeft_ - dt);

    const float distance = length(target->position() - unit.position()) - target->radius();
    if (distance <= range_)
    {
        if (cooldownLeft_ <= 0.f)
        {
            target->takeDamage(damage_);
            cooldownLeft_ = cooldown_;
        }
    }
    else if (unit.walkTo(target->position(), dt, ctx.map()) == WalkResult::NoPath)
    {
        return true;   // цель недостижима
    }
    return false;
}