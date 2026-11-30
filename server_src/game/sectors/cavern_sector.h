#ifndef CAVERN_SECTOR_H_
#define CAVERN_SECTOR_H_

#include "../entities/enemies/enemies_factory.h"
#include "sector.h"

#include <map>
#include <memory>
#include <random>
#include <set>
#include <utility>
#include <vector>

struct EnemySpawnConfig {
  EnemyType type{};
  size_t minGroup{0};
  size_t maxGroup{0};
  size_t maxLevel{0};
  size_t currentCount = 0;
};

struct CavernLevelConfig {
  size_t minMinerals{0};
  size_t maxMinerals{0};
  size_t minEnemyGroups{0};
  size_t maxEnemyGroups{0};
  std::vector<MineralTypes> availableMinerals;
  std::vector<EnemySpawnConfig> availableEnemies;
};

class CavernSector : public Sector {
private:
  CavernLevelConfig config;
  // posiciones reservadas para las puertas
  std::set<Position> reservedPositions;
  int nextOrcGroupId = 0;
  bool pendingReset = false;
  std::mt19937 rng;
  EnemiesFactory enemiesFactory;

  void spawnEnemyGroup(EnemyType type, size_t count, Position center);

  void spawnMinerals();
  void spawnEnemies();
  void spawnTraps();
  void clearEntities();
  void initEntities();
  bool isSpawnable(Position pos) const;
  Position randomFreePosition();
  Position randomNearPosition(Position center, int radius);

public:
  CavernSector(size_t width, size_t height, IdSector id,
               const CavernLevelConfig &config,
               std::map<Position, TerrainDecoration> decorations = {},
               std::vector<Building> buildings = {},
               std::set<Position> reservedPositions = {})
      : Sector(width, height, id, Terrain(true, false, TerrainType::GROUND),
               std::move(decorations), std::move(buildings)),
        config(config), reservedPositions(std::move(reservedPositions)),
        enemiesFactory() {
    // cppcheck-suppress virtualCallInConstructor
    initEntities();
  }

  // cppcheck-suppress virtualCallInConstructor
  bool tryAddEntity(std::unique_ptr<Entity> &entity, Position pos) override;

  void reset() override;
  void endDay() override;

  void spawnHordeNear(Position playerPosition) override;
};

#endif // CAVERN_SECTOR_H_
