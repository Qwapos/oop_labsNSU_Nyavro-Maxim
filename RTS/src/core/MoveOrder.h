#ifndef RTS_MOVEORDER_H
#define RTS_MOVEORDER_H
#include <cstddef>
#include <vector>
#include "core/Order.h"
#include "core/Vec2.h"

class MoveOrder : public Order
{
public:
    explicit MoveOrder(Vec2 target);                    // одна точка
    explicit MoveOrder(std::vector<Vec2> waypoints);    // путь по точкам
    bool update(Unit& unit, WorldContext& ctx, float dt) override;
private:
    std::vector<Vec2> waypoints_;
    std::size_t next_ = 0;
};

#endif