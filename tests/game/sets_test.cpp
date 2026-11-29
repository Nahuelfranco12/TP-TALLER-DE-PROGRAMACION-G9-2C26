#include "gtest/gtest.h"

#include "server_src/game/sets/set_crop.h"
#include "server_src/game/sets/set_metal.h"
#include "server_src/game/sets/set_animal.h"
#include "server_src/game/sets/set_gold.h"
#include "server_src/game/sets/set_fight.h"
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

TEST(SetsTest, MetalSetCompletesWhenAllGoalsReached)
{
    SetMetal set;
    set.complete(MineralTypes::COAL, SET_METALS_COUNT_COAL);
    set.complete(MineralTypes::LAPIZLAZULI, SET_METALS_COUNT_LAPIZLAZULI);
    set.complete(MineralTypes::IRON, SET_METALS_COUNT_IRON);
    EXPECT_FALSE(set.complete(MineralTypes::GOLD, SET_METALS_COUNT_GOLD - 1));
    EXPECT_TRUE(set.complete(MineralTypes::GOLD, 1));
    EXPECT_TRUE(set.isComplete());
}

TEST(SetsTest, AnimalSetCompletesWhenAllGoalsReached)
{
    SetAnimal set;
    set.complete(AnimalType::COW, SET_ANIMALS_COUNT_MILK);
    EXPECT_FALSE(set.complete(AnimalType::CHICKEN, SET_ANIMALS_COUNT_EGG - 1));
    EXPECT_TRUE(set.complete(AnimalType::CHICKEN, 1));
    EXPECT_TRUE(set.isComplete());
}

TEST(SetsTest, GoldSetCompletesWhenTargetReached)
{
    SetGold set;
    EXPECT_FALSE(set.complete(MoneyType::GOLD, SET_MONEY_COUNT_GOLD - 1));
    EXPECT_TRUE(set.complete(MoneyType::GOLD, 1));
    EXPECT_TRUE(set.isComplete());
}

TEST(SetsTest, FightSetTracksPartialProgress)
{
    SetFight set;
    set.recordSkeletonKill(IdSector::CAVERN_LEVEL_1);
    set.recordSkeletonKill(IdSector::CAVERN_LEVEL_2);
    set.recordSkeletonKill(IdSector::CAVERN_LEVEL_3);
    set.recordOrcKill(1);
    set.recordOrcKill(1);
    set.recordOrcKill(1);
    set.recordOrcKill(1);
    set.recordSkullSurvival(IdSector::CAVERN_LEVEL_1);

    EXPECT_FALSE(set.isComplete());
    EXPECT_EQ(set.state().goals[0].current, 3u);
    EXPECT_EQ(set.state().goals[2].current, 4u);
    EXPECT_EQ(set.state().goals[3].current, 1u);
}

} // namespace