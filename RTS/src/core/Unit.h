#ifndef RTS_UNIT_H
#define RTS_UNIT_H
#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

#include "core/CellPos.h"
#include "core/GameObject.h"
#include "core/Order.h"

class GameMap;

enum class WalkResult { Walking, Arrived, NoPath };

class Unit : public GameObject
{
public:
    Unit(Vec2 pos, float health, float speed, PlayerId owner = {});
    void update(float dt, WorldContext& ctx) override;
    ObjectKind kind() const override { return ObjectKind::Unit; }
    Appearance appearance() const override { return Appearance::Unit; }
    void moveTo(Vec2 destination);
    void followPath(std::vector<Vec2> waypoints);
    void setOrder(std::unique_ptr<Order> order);
    // Шаг к цели на speed*dt. true = дошёл.
    bool stepToward(Vec2 target, float dt);
    // Шаг к цели в обход стен. Маршрут кэшируется, пока клетка цели не сменилась.
    WalkResult walkTo(Vec2 target, float dt, const GameMap& map);
    bool hasOrder() const { return order_ != nullptr; }

private:
    bool buildRoute(Vec2 target, const GameMap& map);
    void resetRoute();

    float speed_;
    std::unique_ptr<Order> order_;
    std::vector<Vec2> route_;
    std::size_t routeNext_ = 0;
    std::optional<CellPos> routeGoal_;
};

#endif //RTS_UNIT_H