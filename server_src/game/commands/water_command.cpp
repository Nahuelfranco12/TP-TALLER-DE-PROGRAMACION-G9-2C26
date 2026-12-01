#include "water_command.h"

#include "../entities/waterable.h"
#include "../world.h"

void WaterCommand::execute(World &world) {
  Player *player = world.getPlayer(this->playerId);
  if (!player)
    return;

  const Tool *tool = player->getSelectedTool();
  if (!tool || tool->toolType != AvailableTools::WATERING_CAN)
    return;

  Position target = player->position.next(direction);
  const Sector *sector = player->getActualSector();
  if (!sector)
    return;

  Entity *entity = sector->getEntity(target);
  if (!entity)
    return;

  IWaterable *waterable = dynamic_cast<IWaterable *>(entity);
  if (!waterable || !waterable->needsWater())
    return;

  if (!player->spendEnergy(waterable->waterEnergyCost()))
    return;

  waterable->water();
}
