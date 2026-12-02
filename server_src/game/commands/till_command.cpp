#include "till_command.h"

#include "../world.h"

void TillCommand::execute(World &world) {
  Player *player = world.getPlayer(this->playerId);
  if (!player)
    return;

  const Tool *tool = player->getSelectedTool();
  if (!tool || tool->toolType != AvailableTools::SHOVEL)
    return;

  Sector *sector = player->getActualSector();
  if (!sector)
    return;

  Position targetPos = player->position.next(this->direction);
  sector->till(targetPos);
}
