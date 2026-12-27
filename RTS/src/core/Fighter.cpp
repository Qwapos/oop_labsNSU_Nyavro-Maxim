#include "core/Fighter.h"
#include "core/AttackOrder.h"

FighterStats Fighter::statsOf(const FighterKind kind)
{
    switch (kind)
    {
    case FighterKind::Soldier: return {100.f, 2.5f, 10.f, 1.0f, 1.0f, 3, 6.f};
    case FighterKind::Archer:  return {60.f,  2.5f, 8.f,  5.0f, 1.2f, 4, 6.f};
    }
    return {100.f, 2.5f, 10.f, 1.0f, 1.0f, 3, 2.f};   // недостижимо, но нужно компилятору
}

std::unique_ptr<Fighter> Fighter::make(const FighterKind kind, const Vec2 pos, const PlayerId owner)
{
    return std::make_unique<Fighter>(pos, owner, statsOf(kind));
}

void Fighter::attack(const ObjectId target)
{
    setOrder(std::make_unique<AttackOrder>(target, damage_, range_, cooldown_));
}

Fighter::Fighter(const Vec2 pos, const PlayerId owner, const FighterStats& s)
    : Unit(pos, s.health, s.speed, owner),
      damage_(s.damage), range_(s.range), cooldown_(s.cooldown), visionRange_(s.visionRange) {}