#include <gtest/gtest.h>
#include "core/GameWorld.h"

namespace
{
    struct Match
    {
        GameWorld world{30, 20};
        PlayerId human = world.addPlayer();
        PlayerId enemy = world.addPlayer();
        ObjectId humanBase{};
        ObjectId enemyBase{};

        Match()
        {
            world.setHumanPlayer(human);
            humanBase = world.addBase({3, 3}, human);
            enemyBase = world.addBase({20, 3}, enemy);
        }
    };
}

TEST(VictoryTest, PlayingWhileBothHaveBases)
{
    Match m;
    m.world.update(0.1f);
    EXPECT_EQ(m.world.result(), GameResult::Playing);
}

TEST(VictoryTest, WonWhenEnemyBaseDestroyed)
{
    Match m;
    m.world.update(0.1f);                          // база запомнена
    m.world.find(m.enemyBase)->takeDamage(10000.f);
    m.world.update(0.1f);
    EXPECT_EQ(m.world.result(), GameResult::Won);
}

TEST(VictoryTest, LostWhenOwnBaseDestroyed)
{
    Match m;
    m.world.update(0.1f);
    m.world.find(m.humanBase)->takeDamage(10000.f);
    m.world.update(0.1f);
    EXPECT_EQ(m.world.result(), GameResult::Lost);
}

TEST(VictoryTest, SimultaneousLossCountsAsDefeat)
{
    Match m;
    m.world.update(0.1f);
    m.world.find(m.humanBase)->takeDamage(10000.f);
    m.world.find(m.enemyBase)->takeDamage(10000.f);
    m.world.update(0.1f);
    EXPECT_EQ(m.world.result(), GameResult::Lost);
}

TEST(VictoryTest, PlayerWhoNeverHadBaseDoesNotLose)
{
    GameWorld world(30, 20);
    const PlayerId human = world.addPlayer();
    world.setHumanPlayer(human);
    world.update(0.1f);
    EXPECT_EQ(world.result(), GameResult::Playing);
}

TEST(VictoryTest, WorldFreezesAfterGameEnds)
{
    Match m;
    m.world.update(0.1f);
    m.world.find(m.enemyBase)->takeDamage(10000.f);
    m.world.update(0.1f);                          // Won
    m.world.player(m.human)->addCrystals(10);
    ASSERT_TRUE(m.world.trainWorker(m.humanBase));
    for (int i = 0; i < 100; ++i) m.world.update(0.1f);
    int objects = 0;
    m.world.forEachObject([&](const GameObject&) { ++objects; });
    EXPECT_EQ(objects, 1);                         // рабочий не появился
}