#ifndef RTS_ORDER_H
#define RTS_ORDER_H

class Unit;
class WorldContext;

class Order
{
public:
    virtual ~Order() = default;
    // true = приказ закончен (выполнен или потерял смысл), его можно убрать
    virtual bool update(Unit& unit, WorldContext& ctx, float dt) = 0;
};

#endif