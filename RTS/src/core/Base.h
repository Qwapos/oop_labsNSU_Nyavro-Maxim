#ifndef RTS_BASE_H
#define RTS_BASE_H
#include "core/Building.h"
#include "core/ProductionQueue.h"

class Base : public Building
{
public:
    static constexpr int kSize = 2;
    static constexpr int kWorkerCost = 5;
    static constexpr int kSupply = 10;
    Base(CellPos topLeft, PlayerId owner);
    void update(float dt, WorldContext& ctx) override;
    Appearance appearance() const override{return Appearance::Base;};
    bool trainWorker();       // true, если заказ встал в очередь
    int queued() const { return queue_.size(); }
    int supplyProvided() const override { return kSupply; }
    int queuedUnits() const override { return queue_.size(); }
private:
    ProductionQueue queue_;
};

#endif