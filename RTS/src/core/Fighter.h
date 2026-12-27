#ifndef RTS_FIGHTER_H
#define RTS_FIGHTER_H
#include <memory>
#include "core/Unit.h"
#include "core/ObjectId.h"

enum class FighterKind { Soldier, Archer };

struct FighterStats
{
    float health;
    float speed;
    float damage;
    float range;      // дальность атаки, в клетках
    float cooldown;   // секунд между ударами
    int cost;         // кристаллов
    float visionRange;
};

class Fighter : public Unit
{
public:
    static FighterStats statsOf(FighterKind kind);
    static std::unique_ptr<Fighter> make(FighterKind kind, Vec2 pos, PlayerId owner);
    Appearance appearance() const override {return Appearance::Fighter;};
    Fighter(Vec2 pos, PlayerId owner, const FighterStats& stats);
    float damage() const { return damage_; }
    float range() const { return range_; }
    float cooldown() const { return cooldown_; }
    float visionRange() const { return visionRange_; }
    void attack(ObjectId target);
private:
    float damage_;
    float range_;
    float cooldown_;
    float visionRange_;
};

#endif