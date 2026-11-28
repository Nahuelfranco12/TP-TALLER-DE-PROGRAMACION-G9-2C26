#ifndef ENTITY_H_
#define ENTITY_H_

#include "../../world_state.h"
#include "../position.h"

class Entity {
private:
  EntityTypes entityType;

public:
  Position position;

  Entity(Position position, EntityTypes type)
      : entityType(type), position(position) {}
  virtual ~Entity() = default;

  void setPosition(Position newPosition) { this->position = newPosition; }
  virtual EntityTypes getType() const { return this->entityType; }

  virtual EntityState entityState() const {
    return EntityState{.type = entityType, .position = position};
  }

  virtual bool canUseDoors() const { return false; }

  virtual void tick() {}
};

#endif // ENTITY_H_
