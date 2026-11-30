#ifndef CHEAT_COMPLETE_SETS_ACTION_H
#define CHEAT_COMPLETE_SETS_ACTION_H

#include "client_action.h"

class CheatCompleteSetsAction : public ClientAction {
public:
  CheatCompleteSetsAction();
  void send_by(ClientProtocol &protocol) const override;
};

#endif // CHEAT_COMPLETE_SETS_ACTION_H
