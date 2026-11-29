#include "gtest/gtest.h"

#include "server_src/game/entities/player.h"
#include "server_src/game/sectors/cavern_sector.h"
#include "server_src/game/game_constants.h"

namespace {

TEST(CavernSectorTest, InitializesWithinConfiguredMineralBounds)
{
    CavernLevelConfig config{1, 1, 0, 0, {MineralTypes::COAL}, {}};
    CavernSector cavern(5, 5, IdSector::CAVERN_LEVEL_1, config);

    SectorState state = cavern.state();
    size_t mineralCount = 0;
    for (const auto &entity : state.entities)
        if (entity.type == EntityTypes::MINERAL) {
            mineralCount++;
            EXPECT_EQ(entity.mineral.type, MineralTypes::COAL);
        }
    EXPECT_GE(mineralCount, config.minMinerals);
    EXPECT_LE(mineralCount, config.maxMinerals);
}

TEST(CavernSectorTest, ResetsMineralsWhenTheLastPlayerLeaves)
{
    CavernLevelConfig config{1, 1, 0, 0, {MineralTypes::IRON}, {}};
    CavernSector cavern(5, 5, IdSector::CAVERN_LEVEL_1, config);
    PlayerOutfit outfit(PlayerHats::HAT_DEFAULT, PlayerHairs::BLONDE,
                        PlayerShirts::TSHIRT_DEFAULT, PlayerPants::PANTS_DEFAULT);

    std::unique_ptr<Entity> player = std::make_unique<Player>(Position(0, 0), 1, "P1", &cavern, outfit);
    ASSERT_TRUE(cavern.tryAddEntity(player, Position(0, 0)));
    EXPECT_EQ(cavern.playerCount(), 1);
    cavern.removeEntity(Position(0, 0));
    cavern.endDay();

    SectorState state = cavern.state();
    size_t mineralCount = 0;
    for (const auto &entity : state.entities)
        if (entity.type == EntityTypes::MINERAL)
            mineralCount++;
    EXPECT_GE(mineralCount, config.minMinerals);
    EXPECT_LE(mineralCount, config.maxMinerals);
}

} // namespace