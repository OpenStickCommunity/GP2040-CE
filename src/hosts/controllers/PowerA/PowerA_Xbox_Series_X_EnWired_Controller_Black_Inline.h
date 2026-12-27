#pragma once
#include "hosts/HostController.h"

HOST_CONTROLLER(PowerA_Xbox_Series_X_EnWired_Controller_Black_Inline) {
    .name = "PowerA Xbox Series X EnWired Controller - Black Inline",
    .protocol = HostProtocol::XboxOne,
    .ids = { {0x20D6, 0x2001} },
};
