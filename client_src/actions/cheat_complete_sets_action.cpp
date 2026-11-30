#include "cheat_complete_sets_action.h"

#include "../client_protocol.h"

CheatCompleteSetsAction::CheatCompleteSetsAction() {}

void CheatCompleteSetsAction::send_by(ClientProtocol &protocol) const {
  protocol.send_complete_sets_cheat();
}
