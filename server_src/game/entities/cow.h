#ifndef COW_H_
#define COW_H_

#include "../cheatable/growth_cheat.h"
#include "../game_constants.h"
#include "../inventory/cow_milk.h"
#include "animal.h"
#include "collectable.h"

#include <memory>

class Cow : public Animal, public ICollectable {
private:
  size_t progress;
  size_t ticksToBeReady;

public:
  explicit Cow(Position position, size_t progress = 0)
      : Animal(position, AnimalType::COW), progress(progress),
        ticksToBeReady(TICKS_FOR_MILK) {}

  void tick() override {
    if (progress < ticksToBeReady)
      progress += 1;
  }

  bool canCollect() const override {
    if (progress >= ticksToBeReady)
      return true;
    return false;
  }

  std::unique_ptr<Item> collect() override {
    if (canCollect()) {
      progress = 0;
      return std::make_unique<CowMilk>(PRICE_MILK);
    }
    return nullptr;
  }

  double energyCost() const override { return ENERGY_COST_COLLECT_ANIMAL; }

  /*
   * IGrowthCheat
   */
  void growthCheat() override { progress = ticksToBeReady; }

  EntityState entityState() const override {
    EntityState state = Animal::entityState();
    state.animal.is_ready = canCollect();
    state.animal.progress = this->progress;
    return state;
  }

  bool removeOnCollect() const override { return false; }
};

#endif // COW_H_
