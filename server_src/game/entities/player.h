#ifndef PLAYER_H_
#define PLAYER_H_

#include <cstdlib>
#include <memory>
#include <string>
#include <utility>

#include "../../world_state.h"
#include "../game_constants.h"
#include "../inventory/bed_item.h"
#include "../inventory/inventory.h"
#include "../inventory/seed.h"
#include "../move_result.h"
#include "entity.h"
#include "player_outfit.h"

class Sector;   // forward declaration
class Mineral;  // forward declaration
class Enemy;    // forward declaration
class Merchant; // forward declaration

struct PendingGift {
  int giverId = 0;
  int slotIndex = 0;
  ItemState item{};
};

class Player : public Entity {
private:
  int id;
  std::string name;
  double life;
  double energy;
  int coins;
  PlayerOutfit outfit;

  DirectionDto facing = DirectionDto::Down;
  Tool *actualTool = nullptr;
  Merchant *talkingTo = nullptr;
  PendingGift pendingGift{};
  Inventory inventory;
  Sector *actualSector;

  bool sleeping = false;
  bool tookDamageInCavernFlag = false;

  int ticksPerMove = PLAYER_TICKS_PER_STEP;
  int moveCooldown = 0;

public:
  Player(Position position, int id, const std::string &name,
         Sector *actualSector, PlayerOutfit outfit,
         int coins = (rand() % 100 + 1))
      : Entity(position, EntityTypes::PLAYER), id(id), name(name), life(100),
        energy(100), coins(coins), outfit(outfit),
        inventory(MAX_INVENTORY_ITEMS, MAX_INVETORY_STACK),
        actualSector(actualSector) {
    this->inventory.addTool(std::make_unique<Tool>(AvailableTools::PICKAXE));
    this->inventory.addTool(std::make_unique<Tool>(AvailableTools::SWORD));
    this->inventory.addTool(std::make_unique<Tool>(AvailableTools::SHOVEL));
    this->inventory.addTool(
        std::make_unique<Tool>(AvailableTools::WATERING_CAN));

    this->inventory.addItem(std::make_unique<BedItem>(id));

    for (int i = 0; i < 5; i++) {
      this->inventory.addItem(
          std::make_unique<Seed>(10, CropTypes::STRAWBERRY));
    }

    this->actualTool = this->inventory.getTool(AvailableTools::PICKAXE);
  }

  void setCoins(int newCoins) {
    if (newCoins >= 0)
      this->coins = newCoins;
  }

  void acquireCoins(size_t count) {
      this->coins += count;
  }

  void spendCoins(size_t count) {
      int gasto = static_cast<int>(count);
      if (this->coins >= gasto)
          this->coins -= gasto;
      else
          this->coins = 0;
  }

  MoveResult move(DirectionDto direction);
  void toggleRunCheat();
  bool mine(Mineral &mineral);
  bool attack(Enemy &enemy);
  void selectTool(AvailableTools tool);

  // getters
  Tool *getSelectedTool();
  int getId() const { return id; }
  const std::string &getName() const { return name; }
  Sector *getActualSector() { return actualSector; }
  void setActualSector(Sector *s) { actualSector = s; }
  double getLife() const { return life; }
  double getEnergy() const { return energy; }
  size_t getCoins() const { return coins; }
  Inventory &getInventory() { return inventory; }

  /*
   * Regalos
   */
  bool hasPendingGift() const { return pendingGift.item.count > 0; }
  const PendingGift &getPendingGift() const { return pendingGift; }
  void setPendingGift(const PendingGift &gift) { pendingGift = gift; }
  void clearPendingGift() { pendingGift = PendingGift{}; }

  /*
   * Energia
   */
  bool hasEnergy(size_t cost);
  bool spendEnergy(size_t cost);
  void setLife(double value);
  void setEnergy(double value);
  void restoreEnergy(size_t amount);
  bool isBadlyHurt() const;
  bool isExhausted() const;

  bool tookDamageInCavern() const { return tookDamageInCavernFlag; }
  void resetCavernDamageFlag() { tookDamageInCavernFlag = false; }

  /*
   * Daño
   */
  void takeDamage(double amount);
  bool isUnconscious() const { return life <= 0 || energy <= 0; }

  void startNewDay(bool sleptInBed);

  /*
   * Tradeo
   */
  int buy(const Item &sample, int price, int amount);
  bool sell(const Item &sample, int price, int amount, int &earned);

  void startTalkingTo(Merchant &merchant) { talkingTo = &merchant; }
  Merchant *getTalkingTo() const { return talkingTo; }

  /*
   * Dormir
   */
  bool isSleeping() const { return sleeping; }
  void goToSleep() { sleeping = true; }
  void wakeUp() { sleeping = false; }
  bool isDoneForTheDay() const { return sleeping || isUnconscious(); }

  bool canUseDoors() const override { return true; }

  /*
   * State
   */
  PlayerState state() const;
  void tick() override;
  EntityState entityState() const override {
    EntityState entity_state = Entity::entityState();
    entity_state.playerId = id;
    return entity_state;
  }
};

#endif // PLAYER_H_
