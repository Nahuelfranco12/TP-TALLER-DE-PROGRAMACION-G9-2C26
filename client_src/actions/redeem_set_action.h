#ifndef REDEEM_SET_ACTION_H
#define REDEEM_SET_ACTION_H

#include "../../common_src/game_dtos.h"
#include "client_action.h"

class RedeemSetAction : public ClientAction {
private:
  RedeemSetDto dto;

public:
  RedeemSetAction(int setIndex, int slotIndex, int amount);

  void send_by(ClientProtocol &protocol) const override;
};

#endif
