#include "gtest/gtest.h"

#include "common_src/game_dtos.h"
#include "server_src/game/commands/move_command.h"
#include "server_src/game/game_constants.h"
#include "server_src/game/sectors/sector.h"
#include "server_src/game/world.h"

namespace {

PlayerOutfit outfit() {
  return PlayerOutfit(PlayerHats::HAT_DEFAULT, PlayerHairs::BLONDE,
                      PlayerShirts::TSHIRT_DEFAULT, PlayerPants::PANTS_DEFAULT);
}

TEST(CommandsMoveTest, MovesThroughDoorToAnotherSector) {
  World world("test", "code");
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::VILLAGE, Terrain(true, true, TerrainType::DIRT)));
  ASSERT_TRUE(world.addDoor(IdSector::FARM, IdSector::VILLAGE, Position(1, 0),
                            Position(0, 0)));
  world.addPlayer(1, "P1", outfit(), IdSector::FARM);

  MoveCommand move(1, DirectionDto::Right);
  move.execute(world);

  EXPECT_EQ(world.getPlayer(1)->getActualSector()->getId(), IdSector::VILLAGE);
  EXPECT_EQ(world.getPlayer(1)->position, Position(0, 0));
}

} // namespace
