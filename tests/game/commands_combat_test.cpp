#include "gtest/gtest.h"

#include "common_src/game_dtos.h"
#include "server_src/game/commands/attack_command.h"
#include "server_src/game/commands/collect_command.h"
#include "server_src/game/commands/mine_command.h"
#include "server_src/game/commands/plant_command.h"
#include "server_src/game/commands/select_tool_command.h"
#include "server_src/game/commands/till_command.h"
#include "server_src/game/commands/water_command.h"
#include "server_src/game/entities/mineral.h"
#include "server_src/game/world.h"
#include "server_src/game/sectors/sector.h"
#include "server_src/game/entities/enemies/enemy.h"
#include "server_src/game/game_constants.h"

namespace {

PlayerOutfit outfit()
{
    return PlayerOutfit(PlayerHats::HAT_DEFAULT, PlayerHairs::BLONDE,
                        PlayerShirts::TSHIRT_DEFAULT, PlayerPants::PANTS_DEFAULT);
}

World makeWorld()
{
    World world("test", "code");
    world.addSector(std::make_unique<Sector>(6, 6, IdSector::FARM, Terrain(true, true, TerrainType::DIRT)));
    world.addPlayer(1, "P1", outfit(), IdSector::FARM);
    return world;
}

TEST(CommandsCombatTest, WatersAdjacentCrop)
{
    World world = makeWorld();
    SelectToolCommand shovel(1, AvailableTools::SHOVEL);
    shovel.execute(world);
    TillCommand till(1, DirectionDto::Down);
    till.execute(world);

    PlantCommand plant(1, Position(0, 1), CropTypes::STRAWBERRY);
    plant.execute(world);

    SelectToolCommand can(1, AvailableTools::WATERING_CAN);
    can.execute(world);

    double before = world.getPlayer(1)->getEnergy();
    WaterCommand water(1, DirectionDto::Down);
    water.execute(world);
    EXPECT_LT(world.getPlayer(1)->getEnergy(), before);
}

TEST(CommandsCombatTest, CollectsAdjacentCow)
{
    World world = makeWorld();
    ASSERT_TRUE(world.spawnAnimal(IdSector::FARM, Position(1, 0), AnimalType::COW, TICKS_FOR_MILK));

    CollectCommand collect(1, DirectionDto::Right);
    double before = world.getPlayer(1)->getEnergy();
    collect.execute(world);
    EXPECT_LT(world.getPlayer(1)->getEnergy(), before);
}

TEST(CommandsCombatTest, DamagesAdjacentSkeleton)
{
    World world = makeWorld();
    ASSERT_TRUE(world.spawnEnemy(IdSector::FARM, Position(1, 0), EnemyType::SKELETON));

    SelectToolCommand sword(1, AvailableTools::SWORD);
    sword.execute(world);

    AttackCommand attack(1, DirectionDto::Right);
    attack.execute(world);
    attack.execute(world);
    attack.execute(world);

    Entity *entity = world.getSector(IdSector::FARM)->getEntity(Position(1, 0));
    ASSERT_NE(entity, nullptr);
    auto *enemy = dynamic_cast<Enemy *>(entity);
    ASSERT_NE(enemy, nullptr);
    EXPECT_TRUE(enemy->isDead());
}

TEST(CommandsCombatTest, AttackWithoutSwordDoesNotDamage)
{
    World world = makeWorld();
    ASSERT_TRUE(world.spawnEnemy(IdSector::FARM, Position(1, 0), EnemyType::SKELETON));

    SelectToolCommand pickaxe(1, AvailableTools::PICKAXE);
    pickaxe.execute(world);

    AttackCommand attack(1, DirectionDto::Right);
    attack.execute(world);

    Entity *entity = world.getSector(IdSector::FARM)->getEntity(Position(1, 0));
    ASSERT_NE(entity, nullptr);
    auto *enemy = dynamic_cast<Enemy *>(entity);
    ASSERT_NE(enemy, nullptr);
    EXPECT_FALSE(enemy->isDead());
    EXPECT_EQ(enemy->getHitsLeft(), SKELETON_LIFE);
}

TEST(CommandsCombatTest, WaterWithoutCanDoesNotSpendEnergy)
{
    World world = makeWorld();
    SelectToolCommand shovel(1, AvailableTools::SHOVEL);
    shovel.execute(world);
    TillCommand till(1, DirectionDto::Down);
    till.execute(world);
    PlantCommand plant(1, Position(0, 1), CropTypes::STRAWBERRY);
    plant.execute(world);

    double before = world.getPlayer(1)->getEnergy();
    WaterCommand water(1, DirectionDto::Down);
    water.execute(world);
    EXPECT_EQ(world.getPlayer(1)->getEnergy(), before);
}

TEST(CommandsCombatTest, MineWithoutPickaxeDoesNotRemoveMineral)
{
    World world = makeWorld();
    std::unique_ptr<Entity> mineral = std::make_unique<Mineral>(Position(1, 0), MineralTypes::COAL, SPAWN_FREQ_COAL, PICKAXE_COUNT_COAL, 0, 0);
    ASSERT_TRUE(world.getSector(IdSector::FARM)->tryAddEntity(mineral, Position(1, 0)));

    SelectToolCommand sword(1, AvailableTools::SWORD);
    sword.execute(world);

    MineCommand mine(1, DirectionDto::Right);
    mine.execute(world);
    EXPECT_NE(world.getSector(IdSector::FARM)->getEntity(Position(1, 0)), nullptr);
}

TEST(CommandsCombatTest, CollectOnNonCollectableDoesNotSpendEnergy)
{
    World world = makeWorld();
    ASSERT_TRUE(world.spawnAnimal(IdSector::FARM, Position(1, 0), AnimalType::COW, 0));

    CollectCommand collect(1, DirectionDto::Right);
    double before = world.getPlayer(1)->getEnergy();
    collect.execute(world);
    EXPECT_EQ(world.getPlayer(1)->getEnergy(), before);
}

} // namespace