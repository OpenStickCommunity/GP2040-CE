#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Arc_Lightning) {
    .name = "PowerA Xbox Series X EnWired Controller Arc Lightning",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x20D6, 0x2018} },
};
