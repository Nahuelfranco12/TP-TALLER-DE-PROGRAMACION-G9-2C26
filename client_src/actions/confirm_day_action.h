#ifndef CONFIRM_DAY_ACTION_H_
#define CONFIRM_DAY_ACTION_H_

#include "client_action.h"

class ConfirmDayAction : public ClientAction {
public:
    ConfirmDayAction();

    void send_by(ClientProtocol &protocol) const override;
};

#endif
