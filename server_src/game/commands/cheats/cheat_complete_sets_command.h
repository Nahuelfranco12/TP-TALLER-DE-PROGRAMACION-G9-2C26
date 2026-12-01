#ifndef CHEAT_COMPLETE_SETS_COMMAND_H_
#define CHEAT_COMPLETE_SETS_COMMAND_H_

#include "../../../../common_src/game_dtos.h"
#include "../../command.h"

class CheatCompleteSetsCommand : public Command {
private:
  int playerId;

public:
  explicit CheatCompleteSetsCommand(int playerId) : playerId(playerId) {}

  void execute(World &world) override;
};

#endif // CHEAT_COMPLETE_SETS_COMMAND_H_
