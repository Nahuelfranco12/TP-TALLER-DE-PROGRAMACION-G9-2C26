#include "gtest/gtest.h"

#include "common_src/game_dtos.h"
#include "server_src/game/commands/chest_move_command.h"
#include "server_src/game/commands/interact_command.h"
#include "server_src/game/entities/chest.h"
#include "server_src/game/world.h"
#include "server_src/game/sectors/sector.h"
#include "server_src/game/game_constants.h"

namespace {

PlayerOutfit outfit()
{
    return PlayerOutfit(PlayerHats::HAT_DEFAULT, PlayerHairs::BLONDE,
                        PlayerShirts::TSHIRT_DEFAULT, PlayerPants::PANTS_DEFAULT);
}

TEST(CommandsChestTest, MovesSlotToChestWhenOpened)
{
    World world("test", "code");
    world.addSector(std::make_unique<Sector>(6, 6, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
    world.addPlayer(1, "P1", outfit(), IdSector::FARM);

    std::unique_ptr<Entity> chest = std::make_unique<Chest>(Position(1, 0));
    ASSERT_TRUE(world.getSector(IdSector::FARM)->tryAddEntity(chest, Position(1, 0)));

    InteractCommand interact(1, Position(1, 0));
    interact.execute(world);

    ChestMoveCommand move(1, 1, true);
    move.execute(world);

    Chest *opened = world.getSector(IdSector::FARM)->findChestOpenedBy(1);
    ASSERT_NE(opened, nullptr);
    EXPECT_FALSE(opened->getInventory().state().items.empty());
}

} // namespace