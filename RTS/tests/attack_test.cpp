#include <gtest/gtest.h>
#include "core/Fighter.h"
#include "core/GameWorld.h"

namespace
{
    struct Duel
    {
        GameWorld world{20, 20};
        PlayerId a = world.addPlayer();
        PlayerId b = world.addPlayer();
    };
}

TEST(AttackTest, ArcherShootsWithoutMovingWhenInRange)
{
    Duel d;
    const ObjectId archer = d.world.addObject(Fighter::make(FighterKind::Archer, {2.5f, 2.5f}, d.a));
    const ObjectId victim = d.world.addObject(std::make_unique<Unit>(Vec2{6.5f, 2.5f}, 100.f, 0.f, d.b));
    ASSERT_TRUE(d.world.orderAttack(archer, victim));
    d.world.update(0.1f);
    EXPECT_FLOAT_EQ(d.world.find(archer)->position().x, 2.5f);   // дальность 5, ходить не нужно
    EXPECT_FLOAT_EQ(d.world.find(victim)->health(), 92.f);       // урон стрелка 8
}

TEST(AttackTest, SoldierWalksUpThenHits)
{
    Duel d;
    const ObjectId soldier = d.world.addObject(Fighter::make(FighterKind::Soldier, {2.5f, 2.5f}, d.a));
    const ObjectId victim = d.world.addObject(std::make_unique<Unit>(Vec2{6.5f, 2.5f}, 100.f, 0.f, d.b));
    ASSERT_TRUE(d.world.orderAttack(soldier, victim));
    for (int i = 0; i < 30; ++i) d.world.update(0.1f);            // 3 секунды
    EXPECT_GT(d.world.find(soldier)->position().x, 2.5f);
    EXPECT_LT(d.world.find(victim)->health(), 100.f);
}

TEST(AttackTest, KilledTargetIsRemovedAndOrderEnds)
{
    Duel d;
    const ObjectId soldier = d.world.addObject(Fighter::make(FighterKind::Soldier, {2.5f, 2.5f}, d.a));
    const ObjectId victim = d.world.addObject(std::make_unique<Unit>(Vec2{4.5f, 2.5f}, 100.f, 0.f, d.b));
    ASSERT_TRUE(d.world.orderAttack(soldier, victim));
    for (int i = 0; i < 200; ++i) d.world.update(0.1f);           // 20 секунд, нужно около 11
    EXPECT_EQ(d.world.find(victim), nullptr);
    EXPECT_NE(d.world.find(soldier), nullptr);
}

TEST(AttackTest, CannotAttackOwnUnits)
{
    Duel d;
    const ObjectId soldier = d.world.addObject(Fighter::make(FighterKind::Soldier, {2.5f, 2.5f}, d.a));
    const ObjectId friendly = d.world.addObject(std::make_unique<Unit>(Vec2{4.5f, 2.5f}, 100.f, 0.f, d.a));
    EXPECT_FALSE(d.world.orderAttack(soldier, friendly));
}

TEST(AttackTest, UnknownTargetAndNonFighterRejected)
{
    Duel d;
    const ObjectId soldier = d.world.addObject(Fighter::make(FighterKind::Soldier, {2.5f, 2.5f}, d.a));
    const ObjectId plain = d.world.addObject(std::make_unique<Unit>(Vec2{4.5f, 2.5f}, 100.f, 1.f, d.a));
    const ObjectId victim = d.world.addObject(std::make_unique<Unit>(Vec2{6.5f, 2.5f}, 100.f, 0.f, d.b));
    EXPECT_FALSE(d.world.orderAttack(soldier, ObjectId{999}));
    EXPECT_FALSE(d.world.orderAttack(plain, victim));             // обычный юнит не боец
}