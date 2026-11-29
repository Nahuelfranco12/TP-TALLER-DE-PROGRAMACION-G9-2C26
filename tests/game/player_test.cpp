#include "gtest/gtest.h"

#include "server_src/game/entities/player.h"
#include "server_src/game/inventory/seed.h"
#include "server_src/game/sectors/sector.h"
#include "server_src/game/game_constants.h"

namespace {

PlayerOutfit outfit()
{
    return PlayerOutfit(PlayerHats::HAT_DEFAULT, PlayerHairs::BLONDE,
                        PlayerShirts::TSHIRT_DEFAULT, PlayerPants::PANTS_DEFAULT);
}

TEST(PlayerTest, StartsWithToolsAndCanSpendEnergy)
{
    Sector sector(4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Player player(Position(0, 0), 7, "Tester", &sector, outfit());

    EXPECT_NE(player.getInventory().getTool(AvailableTools::PICKAXE), nullptr);
    EXPECT_EQ(player.getEnergy(), PLAYER_MAX_ENERGY);
    EXPECT_TRUE(player.spendEnergy(ENERGY_COST_MINE));
    EXPECT_EQ(player.getEnergy(), PLAYER_MAX_ENERGY - ENERGY_COST_MINE);
    player.restoreEnergy(ENERGY_COST_MINE);
    EXPECT_EQ(player.getEnergy(), PLAYER_MAX_ENERGY);
}

TEST(PlayerTest, EnergyBounds)
{
    Sector sector(4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Player player(Position(0, 0), 1, "P", &sector, outfit());

    EXPECT_TRUE(player.spendEnergy(PLAYER_MAX_ENERGY));
    EXPECT_EQ(player.getEnergy(), 0);
    EXPECT_FALSE(player.spendEnergy(1));
    player.restoreEnergy(5);
    EXPECT_EQ(player.getEnergy(), 5);
}

TEST(PlayerTest, TakeDamageAndBadlyHurt)
{
    Sector sector(4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Player player(Position(0, 0), 1, "P", &sector, outfit());

    player.setLife(PLAYER_MAX_LIFE);
    player.takeDamage(90);
    EXPECT_TRUE(player.isBadlyHurt());
    EXPECT_FALSE(player.isUnconscious());
    player.takeDamage(20);
    EXPECT_TRUE(player.isUnconscious());
}

TEST(PlayerTest, ExhaustedThreshold)
{
    Sector sector(4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Player player(Position(0, 0), 1, "P", &sector, outfit());

    player.setEnergy(PLAYER_ENERGY_UMBRAL);
    EXPECT_TRUE(player.isExhausted());
    player.setEnergy(PLAYER_ENERGY_UMBRAL + 1);
    EXPECT_FALSE(player.isExhausted());
}

TEST(PlayerTest, StartNewDayRestoresAccordingToSleep)
{
    Sector sector(4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Player player(Position(0, 0), 1, "P", &sector, outfit());

    player.startNewDay(true);
    EXPECT_EQ(player.getLife(), PLAYER_MAX_LIFE);
    EXPECT_EQ(player.getEnergy(), PLAYER_MAX_ENERGY);

    player.startNewDay(false);
    EXPECT_EQ(player.getLife(), PLAYER_MAX_LIFE / 2.0);
    EXPECT_EQ(player.getEnergy(), PLAYER_MAX_ENERGY / 2.0);
}

TEST(PlayerTest, BuyAndSellItems)
{
    Sector sector(4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Player player(Position(0, 0), 1, "P", &sector, outfit());
    player.setCoins(100);

    Seed sample(PRICE_SEED, CropTypes::STRAWBERRY);
    EXPECT_EQ(player.buy(sample, PRICE_SEED, 3), 3);
    EXPECT_EQ(player.getCoins(), 70u);

    int earned = 0;
    EXPECT_TRUE(player.sell(sample, PRICE_SEED, 1, earned));
    EXPECT_EQ(earned, PRICE_SEED);
    EXPECT_EQ(player.getCoins(), 80u);
}

TEST(PlayerTest, PendingGiftLifecycle)
{
    Sector sector(4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Player player(Position(0, 0), 1, "P", &sector, outfit());

    EXPECT_FALSE(player.hasPendingGift());
    PendingGift gift{};
    gift.giverId = 2;
    gift.item.count = 1;
    player.setPendingGift(gift);
    EXPECT_TRUE(player.hasPendingGift());
    player.clearPendingGift();
    EXPECT_FALSE(player.hasPendingGift());
}

} // namespace