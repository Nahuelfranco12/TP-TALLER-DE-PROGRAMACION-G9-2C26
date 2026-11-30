#include "gtest/gtest.h"

#include "server_src/game/entities/mineral.h"
#include "server_src/game/entities/player.h"
#include "server_src/game/game_constants.h"
#include "server_src/game/sectors/sector.h"
#include "server_src/game/world.h"

namespace {

PlayerOutfit outfit() {
  return PlayerOutfit(PlayerHats::HAT_DEFAULT, PlayerHairs::BLONDE,
                      PlayerShirts::TSHIRT_DEFAULT, PlayerPants::PANTS_DEFAULT);
}

TEST(WorldTest, ManagesSectorsPlayersAndSpawns) {
  World world("test", "code");
  ASSERT_TRUE(world.addSector(std::make_unique<Sector>(
      5, 5, IdSector::FARM, Terrain(true, true, TerrainType::DIRT))));
  EXPECT_FALSE(world.addSector(std::make_unique<Sector>(
      5, 5, IdSector::FARM, Terrain(true, true, TerrainType::DIRT))));

  world.addPlayer(7, "Tester", outfit(), IdSector::FARM);
  ASSERT_NE(world.getPlayer(7), nullptr);
  EXPECT_EQ(world.getSector(IdSector::FARM)->playerCount(), 1);
  {
    std::unique_ptr<Entity> mineral =
        std::make_unique<Mineral>(Position(2, 2), MineralTypes::COAL,
                                  SPAWN_FREQ_COAL, PICKAXE_COUNT_COAL, 0, 0);
    EXPECT_TRUE(
        world.getSector(IdSector::FARM)->tryAddEntity(mineral, Position(2, 2)));
  }
  EXPECT_TRUE(
      world.spawnAnimal(IdSector::FARM, Position(3, 3), AnimalType::CHICKEN));
  EXPECT_FALSE(world.spawnAnimal(IdSector::VILLAGE, Position(0, 0),
                                 AnimalType::CHICKEN));

  world.removePlayer(7);
  EXPECT_EQ(world.getPlayer(7), nullptr);
}

TEST(WorldTest, InitialTimeAndChat) {
  World world("mundo", "CODE");
  EXPECT_EQ(world.currentTime().hours, DAY_START_HOUR);
  EXPECT_EQ(world.currentTime().minutes, 0);

  world.addChat({1, "A", 2, "hola"});
  ASSERT_EQ(world.state().chat.size(), 1);
  world.clearChat();
  EXPECT_TRUE(world.state().chat.empty());
}

TEST(WorldTest, PlayerByNameAndInvalidSpawns) {
  World world("mundo", "CODE");
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
  world.addPlayer(1, "Alice", outfit(), IdSector::FARM);

  EXPECT_EQ(world.getPlayerByName("Alice")->getId(), 1);
  EXPECT_EQ(world.getPlayerByName("Bob"), nullptr);

  EXPECT_FALSE(
      world.spawnEnemy(IdSector::VILLAGE, Position(0, 0), EnemyType::SKELETON));
  EXPECT_FALSE(world.spawnMerchant(IdSector::VILLAGE, Position(0, 0),
                                   MerchantType::PIERRE));
  EXPECT_FALSE(
      world.spawnAnimal(IdSector::VILLAGE, Position(0, 0), AnimalType::COW));
}

TEST(WorldTest, DoorCreation) {
  World world("mundo", "CODE");
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::VILLAGE, Terrain(true, true, TerrainType::DIRT)));

  EXPECT_TRUE(world.addDoor(IdSector::FARM, IdSector::VILLAGE, Position(1, 1),
                            Position(2, 2)));
  EXPECT_FALSE(world.addDoor(IdSector::FARM, IdSector::CAVERN_LEVEL_1,
                             Position(1, 1), Position(2, 2)));
}

TEST(WorldTest, TickStartsNewDayWhenAllPlayersDone) {
  World world("mundo", "CODE");
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
  world.addPlayer(1, "Alice", outfit(), IdSector::FARM);
  world.getPlayer(1)->goToSleep();
  ASSERT_TRUE(world.allPlayersDoneForTheDay());

  world.addADayConfirmation(1);
  EXPECT_TRUE(world.tick());
  EXPECT_EQ(world.state().dayNumber, 2u);
}

TEST(WorldTest, MetalSetRewardGrantsCoins) {
  World world("mundo", "CODE");
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
  world.addPlayer(1, "Alice", outfit(), IdSector::FARM);
  world.getPlayer(1)->setCoins(0);

  world.recordProgress(GoalTypes(MineralTypes::COAL), SET_METALS_COUNT_COAL);
  world.recordProgress(GoalTypes(MineralTypes::LAPIZLAZULI),
                       SET_METALS_COUNT_LAPIZLAZULI);
  world.recordProgress(GoalTypes(MineralTypes::IRON), SET_METALS_COUNT_IRON);
  world.recordProgress(GoalTypes(MineralTypes::GOLD), SET_METALS_COUNT_GOLD);

  EXPECT_EQ(world.getPlayer(1)->getCoins(), SET_METALS_RECOMPENSE_GOLD);
}

TEST(WorldTest, EndDayKeepsPlayerInFarm) {
  World world("mundo", "CODE");
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
  world.addPlayer(1, "Alice", outfit(), IdSector::FARM);

  world.endDay();
  EXPECT_EQ(world.getPlayer(1)->getActualSector()->getId(), IdSector::FARM);
}

TEST(WorldTest, GrowthAndCavernCheatsDoNotCrash) {
  World world("mundo", "CODE");
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
  world.growthCheatAll();
  world.cavernCheat();
  world.endDayCheat();
  EXPECT_LT(world.state().time.hours, 24);
}

TEST(WorldTest, SpawnEnemyAndMerchantInFarm) {
  World world("mundo", "CODE");
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
  EXPECT_TRUE(
      world.spawnEnemy(IdSector::FARM, Position(1, 1), EnemyType::SKELETON));
  EXPECT_TRUE(world.spawnMerchant(IdSector::FARM, Position(2, 2),
                                  MerchantType::PIERRE));
}

TEST(WorldTest, TickReturnsFalseBeforeDayEnd) {
  World world("mundo", "CODE");
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
  world.addPlayer(1, "Alice", outfit(), IdSector::FARM);
  EXPECT_FALSE(world.tick());
}

TEST(WorldTest, DayStateHelpers) {
  World world("mundo", "CODE");
  world.addSector(std::make_unique<Sector>(
      4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
  world.addPlayer(1, "Alice", outfit(), IdSector::FARM);

  EXPECT_FALSE(world.allPlayersDoneForTheDay());
  world.getPlayer(1)->goToSleep();
  EXPECT_TRUE(world.allPlayersDoneForTheDay());

  world.endDayCheat();
  EXPECT_LT(world.state().time.hours, 24);
}

} // namespace
