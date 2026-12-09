#include "core/Worker.h"
#include <memory>
#include "core/GatherOrder.h"

Worker::Worker(Vec2 pos, PlayerId owner, ObjectId base)
    : Unit(pos, 50.f, 3.f, owner), base_(base) {}

void Worker::gather(CrystalId crystal)
{
    setOrder(std::make_unique<GatherOrder>(crystal, base_));
}