#include "mine_command.h"

#include "../entities/mineral.h"

void MineCommand::execute(World &world) {
  Player *player = world.getPlayer(this->playerId);
  if (!player)
    return;

  const Sector *sector = player->getActualSector();
  if (!sector)
    return;

  Position targetPos = player->position.next(this->direction);
  Entity *entity = sector->getEntity(targetPos);
  if (!entity)
    return;

  Mineral *mineral = dynamic_cast<Mineral *>(entity);
  if (!mineral)
    return;

  player->mine(*mineral);
}
