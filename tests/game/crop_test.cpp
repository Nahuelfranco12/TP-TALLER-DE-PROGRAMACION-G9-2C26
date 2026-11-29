#include "gtest/gtest.h"

#include "server_src/game/entities/crop.h"
#include "server_src/game/game_constants.h"

namespace {

TEST(CropTest, StartsNeedingWaterAndCanBeWatered)
{
    Crop crop(Position(1, 1), CropTypes::STRAWBERRY);

    EXPECT_TRUE(crop.needsWater());
    EXPECT_TRUE(crop.water());
    EXPECT_FALSE(crop.needsWater());
    EXPECT_FALSE(crop.water());
}

TEST(CropTest, GrowthCheatMakesCollectable)
{
    Crop crop(Position(1, 1), CropTypes::STRAWBERRY);
    EXPECT_FALSE(crop.canCollect());
    crop.growthCheat();
    EXPECT_TRUE(crop.canCollect());
    auto item = crop.collect();
    ASSERT_NE(item, nullptr);
}

TEST(CropTest, WaterResetsThirst)
{
    Crop crop(Position(1, 1), CropTypes::STRAWBERRY);
    EXPECT_TRUE(crop.water());
    crop.tick();
    EXPECT_FALSE(crop.needsWater());
}

} // namespace