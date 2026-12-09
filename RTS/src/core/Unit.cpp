#include "core/Unit.h"
#include <cassert>
#include "core/MoveOrder.h"

Unit::Unit(Vec2 pos, float health, float speed, PlayerId owner)
    : GameObject(pos, health, 0.35f, owner), speed_(speed)
{
    assert(speed >= 0.f);
}

void Unit::update(const float dt, WorldContext& ctx)
{
    assert(dt >= 0.f);
    if (!order_) return;
    if (order_->update(*this, ctx, dt))
        order_.reset();
}

void Unit::moveTo(const Vec2 destination)
{
    order_ = std::make_unique<MoveOrder>(destination);
}

void Unit::setOrder(std::unique_ptr<Order> order)
{
    order_ = std::move(order);
}

bool Unit::stepToward(const Vec2 target, const float dt)
{
    const Vec2 delta = target - position();
    const float dist = length(delta);
    const float step = speed_ * dt;
    if (dist <= step)
    {
        setPosition(target);
        return true;
    }
    setPosition(position() + delta / dist * step);
    return false;
}