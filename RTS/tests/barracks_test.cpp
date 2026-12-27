#include <gtest/gtest.h>
#include "core/Fighter.h"
#include "core/GameWorld.h"

static int countObjects(const GameWorld& world)
{
    int n = 0;
    world.forEachObject([&](const GameObject&) { ++n; });
    return n;
}

TEST(SupplyTest, BaseProvidesSupply)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    world.addBase({3, 3}, p);
    EXPECT_EQ(world.supplyCap(p), 10);
}

TEST(SupplyTest, DepotRaisesCapAndDeadDepotLowersIt)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    world.addBase({3, 3}, p);
    const ObjectId depot = world.addDepot({8, 8}, p);
    EXPECT_EQ(world.supplyCap(p), 18);
    world.find(depot)->takeDamage(10000.f);
    EXPECT_EQ(world.supplyCap(p), 10);
}

TEST(SupplyTest, QueuedWorkerCountsAsUsed)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    world.player(p)->addCrystals(10);
    const ObjectId base = world.addBase({3, 3}, p);
    EXPECT_EQ(world.supplyUsed(p), 0);
    EXPECT_TRUE(world.trainWorker(base));
    EXPECT_EQ(world.supplyUsed(p), 1);
}

TEST(BarracksTest, TrainsSoldierAfterTime)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    world.player(p)->addCrystals(10);
    world.addBase({10, 10}, p);                       // нужен для лимита
    const ObjectId barracks = world.addBarracks({3, 3}, p);

    EXPECT_TRUE(world.trainFighter(barracks, FighterKind::Soldier));
    EXPECT_EQ(world.player(p)->crystals(), 7);        // солдат стоит 3
    EXPECT_EQ(countObjects(world), 2);

    for (int i = 0; i < 14; ++i) world.update(0.5f);  // 7 секунд при времени заказа 6
    EXPECT_EQ(countObjects(world), 3);
}

TEST(BarracksTest, FailsWithoutSupply)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    world.player(p)->addCrystals(10);
    const ObjectId barracks = world.addBarracks({3, 3}, p);   // базы нет, лимит 0
    EXPECT_FALSE(world.trainFighter(barracks, FighterKind::Soldier));
    EXPECT_EQ(world.player(p)->crystals(), 10);
}

TEST(BarracksTest, FailsWithoutCrystals)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    world.addBase({10, 10}, p);
    const ObjectId barracks = world.addBarracks({3, 3}, p);
    EXPECT_FALSE(world.trainFighter(barracks, FighterKind::Archer));
}

TEST(FighterTest, ArcherOutrangesSoldier)
{
    EXPECT_GT(Fighter::statsOf(FighterKind::Archer).range,
              Fighter::statsOf(FighterKind::Soldier).range);
}