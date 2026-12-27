#ifndef RTS_DEPOT_H
#define RTS_DEPOT_H
#include "core/Building.h"

class Depot : public Building
{
public:
    static constexpr int kSize = 1;
    static constexpr int kSupply = 8;
    Depot(CellPos topLeft, PlayerId owner);
    void update(float, WorldContext&) override {}   // дом ничего не делает сам
    Appearance appearance() const override {return Appearance::Depot;};
    int supplyProvided() const override { return kSupply; }
};

#endif