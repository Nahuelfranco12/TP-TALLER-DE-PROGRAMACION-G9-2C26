#include "gtest/gtest.h"

#include "server_src/game/commands/confirm_day_command.h"
#include "server_src/game/world.h"
#include "server_src/game/sectors/sector.h"
#include "server_src/game/game_constants.h"

namespace {

PlayerOutfit outfit()
{
    return PlayerOutfit(PlayerHats::HAT_DEFAULT, PlayerHairs::BLONDE,
                        PlayerShirts::TSHIRT_DEFAULT, PlayerPants::PANTS_DEFAULT);
}

TEST(CommandsDayTest, ConfirmDayOnlyWhenDayOver)
{
    World world("test", "code");
    world.addSector(std::make_unique<Sector>(4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
    world.addPlayer(1, "P1", outfit(), IdSector::FARM);

    ConfirmDayCommand confirm(1);
    confirm.execute(world);
    EXPECT_FALSE(world.tick());

    world.getPlayer(1)->goToSleep();
    world.addADayConfirmation(1);
    EXPECT_TRUE(world.tick());
}

} // namespace