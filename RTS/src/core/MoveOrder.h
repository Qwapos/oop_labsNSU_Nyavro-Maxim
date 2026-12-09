#ifndef RTS_MOVEORDER_H
#define RTS_MOVEORDER_H
#include "core/Order.h"
#include "core/Vec2.h"

class MoveOrder : public Order
{
public:
    explicit MoveOrder(Vec2 target) : target_(target) {}
    bool update(Unit& unit, WorldContext& ctx, float dt) override;
private:
    Vec2 target_;
};

#endif