#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include "core/GameWorld.h"
#include "core/Unit.h"

TEST(GameWorldTest, AddNullThrows)
{
    GameWorld world(10, 10);
    EXPECT_THROW(world.addObject(nullptr), std::invalid_argument);
}

TEST(GameWorldTest, UpdateMovesObjects)
{
    GameWorld world(10, 10);
    auto unit = std::make_unique<Unit>(Vec2{1.f, 1.f}, 100.f, 2.f);
    unit->moveTo({9.f, 1.f});
    world.addObject(std::move(unit));

    world.update(1.f);

    int count = 0;
    world.forEachObject([&](const GameObject& obj)
    {
        ++count;
        EXPECT_NEAR(obj.position().x, 3.f, 1e-5f);
        EXPECT_NEAR(obj.position().y, 1.f, 1e-5f);
    });
    EXPECT_EQ(count, 1);
}
TEST(GameWorldTest, IdsAreUnique)
{
    GameWorld world(10, 10);
    ObjectId a = world.addObject(std::make_unique<Unit>(Vec2{1.5f, 1.5f}, 100.f, 1.f));
    ObjectId b = world.addObject(std::make_unique<Unit>(Vec2{2.5f, 1.5f}, 100.f, 1.f));
    EXPECT_FALSE(a == b);
}

TEST(GameWorldTest, FindReturnsTheSameObject)
{
    GameWorld world(10, 10);
    ObjectId id = world.addObject(std::make_unique<Unit>(Vec2{1.5f, 1.5f}, 100.f, 1.f));
    GameObject* found = world.find(id);
    ASSERT_NE(found, nullptr);
    EXPECT_TRUE(found->id() == id);
}

TEST(GameWorldTest, FindUnknownReturnsNull)
{
    GameWorld world(10, 10);
    EXPECT_EQ(world.find(ObjectId{999}), nullptr);
}

TEST(GameWorldTest, OrderMoveAcceptedAndUnitMoves)
{
    GameWorld world(10, 10);
    ObjectId id = world.addObject(std::make_unique<Unit>(Vec2{1.5f, 1.5f}, 100.f, 1.f));
    EXPECT_TRUE(world.orderMove(id, {1.5f, 5.5f}));
    world.update(1.f);
    EXPECT_NEAR(world.find(id)->position().y, 2.5f, 1e-5f);
}

TEST(GameWorldTest, OrderMoveToWallRejected)
{
    GameWorld world(10, 10);
    ObjectId id = world.addObject(std::make_unique<Unit>(Vec2{1.5f, 1.5f}, 100.f, 1.f));
    EXPECT_FALSE(world.orderMove(id, {0.5f, 5.5f}));
}

TEST(GameWorldTest, OrderMoveOutsideMapRejected)
{
    GameWorld world(10, 10);
    ObjectId id = world.addObject(std::make_unique<Unit>(Vec2{1.5f, 1.5f}, 100.f, 1.f));
    EXPECT_FALSE(world.orderMove(id, {-0.5f, 5.5f}));   // floor(-0.5) = -1
    EXPECT_FALSE(world.orderMove(id, {50.f, 5.5f}));
}

TEST(GameWorldTest, OrderMoveUnknownIdRejected)
{
    GameWorld world(10, 10);
    EXPECT_FALSE(world.orderMove(ObjectId{999}, {1.5f, 1.5f}));
}
TEST(GameWorldTest, ObjectAtHit)
{
    GameWorld world(10, 10);
    ObjectId id = world.addObject(std::make_unique<Unit>(Vec2{3.5f, 3.5f}, 100.f, 1.f));
    auto found = world.objectAt({3.6f, 3.5f});    // внутри радиуса 0.35
    ASSERT_TRUE(found.has_value());
    EXPECT_TRUE(*found == id);
}

TEST(GameWorldTest, ObjectAtMissReturnsEmpty)
{
    GameWorld world(10, 10);
    world.addObject(std::make_unique<Unit>(Vec2{3.5f, 3.5f}, 100.f, 1.f));
    EXPECT_FALSE(world.objectAt({5.5f, 5.5f}).has_value());
}

TEST(GameWorldTest, ObjectAtEmptyWorld)
{
    GameWorld world(10, 10);
    EXPECT_FALSE(world.objectAt({1.f, 1.f}).has_value());
}

TEST(GameWorldTest, ObjectAtPicksNearest)
{
    GameWorld world(10, 10);
    world.addObject(std::make_unique<Unit>(Vec2{3.5f, 3.5f}, 100.f, 1.f));
    ObjectId second = world.addObject(std::make_unique<Unit>(Vec2{3.9f, 3.5f}, 100.f, 1.f));
    // точка (3.8, 3.5): до первого 0.3, до второго 0.1, попадают оба
    auto found = world.objectAt({3.8f, 3.5f});
    ASSERT_TRUE(found.has_value());
    EXPECT_TRUE(*found == second);
}

TEST(GameWorldTest, ObjectAtIgnoresDead)
{
    GameWorld world(10, 10);
    ObjectId id = world.addObject(std::make_unique<Unit>(Vec2{3.5f, 3.5f}, 100.f, 1.f));
    world.find(id)->takeDamage(1000.f);
    EXPECT_FALSE(world.objectAt({3.5f, 3.5f}).has_value());
}
TEST(GameWorldTest, ObjectsInBoxSelectsInside)
{
    GameWorld world(10, 10);
    ObjectId a = world.addObject(std::make_unique<Unit>(Vec2{2.5f, 2.5f}, 100.f, 1.f));
    world.addObject(std::make_unique<Unit>(Vec2{8.5f, 8.5f}, 100.f, 1.f));
    auto found = world.objectsIn({1.f, 1.f}, {4.f, 4.f});
    ASSERT_EQ(found.size(), 1u);
    EXPECT_TRUE(found[0] == a);
}

TEST(GameWorldTest, ObjectsInBoxReversedCorners)
{
    GameWorld world(10, 10);
    world.addObject(std::make_unique<Unit>(Vec2{2.5f, 2.5f}, 100.f, 1.f));
    EXPECT_EQ(world.objectsIn({4.f, 4.f}, {1.f, 1.f}).size(), 1u);
}

TEST(GameWorldTest, ObjectsInBoxChecksEachAxis)
{
    GameWorld world(10, 10);
    // x внутри рамки, y далеко за ней: это ловит ошибку "сравнение по очереди"
    world.addObject(std::make_unique<Unit>(Vec2{2.5f, 8.5f}, 100.f, 1.f));
    EXPECT_TRUE(world.objectsIn({1.f, 1.f}, {4.f, 4.f}).empty());
}

TEST(GameWorldTest, ObjectsInBoxIgnoresDead)
{
    GameWorld world(10, 10);
    ObjectId id = world.addObject(std::make_unique<Unit>(Vec2{2.5f, 2.5f}, 100.f, 1.f));
    world.find(id)->takeDamage(1000.f);
    EXPECT_TRUE(world.objectsIn({1.f, 1.f}, {4.f, 4.f}).empty());
}