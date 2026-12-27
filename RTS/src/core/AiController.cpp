#include "core/AiController.h"
#include <optional>
#include <vector>
#include "core/Barracks.h"
#include "core/Base.h"
#include "core/CrystalNode.h"
#include "core/Fighter.h"
#include "core/GameWorld.h"
#include "core/Worker.h"

namespace
{
    struct IdleWorker { ObjectId id; Vec2 pos; };
    struct CrystalInfo { CrystalId id; Vec2 pos; };

    struct Snapshot
    {
        std::optional<ObjectId> base;
        std::optional<ObjectId> barracks;
        Vec2 basePos{0.f, 0.f};
        int workers = 0;
        int fighters = 0;
        int queuedWorkers = 0;
        int queuedFighters = 0;
        std::vector<IdleWorker> idleWorkers;
        std::vector<ObjectId> idleFighters;
    };
}

AiController::AiController(const PlayerId me) : me_(me) {}

void AiController::update(const float dt, GameWorld& world)
{
    timer_ += dt;
    if (timer_ < kThinkInterval) return;
    timer_ = 0.f;
    think(world);
}

void AiController::think(GameWorld& world)
{
    // 1. Смотрим на мир (только читаем: приказы отдаём после обхода)
    Snapshot s;
    world.forEachObject([&](const GameObject& o)
    {
        if (o.owner() != me_ || !o.isAlive()) return;
        if (const auto* b = dynamic_cast<const Base*>(&o))
        {
            if (!s.base) { s.base = o.id(); s.basePos = o.position(); }
            s.queuedWorkers += b->queued();
        }
        else if (const auto* br = dynamic_cast<const Barracks*>(&o))
        {
            if (!s.barracks) s.barracks = o.id();
            s.queuedFighters += br->queuedUnits();
        }
        else if (const auto* w = dynamic_cast<const Worker*>(&o))
        {
            ++s.workers;
            if (!w->hasOrder()) s.idleWorkers.push_back({o.id(), o.position()});
        }
        else if (const auto* f = dynamic_cast<const Fighter*>(&o))
        {
            ++s.fighters;
            if (!f->hasOrder()) s.idleFighters.push_back(o.id());
        }
    });

    std::vector<CrystalInfo> crystals;
    world.forEachCrystal([&](const CrystalNode& c)
    {
        if (!c.isDepleted()) crystals.push_back({c.id(), c.position()});
    });

    // 2. Экономика
    if (s.base && s.workers + s.queuedWorkers < kWantedWorkers)
        world.trainWorker(*s.base);

    for (const IdleWorker& w : s.idleWorkers)
    {
        const CrystalInfo* best = nullptr;
        float bestDist = 0.f;
        for (const CrystalInfo& c : crystals)
        {
            const float d = length(c.pos - w.pos);
            if (!best || d < bestDist) { best = &c; bestDist = d; }
        }
        if (best) world.orderGather(w.id, best->id);
    }

    // 3. Армия
    if (s.barracks)
    {
        const FighterKind kind = nextArcher_ ? FighterKind::Archer : FighterKind::Soldier;
        if (world.trainFighter(*s.barracks, kind)) nextArcher_ = !nextArcher_;
    }

    if (s.fighters >= kWaveSize) attacking_ = true;
    if (!attacking_ || s.idleFighters.empty()) return;

    // 4. Цель: ближайший к нашей базе объект игрока (не наш и не нейтральный)
    std::optional<ObjectId> target;
    float bestDist = 0.f;
    world.forEachObject([&](const GameObject& o)
    {
        if (!o.isAlive() || o.owner() == me_ || o.owner().value == 0) return;
        const float d = length(o.position() - s.basePos);
        if (!target || d < bestDist) { target = o.id(); bestDist = d; }
    });
    if (!target) return;

    for (const ObjectId id : s.idleFighters)
        world.orderAttack(id, *target);
}