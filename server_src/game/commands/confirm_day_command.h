#ifndef CONFIRM_DAY_COMMAND_H_
#define CONFIRM_DAY_COMMAND_H_

#include "../command.h"
#include "../world.h"

class ConfirmDayCommand : public Command {
private:
  int playerId;

public:
  explicit ConfirmDayCommand(int playerId) : playerId(playerId) {}
  void execute(World &world) override { world.addADayConfirmation(playerId); }
};

#endif // CONFIRM_DAY_COMMAND_H_
