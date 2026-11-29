#include "gtest/gtest.h"

#include "common_src/game_dtos.h"
#include "server_src/game/commands/redeem_set_command.h"
#include "server_src/game/world.h"
#include "server_src/game/sectors/sector.h"
#include "server_src/game/game_constants.h"

namespace {

PlayerOutfit outfit()
{
    return PlayerOutfit(PlayerHats::HAT_DEFAULT, PlayerHairs::BLONDE,
                        PlayerShirts::TSHIRT_DEFAULT, PlayerPants::PANTS_DEFAULT);
}

TEST(CommandsRedeemTest, MoneyRedeemReducesCoins)
{
    World world("test", "code");
    world.addSector(std::make_unique<Sector>(4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
    world.addPlayer(1, "P1", outfit(), IdSector::FARM);
    world.getPlayer(1)->setCoins(100);

    RedeemSetCommand redeem(1, static_cast<int>(SetType::MONEY), 0, 10);
    redeem.execute(world);

    EXPECT_EQ(world.getPlayer(1)->getCoins(), 90u);
}

} // namespace