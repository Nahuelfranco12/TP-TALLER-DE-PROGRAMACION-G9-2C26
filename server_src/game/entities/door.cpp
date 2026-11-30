#include "door.h"

#include <memory>
#include <utility>

#include "../sectors/sector.h"

bool Door::moveEntity(std::unique_ptr<Entity> &entity, Position &outDestine) {
  if (this->destineSector.canMoveTo(this->destinePosition) &&
      this->destineSector.tryAddEntity(entity, this->destinePosition)) {
    outDestine = this->destinePosition;
    return true;
  }

  Position freePosition(0, 0);
  if (!this->destineSector.findFreeNextTo(this->destinePosition, freePosition))
    return false;

  if (!this->destineSector.tryAddEntity(entity, freePosition))
    return false;

  outDestine = freePosition;
  return true;
}
