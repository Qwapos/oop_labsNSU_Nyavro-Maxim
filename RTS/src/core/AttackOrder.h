#ifndef RTS_ATTACKORDER_H
#define RTS_ATTACKORDER_H
#include "core/ObjectId.h"
#include "core/Order.h"

class AttackOrder : public Order
{
public:
    AttackOrder(ObjectId target, float damage, float range, float cooldown);
    bool update(Unit& unit, WorldContext& ctx, float dt) override;
private:
    ObjectId target_;
    float damage_;
    float range_;
    float cooldown_;
    float cooldownLeft_ = 0.f;   // 0 = можно бить сразу
};

#endif