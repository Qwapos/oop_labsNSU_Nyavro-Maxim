#ifndef RTS_WORLDCONTEXT_H
#define RTS_WORLDCONTEXT_H
#include <memory>
#include "core/PlayerId.h"
#include "core/CrystalId.h"
#include "core/ObjectId.h"
#include "core/GameMap.h"

class GameObject;
class Player;
class CrystalNode;
class GameMap;
// Что объектам и приказам разрешено делать с миром.
class WorldContext
{
public:
    virtual ~WorldContext() = default;
    // nullptr, если игрока нет. Указатель не хранить.
    virtual Player* player(PlayerId id) = 0;
    // Объект появится в мире ПОСЛЕ окончания текущего обновления.
    virtual void spawn(std::unique_ptr<GameObject> obj) = 0;
    // nullptr, если кристалла нет (или он иссяк). Указатель не хранить.
    virtual CrystalNode* findCrystal(CrystalId id) = 0;
    // nullptr, если объекта нет. Указатель не хранить.
    virtual GameObject* find(ObjectId id) = 0;
    virtual const GameMap& map() const = 0;
};

#endif