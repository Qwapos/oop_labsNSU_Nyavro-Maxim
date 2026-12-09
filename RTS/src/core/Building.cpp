#include "core/Building.h"

namespace
{
    Vec2 centerOf(const CellPos c, const int size)
    {
        const float half = static_cast<float>(size) / 2.f;
        return {static_cast<float>(c.x) + half, static_cast<float>(c.y) + half};
    }
}

Building::Building(const CellPos topLeft, const int sizeCells, const float health, const PlayerId owner)
    : GameObject(centerOf(topLeft, sizeCells), health, static_cast<float>(sizeCells) / 2.f, owner),
      topLeft_(topLeft), size_(sizeCells) {}