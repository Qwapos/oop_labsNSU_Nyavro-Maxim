#include "core/GameWorld.h"

#include <algorithm>
#include <memory>
#include <stdexcept>

#include "core/CellPos.h"
#include "core/Unit.h"
#include "core/Worker.h"
#include "core/Base.h"
#include "core/Building.h"

GameWorld::GameWorld(int width, int height) : map_(width, height)
{
    for (int x = 0; x < width; x++)
    {
        map_.setPassable(x, 0, Passability::Wall);
        map_.setPassable(x, height - 1, Passability::Wall);
    }
    for (int y = 0; y < height; y++)
    {
        map_.setPassable(0, y, Passability::Wall);
        map_.setPassable(width - 1, y, Passability::Wall);
    }
    for (int x = 0; x < width; x++)
    {
        for (int y = 0; y < height; y++)
        {
            if (x >= width / 4 && x <= width * 3 / 4 && y >= height / 4 && y <= height * 3 / 4)
                map_.setPassable(x, y, Passability::Wall);
            if (x > width / 4 && x < width * 3 / 4 && y > height / 4 && y < height * 3 / 4)
                map_.setPassable(x, y, Passability::Floor);
        }
    }
}

const GameMap& GameWorld::map() const
{
    return map_;
}

ObjectId GameWorld::addObject(std::unique_ptr<GameObject> obj)
{
    if (!obj) throw std::invalid_argument("GameWorld::addObject: object must not be null");
    obj->setId({nextId_++});
    objects_.push_back(std::move(obj));
    return objects_.back()->id();
}

void GameWorld::spawn(std::unique_ptr<GameObject> obj)
{
    if (!obj) throw std::invalid_argument("GameWorld::spawn: object must not be null");
    pending_.push_back(std::move(obj));   // objects_ во время обхода не трогаем
}

void GameWorld::update(const float dt)
{
    for (const auto& obj : objects_)
        obj->update(dt, *this);           // *this приводится к WorldContext&

    for (auto& obj : pending_)            // после цикла добавлять безопасно
        addObject(std::move(obj));
    std::erase_if(crystals_, [this](const CrystalNode& c){
        if (!c.isDepleted()) return false;
        const CellPos cell = cellOf(c.position());
        map_.setPassable(cell.x, cell.y, Passability::Floor);   // клетка снова свободна
        return true;
    });
    std::erase_if(objects_, [this](const std::unique_ptr<GameObject>& o){
        if (o->isAlive()) return false;
        if (const auto* b = dynamic_cast<const Building*>(o.get()))
            for (int dy = 0; dy < b->sizeCells(); ++dy)
                for (int dx = 0; dx < b->sizeCells(); ++dx)
                    map_.setPassable(b->topLeft().x + dx, b->topLeft().y + dy, Passability::Floor);
        return true;
    });
    pending_.clear();

}

void GameWorld::forEachObject(const std::function<void(const GameObject&)>& action) const
{
    for (const auto& obj : objects_)
        action(*obj);
}

GameObject* GameWorld::find(const ObjectId id)
{
    for (const auto& obj : objects_)
        if (obj->id() == id) return obj.get();
    return nullptr;
}

const GameObject* GameWorld::find(const ObjectId id) const
{
    for (const auto& obj : objects_)
        if (obj->id() == id) return obj.get();
    return nullptr;
}

bool GameWorld::orderMove(const ObjectId id, const Vec2 target)
{
    GameObject* obj = find(id);
    if (!obj) return false;
    auto* cur = dynamic_cast<Unit*>(obj);
    if (!cur) return false;
    if (!cur->isAlive()) return false;
    if (!map_.isPassable(cellOf(target))) return false;
    cur->moveTo(target);
    return true;
}

// Попали, если расстояние до центра <= радиус. Из нескольких побеждает ближайший.
std::optional<ObjectId> GameWorld::objectAt(const Vec2 point) const
{
    std::optional<ObjectId> best;
    float bestDist = 0.f;
    forEachObject([&](const GameObject& obj)
    {
        const float dist = length(obj.position() - point);
        if (obj.isAlive() && dist <= obj.radius() && (!best.has_value() || dist < bestDist))
        {
            best = obj.id();
            bestDist = dist;
        }
    });
    return best;
}

std::vector<ObjectId> GameWorld::objectsIn(const Vec2 a, const Vec2 b) const
{
    std::vector<ObjectId> result;
    const float minX = std::min(a.x, b.x), maxX = std::max(a.x, b.x);
    const float minY = std::min(a.y, b.y), maxY = std::max(a.y, b.y);
    forEachObject([&](const GameObject& obj)
    {
        const Vec2 p = obj.position();
        if (obj.isAlive() && p.x >= minX && p.x <= maxX && p.y >= minY && p.y <= maxY)
            result.push_back(obj.id());
    });
    return result;
}

PlayerId GameWorld::addPlayer()
{
    const PlayerId id{nextPlayerId_++};
    players_.emplace_back(id);
    return id;
}

Player* GameWorld::player(const PlayerId id)
{
    for (auto& p : players_)
        if (p.id() == id) return &p;
    return nullptr;
}
CrystalId GameWorld::addCrystal(const Vec2 position, const int amount)
{
    if (amount <= 0) throw std::invalid_argument("GameWorld::addCrystal: amount must be positive");
    const CellPos cell = cellOf(position);
    if (!map_.isPassable(cell)) throw std::invalid_argument("GameWorld::addCrystal: cell is not free");
    const CrystalId id{nextCrystalId_++};
    crystals_.emplace_back(id, position, amount);
    map_.setPassable(cell.x, cell.y, Passability::Wall);   // кристалл непроходим
    return id;
}

CrystalNode* GameWorld::findCrystal(const CrystalId id)
{
    for (auto& c : crystals_)
        if (c.id() == id) return &c;
    return nullptr;
}

std::optional<CrystalId> GameWorld::crystalAt(const Vec2 point) const
{
    for (const auto& c : crystals_)
        if (length(c.position() - point) <= c.radius()) return c.id();
    return std::nullopt;
}

void GameWorld::forEachCrystal(const std::function<void(const CrystalNode&)>& action) const
{
    for (const auto& c : crystals_)
        action(c);
}

bool GameWorld::orderGather(const ObjectId id, const CrystalId crystal)
{
    auto* worker = dynamic_cast<Worker*>(find(id));   // для nullptr вернёт nullptr
    if (!worker || !worker->isAlive()) return false;
    if (!findCrystal(crystal)) return false;
    worker->gather(crystal);
    return true;
}
ObjectId GameWorld::addBase(const CellPos topLeft, const PlayerId owner)
{
    for (int dy = 0; dy < Base::kSize; ++dy)
        for (int dx = 0; dx < Base::kSize; ++dx)
            if (!map_.isPassable(topLeft.x + dx, topLeft.y + dy))
                throw std::invalid_argument("GameWorld::addBase: cells are not free");

    for (int dy = 0; dy < Base::kSize; ++dy)
        for (int dx = 0; dx < Base::kSize; ++dx)
            map_.setPassable(topLeft.x + dx, topLeft.y + dy, Passability::Wall);

    return addObject(std::make_unique<Base>(topLeft, owner));
}

bool GameWorld::trainWorker(const ObjectId baseId)
{
    auto* base = dynamic_cast<Base*>(find(baseId));
    if (!base || !base->isAlive()) return false;
    Player* p = player(base->owner());
    if (!p || !p->trySpend(Base::kWorkerCost)) return false;
    if (!base->trainWorker())
    {
        p->addCrystals(Base::kWorkerCost);   // очередь полна: вернуть деньги
        return false;
    }
    return true;
}