#ifndef RTS_STUB_CONTEXT_H
#define RTS_STUB_CONTEXT_H
#include "core/GameObject.h"
#include "core/WorldContext.h"
#include "core/CrystalNode.h"
#include "core/GameMap.h"

class StubContext : public WorldContext
{
public:
    Player* player(PlayerId) override { return nullptr; }
    void spawn(std::unique_ptr<GameObject>) override {}
    CrystalNode* findCrystal(CrystalId) override { return nullptr; }
    GameObject* find(ObjectId) override { return nullptr; }
    GameMap map_{10, 10};
    const GameMap& map() const override { return map_; }
};

#endif