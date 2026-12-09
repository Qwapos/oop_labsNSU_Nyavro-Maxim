#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include "core/Base.h"
#include "core/GameWorld.h"
#include "core/ProductionQueue.h"

static int countObjects(const GameWorld& world)
{
    int n = 0;
    world.forEachObject([&](const GameObject&) { ++n; });
    return n;
}

TEST(ProductionQueueTest, EmptyQueueNeverFinishes)
{
    ProductionQueue q(2.f, 3);
    EXPECT_FALSE(q.update(10.f));
}

TEST(ProductionQueueTest, FinishesAfterTime)
{
    ProductionQueue q(2.f, 3);
    q.enqueue();
    EXPECT_FALSE(q.update(1.f));
    EXPECT_TRUE(q.update(1.f));
    EXPECT_EQ(q.size(), 0);
}

TEST(ProductionQueueTest, RejectsWhenFull)
{
    ProductionQueue q(2.f, 2);
    EXPECT_TRUE(q.enqueue());
    EXPECT_TRUE(q.enqueue());
    EXPECT_FALSE(q.enqueue());
}

TEST(BaseTest, BlocksItsCells)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    world.addBase({3, 3}, p);
    EXPECT_FALSE(world.map().isPassable(3, 3));
    EXPECT_FALSE(world.map().isPassable(4, 4));
    EXPECT_TRUE(world.map().isPassable(2, 3));
}

TEST(BaseTest, CannotBuildOnWall)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    EXPECT_THROW(world.addBase({0, 0}, p), std::invalid_argument);   // рамка карты
}

TEST(BaseTest, TrainWorkerSpendsCrystalsAndSpawnsAfterTime)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    world.player(p)->addCrystals(10);
    const ObjectId base = world.addBase({3, 3}, p);

    EXPECT_TRUE(world.trainWorker(base));
    EXPECT_EQ(world.player(p)->crystals(), 5);
    EXPECT_EQ(countObjects(world), 1);

    for (int i = 0; i < 12; ++i) world.update(0.5f);   // 6 секунд при времени заказа 5
    EXPECT_EQ(countObjects(world), 2);
}

TEST(BaseTest, TrainWorkerFailsWithoutCrystals)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    const ObjectId base = world.addBase({3, 3}, p);
    EXPECT_FALSE(world.trainWorker(base));
}

TEST(BaseTest, DestroyedBaseIsRemovedAndFreesCells)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    const ObjectId base = world.addBase({3, 3}, p);
    world.find(base)->takeDamage(10000.f);
    world.update(0.f);
    EXPECT_EQ(world.find(base), nullptr);
    EXPECT_TRUE(world.map().isPassable(3, 3));
}