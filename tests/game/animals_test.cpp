#include "gtest/gtest.h"

#include "server_src/game/entities/cow.h"
#include "server_src/game/entities/chicken.h"
#include "server_src/game/game_constants.h"

namespace {

TEST(CowTest, CollectResetsProgress)
{
    Cow cow(Position(1, 1));
    EXPECT_FALSE(cow.canCollect());
    cow.growthCheat();
    EXPECT_TRUE(cow.canCollect());
    auto item = cow.collect();
    ASSERT_NE(item, nullptr);
    EXPECT_FALSE(cow.canCollect());
}

TEST(ChickenTest, CollectResetsProgress)
{
    Chicken chicken(Position(1, 1));
    EXPECT_FALSE(chicken.canCollect());
    chicken.growthCheat();
    EXPECT_TRUE(chicken.canCollect());
    auto item = chicken.collect();
    ASSERT_NE(item, nullptr);
    EXPECT_FALSE(chicken.canCollect());
}

} // namespace