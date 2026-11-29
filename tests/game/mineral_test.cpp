#include "gtest/gtest.h"

#include "server_src/game/entities/mineral.h"
#include "server_src/game/game_constants.h"

namespace {

TEST(MineralTest, DepletesAfterConfiguredHits)
{
    Mineral mineral(Position(1, 1), MineralTypes::IRON, SPAWN_FREQ_IRON,
                     PICKAXE_COUNT_IRON, 0, 0);

    for (size_t hit = 0; hit + 1 < PICKAXE_COUNT_IRON; ++hit)
        EXPECT_FALSE(mineral.hit());
    EXPECT_TRUE(mineral.hit());
    EXPECT_EQ(mineral.getHitsLeft(), 0);
}

TEST(MineralTest, GoldDepletesAfterConfiguredHits)
{
    Mineral mineral(Position(1, 1), MineralTypes::GOLD, SPAWN_FREQ_GOLD,
                    PICKAXE_COUNT_GOLD, 0, 0);
    for (size_t i = 0; i + 1 < PICKAXE_COUNT_GOLD; ++i)
        EXPECT_FALSE(mineral.hit());
    EXPECT_TRUE(mineral.hit());
    EXPECT_EQ(mineral.getHitsLeft(), 0);
}

} // namespace