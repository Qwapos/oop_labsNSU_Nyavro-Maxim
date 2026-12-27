#include "core/Barracks.h"
#include "core/WorldContext.h"

Barracks::Barracks(const CellPos topLeft, const PlayerId owner)
    : Building(topLeft, kSize, 400.f, owner), queue_(6.f, 5) {}

void Barracks::update(const float dt, WorldContext& ctx)
{
    if (queue_.update(dt))
    {
        const FighterKind kind = kinds_.front();   // очередь не пуста, раз заказ готов
        kinds_.pop_front();
        const Vec2 spawnPos = position() + Vec2{0.f, radius() + 0.5f};
        ctx.spawn(Fighter::make(kind, spawnPos, owner()));
    }
}

bool Barracks::train(const FighterKind kind)
{
    if (!queue_.enqueue()) return false;
    kinds_.push_back(kind);
    return true;
}