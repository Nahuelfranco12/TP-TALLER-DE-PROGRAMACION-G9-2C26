#include "place_command.h"

#include <memory>

#include "../inventory/placeable.h"
#include "../world.h"

void PlaceCommand::execute(World &world) {
  Player *player = world.getPlayer(playerId);
  if (!player)
    return;

  Sector *sector = player->getActualSector();
  if (!sector)
    return;

  Position target = player->position.next(this->direction);
  if (!sector->isEmpty(target))
    return;

  const Item *item = player->getInventory().itemAt(slotIndex);
  const auto *placeable = dynamic_cast<const Placeable *>(item);
  if (!placeable || !placeable->canBePlacedAt(*sector, target))
    return;

  std::unique_ptr<Entity> entity = placeable->toEntity(target);
  if (sector->tryAddEntity(entity, target))
    player->getInventory().removeFromSlot(slotIndex);
}
