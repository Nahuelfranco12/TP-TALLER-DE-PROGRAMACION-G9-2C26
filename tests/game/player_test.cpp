#include "gtest/gtest.h"

#include "server_src/game/entities/player.h"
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

} // namespace