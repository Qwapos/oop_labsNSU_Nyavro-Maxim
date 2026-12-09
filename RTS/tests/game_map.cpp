#include <gtest/gtest.h>
#include "core/GameMap.h"
#include <stdexcept>

TEST(GameMapTest, DefaultCellsArePassable) {
    const GameMap map(3, 2);
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            EXPECT_TRUE(map.isPassable(i, j));
        }
    }
}
TEST(GameMapTest, SameCharacteristics)
{
    GameMap map(3, 2);
    EXPECT_EQ(3, map.width());
    EXPECT_EQ(2, map.height());
    EXPECT_FALSE(map.isPassable(3, 3));
    EXPECT_ANY_THROW(map.setPassable(3,3, Passability::Floor));
}
TEST(GameMapTest, setPassable)
{
    GameMap map(3, 2);
    map.setPassable(2, 1, Passability::Wall);
    EXPECT_TRUE(map.isPassable(2, 0));
    EXPECT_TRUE(map.isPassable(1, 1));
    EXPECT_FALSE(map.isPassable(2, 1));
}
TEST(GameMapTest, ConstructorEx)
{
    EXPECT_THROW(GameMap map(0, 7), std::invalid_argument);
}