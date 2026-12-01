#include "move_command.h"

#include "../entities/player.h"
#include "../game_constants.h"
#include "../sets/set_fight.h"
#include "../world.h"

void MoveCommand::execute(World &world) {
  Player *player = world.getPlayer(this->playerId);
  if (!player)
    return;

  MoveResult moveRes = player->move(this->direction);

  if (moveRes.success &&
      moveRes.idSector != player->getActualSector()->getId()) {
    IdSector oldSector = player->getActualSector()->getId();

    // Registrar supervivencia de la calavera al salir de un nivel de caverna
    // sin haber recibido daño
    if (oldSector >= IdSector::CAVERN_LEVEL_1 &&
        oldSector <= IdSector::CAVERN_LEVEL_10 &&
        !player->tookDamageInCavern()) {
      SetFight *fightSet = nullptr;
      for (const auto &set : world.getSets()) {
        if (set->type() == SetType::FIGHT) {
          fightSet = dynamic_cast<SetFight *>(set.get());
          break;
        }
      }
      if (fightSet) {
        bool wasComplete = fightSet->isComplete();
        fightSet->recordSkullSurvival(oldSector);
        if (!wasComplete && fightSet->isComplete() &&
            !fightSet->isRewardApplied()) {
          if (world.applySetReward(SetType::FIGHT))
              fightSet->markRewardApplied();
        }
      }
    }

    player->setActualSector(world.getSector(moveRes.idSector));
    if (oldSector != moveRes.idSector)
      player->resetCavernDamageFlag();
  }
}
