#include "world.h"

#include <utility>

#include "entities/chicken.h"
#include "entities/cow.h"
#include "entities/enemies/enemies_factory.h"
#include "entities/merchants_factory.h"
#include "entities/mineral.h"
#include "inventory/item_factory.h"

bool World::addSector(std::unique_ptr<Sector> sector) {
  IdSector id = sector->getId();
  auto [it, inserted] = this->sectors.try_emplace(id, std::move(sector));
  return inserted;
}

bool World::addDoor(IdSector idSectorOrigin, IdSector idSectorDestine,
                    Position posOrigin, Position posDestine,
                    DoorType typeOrigin, DoorType typeDestine) {
  auto sectorOriginIt = this->sectors.find(idSectorOrigin);
  auto sectorDestineIt = this->sectors.find(idSectorDestine);

  if (sectorOriginIt == this->sectors.end() ||
      sectorDestineIt == this->sectors.end())
    return false;

  Sector &sectorOrigin = *sectorOriginIt->second;
  Sector &sectorDestine = *sectorDestineIt->second;

  bool doorOrigin = sectorOrigin.addDoor(
      std::make_unique<Door>(typeOrigin, posOrigin, idSectorDestine,
                             sectorDestine, posDestine),
      posOrigin);
  bool doorDestine = sectorDestine.addDoor(
      std::make_unique<Door>(typeDestine, posDestine, idSectorOrigin,
                             sectorOrigin, posOrigin),
      posDestine);

  return doorOrigin && doorDestine;
}

void World::createCabins() {
  const auto *farm =
      dynamic_cast<FarmSector *>(this->getSector(IdSector::FARM));
  if (!farm)
    return;

  for (int slot = 0; slot < MAX_PLAYERS; slot++) {
    auto building = farm->findBuilding(cabinBuildingType(slot));
    if (!building)
      continue;

    IdSector cabinId = cabinSectorId(slot);
    this->addSector(std::make_unique<CabinSector>(cabinId));
    this->addDoor(IdSector::FARM, cabinId, building->door,
                  Position(CABIN_ENTRY_X, CABIN_ENTRY_Y));
  }
}

void World::addPlayer(int id, const std::string &name, PlayerOutfit outfit,
                      IdSector idSector) {
  auto sectorIt = this->sectors.find(idSector);
  if (sectorIt == this->sectors.end())
    return;

  Sector &sector = *sectorIt->second;
  Position startPos(0, 0);
  if (!sector.findFreePosition(startPos))
    return;

  std::unique_ptr<Entity> player =
      std::make_unique<Player>(startPos, id, name, &sector, outfit);
  Player *playerPtr = dynamic_cast<Player *>(player.get());

  if (!sector.tryAddEntity(player, startPos))
    return;

  this->players.emplace(id, playerPtr);
}

void World::removePlayer(int id) {
  Player *player = getPlayer(id);
  if (player) {
    Sector *sector = player->getActualSector();
    if (sector) {
      sector->closeChestsOf(id);
      sector->removeEntity(player->position);
    }
  }
  dayConfirmations.erase(id);
  this->players.erase(id);
}

bool World::spawnAnimal(IdSector sectorId, Position pos, AnimalType type,
                        size_t progress) {
  auto it = this->sectors.find(sectorId);
  if (it == this->sectors.end())
    return false;

  std::unique_ptr<Entity> animal;
  switch (type) {
  case AnimalType::COW:
    animal = std::make_unique<Cow>(pos, progress);
    break;
  case AnimalType::CHICKEN:
    animal = std::make_unique<Chicken>(pos, progress);
    break;
  default:
    return false;
  }
  return it->second->tryAddEntity(animal, pos);
}

bool World::spawnMerchant(IdSector sectorId, Position pos, MerchantType type) {
  auto it = this->sectors.find(sectorId);
  if (it == this->sectors.end())
    return false;

  MerchantsFactory factory;
  std::unique_ptr<Entity> merchant = factory.create(type, pos);
  if (!merchant)
    return false;
  return it->second->tryAddEntity(merchant, pos);
}

bool World::spawnEnemy(IdSector sectorId, Position pos, EnemyType type) {
  auto it = this->sectors.find(sectorId);
  if (it == this->sectors.end())
    return false;

  EnemiesFactory factory;
  std::unique_ptr<Entity> enemy;
  switch (type) {
  case EnemyType::SKELETON:
    enemy = factory.createEnemy(type, pos);
    break;

  case EnemyType::ORC:
    enemy = factory.createEnemy(type, pos);
    break;

  case EnemyType::TRAP_FLAME:
    enemy = factory.createTrap(type, pos);
    break;

  case EnemyType::TRAP_PINCH:
    enemy = factory.createTrap(type, pos);
    break;

  case EnemyType::VAMPIRE_MALE:
  case EnemyType::VAMPIRE_FEMALE:
    return false;

  case EnemyType::SKULL_BLUE:
  case EnemyType::SKULL_GREEN:
    enemy = factory.createEnemy(type, pos);
    break;
  }

  if (!enemy)
    return false;
  return it->second->tryAddEntity(enemy, pos);
}

Player *World::getPlayer(int id) {
  auto it = this->players.find(id);
  return (it != this->players.end()) ? it->second : nullptr;
}

const std::map<int, Player *> World::getPlayers() const {
  return this->players;
}

Sector *World::getSector(IdSector id) {
  auto it = this->sectors.find(id);
  return (it != this->sectors.end()) ? it->second.get() : nullptr;
}

const Sector *World::getSector(IdSector id) const {
  auto it = this->sectors.find(id);
  return (it != this->sectors.end()) ? it->second.get() : nullptr;
}

void World::growthCheatAll() {
  for (auto &[id, sector] : sectors)
    sector->growthCheatAll();
}

void World::cheatCompleteAllSets() {
  for (const auto &set : sets) {
    bool wasComplete = set->isComplete();
    set->cheatComplete();
    if (!wasComplete && rewardedSets.count(set->type()) == 0)
      applySetReward(set->type());
  }
  moneySetRewardPending = false;
  moneySetRewardActive = true;
  gameFinished = true;
}

bool World::allPlayersDoneForTheDay() const {
  if (players.empty())
    return false;

  for (const auto &[playerId, player] : players) {
    if (!player->isDoneForTheDay())
      return false;
  }
  return true;
}

void World::endDayCheat() { this->dayTick = TICKS_PER_DAY - 240; }

void World::cavernCheat() {
  for (auto &[id, sectorPtr] : this->sectors) {
    sectorPtr->cheatEnemies();
  }
}

GameTime World::currentTime() const {
  size_t GAME_TOTAL_MINUTES = DAY_DURATION_HOUR * 60;

  size_t gameMinutes = (dayTick * GAME_TOTAL_MINUTES) / TICKS_PER_DAY;
  size_t quantized = (gameMinutes / TIME_INTERVAL) * TIME_INTERVAL;

  size_t absoluteMinutes = DAY_START_HOUR * 60 + quantized;
  return {(absoluteMinutes / 60) % 24, absoluteMinutes % 60};
}

WorldState World::state() const {
  WorldState state;
  state.name = this->name;
  state.code = this->code;

  state.sectors.reserve(sectors.size());

  for (const auto &[id, sector] : sectors)
    state.sectors.push_back(sector->state());

  for (const auto &[id, player] : players)
    state.players.push_back(player->state());

  state.dayNumber = dayNumber;
  state.time = currentTime();
  state.chat = chat;
  state.waitingNewDayConfirmation = dayIsOver();

  for (const auto &set : sets)
    state.sets.push_back(set->state());

  state.gameFinished = gameFinished;

  return state;
}

void World::recordProgress(GoalTypes goal, size_t count) {
  for (const auto &set : sets) {
    bool wasComplete = set->isComplete();
    bool nowComplete = set->complete(goal, count);
    if (!wasComplete && nowComplete && rewardedSets.count(set->type()) == 0) {
      applySetReward(set->type());
    }
  }
}

void World::checkGameFinished() {
  if (gameFinished)
    return;

  for (const auto &set : sets) {
    if (!set->isComplete())
      return;
  }

  if (rewardedSets.size() < sets.size())
    return;

  gameFinished = true;
}

bool World::applySetMetalReward() {
  for (const auto &[id, player] : getPlayers())
    if (player)
      player->acquireCoins(SET_METALS_RECOMPENSE_GOLD);
  return true;
}

bool World::applySetAnimalReward() {
  for (const auto &[id, player] : getPlayers()) {
    if (!player)
      continue;
    ItemFactory factory;
    for (int i = 0; i < SET_ANIMALS_RECOMPENSE_COW; ++i)
      if (!player->getInventory().addItem(factory.create(
              ItemType::ANIMAL, static_cast<int>(AnimalType::COW), PRICE_COW)))
        return false;
    for (int i = 0; i < SET_ANIMALS_RECOMPENSE_CHICKEN; ++i)
      if (!player->getInventory().addItem(factory.create(
              ItemType::ANIMAL, static_cast<int>(AnimalType::CHICKEN),
              PRICE_CHICKEN)))
        return false;
  }
  return true;
}

bool World::applySetFightReward() {
  for (const auto &[id, player] : getPlayers()) {
    if (!player)
      continue;
    player->setLife(player->state().life +
                    PLAYER_MAX_LIFE * SET_FIGHT_RECOMPENSE_LIFE_ENERGY_PERCENT /
                        100.0);
    player->setEnergy(player->state().energy +
                      PLAYER_MAX_ENERGY *
                          SET_FIGHT_RECOMPENSE_LIFE_ENERGY_PERCENT / 100.0);
  }
  return true;
}

bool World::applySetCropReward() {
  for (const auto &[id, player] : getPlayers()) {
    if (!player)
      continue;
    ItemFactory factory;
    for (int crop = static_cast<int>(CropTypes::STRAWBERRY);
         crop <= static_cast<int>(CropTypes::PUMPKIN); ++crop) {
      for (int i = 0; i < SET_CROP_RECOMPENSE_SEEDS; ++i)
        if (!player->getInventory().addItem(
                factory.create(ItemType::SEED, crop, PRICE_SEED)))
          return false;
    }
  }

  return true;
}

bool World::applySetReward(SetType type) {
  bool rewarded = true;
  switch (type) {
  case SetType::METAL:
    rewarded = applySetMetalReward();
    break;
  case SetType::ANIMAL:
    rewarded = applySetAnimalReward();
    break;
  case SetType::FIGHT:
    rewarded = applySetFightReward();
    break;
  case SetType::CROP:
    rewarded = applySetCropReward();
    break;
  case SetType::MONEY:
    moneySetRewardPending = true;
    rewarded = true;
    break;
  default:
    break;
  }
  // El set cuenta como premiado aunque a alguno no le entre el premio
  rewardedSets.insert(type);
  checkGameFinished();

  return rewarded;
}

bool World::tick() {
  if (dayIsOver()) {
    if (dayConfirmations.size() >= players.size()) {
      moneySetRewardActive = false;
      dayTick = 0;
      dayNumber++;
      endDay();
      dayConfirmations.clear();
      if (moneySetRewardPending) {
        moneySetRewardActive = true;
        moneySetRewardPending = false;
      }
      return true;
    }
    return false;
  }

  dayConfirmations.clear();
  for (auto &[id, sector] : sectors) {
    sector->tick();
  }

  dayTick++;
  return false;
}

void World::endDay() {
  Sector *farm = getSector(IdSector::FARM);
  for (auto &[playerId, player] : players) {
    bool slept = player->isSleeping();

    Sector *bedSector = nullptr;
    const Bed *ownBed = findBedOf(playerId, bedSector);
    if (ownBed) {
      respawnNextTo(*player, *bedSector, ownBed->position);
    } else if (farm) {
      respawnNextTo(*player, *farm, Position(0, 0));
    }

    player->startNewDay(slept);
  }
  for (auto &[id, sector] : sectors) {
    sector->releaseBeds();
    sector->endDay();
  }
}

Bed *World::findBedOf(int playerId, Sector *&bedSector) {
  for (auto &[id, sector] : this->sectors) {
    Bed *bed = sector->findBedOf(playerId);
    if (bed) {
      bedSector = sector.get();
      return bed;
    }
  }
  return nullptr;
}

void World::respawnNextTo(Player &player, Sector &sector, Position spot) {
  Position spawn(0, 0);
  if (!sector.findFreeNextTo(spot, spawn))
    return;
  Sector *origin = player.getActualSector();
  if (!origin)
    return;

  // Registrar supervivencia de la calavera si se sale de un nivel de caverna
  // sin haber recibido dano.
  if (origin->getId() >= IdSector::CAVERN_LEVEL_1 &&
      origin->getId() <= IdSector::CAVERN_LEVEL_10 &&
      !player.tookDamageInCavern()) {
    SetFight *fightSet = nullptr;
    for (const auto &set : sets) {
      if (set->type() == SetType::FIGHT) {
        fightSet = dynamic_cast<SetFight *>(set.get());
        break;
      }
    }
    if (fightSet) {
      bool wasComplete = fightSet->isComplete();
      fightSet->recordSkullSurvival(origin->getId());
      if (!wasComplete && fightSet->isComplete() &&
          !fightSet->isRewardApplied()) {
        applySetReward(SetType::FIGHT);
        fightSet->markRewardApplied();
      }
    }
  }

  origin->closeChestsOf(player.getId());
  std::unique_ptr<Entity> entity = origin->removeEntity(player.position);
  if (!entity)
    return;

  if (sector.tryAddEntity(entity, spawn))
    player.setActualSector(&sector);
  else
    origin->tryAddEntity(entity, player.position);
}

void World::addChat(const ChatMessageState &message) {
  chat.push_back(message);
}

void World::clearChat() { chat.clear(); }

Player *World::getPlayerByName(const std::string &name) {
  for (auto &[id, player] : this->players)
    if (player->getName() == name)
      return player;
  return nullptr;
}

bool World::dayIsOver() const {
  return allPlayersDoneForTheDay() || dayTick >= TICKS_PER_DAY;
}

void World::addADayConfirmation(int playerId) {
  if (dayIsOver())
    dayConfirmations.insert(playerId);
}

size_t World::getCabinCount() const {
  size_t count = 0;
  for (int slot = 0; slot < MAX_PLAYERS; slot++)
    if (sectors.count(cabinSectorId(slot)))
      count++;
  return count;
}
