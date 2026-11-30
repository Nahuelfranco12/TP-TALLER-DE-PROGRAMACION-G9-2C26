#ifndef PLACE_ACTION_H
#define PLACE_ACTION_H

#include "../../common_src/game_dtos.h"
#include "client_action.h"

class PlaceAction : public ClientAction {
private:
  PlaceDto dto;

public:
  PlaceAction(int slotIndex, DirectionDto direction);
  void send_by(ClientProtocol &protocol) const override;
};

#endif
