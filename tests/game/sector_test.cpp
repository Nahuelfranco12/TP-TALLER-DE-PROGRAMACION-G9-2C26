#include "gtest/gtest.h"

#include "server_src/game/entities/entity.h"
#include "server_src/game/entities/player.h"
#include "server_src/game/sectors/sector.h"

namespace {

class TestEntity : public Entity {
public:
    TestEntity(Position pos) : Entity(pos, EntityTypes::NPC) {}
};

TEST(SectorTest, AddsAndRemovesEntities)
{
    Sector sector(4, 4, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Position position(1, 2);

    std::unique_ptr<Entity> entity1 = std::make_unique<TestEntity>(Position(0, 0));
    EXPECT_TRUE(sector.tryAddEntity(entity1, position));
    std::unique_ptr<Entity> entity2 = std::make_unique<TestEntity>(Position(0, 0));
    EXPECT_FALSE(sector.tryAddEntity(entity2, position));
    ASSERT_NE(sector.getEntity(position), nullptr);
    EXPECT_EQ(sector.getEntity(position)->position, position);

    EXPECT_NE(sector.removeEntity(position), nullptr);
    EXPECT_EQ(sector.getEntity(position), nullptr);
}

TEST(SectorTest, MovesOnlyToValidEmptyPositions)
{
    Sector sector(4, 4, IdSector::FARM, Terrain(true, false, TerrainType::GRASS));
    Position origin(1, 1);
    Position destination(1, 2);
    std::unique_ptr<Entity> entity = std::make_unique<TestEntity>(Position(0, 0));
    ASSERT_TRUE(sector.tryAddEntity(entity, origin));

    MoveResult result = sector.move(origin, destination);

    EXPECT_TRUE(result.success);
    EXPECT_EQ(result.position, destination);
    EXPECT_EQ(sector.getEntity(origin), nullptr);
    EXPECT_NE(sector.getEntity(destination), nullptr);
    EXPECT_FALSE(sector.move(destination, Position(8, 8)).success);
}

TEST(SectorTest, TillsArableTilesOnce)
{
    Sector sector(3, 3, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Position position(1, 1);

    EXPECT_TRUE(sector.till(position));
    EXPECT_TRUE(sector.isTilled(position));
    EXPECT_FALSE(sector.till(position));
    EXPECT_FALSE(sector.till(Position(9, 9)));
}

TEST(SectorTest, FindFreePositionAndEmpty)
{
    Sector sector(3, 3, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Position pos(1, 1);
    EXPECT_TRUE(sector.isEmpty(pos));

    Position freePos(0, 0);
    EXPECT_TRUE(sector.findFreePosition(freePos));
}

TEST(SectorTest, MoveRejectsOutOfBounds)
{
    Sector sector(3, 3, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Position origin(1, 1);
    std::unique_ptr<Entity> entity = std::make_unique<TestEntity>(Position(0, 0));
    ASSERT_TRUE(sector.tryAddEntity(entity, origin));

    MoveResult result = sector.move(origin, Position(9, 9));
    EXPECT_FALSE(result.success);
}

TEST(SectorTest, CanMoveToChecksBoundsTerrainAndOccupancy)
{
    Sector sector(3, 3, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Position pos(1, 1);
    EXPECT_TRUE(sector.canMoveTo(pos));

    EXPECT_FALSE(sector.canMoveTo(Position(9, 9)));
    sector.blockTile(Position(0, 0), TerrainType::GRASS);
    EXPECT_FALSE(sector.canMoveTo(Position(0, 0)));

    std::unique_ptr<Entity> entity = std::make_unique<TestEntity>(Position(0, 0));
    ASSERT_TRUE(sector.tryAddEntity(entity, pos));
    EXPECT_FALSE(sector.canMoveTo(pos));
}

TEST(SectorTest, FindFreeNextToFindsNeighbor)
{
    Sector sector(3, 3, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    Position center(1, 1);
    Position result(0, 0);
    EXPECT_TRUE(sector.findFreeNextTo(center, result));
}

TEST(SectorTest, PlayerCountTracksPlayers)
{
    Sector sector(3, 3, IdSector::FARM, Terrain(true, true, TerrainType::DIRT));
    EXPECT_EQ(sector.playerCount(), 0u);

    PlayerOutfit outfit(PlayerHats::HAT_DEFAULT, PlayerHairs::BLONDE,
                        PlayerShirts::TSHIRT_DEFAULT, PlayerPants::PANTS_DEFAULT);
    std::unique_ptr<Entity> player = std::make_unique<Player>(Position(0, 0), 1, "P1", &sector, outfit);
    ASSERT_TRUE(sector.tryAddEntity(player, Position(0, 0)));
    EXPECT_EQ(sector.playerCount(), 1u);
}

} // namespace