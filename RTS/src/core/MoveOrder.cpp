#include "core/MoveOrder.h"
#include <utility>
#include "core/Unit.h"

MoveOrder::MoveOrder(const Vec2 target) : waypoints_{target} {}

MoveOrder::MoveOrder(std::vector<Vec2> waypoints) : waypoints_(std::move(waypoints)) {}

bool MoveOrder::update(Unit& unit, WorldContext&, const float dt)
{
    if (next_ >= waypoints_.size()) return true;
    if (unit.stepToward(waypoints_[next_], dt)) ++next_;
    return next_ >= waypoints_.size();
}