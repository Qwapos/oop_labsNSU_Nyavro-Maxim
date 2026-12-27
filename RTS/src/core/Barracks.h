#ifndef RTS_BARRACKS_H
#define RTS_BARRACKS_H
#include <deque>
#include "core/Building.h"
#include "core/Fighter.h"
#include "core/ProductionQueue.h"

class Barracks : public Building
{
public:
    static constexpr int kSize = 2;
    Barracks(CellPos topLeft, PlayerId owner);
    void update(float dt, WorldContext& ctx) override;
    Appearance appearance() const override {return Appearance::Barracks;};
    bool train(FighterKind kind);   // true, если заказ встал в очередь
    int queuedUnits() const override { return queue_.size(); }
private:
    ProductionQueue queue_;
    std::deque<FighterKind> kinds_;   // типы заказов в том же порядке, что и очередь
};

#endif