#include "core/MoveOrder.h"
#include "core/Unit.h"

bool MoveOrder::update(Unit& unit, WorldContext&, float dt)
{
    return unit.stepToward(target_, dt);
}