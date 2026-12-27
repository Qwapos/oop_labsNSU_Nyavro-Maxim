#include "core/GatherOrder.h"
#include "core/CrystalNode.h"
#include "core/Player.h"
#include "core/Unit.h"
#include "core/WorldContext.h"
#include "core/GameObject.h"

GatherOrder::GatherOrder(CrystalId crystal, ObjectId base) : crystal_(crystal), base_(base) {}

bool GatherOrder::update(Unit& unit, WorldContext& ctx, const float dt)
{
    switch (state_)
    {
    case State::GoingToCrystal:
        {
            CrystalNode* crystal = ctx.findCrystal(crystal_);
            if (!crystal) return true;                       // кристалл исчез: приказ закончен
            if (length(crystal->position() - unit.position()) <= kReach)
            {
                state_ = State::Mining;
                timer_ = 0.f;
            }
            else if (unit.walkTo(crystal->position(), dt, ctx.map()) == WalkResult::NoPath)
            {
                return true;
            }
            return false;
        }
    case State::Mining:
        {
            CrystalNode* crystal = ctx.findCrystal(crystal_);
            if (!crystal) return true;
            timer_ += dt;
            if (timer_ >= kMineTime)
            {
                carried_ = crystal->extract(kCapacity);
                if (carried_ == 0) return true;              // успел забрать другой рабочий
                state_ = State::GoingToBase;
            }
            return false;
        }
    case State::GoingToBase:
        {
            const GameObject* base = ctx.find(base_);
            if (!base || !base->isAlive()) return true;       // базы нет: приказ закончен
            if (length(base->position() - unit.position()) <= base->radius() + kReach)
            {
                if (Player* player = ctx.player(unit.owner()))
                    player->addCrystals(carried_);
                carried_ = 0;
                state_ = State::GoingToCrystal;
            }
            else if (unit.walkTo(base->position(), dt, ctx.map()) == WalkResult::NoPath)
            {
                return true;   // до базы не дойти
            }
            return false;
        }
    }
    return false;
}