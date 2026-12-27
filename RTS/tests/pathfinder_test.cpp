#include <gtest/gtest.h>
#include "core/GameMap.h"
#include "core/GameWorld.h"
#include "core/Pathfinder.h"
#include "core/Unit.h"
#include "core/Worker.h"
#include <memory>
#include <core/Fighter.h>

TEST(PathfinderTest, StraightLineOnOpenMap)
{
    const GameMap map(10, 10);
    const auto path = findPath(map, {0, 0}, {4, 0});
    ASSERT_EQ(path.size(), 5u);
    EXPECT_TRUE(path.front() == CellPos(0, 0));
    EXPECT_TRUE(path.back() == CellPos(4, 0));
}

TEST(PathfinderTest, UsesDiagonalsForShortestPath)
{
    const GameMap map(10, 10);
    EXPECT_EQ(findPath(map, {0, 0}, {3, 3}).size(), 4u);
}

TEST(PathfinderTest, StartEqualsGoal)
{
    const GameMap map(5, 5);
    const auto path = findPath(map, {2, 2}, {2, 2});
    ASSERT_EQ(path.size(), 1u);
    EXPECT_TRUE(path[0] == CellPos(2, 2));
}

TEST(PathfinderTest, GoesAroundWall)
{
    GameMap map(7, 5);
    for (int y = 0; y < 4; ++y) map.setPassable(3, y, Passability::Wall);   // щель только в y = 4
    const auto path = findPath(map, {0, 0}, {6, 0});
    ASSERT_FALSE(path.empty());
    bool passedGap = false;
    for (const CellPos c : path)
    {
        EXPECT_TRUE(map.isPassable(c));
        if (c.x == 3 && c.y == 4) passedGap = true;
    }
    EXPECT_TRUE(passedGap);
}

TEST(PathfinderTest, NoPathWhenFullyBlocked)
{
    GameMap map(7, 5);
    for (int y = 0; y < 5; ++y) map.setPassable(3, y, Passability::Wall);
    EXPECT_TRUE(findPath(map, {0, 0}, {6, 0}).empty());
}

TEST(PathfinderTest, GoalInsideWallOrOutsideMapGivesNoPath)
{
    GameMap map(5, 5);
    map.setPassable(4, 4, Passability::Wall);
    EXPECT_TRUE(findPath(map, {0, 0}, {4, 4}).empty());
    EXPECT_TRUE(findPath(map, {0, 0}, {9, 9}).empty());
}

TEST(PathfinderTest, DoesNotCutCorners)
{
    GameMap map(3, 3);
    map.setPassable(1, 0, Passability::Wall);
    map.setPassable(0, 1, Passability::Wall);
    // из (0,0) в (1,1) только по диагонали между двумя стенами: так нельзя
    EXPECT_TRUE(findPath(map, {0, 0}, {1, 1}).empty());
}

TEST(WorldPathTest, UnitWalksAroundInnerRoomWithoutEnteringWalls)
{
    GameWorld world(10, 10);
    const ObjectId id = world.addObject(std::make_unique<Unit>(Vec2{1.5f, 5.5f}, 100.f, 1.f));
    ASSERT_TRUE(world.orderMove(id, {8.5f, 5.5f}));       // прямая идёт сквозь комнату
    for (int i = 0; i < 300; ++i)
    {
        world.update(0.1f);
        EXPECT_TRUE(world.map().isPassable(cellOf(world.find(id)->position())));
    }
    EXPECT_NEAR(world.find(id)->position().x, 8.5f, 1e-4f);
    EXPECT_NEAR(world.find(id)->position().y, 5.5f, 1e-4f);
}

TEST(WorldPathTest, UnreachableTargetRejected)
{
    GameWorld world(10, 10);
    const ObjectId id = world.addObject(std::make_unique<Unit>(Vec2{1.5f, 1.5f}, 100.f, 1.f));
    EXPECT_FALSE(world.orderMove(id, {4.5f, 4.5f}));      // внутри комнаты: пол внутри замкнут стенами
}
TEST(PathfinderTest, BlockedGoalAllowedOnlyWithFlag)
{
    GameMap map(5, 5);
    map.setPassable(3, 2, Passability::Wall);
    EXPECT_TRUE(findPath(map, {0, 2}, {3, 2}).empty());
    const auto path = findPath(map, {0, 2}, {3, 2}, true);
    ASSERT_EQ(path.size(), 4u);
    EXPECT_TRUE(path.back() == CellPos(3, 2));
}

TEST(WorldPathTest, WorkerGathersAroundInnerRoom)
{
    GameWorld world(20, 20);
    const PlayerId p = world.addPlayer();
    const ObjectId base = world.addBase({1, 9}, p);
    world.addCrystal({18.5f, 10.5f}, 50);                // прямая из базы идёт сквозь комнату
    const ObjectId w = world.addObject(std::make_unique<Worker>(Vec2{3.5f, 10.5f}, p, base));
    ASSERT_TRUE(world.orderGather(w, CrystalId{1}));
    for (int i = 0; i < 600; ++i)                        // 60 секунд
    {
        world.update(0.1f);
        EXPECT_TRUE(world.map().isPassable(cellOf(world.find(w)->position())));
    }
    EXPECT_GT(world.player(p)->crystals(), 0);
}

TEST(WorldPathTest, SoldierReachesTargetBehindInnerRoom)
{
    GameWorld world(20, 20);
    const PlayerId a = world.addPlayer();
    const PlayerId b = world.addPlayer();
    const ObjectId soldier = world.addObject(Fighter::make(FighterKind::Soldier, {2.5f, 10.5f}, a));
    const ObjectId victim = world.addObject(std::make_unique<Unit>(Vec2{17.5f, 10.5f}, 100.f, 0.f, b));
    ASSERT_TRUE(world.orderAttack(soldier, victim));
    for (int i = 0; i < 400; ++i)                        // 40 секунд
    {
        world.update(0.1f);
        if (const GameObject* s = world.find(soldier))
        {
            EXPECT_TRUE(world.map().isPassable(cellOf(s->position())));
        }
    }
    EXPECT_EQ(world.find(victim), nullptr);
}
TEST(WalkTest, WalksToTargetOnOpenMap)
{
    const GameMap map(10, 10);
    Unit u({0.5f, 0.5f}, 100.f, 2.f);
    WalkResult r = WalkResult::Walking;
    for (int i = 0; i < 100 && r == WalkResult::Walking; ++i)
        r = u.walkTo({8.5f, 0.5f}, 0.1f, map);
    EXPECT_EQ(r, WalkResult::Arrived);
    EXPECT_NEAR(u.position().x, 8.5f, 1e-4f);
}