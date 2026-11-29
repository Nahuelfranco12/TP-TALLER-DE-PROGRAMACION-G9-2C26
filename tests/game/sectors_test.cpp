#include "gtest/gtest.h"

#include "server_src/game/sectors/farm_sector.h"
#include "server_src/game/sectors/village_sector.h"
#include "server_src/game/sectors/cabin_sector.h"
#include "server_src/game/sectors/community_center_sector.h"
#include "server_src/game/game_constants.h"

namespace {

TEST(SectorsTest, FarmHasRoomForAnimalsInitially)
{
    FarmSector farm(10, 10);
    EXPECT_TRUE(farm.hasRoomFor(AnimalType::COW));
    EXPECT_TRUE(farm.hasRoomFor(AnimalType::CHICKEN));
}

TEST(SectorsTest, VillageAndCabinAndCommunityCenterConstruct)
{
    VillageSector village(10, 10);
    CabinSector cabin(CABIN_PLAYER_1);
    CommunityCenterSector center(COMMUNITY_CENTER_WIDTH, COMMUNITY_CENTER_HEIGHT);

    EXPECT_EQ(village.getId(), IdSector::VILLAGE);
    EXPECT_EQ(cabin.getId(), CABIN_PLAYER_1);
    EXPECT_EQ(center.getId(), IdSector::COMMUNITY_CENTER);
}

} // namespace