#include "core/Depot.h"

Depot::Depot(const CellPos topLeft, const PlayerId owner)
    : Building(topLeft, kSize, 200.f, owner) {}