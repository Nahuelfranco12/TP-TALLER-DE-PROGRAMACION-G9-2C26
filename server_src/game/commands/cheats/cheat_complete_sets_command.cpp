#include "cheat_complete_sets_command.h"

#include "../../world.h"

void CheatCompleteSetsCommand::execute(World &world) {
  world.cheatCompleteAllSets();
}
