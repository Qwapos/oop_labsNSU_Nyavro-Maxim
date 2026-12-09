#include "core/Base.h"
#include <memory>
#include "core/Worker.h"
#include "core/WorldContext.h"

Base::Base(const CellPos topLeft, const PlayerId owner)
    : Building(topLeft, kSize, 500.f, owner), queue_(5.f, 5) {}

void Base::update(const float dt, WorldContext& ctx)
{
    if (queue_.update(dt))
    {
        // под зданием, на свободной клетке
        const Vec2 spawnPos = position() + Vec2{0.f, radius() + 0.5f};
        ctx.spawn(std::make_unique<Worker>(spawnPos, owner(), id()));
    }
}

bool Base::trainWorker()
{
    return queue_.enqueue();
}