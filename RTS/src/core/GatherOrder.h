#ifndef RTS_GATHERORDER_H
#define RTS_GATHERORDER_H
#include "core/CrystalId.h"
#include "core/Order.h"
#include "core/Vec2.h"
#include "core/ObjectId.h"

class GatherOrder : public Order
{
public:
    GatherOrder(CrystalId crystal, ObjectId base);
    bool update(Unit& unit, WorldContext& ctx, float dt) override;
private:
    enum class State { GoingToCrystal, Mining, GoingToBase };
    static constexpr float kReach = 0.9f;     // на каком расстоянии "достал", в клетках
    static constexpr float kMineTime = 2.f;   // секунд на одну добычу
    static constexpr int kCapacity = 5;       // сколько уносит за раз

    CrystalId crystal_;
    ObjectId base_;
    State state_ = State::GoingToCrystal;
    float timer_ = 0.f;
    int carried_ = 0;
};

#endif