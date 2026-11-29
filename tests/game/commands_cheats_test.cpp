#include "gtest/gtest.h"

#include "common_src/game_dtos.h"
#include "server_src/game/commands/cheats/energy_cheat_command.h"
#include "server_src/game/commands/cheats/life_cheat_command.h"
#include "server_src/game/commands/cheats/gold_cheat_command.h"
#include "server_src/game/world.h"
#include "server_src/game/sectors/sector.h"
#include "server_src/game/game_constants.h"

namespace {

PlayerOutfit outfit()
{
    return PlayerOutfit(PlayerHats::HAT_DEFAULT, PlayerHairs::BLONDE,
                        PlayerShirts::TSHIRT_DEFAULT, PlayerPants::PANTS_DEFAULT);
}

TEST(CommandsCheatsTest, EnergyLifeGoldCheatsApply)
{
    World world("test", "code");
    world.addSector(std::make_unique<Sector>(4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
    world.addPlayer(1, "P1", outfit(), IdSector::FARM);

    EnergyCheatCommand energy(1, "42");
    energy.execute(world);
    EXPECT_EQ(world.getPlayer(1)->getEnergy(), 42);

    LifeCheatCommand life(1, "77");
    life.execute(world);
    EXPECT_EQ(world.getPlayer(1)->getLife(), 77);

    GoldCheatCommand gold(1, "123");
    gold.execute(world);
    EXPECT_EQ(world.getPlayer(1)->getCoins(), 123u);
}

} // namespace