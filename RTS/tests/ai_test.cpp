#include <gtest/gtest.h>
#include <memory>
#include "core/AiController.h"
#include "core/Fighter.h"
#include "core/GameWorld.h"
#include "core/Worker.h"

namespace
{
    bool hasOrder(GameWorld& world, const ObjectId id)
    {
        const auto* u = dynamic_cast<const Unit*>(world.find(id));
        return u && u->hasOrder();
    }
}

TEST(AiTest, HiresWorkerWhenBelowTarget)
{
    GameWorld world(40, 22);
    const PlayerId p = world.addPlayer();
    world.player(p)->addCrystals(20);
    world.addBase({34, 2}, p);
    AiController ai(p);
    ai.update(1.f, world);
    EXPECT_EQ(world.supplyUsed(p), 1);        // один рабочий в очереди
}

TEST(AiTest, DoesNothingBeforeThinkInterval)
{
    GameWorld world(40, 22);
    const PlayerId p = world.addPlayer();
    world.player(p)->addCrystals(20);
    world.addBase({34, 2}, p);
    AiController ai(p);
    ai.update(0.5f, world);
    EXPECT_EQ(world.supplyUsed(p), 0);
}

TEST(AiTest, SendsIdleWorkerToCrystal)
{
    GameWorld world(40, 22);
    const PlayerId p = world.addPlayer();
    const ObjectId base = world.addBase({34, 2}, p);
    world.addCrystal({31.5f, 2.5f}, 50);
    const ObjectId w = world.addObject(std::make_unique<Worker>(Vec2{34.5f, 4.5f}, p, base));
    ASSERT_FALSE(hasOrder(world, w));
    AiController ai(p);
    ai.update(1.f, world);
    EXPECT_TRUE(hasOrder(world, w));
}

TEST(AiTest, AttacksOnlyWhenWaveIsReady)
{
    GameWorld world(40, 22);
    const PlayerId me = world.addPlayer();
    const PlayerId enemy = world.addPlayer();
    world.addObject(std::make_unique<Unit>(Vec2{3.5f, 3.5f}, 100.f, 0.f, enemy));

    std::vector<ObjectId> fighters;
    for (int i = 0; i < 4; ++i)
        fighters.push_back(world.addObject(Fighter::make(FighterKind::Soldier, {30.5f, 3.5f}, me)));

    AiController ai(me);
    ai.update(1.f, world);
    for (const ObjectId f : fighters) EXPECT_FALSE(hasOrder(world, f));   // четверых мало

    fighters.push_back(world.addObject(Fighter::make(FighterKind::Soldier, {30.5f, 3.5f}, me)));
    ai.update(1.f, world);
    for (const ObjectId f : fighters) EXPECT_TRUE(hasOrder(world, f));    // пятеро: атака
}

TEST(AiTest, NeverTargetsOwnOrNeutralObjects)
{
    GameWorld world(40, 22);
    const PlayerId me = world.addPlayer();
    std::vector<ObjectId> fighters;
    for (int i = 0; i < 5; ++i)
        fighters.push_back(world.addObject(Fighter::make(FighterKind::Soldier, {30.5f, 3.5f}, me)));
    AiController ai(me);
    ai.update(1.f, world);                    // чужих объектов нет
    for (const ObjectId f : fighters) EXPECT_FALSE(hasOrder(world, f));
}