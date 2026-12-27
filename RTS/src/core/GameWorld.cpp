#include "core/GameWorld.h"

#include <algorithm>
#include <memory>
#include <stdexcept>

#include "Pathfinder.h"
#include "core/CellPos.h"
#include "core/Unit.h"
#include "core/Worker.h"
#include "core/Base.h"
#include "core/Building.h"
#include "core/Depot.h"
#include "core/Barracks.h"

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
    if (result_ != GameResult::Playing) return;
    for (const auto& obj : objects_)
        obj->update(dt, *this);           // *this приводится к WorldContext&

    for (auto& obj : pending_)            // после цикла добавлять безопасно
        addObject(std::move(obj));
    pending_.clear();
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
    checkVictory();
    autoAttack();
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

    const CellPos goal = cellOf(target);
    if (!map_.isPassable(goal)) return false;

    const std::vector<CellPos> cells = findPath(map_, cellOf(cur->position()), goal);
    if (cells.empty()) return false;                     // цель недостижима

    std::vector<Vec2> waypoints;                         // первая клетка это та, где юнит уже стоит
    for (std::size_t i = 1; i < cells.size(); ++i)
        waypoints.push_back({static_cast<float>(cells[i].x) + 0.5f, static_cast<float>(cells[i].y) + 0.5f});
    if (waypoints.empty()) waypoints.push_back(target);  // та же клетка
    else waypoints.back() = target;                      // в конце встаём в точку клика

    cur->followPath(std::move(waypoints));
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

PlayerId GameWorld::addPlayer(const Player::Color color)
{
    const PlayerId id{nextPlayerId_++};
    players_.emplace_back(id, color);
    return id;
}

Player* GameWorld::player(const PlayerId id)
{
    for (auto& p : players_)
        if (p.id() == id) return &p;
    return nullptr;
}
const Player* GameWorld::player(const PlayerId id) const
{
    for (const auto& p : players_)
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
ObjectId GameWorld::placeBuilding(std::unique_ptr<Building> building)
{
    const CellPos tl = building->topLeft();
    const int size = building->sizeCells();
    for (int dy = 0; dy < size; ++dy)
        for (int dx = 0; dx < size; ++dx)
            if (!map_.isPassable(tl.x + dx, tl.y + dy))
                throw std::invalid_argument("GameWorld::placeBuilding: cells are not free");

    for (int dy = 0; dy < size; ++dy)
        for (int dx = 0; dx < size; ++dx)
            map_.setPassable(tl.x + dx, tl.y + dy, Passability::Wall);

    return addObject(std::move(building));
}

ObjectId GameWorld::addBase(const CellPos topLeft, const PlayerId owner)
{
    return placeBuilding(std::make_unique<Base>(topLeft, owner));
}

ObjectId GameWorld::addDepot(const CellPos topLeft, const PlayerId owner)
{
    return placeBuilding(std::make_unique<Depot>(topLeft, owner));
}

ObjectId GameWorld::addBarracks(const CellPos topLeft, const PlayerId owner)
{
    return placeBuilding(std::make_unique<Barracks>(topLeft, owner));
}

int GameWorld::supplyCap(const PlayerId owner) const
{
    int cap = 0;
    forEachObject([&](const GameObject& o)
    {
        if (o.owner() == owner && o.isAlive())
            if (const auto* b = dynamic_cast<const Building*>(&o))
                cap += b->supplyProvided();
    });
    return cap;
}

int GameWorld::supplyUsed(const PlayerId owner) const
{
    int used = 0;
    forEachObject([&](const GameObject& o)
    {
        if (o.owner() != owner || !o.isAlive()) return;
        if (o.kind() == ObjectKind::Unit)
            ++used;
        else if (const auto* b = dynamic_cast<const Building*>(&o))
            used += b->queuedUnits();
    });
    return used;
}

bool GameWorld::trainFighter(const ObjectId barracksId, const FighterKind kind)
{
    auto* barracks = dynamic_cast<Barracks*>(find(barracksId));
    if (!barracks || !barracks->isAlive()) return false;
    Player* p = player(barracks->owner());
    if (!p) return false;
    if (supplyUsed(barracks->owner()) >= supplyCap(barracks->owner())) return false;
    const int cost = Fighter::statsOf(kind).cost;
    if (!p->trySpend(cost)) return false;
    if (!barracks->train(kind))
    {
        p->addCrystals(cost);   // очередь полна: вернуть деньги
        return false;
    }
    return true;
}
bool GameWorld::trainWorker(const ObjectId baseId)
{
    auto* base = dynamic_cast<Base*>(find(baseId));
    if (!base || !base->isAlive()) return false;
    Player* p = player(base->owner());
    if (supplyUsed(base->owner()) >= supplyCap(base->owner())) return false;
    if (!p || !p->trySpend(Base::kWorkerCost)) return false;
    if (!base->trainWorker())
    {
        p->addCrystals(Base::kWorkerCost);   // очередь полна: вернуть деньги
        return false;
    }
    return true;
}
bool GameWorld::orderAttack(const ObjectId attacker, const ObjectId target)
{
    auto* fighter = dynamic_cast<Fighter*>(find(attacker));   // для nullptr вернёт nullptr
    if (!fighter || !fighter->isAlive()) return false;
    const GameObject* victim = find(target);
    if (!victim || !victim->isAlive()) return false;
    if (victim->owner() == fighter->owner()) return false;
    fighter->attack(target);
    return true;
}
void GameWorld::setHumanPlayer(const PlayerId id)
{
    human_ = id;
}

bool GameWorld::hasLiveBase(const PlayerId owner) const
{
    bool found = false;
    forEachObject([&](const GameObject& o)
    {
        if (o.owner() == owner && o.isAlive() && dynamic_cast<const Base*>(&o))
            found = true;
    });
    return found;
}

void GameWorld::checkVictory()
{
    if (!human_) return;

    // запоминаем, у кого база уже была
    for (const auto& p : players_)
    {
        const bool known = std::ranges::find(everHadBase_, p.id()) != everHadBase_.end();
        if (!known && hasLiveBase(p.id())) everHadBase_.push_back(p.id());
    }

    const auto lostBase = [this](const PlayerId id)
    {
        const bool had = std::ranges::find(everHadBase_, id) != everHadBase_.end();
        return had && !hasLiveBase(id);
    };

    if (lostBase(*human_))
    {
        result_ = GameResult::Lost;
        return;
    }
    for (const auto& p : players_)
        if (!(p.id() == *human_) && lostBase(p.id()))
            result_ = GameResult::Won;   // враг без базы; поражение выше проверено первым
}

void GameWorld::autoAttack()
{
    for (const auto& obj : objects_)
    {
        auto* fighter = dynamic_cast<Fighter*>(obj.get());
        if (!fighter || !fighter->isAlive() || fighter->hasOrder()) continue;
        std::optional<ObjectId> best;
        float bestDist = 0.f;
        // найти ближайшего врага в радиусе обзора
        forEachObject([&](const GameObject& obj)
        {
           const float dist = length(obj.position() - fighter->position());
           if (obj.isAlive() && obj.owner().value != 0 && obj.owner()!=fighter->owner() && dist <= obj.radius()+fighter->visionRange() && (!best.has_value() || dist-obj.radius() < bestDist))
           {
               best = obj.id();
               bestDist = dist - obj.radius();
           }
        });
        if (best.has_value()) fighter->attack(best.value());
        // если нашёлся: fighter->attack(id);
    }
}
