#include <gtest/gtest.h>
#include "core/Base.h"
#include "core/CrystalNode.h"
#include "core/Player.h"
#include "core/Worker.h"
#include "core/WorldContext.h"
#include "core/GameMap.h"

class FakeContext : public WorldContext
{
public:
    explicit FakeContext(int amount = 10)
        : crystal_(CrystalId{1}, {5.f, 0.f}, amount), player_(PlayerId{1}) {}
    Player* player(PlayerId id) override { return id == player_.id() ? &player_ : nullptr; }
    CrystalNode* findCrystal(CrystalId id) override { return id == crystal_.id() ? &crystal_ : nullptr; }
    GameObject* find(ObjectId id) override { return id == ObjectId{7} ? &base_ : nullptr; }
    void spawn(std::unique_ptr<GameObject>) override {}
    const GameMap& map() const override { return map_; }

    GameMap map_{10, 10};
    CrystalNode crystal_;
    Player player_;
    Base base_{CellPos{-1, -1}, PlayerId{1}};   // центр в (0, 0)
};

static void runUntilDelivered(Worker& w, FakeContext& ctx)
{
    for (int i = 0; i < 200 && ctx.player_.crystals() == 0; ++i)
        w.update(0.5f, ctx);
}

TEST(GatherTest, WorkerDeliversCrystalsToOwner)
{
    FakeContext ctx;
    Worker w({0.f, 0.f}, PlayerId{1}, ObjectId{7});
    w.gather(CrystalId{1});
    runUntilDelivered(w, ctx);
    EXPECT_EQ(ctx.player_.crystals(), 5);
    EXPECT_EQ(ctx.crystal_.remaining(), 5);
}

TEST(GatherTest, TakesOnlyWhatIsLeft)
{
    FakeContext ctx(3);
    Worker w({0.f, 0.f}, PlayerId{1}, ObjectId{7});
    w.gather(CrystalId{1});
    runUntilDelivered(w, ctx);
    EXPECT_EQ(ctx.player_.crystals(), 3);
    EXPECT_TRUE(ctx.crystal_.isDepleted());
}

TEST(GatherTest, UnknownCrystalEndsOrderWithoutMoving)
{
    FakeContext ctx;
    Worker w({0.f, 0.f}, PlayerId{1}, ObjectId{7});
    w.gather(CrystalId{99});
    w.update(1.f, ctx);
    EXPECT_FLOAT_EQ(w.position().x, 0.f);
    EXPECT_FLOAT_EQ(w.position().y, 0.f);
}

TEST(GatherTest, MissingBaseDropsCargoAndEndsOrder)
{
    FakeContext ctx;
    Worker w({0.f, 0.f}, PlayerId{1}, ObjectId{99});   // такой базы нет
    w.gather(CrystalId{1});
    for (int i = 0; i < 40; ++i) w.update(0.5f, ctx);
    EXPECT_EQ(ctx.player_.crystals(), 0);
}

TEST(CrystalNodeTest, ExtractNeverGoesNegative)
{
    CrystalNode c(CrystalId{1}, {0.f, 0.f}, 4);
    EXPECT_EQ(c.extract(5), 4);
    EXPECT_TRUE(c.isDepleted());
    EXPECT_EQ(c.extract(5), 0);
    EXPECT_EQ(c.extract(-3), 0);
}