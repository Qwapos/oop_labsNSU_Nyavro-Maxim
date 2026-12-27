#include <gtest/gtest.h>
#include <cmath>
#include "core/Unit.h"
#include "stub_context.h"

TEST(UnitTest, MovesTowardTargetByStep)
{
    StubContext ctx;
    Unit unit({0.f, 0.f}, 100.f, 2.f);   // позиция, здоровье, скорость
    unit.moveTo({10.f, 0.f});
    unit.update(1.f, ctx);
    EXPECT_FLOAT_EQ(unit.position().x, 2.f);
    EXPECT_FLOAT_EQ(unit.position().y, 0.f);
}

TEST(UnitTest, DoesNotOvershootTarget)
{
    StubContext ctx;
    Unit unit({0.f, 0.f}, 100.f, 1.f);
    unit.moveTo({1.f, 0.f});
    unit.update(5.f, ctx);               // шаг 5, а до цели 1
    EXPECT_FLOAT_EQ(unit.position().x, 1.f);
    EXPECT_FLOAT_EQ(unit.position().y, 0.f);
}

TEST(UnitTest, StaysAfterReachingTarget)
{
    StubContext ctx;
    Unit unit({0.f, 0.f}, 100.f, 1.f);
    unit.moveTo({1.f, 0.f});
    unit.update(5.f, ctx);
    unit.update(5.f, ctx);               // цель уже достигнута
    EXPECT_FLOAT_EQ(unit.position().x, 1.f);
    EXPECT_FLOAT_EQ(unit.position().y, 0.f);
}

TEST(UnitTest, DoesNotMoveWithoutTarget)
{
    StubContext ctx;
    Unit unit({3.f, 4.f}, 100.f, 10.f);
    unit.update(1.f, ctx);
    EXPECT_FLOAT_EQ(unit.position().x, 3.f);
    EXPECT_FLOAT_EQ(unit.position().y, 4.f);
}

TEST(UnitTest, DiagonalSpeedIsNotFaster)
{
    StubContext ctx;
    Unit unit({0.f, 0.f}, 100.f, 1.f);
    unit.moveTo({3.f, 4.f});             // расстояние до цели 5
    unit.update(1.f, ctx);
    EXPECT_NEAR(unit.position().x, 0.6f, 1e-5f);
    EXPECT_NEAR(unit.position().y, 0.8f, 1e-5f);
}

TEST(UnitTest, NewOrderOverridesTarget)
{
    StubContext ctx;
    Unit unit({0.f, 0.f}, 100.f, 2.f);
    unit.moveTo({10.f, 0.f});
    unit.update(1.f, ctx);               // теперь в (2, 0)
    unit.moveTo({2.f, 10.f});            // новый приказ посреди пути
    unit.update(1.f, ctx);
    EXPECT_NEAR(unit.position().x, 2.f, 1e-5f);
    EXPECT_NEAR(unit.position().y, 2.f, 1e-5f);
}

TEST(UnitTest, NewUnitIsAlive)
{
    Unit unit({0.f, 0.f}, 100.f, 1.f);
    EXPECT_TRUE(unit.isAlive());
    EXPECT_FLOAT_EQ(unit.health(), 100.f);
}

TEST(UnitTest, DamageReducesHealth)
{
    Unit unit({0.f, 0.f}, 100.f, 1.f);
    unit.takeDamage(30.f);
    EXPECT_FLOAT_EQ(unit.health(), 70.f);
    EXPECT_TRUE(unit.isAlive());
}

TEST(UnitTest, LethalDamageKillsAndClampsHealthToZero)
{
    Unit unit({0.f, 0.f}, 100.f, 1.f);
    unit.takeDamage(250.f);              // урона больше, чем здоровья
    EXPECT_FALSE(unit.isAlive());
    EXPECT_FLOAT_EQ(unit.health(), 0.f); // не уходит в минус
}

TEST(UnitTest, ZeroSpeed)
{
    StubContext ctx;
    Unit unit({0.f, 0.f}, 100.f, 0.f);
    unit.moveTo({10.f, 0.f});
    unit.update(1.f, ctx);
    EXPECT_FLOAT_EQ(unit.position().x, 0.f);
    EXPECT_FLOAT_EQ(unit.position().y, 0.f);
    EXPECT_FALSE(std::isnan(unit.position().x));
}
TEST(UnitTest, MaxHealthEqualsInitialHealth)
{
    Unit unit({0.f, 0.f}, 80.f, 1.f);
    EXPECT_FLOAT_EQ(unit.maxHealth(), 80.f);
}

TEST(UnitTest, MaxHealthDoesNotChangeAfterDamage)
{
    Unit unit({0.f, 0.f}, 80.f, 1.f);
    unit.takeDamage(30.f);
    EXPECT_FLOAT_EQ(unit.maxHealth(), 80.f);
    EXPECT_FLOAT_EQ(unit.health(), 50.f);
}