#ifndef CHICKEN_H_
#define CHICKEN_H_

#include "../game_constants.h"
#include "../inventory/chicken_egg.h"
#include "animal.h"
#include "collectable.h"

#include <memory>

class Chicken : public Animal, public ICollectable {
private:
  size_t progress;
  size_t ticksToBeReady;

public:
  explicit Chicken(Position position, size_t progress = 0)
      : Animal(position, AnimalType::CHICKEN), progress(progress),
        ticksToBeReady(TICKS_FOR_EGG) {}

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
      return std::make_unique<ChickenEgg>(PRICE_EGG);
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

#endif // CHICKEN_H_
