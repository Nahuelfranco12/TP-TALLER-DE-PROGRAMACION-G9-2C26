#ifndef CROP_H_
#define CROP_H_

#include <cstddef>
#include <memory>

#include "../cheatable/growth_cheat.h"
#include "../game_constants.h"
#include "../inventory/crop_item.h"
#include "collectable.h"
#include "crop_config.h"
#include "entity.h"
#include "waterable.h"

class Crop : public Entity,
             public ICollectable,
             public IWaterable,
             public IGrowthCheat {
private:
  CropTypes type;
  const CropConfig &config;

  size_t growthTicks = 0;
  size_t sinceWatered;
  size_t thirstyTicks = 0;
  size_t readyTicks = 0;
  size_t extraHarvestsLeft;
  double luck;

  size_t totalGrowthTicks() const { return config.daysToGrow * TICKS_PER_DAY; }
  size_t waterIntervalTicks() const {
    return TICKS_PER_DAY / config.wateringsPerDay;
  }
  bool fullyGrown() const { return growthTicks >= totalGrowthTicks(); }

public:
  Crop(Position position, CropTypes type, size_t growthTicks = 0,
       size_t sinceWatered = 0, size_t thirstyTicks = 0, size_t readyTicks = 0,
       size_t extraHarvestLeft = 0, double luck = 0);
  CropTypes getCropType() const { return type; }

  CropGrowth growth() const;
  CropQuality quality() const;
  double price() const;

  bool needsWater() const override;
  bool water() override;
  double waterEnergyCost() const override { return ENERGY_COST_WATER; }

  bool canCollect() const override { return fullyGrown(); }
  std::unique_ptr<Item> collect() override;
  bool removeOnCollect() const override { return extraHarvestsLeft == 0; }
  double energyCost() const override { return ENERGY_COST_HARVEST_CROP; }

  void forceWater() { sinceWatered = 0; }

  void growthCheat() override { growthTicks = totalGrowthTicks(); }

  void tick() override;
  EntityState entityState() const override;
};

#endif // CROP_H_
