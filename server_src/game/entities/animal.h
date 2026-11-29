#ifndef ANIMAL_H_
#define ANIMAL_H_

#include "../cheatable/growth_cheat.h"
#include "../game_constants.h"
#include "entity.h"

class Animal : public Entity, public IGrowthCheat {
private:
  AnimalType animalType;

public:
  Animal(Position position, AnimalType animalType)
      : Entity(position, EntityTypes::ANIMAL), animalType(animalType) {}

  ~Animal() override = default;

  AnimalType getAnimalType() const { return animalType; }

  EntityState entityState() const override {
    EntityState state = Entity::entityState();
    state.animal.type = animalType;
    return state;
  }
};

#endif // ANIMAL_H_
