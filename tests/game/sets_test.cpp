#include "gtest/gtest.h"

#include "server_src/game/sets/set_crop.h"
#include "server_src/game/game_constants.h"

namespace {

TEST(SetsTest, CropSetCompletesWhenAllGoalsReached)
{
    SetCrop set;
    EXPECT_FALSE(set.isComplete());

    set.complete(CropTypes::STRAWBERRY, SET_CROP_COUNT_STRAWBERRY);
    set.complete(CropTypes::GREEN_ONION, SET_CROP_COUNT_GREEN_ONION);
    set.complete(CropTypes::POTATO, SET_CROP_COUNT_POTATO);
    EXPECT_FALSE(set.complete(CropTypes::PUMPKIN, SET_CROP_COUNT_PUMPKIN - 1));
    EXPECT_TRUE(set.complete(CropTypes::PUMPKIN, 1));
    EXPECT_TRUE(set.isComplete());
}

TEST(SetsTest, CropSetRejectsWrongGoalType)
{
    SetCrop set;
    EXPECT_FALSE(set.complete(MineralTypes::COAL, 1));
}

} // namespace