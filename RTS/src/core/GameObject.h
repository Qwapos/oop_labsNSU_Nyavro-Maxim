#ifndef RTS_GAMEOBJECT_H
#define RTS_GAMEOBJECT_H

#include "core/Vec2.h"
#include "core/ObjectId.h"
#include "core/PlayerId.h"
#include "core/Appearance.h"

class WorldContext;
enum class ObjectKind { Unit, Building };

class GameObject
{
public:
    virtual void update(float dt, WorldContext& ctx) = 0;
    virtual ~GameObject() = default;
    virtual Appearance appearance() const = 0;
    GameObject(const GameObject&) = delete;
    GameObject& operator=(const GameObject&) = delete;
    virtual ObjectKind kind() const = 0;
    Vec2 position() const { return position_; }
    float health() const { return health_; }
    void setPosition(Vec2 position) { position_ = position; }
    bool isAlive() const { return health_ > 0; }
    // при отрицательном уроне assert, в релизе игнорируется
    void takeDamage(float damage);
    ObjectId id() const { return id_; }
    float radius() const { return radius_; }
    PlayerId owner() const { return owner_; }
    float maxHealth() const { return maxHealth_; }
protected:
    GameObject(Vec2 position, float health, float radius, PlayerId owner);

private:
    friend class GameWorld;
    void setId(const ObjectId id) { id_ = id; }

    Vec2 position_;
    float health_;
    ObjectId id_{};
    float radius_;
    PlayerId owner_;
    float maxHealth_;
};

#endif //RTS_GAMEOBJECT_H