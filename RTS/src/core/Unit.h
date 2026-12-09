#ifndef RTS_UNIT_H
#define RTS_UNIT_H
#include <memory>

#include "core/GameObject.h"
#include "core/Order.h"

class Unit : public GameObject
{
public:
    Unit(Vec2 pos, float health, float speed, PlayerId owner = {});
    void update(float dt, WorldContext& ctx) override;
    void moveTo(Vec2 destination);
    void setOrder(std::unique_ptr<Order> order);
    // Шаг к цели на speed*dt. true = дошёл.
    bool stepToward(Vec2 target, float dt);
    ObjectKind kind() const override { return ObjectKind::Unit; }
private:
    float speed_;
    std::unique_ptr<Order> order_;
};

#endif //RTS_UNIT_H