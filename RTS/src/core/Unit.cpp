#include "core/Unit.h"
#include <cassert>
#include "core/GameMap.h"
#include "core/MoveOrder.h"
#include "core/Pathfinder.h"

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
    resetRoute();
    order_ = std::make_unique<MoveOrder>(destination);
}

void Unit::followPath(std::vector<Vec2> waypoints)
{
    resetRoute();
    order_ = std::make_unique<MoveOrder>(std::move(waypoints));
}

void Unit::setOrder(std::unique_ptr<Order> order)
{
    resetRoute();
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

void Unit::resetRoute()
{
    route_.clear();
    routeNext_ = 0;
    routeGoal_.reset();
}

bool Unit::buildRoute(const Vec2 target, const GameMap& map)
{
    resetRoute();
    const CellPos goal = cellOf(target);
    std::vector<CellPos> cells = findPath(map, cellOf(position()), goal, true);
    if (cells.empty()) return false;
    if (!map.isPassable(goal)) cells.pop_back();   // цель в стене: останавливаемся рядом
    for (std::size_t i = 1; i < cells.size(); ++i)  // cells[0] это клетка, где юнит уже стоит
        route_.push_back({static_cast<float>(cells[i].x) + 0.5f,
                          static_cast<float>(cells[i].y) + 0.5f});
    routeGoal_ = goal;
    return true;
}

WalkResult Unit::walkTo(const Vec2 target, const float dt, const GameMap& map)
{
    const CellPos goal = cellOf(target);
    if (!routeGoal_ || !(*routeGoal_ == goal))
    {
        if (!buildRoute(target, map)) return WalkResult::NoPath;
    }
    if (routeNext_ < route_.size())
    {
        if (stepToward(route_[routeNext_], dt)) ++routeNext_;
        return WalkResult::Walking;
    }
    return stepToward(target, dt) ? WalkResult::Arrived : WalkResult::Walking;
}