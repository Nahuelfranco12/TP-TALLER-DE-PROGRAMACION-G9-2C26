#include "confirm_day_action.h"

ConfirmDayAction::ConfirmDayAction() {}

void ConfirmDayAction::send_by(ClientProtocol &protocol) const {
    protocol.send_confirm_day();
}