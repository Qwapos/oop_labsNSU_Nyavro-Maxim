#include <gtest/gtest.h>
#include <memory>
#include "core/Fighter.h"
#include "core/GameWorld.h"

namespace
{
    struct Field
    {
        GameWorld world{20, 20};
        PlayerId a = world.addPlayer();
        PlayerId b = world.addPlayer();

        ObjectId addEnemy(const Vec2 pos, const float health = 100.f)
        {
            return world.addObject(std::make_unique<Unit>(pos, health, 0.f, b));
        }
        bool hasOrder(const ObjectId id)
        {
            const auto* u = dynamic_cast<const Unit*>(world.find(id));
            return u && u->hasOrder();
        }
        void tick(const int times)
        {
            for (int i = 0; i < times; ++i) world.update(0.1f);
        }
    };
}

TEST(AutoAttackTest, IdleFighterAttacksEnemyInVision)
{
    Field f;
    const ObjectId archer = f.world.addObject(Fighter::make(FighterKind::Archer, {2.5f, 2.5f}, f.a));
    const ObjectId enemy = f.addEnemy({6.5f, 2.5f});
    f.tick(1);
    EXPECT_TRUE(f.hasOrder(archer));                      // приказ выдан автоматически
    f.tick(1);
    EXPECT_FLOAT_EQ(f.world.find(enemy)->health(), 92.f); // урон стрелка 8
}

TEST(AutoAttackTest, IgnoresEnemyOutsideVision)
{
    Field f;
    const ObjectId soldier = f.world.addObject(Fighter::make(FighterKind::Soldier, {2.5f, 2.5f}, f.a));
    f.addEnemy({17.5f, 2.5f});                            // 15 клеток, обзор 6
    f.tick(3);
    EXPECT_FALSE(f.hasOrder(soldier));
}

TEST(AutoAttackTest, IgnoresOwnUnits)
{
    Field f;
    const ObjectId soldier = f.world.addObject(Fighter::make(FighterKind::Soldier, {2.5f, 2.5f}, f.a));
    f.world.addObject(std::make_unique<Unit>(Vec2{4.5f, 2.5f}, 100.f, 0.f, f.a));
    f.tick(3);
    EXPECT_FALSE(f.hasOrder(soldier));
}

TEST(AutoAttackTest, IgnoresNeutral)
{
    Field f;
    const ObjectId soldier = f.world.addObject(Fighter::make(FighterKind::Soldier, {2.5f, 2.5f}, f.a));
    f.world.addObject(std::make_unique<Unit>(Vec2{4.5f, 2.5f}, 100.f, 0.f));   // владелец по умолчанию: ничей
    f.tick(3);
    EXPECT_FALSE(f.hasOrder(soldier));
}

TEST(AutoAttackTest, IgnoresDeadEnemy)
{
    Field f;
    const ObjectId soldier = f.world.addObject(Fighter::make(FighterKind::Soldier, {2.5f, 2.5f}, f.a));
    const ObjectId enemy = f.addEnemy({4.5f, 2.5f});
    f.world.find(enemy)->takeDamage(1000.f);
    f.tick(3);
    EXPECT_FALSE(f.hasOrder(soldier));
}

TEST(AutoAttackTest, FighterWithOrderIsNotDistracted)
{
    Field f;
    const ObjectId archer = f.world.addObject(Fighter::make(FighterKind::Archer, {2.5f, 2.5f}, f.a));
    const ObjectId enemy = f.addEnemy({6.5f, 2.5f});
    ASSERT_TRUE(f.world.orderMove(archer, {1.5f, 2.5f}));  // идти 1 клетку, это 0.4 с
    f.tick(2);                                             // ещё в пути
    EXPECT_FLOAT_EQ(f.world.find(enemy)->health(), 100.f);
}

TEST(AutoAttackTest, ChoosesNearestEnemy)
{
    Field f;
    f.world.addObject(Fighter::make(FighterKind::Archer, {2.5f, 2.5f}, f.a));
    const ObjectId far = f.addEnemy({7.5f, 2.5f});
    const ObjectId near = f.addEnemy({5.5f, 2.5f});
    f.tick(2);
    EXPECT_FLOAT_EQ(f.world.find(near)->health(), 92.f);
    EXPECT_FLOAT_EQ(f.world.find(far)->health(), 100.f);
}

TEST(AutoAttackTest, SwitchesToNextEnemyAfterKill)
{
    Field f;
    f.world.addObject(Fighter::make(FighterKind::Archer, {2.5f, 2.5f}, f.a));
    const ObjectId weak = f.addEnemy({5.5f, 2.5f}, 8.f);   // умирает с одного выстрела
    const ObjectId next = f.addEnemy({6.5f, 2.5f});
    f.tick(5);
    EXPECT_EQ(f.world.find(weak), nullptr);
    EXPECT_FLOAT_EQ(f.world.find(next)->health(), 92.f);
}