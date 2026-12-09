#ifndef RTS_GAMEWORLD_H
#define RTS_GAMEWORLD_H
#include <functional>
#include <memory>
#include <optional>
#include <vector>

#include "core/GameMap.h"
#include "core/GameObject.h"
#include "core/Player.h"
#include "core/WorldContext.h"
#include "core/CrystalNode.h"

class GameWorld : public WorldContext
{
public:
    GameWorld(int width, int height);
    const GameMap& map() const;

    ObjectId addObject(std::unique_ptr<GameObject> obj);
    void update(float dt);
    void forEachObject(const std::function<void(const GameObject&)>& action) const;
    GameObject* find(ObjectId id) override;
    const GameObject* find(ObjectId id) const;

    bool orderMove(ObjectId id, Vec2 target);
    std::optional<ObjectId> objectAt(Vec2 point) const;
    // объект внутри рамки, если его центр внутри (границы включены)
    std::vector<ObjectId> objectsIn(Vec2 a, Vec2 b) const;

    PlayerId addPlayer();
    Player* player(PlayerId id) override;
    void spawn(std::unique_ptr<GameObject> obj) override;
    CrystalId addCrystal(Vec2 position, int amount);   // клетка должна быть проходима
    CrystalNode* findCrystal(CrystalId id) override;
    std::optional<CrystalId> crystalAt(Vec2 point) const;
    void forEachCrystal(const std::function<void(const CrystalNode&)>& action) const;
    bool orderGather(ObjectId id, CrystalId crystal);

    ObjectId addBase(CellPos topLeft, PlayerId owner);
    bool trainWorker(ObjectId baseId);
private:
    GameMap map_;
    std::vector<std::unique_ptr<GameObject>> objects_;
    std::vector<std::unique_ptr<GameObject>> pending_;   // ждут добавления после обновления
    int nextId_ = 1;
    std::vector<Player> players_;
    int nextPlayerId_ = 1;
    std::vector<CrystalNode> crystals_;
    int nextCrystalId_ = 1;
};

#endif //RTS_GAMEWORLD_H